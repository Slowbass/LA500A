# LA500A (simulation)

Simulation en VST3 du compresseur optique **JLM Audio LA500A « Levelling Amplifier »** (format 500, esprit
LA-2A / LA-3A), avec la carte d'entrée/sortie **JLM BIO500v2**. Écrite en [Faust](https://faust.grame.fr),
emballée avec [JUCE](https://juce.com).

![Interface](docs/interface.png)

L'interface reprend la façade noire de l'appareil, posée à la verticale comme un module 500 : VU-mètre à aiguille
en haut, inverseurs RATIO / METER / SC HPF (cliquer au-dessus, au milieu ou en dessous du levier), puis les boutons
THRES et MAKEUP. Les pastilles orange (ATTACK SLOW) et bleue (STEREO LINK) s'allument quand la tirette est tirée.
La petite pastille TRANSFO en bas à droite est le réglage interne du transformateur de sortie.
La fenêtre s'agrandit ou se réduit par le coin en bas à droite. Les paramètres n'ont pas changé depuis la v0.1.

Commandes, comme la façade : THRES et MAKEUP (MIN à MAX), RATIO (3:1 / 10:1 / 5:1), SC HPF (FLAT / 200 Hz /
100 Hz), METER (GR / OFF / VU), tirettes ATTACK SLOW et STEREO LINK ; en réglage interne, le transformateur de
sortie optionnel de la BIO500v2. Repère de niveau : 0 dBFS = +22 dBu, 0 VU = +4 dBu.

## Ce qui est simulé (v0.3, recalée sur le module d'Ali)

Mesures du 2026-12-20 avec le plugin Mesure Avant / Mesure Après, THRES à 9 h et MAKEUP au minimum.
Points = l'appareil, traits = le plugin :

![Comparaison mesure / plugin](docs/comparaison_mesure_2026_12_20.png)

| Étage | Modèle (mesuré) |
|---|---|
| Pente et seuil | dépendent de la position RATIO : 3:1 → pente réelle 2,4:1, coude à −8,8 dBFS ; 5:1 → 5,3:1, −13,3 dBFS ; 10:1 → 7,7:1, −13,9 dBFS (THRES à 9 h). Genou franc (1 dB). |
| ATTACK SLOW | sur ce module, la tirette ne ralentit pas l'attaque : le coude descend de 6,9 dB, la pente s'adoucit (3,5:1 au lieu de 5,3:1), l'attaque et le relâchement sont un peu plus rapides et l'harmonique 2 monte fortement (−28 dB à 100 Hz avec 7 dB de réduction) |
| Attaque | d'autant plus rapide que le dépassement est grand : 63 % en ~50 ms (5:1, salve à −10 dBFS), ~16 ms à 10:1, ~7 ms sur une salve forte |
| Relâchement | en trois temps (~20 ms, ~55 ms, ~280 ms) ; la partie lente se charge si la compression dure. Retour complet en ~1 s |
| Détection | lumière qui monte en ~2 ms (les crêtes brèves comptent moins, d'où la réaction mesurée au bruit rose) et persiste ~50 ms |
| SC HPF 200 Hz | 1er ordre vers 220 Hz (mesuré : −7,6 dB de détection à 100 Hz) |
| SC HPF 100 Hz | aucun effet mesuré sur le module (à vérifier) ; le plugin garde un 1er ordre à 100 Hz |
| Ondulation de la cellule | harmonique 3 dans le grave en compression (−34 dB à 100 Hz avec 7 dB de réduction) |
| Couleur de sortie | harmonique 3 dans le grave à bas niveau (−50 dB à 100 Hz / −20 dBFS), typique d'un transformateur, et chute du grave : −2,8 dB à 20 Hz, −0,8 dB à 50 Hz, −0,4 dB à 100 Hz |
| Carte BIO500v2 | sortie symétrique de l'ampli discret JLM99V (écrêtage doux vers +27 dBu) ; MAKEUP au minimum = gain unité (mesuré) |
| Transfo de sortie (réglage interne) | ancien modèle générique de saturation, désactivé par défaut (la couleur mesurée est déjà incluse) |

Non reproduit : l'attaque plus lente d'une cellule « froide » (au repos depuis longtemps), mesurée à ~180 ms au lieu de ~50 ms.

## Hypothèses restantes

- La carte de compression du LA500A n'a pas de schéma : le modèle est ajusté sur les mesures, pas calculé.
- **THRES** : 4 dB par graduation (sur 10), calé à 9 h = 2 ; seul ce point a été mesuré. **MAKEUP** : 0 à +30 dB.
- **Ordre des positions des inverseurs** lu sur la photo de la façade (haut / milieu / bas).
- Outils et données du recalage : `outils/recalage_2026_12_20/`.

## Récupérer le plugin compilé

1. Onglet **Actions** du dépôt → dernière exécution réussie (coche verte).
2. En bas de la page, section **Artifacts** : télécharger **LA500A-Windows**.
3. Décompresser, puis suivre `INSTALLATION.txt`.

## Organisation

| Dossier | Contenu |
|---|---|
| `dsp/la500a.dsp` | le traitement audio, en Faust |
| `outils/` | recalage sur mesures (`recalage_2026_12_20/`), mesures (`mesure.cpp`), rendu de fichiers (`rendu.cpp`), basse d'essai (`basse.py`), courbes (`courbes.py`) |
| `generated/` | C++ produit automatiquement à partir du `.dsp` (ne pas modifier à la main) |
| `src/` | l'enveloppe plugin : paramètres, interface |
| `.github/workflows/build.yml` | la compilation automatique sur les machines Windows de GitHub |
