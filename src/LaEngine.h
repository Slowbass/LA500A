// Moteur audio du LA500A, indépendant de JUCE : le code Faust généré + la liste des paramètres.
#pragma once

#include "FaustBase.h"
#if defined (_MSC_VER)
 #pragma warning (push, 0)
#elif defined (__clang__)
 #pragma clang diagnostic push
 #pragma clang diagnostic ignored "-Weverything"
#elif defined (__GNUC__)
 #pragma GCC diagnostic push
 #pragma GCC diagnostic ignored "-Wzero-as-null-pointer-constant"
 #pragma GCC diagnostic ignored "-Wfloat-equal"
 #pragma GCC diagnostic ignored "-Wunused-parameter"
 #pragma GCC diagnostic ignored "-Wconversion"
 #pragma GCC diagnostic ignored "-Wsign-conversion"
 #pragma GCC diagnostic ignored "-Wshadow"
 #pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "../generated/FaustLA.h"
#if defined (_MSC_VER)
 #pragma warning (pop)
#elif defined (__clang__)
 #pragma clang diagnostic pop
#elif defined (__GNUC__)
 #pragma GCC diagnostic pop
#endif

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace la500a
{

enum class Kind { Thres, Makeup, Ratio, Hpf, Toggle, MeterMode };

struct ParamDef
{
    std::string id;         // identifiant stable (automation, presets)
    std::string name;       // nom affiché dans Cubase (UTF-8)
    std::string faustPath;  // chemin de la commande dans le code Faust ("" = commande de l'interface seulement)
    Kind kind;
    float min = 0, max = 1, init = 0;
};

inline std::vector<ParamDef> makeParams()
{
    return {
        { "ratio",   "Ratio",                          "Fa\xc3\xa7" "ade/Ratio",                         Kind::Ratio,  0, 2, 0 },
        { "schpf",   "Filtre d\xc3\xa9" "tection",    "Fa\xc3\xa7" "ade/Filtre d\xc3\xa9" "tection", Kind::Hpf,    0, 2, 0 },
        { "seuil",   "Seuil",                          "Fa\xc3\xa7" "ade/Seuil",                         Kind::Thres,  0, 10, 5 },
        { "lent",    "Attaque lente",                  "Fa\xc3\xa7" "ade/Attaque lente",                 Kind::Toggle, 0, 1, 0 },
        { "gain",    "Gain",                           "Fa\xc3\xa7" "ade/Gain",                          Kind::Makeup, 0, 10, 1 },
        { "liee",    "St\xc3\xa9" "r\xc3\xa9" "o li\xc3\xa9" "e", "Fa\xc3\xa7" "ade/St\xc3\xa9" "r\xc3\xa9" "o li\xc3\xa9" "e", Kind::Toggle, 0, 1, 0 },
        { "transfo", "Transfo de sortie",              "R\xc3\xa9" "glages internes/Transfo de sortie",  Kind::Toggle, 0, 1, 0 },
        { "meter",   "VU-m\xc3\xa8" "tre",           "",                                                 Kind::MeterMode, 0, 2, 0 },
    };
}

// Retrouve les zones mémoire des commandes et des indicateurs Faust par leur chemin.
class ZoneCollector : public UI
{
public:
    std::map<std::string, FAUSTFLOAT*> zones;

    void openTabBox (const char* l) override        { push (l); }
    void openHorizontalBox (const char* l) override { push (l); }
    void openVerticalBox (const char* l) override   { push (l); }
    void closeBox() override                        { if (! path.empty()) path.pop_back(); }
    void addButton (const char* l, FAUSTFLOAT* z) override      { add (l, z); }
    void addCheckButton (const char* l, FAUSTFLOAT* z) override { add (l, z); }
    void addVerticalSlider (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override   { add (l, z); }
    void addHorizontalSlider (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { add (l, z); }
    void addNumEntry (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override         { add (l, z); }
    void addHorizontalBargraph (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT) override { add (l, z); }
    void addVerticalBargraph (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT) override   { add (l, z); }

private:
    std::vector<std::string> path;
    void push (const char* l) { path.push_back (l); }
    void add (const char* l, FAUSTFLOAT* z)
    {
        std::string p;   // on ignore le groupe racine (nom du programme)
        for (size_t i = 1; i < path.size(); ++i) p += path[i] + "/";
        zones[p + l] = z;
    }
};

struct Meters { float grDb = 0, vuOut = -60; };

class Engine
{
public:
    Engine() : params (makeParams())
    {
        dsp = std::make_unique<FaustLA>();
        ZoneCollector col;
        dsp->buildUserInterface (&col);
        for (auto& p : params)
        {
            auto it = col.zones.find (p.faustPath);
            zones.push_back (p.faustPath.empty() || it == col.zones.end() ? nullptr : it->second);
            if (zones.back()) *zones.back() = (FAUSTFLOAT) p.init;
        }
        auto find = [&] (const char* p) { auto it = col.zones.find (p); return it != col.zones.end() ? it->second : nullptr; };
        zGr = find ("M\xc3\xa8" "tres/R\xc3\xa9" "duction");
        zOut = find ("M\xc3\xa8" "tres/VU sortie");
    }

    const std::vector<ParamDef>& getParams() const { return params; }
    bool allZonesFound() const
    {
        for (size_t i = 0; i < params.size(); ++i)
            if (! params[i].faustPath.empty() && zones[i] == nullptr) return false;
        return zGr && zOut;
    }

    void prepare (int sampleRate)
    {
        std::vector<float> keep;
        for (auto* z : zones) keep.push_back (z ? (float) *z : 0.0f);
        dsp->init (sampleRate);
        for (size_t i = 0; i < zones.size(); ++i) if (zones[i]) *zones[i] = (FAUSTFLOAT) keep[i];
    }

    void setParam (size_t i, float v) { if (i < zones.size() && zones[i]) *zones[i] = (FAUSTFLOAT) v; }

    Meters meters() const { return { (float) *zGr, (float) *zOut }; }

    // Traite en place, par morceaux de taille fixe (copie des entrées : Faust veut des tampons distincts)
    void process (float* left, float* right, int n)
    {
        int pos = 0;
        while (pos < n)
        {
            const int k = std::min (chunk, n - pos);
            std::memcpy (inL.data(), left + pos, sizeof (float) * (size_t) k);
            std::memcpy (inR.data(), right + pos, sizeof (float) * (size_t) k);
            FAUSTFLOAT* in[2] = { inL.data(), inR.data() };
            FAUSTFLOAT* out[2] = { left + pos, right + pos };
            dsp->compute (k, in, out);
            pos += k;
        }
    }

private:
    std::vector<ParamDef> params;
    std::vector<FAUSTFLOAT*> zones;
    FAUSTFLOAT* zGr = nullptr;
    FAUSTFLOAT* zOut = nullptr;
    std::unique_ptr<FaustLA> dsp;
    static constexpr int chunk = 256;
    std::vector<float> inL = std::vector<float> (chunk), inR = std::vector<float> (chunk);
};

} // namespace la500a
