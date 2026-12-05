#include "PluginEditor.h"
#include "Format.h"

using la500a::Kind;

namespace
{
// Couleurs de la façade : aluminium anodisé noir, sérigraphie blanche
const juce::Colour plateTop  { 0xff202124 };
const juce::Colour plateBot  { 0xff0f1012 };
const juce::Colour silk      { 0xfff0f0f0 };
const juce::Colour silkDim   { 0xff8e9096 };
const juce::Colour redVu     { 0xffb8412f };

// course des boutons de la façade : MIN vers 4 h 30, puis dans le sens horaire jusqu'à MAX vers 2 h
constexpr float startAngle = juce::MathConstants<float>::pi * 0.75f;
constexpr float endAngle   = juce::MathConstants<float>::pi * (7.0f / 3.0f);

// positions sur la façade de référence (260 x 900)
const juce::Point<float> thresCentre  { 132.0f, 520.0f };
const juce::Point<float> makeupCentre { 132.0f, 748.0f };
constexpr float knobBox = 200.0f;

juce::String u (const char* s) { return juce::String::fromUTF8 (s); }

void drawScrew (juce::Graphics& g, juce::Point<float> c, float r)
{
    juce::ColourGradient grad (juce::Colour (0xff5a5b5f), c.x - r, c.y - r, juce::Colour (0xff141416), c.x + r, c.y + r, false);
    g.setGradientFill (grad);
    g.fillEllipse (juce::Rectangle<float> (r * 2.0f, r * 2.0f).withCentre (c));
    g.setColour (juce::Colour (0xff050505));
    const float k = r * 0.65f;
    g.drawLine (c.x - k, c.y, c.x + k, c.y, 1.8f);
    g.drawLine (c.x, c.y - k, c.x, c.y + k, 1.8f);
}
}

//==============================================================================
LaEditor::Knob::Knob (juce::String t, Kind k)
    : juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox),
      title (std::move (t)), kind (k)
{
    setRotaryParameters (startAngle, endAngle, true);
    setMouseDragSensitivity (260);
    setVelocityBasedMode (false);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

bool LaEditor::Knob::hitTest (int x, int y)
{
    return getLocalBounds().toFloat().getCentre().getDistanceFrom ({ (float) x, (float) y }) <= 46.0f;
}

void LaEditor::Knob::paint (juce::Graphics& g)
{
    const auto c = getLocalBounds().toFloat().getCentre();
    const float body = 30.0f;
    const auto range = getNormalisableRange();
    auto angleOf = [&] (double v) { return startAngle + (float) range.convertTo0to1 (v) * (endAngle - startAngle); };
    const float angle = angleOf (getValue());

    // 11 graduations comme la façade, les extrêmes plus longues, et les mots MIN / MAX
    for (int i = 0; i <= 10; ++i)
    {
        const float a = angleOf (i);
        const bool end = i == 0 || i == 10;
        g.setColour (silk.withAlpha (end ? 1.0f : 0.85f));
        g.drawLine ({ c.getPointOnCircumference (body + 22.0f, a), c.getPointOnCircumference (body + (end ? 38.0f : 32.0f), a) }, end ? 2.2f : 1.8f);
    }
    g.setColour (silk);
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("MIN", juce::Rectangle<float> (40, 15).withCentre (c.getPointOnCircumference (body + 52.0f, angleOf (0)).translated (6, 2)), juce::Justification::centred);
    g.drawText ("MAX", juce::Rectangle<float> (40, 15).withCentre (c.getPointOnCircumference (body + 52.0f, angleOf (10)).translated (6, 0)), juce::Justification::centred);

    // ombre, embase ronde, puis pointeur « tête de poulet » avec un trait blanc
    const auto rot = juce::AffineTransform::rotation (angle).translated (c.x, c.y);
    juce::Path head;
    head.addRoundedRectangle (-body * 0.36f, -body * 1.22f, body * 0.72f, body * 1.85f, body * 0.33f);
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (juce::Rectangle<float> (body * 1.7f, body * 1.7f).withCentre (c.translated (2.0f, 3.0f)));
    g.fillPath (head, rot.translated (2.0f, 3.0f));

    juce::ColourGradient baseGrad (juce::Colour (0xff3b3d42), c.x - body * 0.6f, c.y - body * 0.6f,
                                   juce::Colour (0xff0b0b0d), c.x + body * 0.7f, c.y + body * 0.8f, false);
    g.setGradientFill (baseGrad);
    g.fillEllipse (juce::Rectangle<float> (body * 1.7f, body * 1.7f).withCentre (c));

    juce::ColourGradient headGrad (juce::Colour (0xff2e3034), c.x - body, c.y - body,
                                   juce::Colour (0xff060607), c.x + body, c.y + body, false);
    g.setGradientFill (headGrad);
    g.fillPath (head, rot);
    g.setColour (juce::Colour (0xff4a4d54));
    g.strokePath (head, juce::PathStrokeType (1.0f), rot);

    juce::Path line;
    line.addRoundedRectangle (-1.6f, -body * 1.16f, 3.2f, body * 0.7f, 1.5f);
    g.setColour (juce::Colours::white);
    g.fillPath (line, rot);
}

//==============================================================================
LaEditor::Toggle3::Toggle3 (juce::String t, juce::StringArray l)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), title (std::move (t)), labels (std::move (l))
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void LaEditor::Toggle3::mouseDown (const juce::MouseEvent& e)
{
    // clic au-dessus, au milieu ou en dessous de l'axe : on pose le levier à cette position
    const int pos = e.y < 37 ? 0 : (e.y < 64 ? 1 : 2);
    setValue (pos, juce::sendNotificationSync);
}

