#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// Interface verticale dessinée comme la façade noire du LA500A (module 500 debout) :
// VU-mètre à aiguille en haut (GR / OFF / VU), trois inverseurs RATIO, METER et SC HPF,
// puis les deux gros boutons « tête de poulet » THRES et MAKEUP gradués de MIN à MAX,
// avec leurs tirettes ATTACK SLOW (pastille orange) et STEREO LINK (pastille bleue).
// Toute la façade est dessinée à une taille de référence (260 x 900) puis mise à l'échelle.
class LaEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LaEditor (LaProcessor&);
    ~LaEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    // gros bouton noir à pointeur, gradué MIN … MAX
    class Knob : public juce::Slider
    {
    public:
        Knob (juce::String title, la500a::Kind kind);
        void paint (juce::Graphics&) override;
        bool hitTest (int x, int y) override;
        juce::String title;
        la500a::Kind kind;
    };

    // inverseur à trois positions (haut, milieu, bas), libellés à droite comme sur la façade
    class Toggle3 : public juce::Slider
    {
    public:
        Toggle3 (juce::String title, juce::StringArray labels);
        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDrag (const juce::MouseEvent&) override {}
        void mouseUp (const juce::MouseEvent&) override {}
        void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override {}
        juce::String title;
        juce::StringArray labels;
    };

    // tirette : pastille de couleur (allumée quand elle est tirée)
    class Pull : public juce::ToggleButton
    {
    public:
        Pull (juce::Colour dot);
        void paintButton (juce::Graphics&, bool over, bool down) override;
        juce::Colour dot;
    };

    class Meter : public juce::Component
    {
    public:
        void paint (juce::Graphics&) override;
        float vu = -20.0f;     // position de l'aiguille en VU
        bool lit = true;
        juce::String caption;
    };

    static constexpr int baseW = 260, baseH = 900;

private:
    void timerCallback() override;

    struct Content : public juce::Component
    {
        std::function<void (juce::Graphics&)> painter;
        void paint (juce::Graphics& g) override { if (painter) painter (g); }
    };

    void paintContent (juce::Graphics&);

    LaProcessor& processor;
    Content content;
    Meter meter;
    std::unique_ptr<Knob> thres, makeup;
    std::unique_ptr<Toggle3> ratio, hpf, meterSw;
    std::unique_ptr<Pull> slow, link, transfo;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
    juce::TooltipWindow tooltips { this, 600 };
    float needle = -20.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LaEditor)
};
