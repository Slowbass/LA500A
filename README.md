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

## Ce qui est simulé

| Étage | Modèle |
|---|---|
| Cellule optique | photorésistance en diviseur (gain = 1 / (1 + conductance)) ; légère distorsion (harmonique 2) qui monte avec la compression |
| Détection | contre-réaction (courbe statique au ratio choisi, genou doux de 6 dB), filtre passe-haut 12 dB/octave commutable, persistance de la lumière (~20 ms) : le grave fait un peu « onduler » la cellule (≈ 0,7 % de distorsion à 40 Hz avec 4 dB de réduction), comme sur un vrai compresseur optique |
| Attaque | ≈ 8 ms à 3:1, plus rapide à 10:1 ; environ 4 fois plus lente avec ATTACK SLOW |
| Relâchement | en deux temps : une partie rapide (~60 ms), puis une mémoire lente de 0,5 à 5 s qui ne se charge que si la compression dure (dépendance au programme) |
| Carte BIO500v2 | liaison 10 µF / 10 kΩ (−3 dB à 1,6 Hz), sortie symétrique de l'ampli discret JLM99V (écrêtage doux vers +27 dBu) |
| Transfo de sortie (option) | flux magnétique intégré, saturation et hystérésis : ≈ 0,1 % à +16 dBu / 30 Hz, ≈ 0,7 % à +20 dBu |

![Courbes calculées](docs/courbes_calculees.png)

## Hypothèses (pas de données publiques)

- Le schéma fourni est celui de la **BIO500v2**, la carte d'entrée/sortie commune aux compresseurs JLM au
  format 500 ; la carte de compression du LA500A n'y figure pas. La cellule optique, les temps et la loi des
  boutons sont donc estimés d'après le comportement connu des cellules de type T4.
- **THRES** : seuil de +20 dBu (MIN) à −20 dBu (MAX) ; **MAKEUP** : 0 à +30 dB.
- **Ordre des positions des inverseurs** lu sur la photo de la façade (haut / milieu / bas).
- SC HPF supposé du 2e ordre (12 dB/octave).
- Transformateur : modèle générique 1:1 attaqué par une source de faible impédance.

## Récupérer le plugin compilé

1. Onglet **Actions** du dépôt → dernière exécution réussie (coche verte).
2. En bas de la page, section **Artifacts** : télécharger **LA500A-Windows**.
3. Décompresser, puis suivre `INSTALLATION.txt`.

## Organisation

| Dossier | Contenu |
|---|---|
| `dsp/la500a.dsp` | le traitement audio, en Faust |
| `outils/` | mesures (`mesure.cpp`), rendu de fichiers (`rendu.cpp`), basse d'essai (`basse.py`), courbes (`courbes.py`) |
| `generated/` | C++ produit automatiquement à partir du `.dsp` (ne pas modifier à la main) |
| `src/` | l'enveloppe plugin : paramètres, interface |
| `.github/workflows/build.yml` | la compilation automatique sur les machines Windows de GitHub |
