// JLM Audio LA500A « Levelling Amplifier » : compresseur à cellule optique au format 500 (esprit LA-2A / LA-3A),
// avec la carte d'entrée/sortie JLM BIO500v2 (récepteur symétrique à ampli-op, sortie ampli discret JLM99V,
// transformateur de sortie 1:1 optionnel).
//
// Chaîne simulée (tensions en volts crête, 0 dBFS = +22 dBu) :
//   entrée -> cellule optique (photorésistance en diviseur : gain = 1 / (1 + c), c = conductance relative)
//   -> gain de rattrapage (Makeup) -> sortie symétrique JLM99V (écrêtage doux vers +28 dBu)
//   -> transformateur de sortie (si monté).
//   Détection en contre-réaction (comme le LA-2A) : filtre passe-haut commutable (Flat / 200 Hz / 100 Hz),
//   redressement, lumière qui monte en ~2 ms et persiste ~50 ms, puis la photorésistance.
//   v0.3 : pentes, seuils, temps, réponse et harmoniques RECALÉS sur les mesures du module d'Ali (2026-12-20,
//   THRES à 9 h, MAKEUP au minimum) : voir outils/recalage_2026_12_20/ et README.
//
// Le schéma fourni (BIO500v2) ne couvre que la carte d'entrée/sortie ; la partie compression est estimée
// d'après le comportement connu des cellules optiques de type T4 : voir README.

declare name "LA500A";
declare author "Ali (simulation Claude)";
import("stdfaust.lib");

SR = ma.SR;
T = 1.0 / SR;
VREF = 13.8;                     // volts crête pour 0 dBFS (+22 dBu)

// ---------- commandes (même disposition que la façade) ----------
// Ratio, inverseur à 3 positions : haut = 3:1, milieu = 10:1, bas = 5:1 (ordre lu sur la façade)
ratioPos = nentry("h:Façade/[0]Ratio", 0, 0, 2, 1);
// Filtre de la détection : haut = Flat, milieu = 200 Hz, bas = 100 Hz
hpfPos   = nentry("h:Façade/[1]Filtre détection", 0, 0, 2, 1);
seuil    = hslider("h:Façade/[2]Seuil", 5, 0, 10, 0.01);           // Thres, Min (0) à Max (10)
lent     = checkbox("h:Façade/[3]Attaque lente");                   // tirette Attack Slow
makeup   = hslider("h:Façade/[4]Gain", 1, 0, 10, 0.01);            // Makeup, Min (0) à Max (10)
liee     = checkbox("h:Façade/[5]Stéréo liée");                     // tirette Stereo Link
transfo  = checkbox("h:Réglages internes/[0]Transfo de sortie");    // transfo 1:1 optionnel de la BIO500v2

db2lin(d) = pow(10.0, d / 20.0);
sgn(x) = (x > 0) - (x < 0);

// ---------- correspondances des boutons (recalées sur les mesures du 2026-12-20) ----------
// Mesures : THRES à 9 h (= 2 sur 10), MAKEUP au minimum (gain unité), sinus 1 kHz.
// Pente réelle et seuil réel de chaque position de l'inverseur RATIO (le seuil bouge avec le ratio) :
//   3:1 -> pente 2,4:1, coude à -8,8 dBFS ; 5:1 -> 5,3:1, -13,3 dBFS ; 10:1 -> 7,7:1, -13,9 dBFS.
// Tirette ATTACK SLOW tirée : le module compresse 6,9 dB plus tôt, avec une pente plus douce (3,5:1 au lieu de 5,3:1),
// une attaque et un relâchement un peu PLUS rapides et nettement plus d'harmonique 2 (mesuré, contre-intuitif).
RATIO0 = ba.selectn(3, int(ratioPos), 2.4, 7.7, 5.3);
RATIO = select2(lent, RATIO0, 1.0 + (RATIO0 - 1.0) * 0.581);
thrOffset = ba.selectn(3, int(ratioPos), 4.49, -0.58, 0.0) + select2(lent, 0.0, -6.88);
thrDbu = 15.53 - 4.0 * seuil + thrOffset;              // 5:1, THRES à 2 (9 h) : coude mesuré à -13,3 dBFS (sinus 1 kHz)
thrPk = 0.7746 * sqrt(2.0) * db2lin(thrDbu);        // seuil en volts crête
gMakeup = db2lin(3.0 * makeup);                     // 0 à +30 dB (minimum = gain unité, mesuré)