void LaEditor::Toggle3::paint (juce::Graphics& g)
{
    const int pos = juce::jlimit (0, 2, juce::roundToInt (getValue()));
    const juce::Point<float> base (20.0f, 50.0f);
    const float ys[3] = { 22.0f, 50.0f, 78.0f };

    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    for (int i = 0; i < 3; ++i)
    {
        g.setColour (i == pos ? silk : silkDim);
        g.drawText (labels[i], 34, (int) ys[i] - 8, getWidth() - 34, 16, juce::Justification::centredLeft);
    }

    // écrou chromé, puis le levier
    juce::ColourGradient nut (juce::Colour (0xffd9dbe0), base.x - 9, base.y - 9, juce::Colour (0xff5d6066), base.x + 9, base.y + 9, false);
    g.setGradientFill (nut);
    g.fillEllipse (juce::Rectangle<float> (20, 20).withCentre (base));
    g.setColour (juce::Colour (0xff1a1a1c));
    g.fillEllipse (juce::Rectangle<float> (11, 11).withCentre (base));

    g.setColour (juce::Colour (0xffd5d8de));
    if (pos == 1)
    {
        juce::ColourGradient tip (juce::Colours::white, base.x - 3, base.y - 3, juce::Colour (0xff8a8d93), base.x + 4, base.y + 4, true);
        g.setGradientFill (tip);
        g.fillEllipse (juce::Rectangle<float> (9, 9).withCentre (base));   // levier pointé vers soi
    }
    else
    {
        const juce::Point<float> tipPt (base.x, pos == 0 ? 25.0f : 75.0f);
        g.drawLine ({ base, tipPt }, 4.5f);
        juce::ColourGradient tip (juce::Colours::white, tipPt.x - 3, tipPt.y - 3, juce::Colour (0xff8a8d93), tipPt.x + 4, tipPt.y + 4, true);
        g.setGradientFill (tip);
        g.fillEllipse (juce::Rectangle<float> (10, 10).withCentre (tipPt));
    }
}

//==============================================================================
LaEditor::Pull::Pull (juce::Colour d) : dot (d)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void LaEditor::Pull::paintButton (juce::Graphics& g, bool over, bool)
{
    const auto c = getLocalBounds().toFloat().getCentre();
    const bool on = getToggleState();
    const float r = 13.0f;

    if (on)   // tirée : la pastille s'allume
    {
        g.setColour (dot.withAlpha (0.35f));
        g.fillEllipse (juce::Rectangle<float> (r + 12, r + 12).withCentre (c));
    }
    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.fillEllipse (juce::Rectangle<float> (r + 3, r + 3).withCentre (c.translated (0.5f, 1.0f)));
    juce::ColourGradient grad (on ? dot.brighter (0.6f) : dot.darker (0.9f), c.x - r * 0.3f, c.y - r * 0.3f,
                               on ? dot : dot.darker (1.6f), c.x + r * 0.4f, c.y + r * 0.4f, true);
    g.setGradientFill (grad);
    g.fillEllipse (juce::Rectangle<float> (r, r).withCentre (c));
    g.setColour (juce::Colours::white.withAlpha (on ? 0.55f : 0.18f));
    g.fillEllipse (juce::Rectangle<float> (r * 0.4f, r * 0.28f).withCentre (c.translated (-r * 0.12f, -r * 0.22f)));
    if (over)
    {
        g.setColour (silk.withAlpha (0.4f));
        g.drawEllipse (juce::Rectangle<float> (r + 8, r + 8).withCentre (c), 1.0f);
    }
}

