// Affichage des valeurs des commandes (texte en français, virgule décimale).
#pragma once
#include <juce_core/juce_core.h>
#include "LaEngine.h"

namespace la500a
{
inline juce::String u8 (const char* s) { return juce::String::fromUTF8 (s); }

inline juce::String num (float v, int dec)
{
    return juce::String (v, dec).replaceCharacter ('.', ',');
}

inline juce::String signedDb (float v)
{
    const int r = juce::roundToInt (v);
    return (r > 0 ? "+" : (r < 0 ? u8 ("\xe2\x88\x92") : juce::String())) + juce::String (std::abs (r));
}

// mêmes positions que les inverseurs de la façade : haut, milieu, bas
inline juce::StringArray ratioNames()  { return { "3:1", "10:1", "5:1" }; }
inline juce::StringArray hpfNames()    { return { "Plat", "200 Hz", "100 Hz" }; }
inline juce::StringArray meterModes()  { return { u8 ("R\xc3\xa9" "duction"), u8 ("Arr\xc3\xaa" "t"), "VU" }; }

inline juce::StringArray choicesOf (Kind k)
{
    return k == Kind::Ratio ? ratioNames() : (k == Kind::Hpf ? hpfNames() : meterModes());
}

// correspondances (les mêmes que dans dsp/la500a.dsp)
inline float thresholdDbu (float pos) { return 20.0f - 4.0f * pos; }
inline float makeupDb (float pos)     { return 3.0f * pos; }

inline juce::String formatValue (Kind k, float v)
{
    switch (k)
    {
        case Kind::Thres:     return num (v, 1) + " (seuil " + signedDb (thresholdDbu (v)) + " dBu)";
        case Kind::Makeup:    return num (v, 1) + " (" + signedDb (makeupDb (v)) + " dB)";
        case Kind::Ratio:
        case Kind::Hpf:
        case Kind::MeterMode: return choicesOf (k)[juce::jlimit (0, 2, juce::roundToInt (v))];
        case Kind::Toggle:    return v > 0.5f ? "oui" : "non";
    }
    return {};
}

inline float parseValue (Kind k, const juce::String& t)
{
    if (k == Kind::Ratio || k == Kind::Hpf || k == Kind::MeterMode)
    {
        const auto m = choicesOf (k);
        for (int i = 0; i < m.size(); ++i) if (t.trim().equalsIgnoreCase (m[i])) return (float) i;
    }
    // seule la position (avant la parenthèse) compte
    auto s = t.upToFirstOccurrenceOf ("(", false, false).replaceCharacter (',', '.').retainCharacters ("0123456789.");
    return s.getFloatValue();
}
}
