# Son d'essai : ligne de basse au doigt, nuances très inégales (notes fantômes, accents, slap léger),
# comme une prise directe (DI) avant compression.
# Usage : python3 basse.py sortie.wav [durée en s]  (WAV 16 bits stéréo 48 kHz, crêtes vers -8 dBFS)
import sys, wave, numpy as np
sr = 48000
dur = float(sys.argv[2]) if len(sys.argv) > 2 else 6.0
n = int(sr * dur)
rng = np.random.default_rng(3)
out = np.zeros(n)

def note(f, d, vel):
    t = np.arange(int(d * sr)) / sr
    s = np.zeros_like(t)
    for k in range(1, 16):
        if f * k > 6000: break
        amp = (1.0 / k ** 1.3) * np.exp(-t * (1.2 + 0.9 * k * vel))   # aigus plus brillants et plus brefs si on attaque fort
        s += amp * np.sin(2 * np.pi * f * k * t * (1 + 0.0004 * k) + rng.uniform(0, 6.28))
    s += vel * 0.4 * rng.normal(0, 1, len(t)) * np.exp(-t * 400)            # attaque du doigt
    env = np.minimum(1, t * 600) * np.minimum(1, (d - t) * 60)
    return s * env * vel

bpm = 100; q = 60 / bpm / 2   # croches
motif = [(41.2, 1.0), (41.2, 0.25), (82.4, 0.55), (41.2, 0.8), (49.0, 0.35), (55.0, 0.9), (55.0, 0.2), (61.7, 0.6),
         (36.7, 1.0), (36.7, 0.3), (73.4, 0.7), (36.7, 0.4), (43.6, 0.95), (49.0, 0.5), (55.0, 0.3), (41.2, 0.75)]
i = 0; t0 = 0.0
while t0 < dur - q:
    f, v = motif[i % len(motif)]
    v = min(1.0, v * rng.uniform(0.85, 1.15))
    s = note(f, q * 0.95, v)
    a = int(t0 * sr); b = min(n, a + len(s)); out[a:b] += s[:b - a]
    i += 1; t0 += q
out /= np.max(np.abs(out)); out *= 0.4
st = np.stack([out, out], axis=1)
w = wave.open(sys.argv[1], 'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr)
w.writeframes((st * 32767).astype(np.int16).tobytes()); w.close()