//==============================================================================
void LaEditor::Meter::paint (juce::Graphics& g)
{
    // cadran crème de VU-mètre : -20 à +3 VU, zone rouge au-dessus de 0 (éclairé ou non selon le commutateur)
    const auto r = getLocalBounds().toFloat();
    juce::ColourGradient face (lit ? juce::Colour (0xfff4ead0) : juce::Colour (0xff8f897a), r.getCentreX(), r.getY() + r.getHeight() * 0.3f,
                               lit ? juce::Colour (0xffd9c9a0) : juce::Colour (0xff6d685c), r.getX(), r.getBottom(), true);
    g.setGradientFill (face);
    g.fillRoundedRectangle (r, 5.0f);

    const juce::Point<float> pivot (r.getCentreX(), r.getBottom() + 2.0f);
    const float radius = r.getHeight() - 12.0f;
    auto toPos = [] (float v)   // position non linéaire du vrai cadran VU (tension)
    {
        const float lin = std::pow (10.0f, v / 20.0f), lo = std::pow (10.0f, -20.0f / 20.0f), hi = std::pow (10.0f, 3.0f / 20.0f);
        return (lin - lo) / (hi - lo);
    };
    const float a0 = -0.80f, a1 = 0.80f;
    auto angleOf = [&] (float v) { return a0 + (a1 - a0) * toPos (juce::jlimit (-22.0f, 4.0f, v)); };

    juce::Path redArc;
    redArc.addCentredArc (pivot.x, pivot.y, radius - 24, radius - 24, 0.0f, angleOf (0.0f), angleOf (3.0f), true);
    g.setColour (redVu);
    g.strokePath (redArc, juce::PathStrokeType (5.0f));
    juce::Path blackArc;
    blackArc.addCentredArc (pivot.x, pivot.y, radius - 24, radius - 24, 0.0f, angleOf (-20.0f), angleOf (0.0f), true);
    g.setColour (juce::Colour (0xff2b2b2e));
    g.strokePath (blackArc, juce::PathStrokeType (1.5f));

    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    for (float v : { -20.0f, -10.0f, -7.0f, -5.0f, -3.0f, -2.0f, -1.0f, 0.0f, 1.0f, 2.0f, 3.0f })
    {
        const float a = angleOf (v);
        g.setColour (v > 0 ? redVu : juce::Colour (0xff2b2b2e));
        g.drawLine ({ pivot.getPointOnCircumference (radius - 28, a), pivot.getPointOnCircumference (radius - 18, a) }, 1.5f);
        const juce::String t = v > 0 ? "+" + juce::String ((int) v) : juce::String ((int) std::abs (v));
        g.drawText (t, juce::Rectangle<float> (26, 12).withCentre (pivot.getPointOnCircumference (radius - 8, a)), juce::Justification::centred);
    }
    g.setColour (redVu);
    g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    g.drawText ("VU", juce::Rectangle<float> (40, 18).withCentre ({ r.getCentreX() - 36, r.getBottom() - 56 }), juce::Justification::centred);
    g.setColour (juce::Colour (0xff2b2b2e));
    g.drawText ("dB", juce::Rectangle<float> (40, 18).withCentre ({ r.getCentreX() + 36, r.getBottom() - 56 }), juce::Justification::centred);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("JLM AUDIO", juce::Rectangle<float> (r.getWidth(), 14).withCentre ({ r.getCentreX(), r.getBottom() - 36 }), juce::Justification::centred);
    g.setFont (juce::FontOptions (9.5f));
    g.drawText (caption, juce::Rectangle<float> (r.getWidth(), 13).withCentre ({ r.getCentreX(), r.getBottom() - 21 }), juce::Justification::centred);

    // aiguille, puis son pivot
    const float a = angleOf (vu);
    {
        juce::Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (r.reduced (2).toNearestInt());
        g.setColour (juce::Colours::black.withAlpha (0.18f));
        g.drawLine ({ pivot.getPointOnCircumference (14.0f, a).translated (2, 2), pivot.getPointOnCircumference (radius - 6, a).translated (2, 2) }, 1.6f);
        g.setColour (juce::Colour (0xff111111));
        g.drawLine ({ pivot.getPointOnCircumference (14.0f, a), pivot.getPointOnCircumference (radius - 6, a) }, 1.6f);
        g.setColour (juce::Colour (0xff1c1c1c));
        g.fillEllipse (juce::Rectangle<float> (22, 22).withCentre (pivot));
    }
    // reflet de la vitre
    juce::ColourGradient glass (juce::Colours::white.withAlpha (0.22f), r.getX(), r.getY(), juce::Colours::transparentWhite, r.getX(), r.getCentreY(), false);
    g.setGradientFill (glass);
    g.fillRoundedRectangle (r.withHeight (r.getHeight() * 0.45f), 5.0f);
}

