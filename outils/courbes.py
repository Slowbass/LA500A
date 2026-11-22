# Trace les courbes calculées du plugin (docs/courbes_calculees.png) à partir de l'outil de mesure.
# Usage : g++ -O2 -std=c++17 -I src -I generated outils/mesure.cpp -o mesure && python3 outils/courbes.py ./mesure
import sys, subprocess, numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
exe = sys.argv[1]
run = lambda *a: subprocess.run([exe, *a], capture_output=True, text=True).stdout

fig, ax = plt.subplots(1, 3, figsize=(16, 4.8))
for pos, nom in ((0, "3:1"), (2, "5:1"), (1, "10:1")):
    rows = [l.split("|") for l in run("statique", f"ratio={pos}", "gain=0").splitlines()[1:]]
    x = [float(r[0]) for r in rows]; y = [float(r[1]) for r in rows]
    ax[0].plot(x, y, label=f"Ratio {nom}")
ax[0].plot([-40, 24], [-40, 24], ":", color="grey", lw=0.8)
ax[0].set(title="Courbe statique (Thres à 5, Makeup à Min, 1 kHz)", xlabel="entrée (dBu)", ylabel="sortie (dBu)"); ax[0].legend(); ax[0].grid(alpha=0.3)

for d in (0.2, 1.0, 5.0):
    data = np.array([[float(v) for v in l.split(";")] for l in run("serie", str(d)).splitlines()])
    ax[1].plot(data[:, 0] - d, data[:, 1], label=f"après {d:g} s de compression")
ax[1].set(title="Relâchement en deux temps (dépend de la durée)", xlabel="temps après la fin de la salve (s)", ylabel="réduction (dB)", xlim=(-0.3, 5)); ax[1].legend(); ax[1].grid(alpha=0.3)

for lent, nom in ((0, "normale"), (1, "Attack Slow tirée")):
    for pos, rn in ((0, "3:1"), (1, "10:1")):
        data = np.array([[float(v) for v in l.split(";")] for l in run("serie", "1.0", f"lent={lent}", f"ratio={pos}").splitlines()])
        ax[2].plot(data[:, 0] * 1000, data[:, 1], label=f"attaque {nom}, {rn}")
ax[2].set(title="Attaque (salve de +20 dB)", xlabel="temps (ms)", ylabel="réduction (dB)", xlim=(-10, 200)); ax[2].legend(); ax[2].grid(alpha=0.3)
fig.tight_layout(); fig.savefig("docs/courbes_calculees.png", dpi=110)