// ---------- filtre de la détection : passe-haut du 1er ordre ----------
// 200 Hz : mesuré (-7,6 dB de détection à 100 Hz, -0,3 dB à 1 kHz) = 1er ordre vers 220 Hz.
// 100 Hz : aucun effet mesuré sur l'appareil (à vérifier) ; on garde un 1er ordre à 100 Hz.
scFiltre(x) = ba.selectn(3, int(hpfPos), x, fi.highpass(1, 220.0, x), fi.highpass(1, 100.0, x));

// ---------- photorésistance ----------
// La cellule suit aussi un peu le signal lui-même (ondulation de la lumière) : c'est ce qui donne l'harmonique 3
// mesurée dans le grave en mode normal (redressement double alternance) et la forte harmonique 2 avec ATTACK SLOW.
ondulation(x) = r : fi.lowpass(1, 70.0) : fi.highpass(2, 30.0)
with { r = select2(lent, abs(x), max(x, 0.0) * 2.0); };
cellule(c, m, v) = v / (1.0 + c * max(0.3, 1.0 + m));

// ---------- étage de sortie JLM99V (sortie symétrique, rails ±16 V : écrêtage doux vers ±27 V crête) ----------
sortieAmp(v) = v / pow(1.0 + pow(abs(v) / 27.0, 8.0), 0.125);

// ---------- transformateur de sortie 1:1 (optionnel) : modèle en flux (inductance non linéaire + hystérésis) ----------
// attaqué par l'ampli discret (faible impédance de source) : très peu de distorsion, sauf dans le grave à fort niveau.
trafoFlux(alpha, g, dg, zm, sig) = step ~ (_, _) : (!, !, _)
with {
  step(phi, z, v) = nphi, nz, (nphi - phi) / T
  with {
    pp = phi + T * v;
    d1 = dg(pp);
    nphi = (phi + T * v - T * alpha * (g(pp) - d1 * pp + z)) / (1.0 + T * alpha * d1);
    d = nphi - phi;
    nz = max(-zm, min(zm, z + sig * d * (1.0 - sgn(d) * z / zm)));
  };
};
PST = 0.12;
gT(p) = p + p * pow(p / PST, 4.0);
dgT(p) = 1.0 + 5.0 * pow(p / PST, 4.0);
trafoSortie(v) = select2(transfo, v, v : trafoFlux(2.0 * ma.PI * 1.5, gT, dgT, 0.05 * PST, 0.1));

// ---------- détection et cellule optique : un pas de calcul ----------
// états : e (lumière), f (réduction rapide, en conductance), s et u (mémoires de la cellule)
// Constantes ajustées sur les salves mesurées (longues 2 s à -10 dBFS, courtes 0,2 s à -6 dBFS) :
//   attaque d'autant plus rapide que le dépassement est grand (en dB, loi quadratique) ;
//   relâchement en trois temps : ~20 ms, ~54 ms et ~280 ms (la dernière, 63 % de la réduction, se charge en ~4 s).
//   ATTACK SLOW : attaque x0,71, relâchements x0,62, mémoires x0,91.
KNEE = 1.0;
genou(o) = select2(o > KNEE / 2.0, select2(o > 0.0 - KNEE / 2.0, 0.0, (o + KNEE / 2.0) ^ 2 / (2.0 * KNEE)), o);
kAE = 1.0 - exp(-1.0 / (0.002 * SR));
kEL = exp(-1.0 / (0.050 * SR));                          // persistance de la lumière (50 ms : le grave est détecté comme le médium, mesuré)
KREL = select2(lent, 1.0, 0.6156);
KMEM = select2(lent, 1.0, 0.9066);
TA = 1.125 * select2(lent, 1.0, 0.7137);
BETA = 0.0337;
kRF = 1.0 - exp(-1.0 / (0.05441 * KREL * SR));
GAM = 1.2161 * KMEM;
GAM3 = 0.6317 * KMEM;
kCS = 1.0 - exp(-1.0 / (4.305 * SR));
kRS = 1.0 - exp(-1.0 / (0.01934 * KREL * SR));
kRU = 1.0 - exp(-1.0 / (0.2836 * KREL * SR));
detecteur(e, f, s, u, c, x) = en, fn, sn, un
with {
  rx = abs(scFiltre(x));
  en = select2(rx > e, e * kEL, e + (rx - e) * kAE);    // la lumière monte en ~2 ms : les crêtes brèves comptent moins (bruit rose mesuré)
  over = 20.0 * log10(max(en, 1e-9) / thrPk) - grdb(c);
  grCible = min((RATIO - 1.0) * genou(over), 40.0);
  cible = db2lin(grCible) - 1.0;
  fdb = 20.0 * log10(1.0 + f);
  ex = grCible - fdb;
  fAtt = db2lin(fdb + ex * (1.0 - exp(0.0 - (1.0 + BETA * ex * ex) / (TA * SR)))) - 1.0;
  fn = select2(cible > f, f + (cible - f) * kRF, fAtt);
  ts = GAM * fn;
  sn = select2(ts > s, s + (ts - s) * kRS, s + (ts - s) * kCS);
  tu = GAM3 * fn;
  un = select2(tu > u, u + (tu - u) * kRU, u + (tu - u) * kCS);
};