//==============================================================================
LaEditor::LaEditor (LaProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    auto& state = processor.getState();
    content.painter = [this] (juce::Graphics& g) { paintContent (g); };
    addAndMakeVisible (content);
    content.addAndMakeVisible (meter);

    auto initOf = [this] (const std::string& id)
    {
        for (auto& d : processor.getParamDefs()) if (d.id == id) return d.init;
        return 0.0f;
    };
    auto attachSlider = [&] (juce::Slider& s, const char* id)
    {
        sliderAtts.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, id, s));
        s.setDoubleClickReturnValue (true, initOf (id));
        content.addAndMakeVisible (s);
    };
    auto attachButton = [&] (juce::Button& b, const char* id)
    {
        buttonAtts.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (state, id, b));
        content.addAndMakeVisible (b);
    };

    ratio   = std::make_unique<Toggle3> ("RATIO", la500a::ratioNames());
    meterSw = std::make_unique<Toggle3> ("METER", juce::StringArray { "GR", "OFF", "VU" });
    hpf     = std::make_unique<Toggle3> ("SC HPF", juce::StringArray { "FLAT", "200Hz", "100Hz" });
    thres   = std::make_unique<Knob> ("THRES", Kind::Thres);
    makeup  = std::make_unique<Knob> ("MAKEUP", Kind::Makeup);
    slow    = std::make_unique<Pull> (juce::Colour (0xffff8a1a));
    link    = std::make_unique<Pull> (juce::Colour (0xff3d7dff));
    transfo = std::make_unique<Pull> (juce::Colour (0xffb0b2b8));

    attachSlider (*meterSw, "meter");
    attachSlider (*ratio, "ratio");
    attachSlider (*hpf, "schpf");
    attachSlider (*thres, "seuil");
    attachSlider (*makeup, "gain");
    attachButton (*slow, "lent");
    attachButton (*link, "liee");
    attachButton (*transfo, "transfo");

    for (auto* k : { thres.get(), makeup.get() })
        k->setPopupDisplayEnabled (true, false, this);   // valeur affichée pendant qu'on tourne

    ratio->setTooltip ("RATIO : 3:1 / 10:1 / 5:1");
    meterSw->setTooltip (u ("METER : r\xc3\xa9" "duction de gain (GR), arr\xc3\xaa" "t, ou niveau de sortie (VU)"));
    hpf->setTooltip (u ("SC HPF : filtre de la d\xc3\xa9" "tection (FLAT, 200 Hz, 100 Hz)"));
    thres->setTooltip (u ("THRES : seuil (double-clic : r\xc3\xa9" "glage par d\xc3\xa9" "faut)"));
    makeup->setTooltip (u ("MAKEUP : gain de sortie (double-clic : r\xc3\xa9" "glage par d\xc3\xa9" "faut)"));
    slow->setTooltip (u ("ATTACK SLOW : tir\xc3\xa9" "e (allum\xc3\xa9" "e), attaque environ 4 fois plus lente"));
    link->setTooltip (u ("STEREO LINK : tir\xc3\xa9" "e (allum\xc3\xa9" "e), les deux canaux compressent ensemble"));
    transfo->setTooltip (u ("R\xc3\xa9" "glage interne : transfo de sortie de la carte BIO500v2 (allum\xc3\xa9 = mont\xc3\xa9)"));

    setResizable (true, true);
    setResizeLimits (baseW * 6 / 10, baseH * 6 / 10, baseW * 3 / 2, baseH * 3 / 2);
    getConstrainer()->setFixedAspectRatio ((double) baseW / baseH);
    setSize (baseW * 9 / 10, baseH * 9 / 10);
    startTimerHz (30);
}

LaEditor::~LaEditor() = default;

void LaEditor::timerCallback()
{
    const int mode = juce::roundToInt (processor.getState().getRawParameterValue ("meter")->load());
    float target;
    bool lit = true;
    if (mode == 0)      { target = -processor.grDb.load(); meter.caption = u ("r\xc3\xa9" "duction de gain"); }
    else if (mode == 2) { target = processor.vuOut.load(); meter.caption = "sortie (0 VU = +4 dBu)"; }
    else                { target = -25.0f; lit = false; meter.caption = {}; }
    if (! std::isfinite (target)) target = -20.0f;
    needle += 0.5f * (target - needle);   // inertie de l'aiguille
    if (std::abs (meter.vu - needle) > 0.01f || meter.lit != lit) { meter.vu = needle; meter.lit = lit; meter.repaint(); }
}

