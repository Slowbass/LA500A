// Mesures hors JUCE sur le moteur LA500A (niveaux en dBu, 0 dBFS = +22 dBu).
// Compilation : g++ -O2 -std=c++17 -I src outils/mesure.cpp -o mesure
// Usage :
//   mesure statique [sr] [id=valeur ...]      courbe entrée -> sortie et réduction (sinus 1 kHz)
//   mesure thd f niveau_dBu [sr] [id=v ...]    distorsion à une fréquence et un niveau d'entrée
//   mesure reponse niveau_dBu [sr] [id=v ...]  réponse en fréquence (sinus pas à pas)
//   mesure temps [sr] [id=v ...]               salves de +10 dBu (0,2 / 1 / 5 s) : attaque et relâchement en deux temps
//   mesure serie durée [id=v ...]              même chose en CSV (pour outils/courbes.py)
//   mesure stress [sr]                         réglages extrêmes, bruit fort, NaN ?
#include "LaEngine.h"
#include <cstdio>
#include <random>

static la500a::Engine* gE = nullptr;
static void apply (int argc, char** argv, int from)
{
    const auto& d = gE->getParams();
    for (int a = from; a < argc; ++a)
    {
        std::string kv = argv[a]; auto p = kv.find ('=');
        if (p == std::string::npos) continue;
        for (size_t i = 0; i < d.size(); ++i) if (d[i].id == kv.substr (0, p)) gE->setParam (i, std::stof (kv.substr (p + 1)));
    }
}
static double dbu2fs (double dbu) { return std::pow (10.0, (dbu - 22.0) / 20.0); }
static double fs2dbu (double a) { return 20 * std::log10 (a + 1e-30) + 22.0; }

struct Res { double rmsDbu, thd, h2, h3; int nan; };
static Res sine (la500a::Engine& e, int sr, double f, double dbu, double secs)
{
    const int n = (int) (secs * sr), m = sr / 2;   // on analyse la dernière demi-seconde
    std::vector<float> L (n), R (n);
    const double a = dbu2fs (dbu) * std::sqrt (2.0);
    for (int i = 0; i < n; ++i) L[i] = R[i] = (float) (a * std::sin (2 * M_PI * f * i / sr));
    e.process (L.data(), R.data(), n);
    Res r { 0, 0, 0, 0, 0 };
    double s = 0;
    for (int i = n - m; i < n; ++i) { s += (double) L[i] * L[i]; if (! std::isfinite (L[i])) ++r.nan; }
    r.rmsDbu = fs2dbu (std::sqrt (s / m));
    auto harm = [&] (int k) {
        double c = 0, d = 0;
        for (int i = n - m; i < n; ++i) { const double w = 0.5 - 0.5 * std::cos (2 * M_PI * (i - n + m) / m); c += w * L[i] * std::cos (2 * M_PI * f * k * i / sr); d += w * L[i] * std::sin (2 * M_PI * f * k * i / sr); }
        return std::sqrt (c * c + d * d); };
    const double h1 = harm (1); double hs = 0;
    for (int k = 2; k <= 9 && f * k < sr / 2.0; ++k) { const double h = harm (k); hs += h * h; if (k == 2) r.h2 = h / h1 * 100; if (k == 3) r.h3 = h / h1 * 100; }
    r.thd = std::sqrt (hs) / h1 * 100;
    return r;
}

