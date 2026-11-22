#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// Interface inspirée de la façade du LA500A : VU-mètre commutable (GR / OFF / VU), inverseurs à trois positions
// RATIO et SC HPF, boutons THRES et MAKEUP gradués de MIN à MAX (pointeur « tête de poulet », même course que
// sur l'appareil), tirettes ATTACK SLOW et STEREO LINK.
// Thème sombre, accent ambre, panneaux par fonction ; la fenêtre peut être agrandie.
class LaEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LaEditor (LaProcessor&);
    ~LaEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    // bouton MIN-MAX à pointeur
    class Knob : public juce::Slider
    {
    public:
        Knob (juce::String title, la500a::Kind kind);
        void paint (juce::Graphics&) override;
        juce::String title;
        la500a::Kind kind;
    };

    // inverseur à trois positions (haut, milieu, bas)
    class Toggle3 : public juce::Slider
    {
    public:
        Toggle3 (juce::String title, juce::StringArray labels);
        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDrag (const juce::MouseEvent&) override {}
        void mouseUp (const juce::MouseEvent&) override {}
        juce::String title;
        juce::StringArray labels;
    };

    // tirette (bouton à tirer, avec pastille de couleur comme sur la façade)
    class Pull : public juce::ToggleButton
    {
    public:
        Pull (juce::String title, juce::Colour dot, juce::String onText, juce::String offText);
        void paintButton (juce::Graphics&, bool over, bool down) override;
        juce::String title, onText, offText;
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

private:
    void timerCallback() override;

    struct Panel { juce::String name; juce::Rectangle<int> bounds; };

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
    std::vector<Panel> panels;
    float needle = -20.0f;

public:
    static constexpr int baseW = 1330, baseH = 300;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LaEditor)
};