void LaEditor::paint (juce::Graphics& g)
{
    g.fillAll (plateBot);
}

void LaEditor::resized()
{
    content.setBounds (0, 0, baseW, baseH);
    content.setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) baseW));

    meter.setBounds (28, 68, 204, 146);

    ratio->setBounds (14, 282, 80, 100);
    meterSw->setBounds (96, 282, 80, 100);
    hpf->setBounds (178, 282, 80, 100);

    auto knobBounds = [] (juce::Point<float> c)
    {
        return juce::Rectangle<float> (knobBox, knobBox).withCentre (c).toNearestInt();
    };
    thres->setBounds (knobBounds (thresCentre));
    makeup->setBounds (knobBounds (makeupCentre));

    auto dotBounds = [] (float x, float y) { return juce::Rectangle<int> (30, 30).withCentre ({ (int) x, (int) y }); };
    slow->setBounds (dotBounds (64.0f, 432.0f));
    link->setBounds (dotBounds (64.0f, 660.0f));
    transfo->setBounds (dotBounds (232.0f, 862.0f));
}

void LaEditor::paintContent (juce::Graphics& g)
{
    const auto area = juce::Rectangle<float> (0, 0, (float) baseW, (float) baseH);
    juce::ColourGradient plate (plateTop, 0.0f, 0.0f, plateBot, area.getWidth() * 0.6f, area.getHeight(), false);
    g.setGradientFill (plate);
    g.fillRoundedRectangle (area, 5.0f);
    g.setColour (juce::Colours::white.withAlpha (0.08f));
    g.drawRoundedRectangle (area.reduced (0.5f), 5.0f, 1.0f);

    drawScrew (g, { 130.0f, 18.0f }, 9.0f);
    drawScrew (g, { 130.0f, 882.0f }, 9.0f);

    g.setColour (silk);
    g.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    g.drawText ("LA500A", 16, 32, 120, 24, juce::Justification::centredLeft);

    // lunette du VU-mètre et vis de réglage du zéro
    const auto bezel = juce::Rectangle<float> (20, 60, 220, 162);
    g.setColour (juce::Colours::black);
    g.fillRoundedRectangle (bezel, 9.0f);
    g.setColour (juce::Colour (0xff3a3c41));
    g.drawRoundedRectangle (bezel.reduced (1.0f), 9.0f, 1.5f);
    {
        const juce::Point<float> c (130.0f, 238.0f);
        g.setColour (juce::Colour (0xff050505));
        g.fillEllipse (juce::Rectangle<float> (14, 14).withCentre (c));
        g.setColour (juce::Colour (0xff6a6c71));
        g.drawEllipse (juce::Rectangle<float> (14, 14).withCentre (c), 1.0f);
        g.drawLine (c.x - 4, c.y, c.x + 4, c.y, 1.6f);
    }

    // titres des inverseurs
    g.setColour (silk);
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("RATIO", 14, 262, 80, 16, juce::Justification::centredLeft);
    g.drawText ("METER", 96, 262, 80, 16, juce::Justification::centredLeft);
    g.drawText ("SC HPF", 178, 262, 80, 16, juce::Justification::centredLeft);

    // légendes des boutons, placées comme sur l'appareil
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText ("ATTACK", 16, 398, 90, 14, juce::Justification::centredLeft);
    g.drawText ("SLOW", 16, 410, 90, 14, juce::Justification::centredLeft);
    g.drawText ("PULL", 82, 425, 50, 14, juce::Justification::centredLeft);
    g.drawText ("STEREO", 16, 626, 90, 14, juce::Justification::centredLeft);
    g.drawText ("LINK", 16, 638, 90, 14, juce::Justification::centredLeft);
    g.drawText ("PULL", 82, 653, 50, 14, juce::Justification::centredLeft);

    g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    g.drawText ("THRES", 14, 590, 80, 16, juce::Justification::centredLeft);
    g.drawText ("MAKEUP", 14, 818, 90, 16, juce::Justification::centredLeft);

    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("LEVELLING AMPLIFIER", 14, 846, 190, 16, juce::Justification::centredLeft);

    g.setColour (silkDim);
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawText ("TRANSFO", 196, 836, 60, 12, juce::Justification::centredRight);
    g.setFont (juce::FontOptions (9.5f));
    g.drawText (juce::String ("v") + JucePlugin_VersionString, 190, 36, 56, 14, juce::Justification::centredRight);
}
