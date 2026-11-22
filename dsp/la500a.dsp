// JLM Audio LA500A « Levelling Amplifier » : compresseur à cellule optique au format 500 (esprit LA-2A / LA-3A),
// avec la carte d'entrée/sortie JLM BIO500v2 (récepteur symétrique à ampli-op, sortie ampli discret JLM99V,
// transformateur de sortie 1:1 optionnel).
//
// Chaîne simulée (tensions en volts crête, 0 dBFS = +22 dBu) :
//   entrée -> cellule optique (photorésistance en diviseur : gain = 1 / (1 + c), c = conductance relative)
//   -> gain de rattrapage (Makeup) -> sortie symétrique JLM99V (écrêtage doux vers +28 dBu)
//   -> transformateur de sortie (si monté).
//   Détection en contre-réaction (comme le LA-2A) : prise après la cellule, filtre passe-haut commutable
//   (Flat / 200 Hz / 100 Hz), redressement, persistance de la source lumineuse (~20 ms), puis la photorésistance :
//   attaque ~10 ms à 3:1 (environ trois fois plus lente avec la tirette Attack Slow), relâchement en deux temps : une partie rapide (~60 ms)
//   et une « mémoire » lente (0,5 à 5 s) qui ne se charge que si la compression dure : c'est ce qui rend le
//   relâchement dépendant du programme.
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

// ---------- correspondances des boutons (estimées) ----------
RATIO = ba.selectn(3, int(ratioPos), 3.0, 10.0, 5.0);
thrDbu = 20.0 - 4.0 * seuil;                       // Min : +20 dBu (presque rien), Max : -20 dBu
thrPk = 0.7746 * sqrt(2.0) * db2lin(thrDbu);        // seuil en volts crête
gMakeup = db2lin(3.0 * makeup);                     // 0 à +30 dB

// ---------- filtre de la détection : passe-haut du 2e ordre ----------
scFiltre(x) = ba.selectn(3, int(hpfPos), x, fi.highpass(2, 200.0, x), fi.highpass(2, 100.0, x));

// ---------- photorésistance : légère non-linéarité (harmonique 2 discret, proportionnel à la compression) ----------
// environ 0,2 % d'harmonique 2 à +4 dBu avec 10 dB de réduction
cellule(c, v) = y + 0.0038 * (c / (1.0 + c)) * y * y
with { y = v / (1.0 + c); };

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
// états : e (lumière), f (conductance rapide), s (mémoire lente), h (« fatigue » de la cellule, 0 à 1)
KNEE = 6.0;
genou(o) = select2(o > KNEE / 2.0, select2(o > 0.0 - KNEE / 2.0, 0.0, (o + KNEE / 2.0) ^ 2 / (2.0 * KNEE)), o);
kEL = exp(-1.0 / (0.020 * SR));                          // persistance de la lumière
kA = 1.0 - exp(-1.0 / (select2(lent, 0.025, 0.100) * SR));  // attaque (divisée par le ratio dans la boucle)
kRF = exp(-1.0 / (0.060 * SR));                          // relâchement rapide
kCS = 1.0 - exp(-1.0 / (0.6 * SR));                      // charge de la mémoire lente
kHU = 1.0 - exp(-1.0 / (5.0 * SR));                      // la cellule « se fatigue » en 5 s de compression
kHD = exp(-1.0 / (20.0 * SR));                           // et récupère en 20 s
// La détection regarde la sortie de la cellule (contre-réaction). Pour éviter que la persistance de la lumière
// ne fasse « pomper » la boucle, on suit l'enveloppe de l'entrée filtrée et on lui retire la réduction en cours :
// en régime établi, c'est exactement le niveau de sortie (même courbe statique qu'une vraie contre-réaction).
detecteur(e, f, s, h, c, x) = en, fn, sn, hn
with {
  en = max(abs(scFiltre(x)), e * kEL);
  over = 20.0 * log10(max(en, 1e-9) / thrPk) - grdb(c);
  grCible = min((RATIO - 1.0) * genou(over), 40.0);
  cible = db2lin(grCible) - 1.0;
  // attaque : suivie en dB (la boucle de contre-réaction reste douce) ; relâchement : décharge de la conductance
  fAtt = db2lin(fdb + kA * (grCible - fdb)) - 1.0 with { fdb = 20.0 * log10(1.0 + f); };
  fn = select2(cible > f, cible + (f - cible) * kRF, fAtt);
  ts = 0.45 * fn;
  kRS = exp(-1.0 / ((0.5 + 4.5 * h) * SR));             // relâchement lent : 0,5 s à 5 s selon l'historique
  sn = select2(ts > s, ts + (s - ts) * kRS, s + kCS * (ts - s));
  hn = select2(fn > 0.26, h * kHD, h + kHU * (1.0 - h));  // compression de plus de 2 dB
};

// ---------- VU-mètre (0 VU = +4 dBu, constante de 65 ms) et réduction de gain ----------
vu(v) = v * v : si.smooth(ba.tau2pole(0.065)) : sqrt : max(1e-6) : /(1.228) : ba.linear2db;
grdb(c) = 20.0 * log10(1.0 + c);

// ---------- deux canaux ----------
apres(y) = y * gMakeup : sortieAmp : trafoSortie : fi.highpass(1, 1.6) : /(VREF);   // liaison 10 µF / 10 kΩ de la BIO500v2

process = coeur ~ (si.bus(8)) : (si.block(8), _, _)
with {
  coeur(eL, fL, sL, hL, eR, fR, sR, hR, xl, xr) = eLn, fLn, sLn, hLn, eRn, fRn, sRn, hRn,
        attach(attach(outL, mgr), mvo), outR
  with {
    cL0 = max(fL, sL);
    cR0 = max(fR, sR);
    cL = select2(liee, cL0, max(cL0, cR0));
    cR = select2(liee, cR0, max(cL0, cR0));
    yl = cellule(cL, xl * VREF);
    yr = cellule(cR, xr * VREF);
    eLn = detecteur(eL, fL, sL, hL, cL, xl * VREF) : (_, !, !, !);
    fLn = detecteur(eL, fL, sL, hL, cL, xl * VREF) : (!, _, !, !);
    sLn = detecteur(eL, fL, sL, hL, cL, xl * VREF) : (!, !, _, !);
    hLn = detecteur(eL, fL, sL, hL, cL, xl * VREF) : (!, !, !, _);
    eRn = detecteur(eR, fR, sR, hR, cR, xr * VREF) : (_, !, !, !);
    fRn = detecteur(eR, fR, sR, hR, cR, xr * VREF) : (!, _, !, !);
    sRn = detecteur(eR, fR, sR, hR, cR, xr * VREF) : (!, !, _, !);
    hRn = detecteur(eR, fR, sR, hR, cR, xr * VREF) : (!, !, !, _);
    outL = apres(yl);
    outR = apres(yr);
    mgr = max(grdb(cL), grdb(cR)) : hbargraph("h:Mètres/Réduction[unit:dB]", 0, 40);
    mvo = max(vu(outL * VREF), vu(outR * VREF)) : hbargraph("h:Mètres/VU sortie", -60, 10);
  };
};