int main (int argc, char** argv)
{
    if (argc < 2) return 1;
    const std::string mode = argv[1];
    la500a::Engine e; gE = &e;
    if (! e.allZonesFound()) { std::fprintf (stderr, "commandes Faust introuvables\n"); return 1; }
    auto srArg = [&] (int i, int def) { return (argc > i && std::string (argv[i]).find ('=') == std::string::npos) ? std::atoi (argv[i]) : def; };

    if (mode == "statique")
    {
        const int sr = srArg (2, 48000);
        std::printf ("entrée dBu | sortie dBu | réduction dB | THD %% | H2 %% | H3 %%\n");
        for (int lv = -40; lv <= 24; lv += 4)
        {
            e.prepare (sr); apply (argc, argv, 2);
            const Res r = sine (e, sr, 1000, lv, 1.5);
            std::printf ("%6d | %7.2f | %5.1f | %6.3f | %6.3f | %6.3f %s\n", lv, r.rmsDbu, e.meters().grDb, r.thd, r.h2, r.h3, r.nan ? "NaN!" : "");
        }
    }
    else if (mode == "thd")
    {
        const double f = std::atof (argv[2]), lv = std::atof (argv[3]); const int sr = srArg (4, 48000);
        e.prepare (sr); apply (argc, argv, 4);
        const Res r = sine (e, sr, f, lv, 2.0);
        std::printf ("%g Hz %g dBu -> sortie %.2f dBu, réduction %.1f dB, THD %.3f %% (H2 %.3f, H3 %.3f)\n", f, lv, r.rmsDbu, e.meters().grDb, r.thd, r.h2, r.h3);
    }
    else if (mode == "reponse")
    {
        const double lv = std::atof (argv[2]); const int sr = srArg (3, 48000);
        double ref = 0;
        for (double f : { 1000.0, 10.0, 20.0, 30.0, 40.0, 60.0, 100.0, 200.0, 500.0, 2000.0, 5000.0, 10000.0, 15000.0, 20000.0 })
        {
            if (f >= sr / 2.0) continue;
            e.prepare (sr); apply (argc, argv, 3);
            const Res r = sine (e, sr, f, lv, f < 50 ? 3.0 : 1.5);
            if (f == 1000.0) ref = r.rmsDbu;
            std::printf ("%7.0f Hz : %+6.2f dB (réduction %.1f)\n", f, r.rmsDbu - ref, e.meters().grDb);
        }
    }
    else if (mode == "temps")
    {
        // repos à -10 dBu, salve à +10 dBu (sinus 1 kHz) de durée variable, puis retour : réduction (dB) au fil du temps
        const int sr = srArg (2, 48000);
        for (double dur : { 0.2, 1.0, 5.0 })
        {
            e.prepare (sr); apply (argc, argv, 2);
            const int n = (int) ((1.0 + dur + 6.0) * sr); std::vector<float> L (n), R (n);
            for (int i = 0; i < n; ++i) { const double t = (double) i / sr; const double lv = (t >= 1.0 && t < 1.0 + dur) ? 10 : -10; L[i] = R[i] = (float) (dbu2fs (lv) * std::sqrt (2.0) * std::sin (2 * M_PI * 1000 * i / sr)); }
            const int blk = sr / 1000;
            std::printf ("salve de %.1f s :", dur);
            const double marks[] = { 0.003, 0.01, 0.03, 0.1, -1, 0.03, 0.1, 0.3, 1.0, 2.0, 4.0 };
            int mi = 0;
            for (int p = 0; p + blk <= n; p += blk)
            {
                e.process (&L[p], &R[p], blk);
                const double t = (double) (p + blk) / sr;
                if (mi < 11)
                {
                    const bool rel = mi >= 5;
                    const double tm = rel ? 1.0 + dur + marks[mi] : 1.0 + marks[mi];
                    if (marks[mi] < 0) { if (t >= 1.0 + dur) { std::printf (" | fin %.1f dB | relâchement :", e.meters().grDb); ++mi; } continue; }
                    if (t >= tm) { std::printf (" %s%gs=%.1f", rel ? "+" : "", marks[mi], e.meters().grDb); ++mi; }
                }
            }
            std::printf ("\n");
        }
    }
    else if (mode == "serie")
    {
        // pour les courbes : salve de +10 dBu (durée en s) depuis -10 dBu, réduction toutes les 5 ms (CSV t;réduction)
        const double dur = std::atof (argv[2]); const int sr = 48000;
        e.prepare (sr); apply (argc, argv, 3);
        const int n = (int) ((0.5 + dur + 5.0) * sr), blk = sr / 200;
        std::vector<float> L (n), R (n);
        for (int i = 0; i < n; ++i) { const double t = (double) i / sr; const double lv = (t >= 0.5 && t < 0.5 + dur) ? 10 : -10; L[i] = R[i] = (float) (dbu2fs (lv) * std::sqrt (2.0) * std::sin (2 * M_PI * 1000 * i / sr)); }
        for (int p = 0; p + blk <= n; p += blk) { e.process (&L[p], &R[p], blk); std::printf ("%.3f;%.3f\n", (double) (p + blk) / sr - 0.5, e.meters().grDb); }
    }
    else if (mode == "stress")
    {
        int bad = 0;
        for (int sr : { 44100, 48000, 96000, 192000 })
        {
            std::mt19937 g (1); std::normal_distribution<float> nd (0, 1);
            for (int k = 0; k < 6; ++k)
            {
                e.prepare (sr);
                const auto& d = e.getParams();
                for (size_t i = 0; i < d.size(); ++i) e.setParam (i, (k & 1) ? d[i].min : d[i].max);
                const int n = sr * 2; std::vector<float> L (n), R (n);
                for (int i = 0; i < n; ++i) { L[i] = (k < 2 ? 4.0f : 1.0f) * nd (g); R[i] = (k == 4) ? 0.0f : nd (g) * (i % 9000 < 40 ? 8.0f : 0.1f); }
                e.process (L.data(), R.data(), n);
                double pk = 0; for (int i = 0; i < n; ++i) { if (! std::isfinite (L[i]) || ! std::isfinite (R[i])) ++bad; pk = std::max (pk, (double) std::max (std::abs (L[i]), std::abs (R[i]))); }
                std::printf ("sr %d cas %d : crête %.1f dBFS\n", sr, k, 20 * std::log10 (pk + 1e-30));
            }
        }
        std::printf ("échantillons non finis : %d\n", bad);
        return bad ? 2 : 0;
    }
    return 0;
}