// ---------- VU-mètre (0 VU = +4 dBu, constante de 65 ms) et réduction de gain ----------
vu(v) = v * v : si.smooth(ba.tau2pole(0.065)) : sqrt : max(1e-6) : /(1.228) : ba.linear2db;
grdb(c) = 20.0 * log10(1.0 + c);

// ---------- deux canaux ----------
// Couleur mesurée sur le module d'Ali (2026-12-20, sans compression) : harmonique 3 dans le grave à bas niveau
// (-50 dB à 100 Hz / -20 dBFS, -57 dB à -10 dBFS, presque rien à 1 kHz), typique d'un transformateur,
// et chute du grave (-2,8 dB à 20 Hz, -0,8 dB à 50 Hz, -0,35 dB à 100 Hz). (-0,2 dB à 20 kHz : négligé.)
couleurGrave(x) = x + CK * p * p * p / (CP * CP + p * p)
with { p = x : fi.lowpass(1, 30.0); };
CK = 0.0948;
CP = 0.0214;
reponse = fi.highpass(1, 18.6) : (_ <: _, (fi.lowpass(1, 155.0) : *(0.0435)) : -);
apres(y) = y * gMakeup : sortieAmp : trafoSortie : fi.highpass(1, 1.6) : /(VREF) : couleurGrave : reponse;   // liaison 10 µF / 10 kΩ de la BIO500v2

DM = select2(lent, dmN, dmS);
dmN = 0.55;
dmS = 0.28;
process = coeur ~ (si.bus(8)) : (si.block(8), _, _)
with {
  coeur(eL, fL, sL, uL, eR, fR, sR, uR, xl, xr) = eLn, fLn, sLn, uLn, eRn, fRn, sRn, uRn,
        attach(attach(outL, mgr), mvo), outR
  with {
    cL0 = max(max(fL, sL), uL);
    cR0 = max(max(fR, sR), uR);
    cL = select2(liee, cL0, max(cL0, cR0));
    cR = select2(liee, cR0, max(cL0, cR0));
    envL = max(abs(xl * VREF), eL * kEL) + 1e-6;
    envR = max(abs(xr * VREF), eR * kEL) + 1e-6;
    yl = cellule(cL, DM * ondulation(xl * VREF) / envL, xl * VREF);
    yr = cellule(cR, DM * ondulation(xr * VREF) / envR, xr * VREF);
eLn = detecteur(eL, fL, sL, uL, cL, xl * VREF) : (_, !, !, !);
    fLn = detecteur(eL, fL, sL, uL, cL, xl * VREF) : (!, _, !, !);
    sLn = detecteur(eL, fL, sL, uL, cL, xl * VREF) : (!, !, _, !);
    uLn = detecteur(eL, fL, sL, uL, cL, xl * VREF) : (!, !, !, _);
eRn = detecteur(eR, fR, sR, uR, cR, xr * VREF) : (_, !, !, !);
    fRn = detecteur(eR, fR, sR, uR, cR, xr * VREF) : (!, _, !, !);
    sRn = detecteur(eR, fR, sR, uR, cR, xr * VREF) : (!, !, _, !);
    uRn = detecteur(eR, fR, sR, uR, cR, xr * VREF) : (!, !, !, _);
    outL = apres(yl);
    outR = apres(yr);
    mgr = max(grdb(cL), grdb(cR)) : hbargraph("h:Mètres/Réduction[unit:dB]", 0, 40);
    mvo = max(vu(outL * VREF), vu(outR * VREF)) : hbargraph("h:Mètres/VU sortie", -60, 10);
  };
};
