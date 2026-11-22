#include "PluginEditor.h"
#include "Format.h"

using la500a::Kind;

namespace
{
const juce::Colour bg      { 0xff16181d };
const juce::Colour panelC  { 0xff22252c };
const juce::Colour accent  { 0xffd9a441 };   // ambre
const juce::Colour textCol { 0xffe8e4dc };
const juce::Colour dimText { 0xff9a968e };

// course des boutons de la façade : MIN vers 4 h 30, puis dans le sens horaire jusqu'à MAX vers 2 h
constexpr float startAngle = juce::MathConstants<float>::pi * 0.75f;
constexpr float endAngle   = juce::MathConstants<float>::pi * (7.0f / 3.0f);

constexpr int knobW = 150, toggleW = 112, pullW = 96, cellH = 176, pad = 8, titleH = 26, gap = 8,
              headerH = 54, margin = 12, meterW = 250;

juce::String u (const char* s) { return juce::String::fromUTF8 (s); }

void drawCaption (juce::Graphics& g, int w, const juce::String& title, const juce::String& value)
{
    g.setColour (textCol);
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText (title, 0, 136, w, 15, juce::Justification::centred);
    g.setColour (accent);
    g.setFont (juce::FontOptions (11.5f));
    g.drawText (value, 0, 154, w, 15, juce::Justification::centred);
}
}

//==============================================================================
LaEditor::Knob::Knob (juce::String t, Kind k)
    : juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox),
      title (std::move (t)), kind (k)
{
    setRotaryParameters (startAngle, endAngle, true);
    setPaintingIsUnclipped (true);
    setMouseDragSensitivity (260);
    setVelocityBasedMode (false);
}

void LaEditor::Knob::paint (juce::Graphics& g)
{
    const float w = (float) getWidth();
    const juce::Point<float> c (w / 2.0f, 70.0f);
    const float body = 26.0f;
    const auto range = getNormalisableRange();
    auto angleOf = [&] (double v) { return startAngle + (float) range.convertTo0to1 (v) * (endAngle - startAngle); };
    const float angle = angleOf (getValue());

    // 11 graduations, comme la façade, et les mots MIN / MAX
    for (int i = 0; i <= 10; ++i)
    {
        const float a = angleOf (i), sx = std::sin (a), cy = -std::cos (a);
        const bool end = i == 0 || i == 10;
        g.setColour (textCol.withAlpha (end ? 0.95f : 0.7f));
        g.drawLine (c.x + sx * (body + 14), c.y + cy * (body + 14), c.x + sx * (body + (end ? 26 : 22)), c.y + cy * (body + (end ? 26 : 22)), end ? 2.0f : 1.6f);
    }
    g.setColour (textCol);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    for (int i : { 0, 10 })
    {
        const float a = angleOf (i), sx = std::sin (a), cy = -std::cos (a);
        const juce::Point<float> p (c.x + sx * (body + 34), c.y + cy * (body + 34));
        g.drawText (i == 0 ? "MIN" : "MAX", juce::Rectangle<float> (34, 12).withCentre (p.translated (8, 0)), juce::Justification::centred);
    }

    // arc ambre de la course parcourue
    juce::Path arc;
    arc.addCentredArc (c.x, c.y, body + 9.0f, body + 9.0f, 0.0f, startAngle, angle, true);
    g.setColour (accent);
    g.strokePath (arc, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // bouton noir à pointeur (« tête de poulet ») avec un trait blanc
    g.setColour (juce::Colour (0xff2c2e33));
    g.fillEllipse (juce::Rectangle<float> (body * 1.5f, body * 1.5f).withCentre (c));
    juce::Path head;
    head.addRoundedRectangle (-body * 0.32f, -body * 1.18f, body * 0.64f, body * 1.75f, body * 0.3f);
    const auto rot = juce::AffineTransform::rotation (angle).translated (c.x, c.y);
    g.setColour (juce::Colour (0xff0e0f12));
    g.fillPath (head, rot);
    g.setColour (juce::Colour (0xff4a4d54));
    g.strokePath (head, juce::PathStrokeType (1.2f), rot);
    juce::Path line;
    line.addRoundedRectangle (-1.4f, -body * 1.12f, 2.8f, body * 0.6f, 1.4f);
    g.setColour (juce::Colours::white);
    g.fillPath (line, rot);

    drawCaption (g, (int) w, title, la500a::formatValue (kind, (float) getValue()));
}

//==============================================================================
LaEditor::Toggle3::Toggle3 (juce::String t, juce::StringArray l)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), title (std::move (t)), labels (std::move (l))
{
    setPaintingIsUnclipped (true);
}

void LaEditor::Toggle3::mouseDown (const juce::MouseEvent& e)
{
    // clic au-dessus, au milieu ou en dessous de l'axe : on pose le levier à cette position
    const int pos = e.y < 56 ? 0 : (e.y < 86 ? 1 : 2);
    setValue (pos, juce::sendNotificationSync);
}

void LaEditor::Toggle3::paint (juce::Graphics& g)
{
    const int w = getWidth();
    const int pos = juce::jlimit (0, 2, juce::roundToInt (getValue()));
    const juce::Point<float> base (30.0f, 70.0f);
    const float ys[3] = { 42.0f, 70.0f, 98.0f };

    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    for (int i = 0; i < 3; ++i)
    {
        g.setColour (i == pos ? accent : dimText);
        g.drawText (labels[i], 48, (int) ys[i] - 7, w - 50, 14, juce::Justification::centredLeft);
    }
    g.setColour (juce::Colour (0xff0c0d10));
    g.fillEllipse (juce::Rectangle<float> (20, 20).withCentre (base));
    g.setColour (juce::Colour (0xff8d9096));
    g.drawEllipse (juce::Rectangle<float> (20, 20).withCentre (base), 1.5f);
    g.setColour (juce::Colour (0xffc9ccd2));
    if (pos == 1)
    {
        g.fillEllipse (juce::Rectangle<float> (11, 11).withCentre (base));   // levier pointé vers soi
    }
    else
    {
        const juce::Point<float> tip (base.x, pos == 0 ? 50.0f : 90.0f);
        g.drawLine ({ base, tip }, 4.0f);
        g.fillEllipse (juce::Rectangle<float> (10, 10).withCentre (tip));
    }
    drawCaption (g, w, title, labels[pos]);
}

//==============================================================================
LaEditor::Pull::Pull (juce::String t, juce::Colour d, juce::String on, juce::String off)
    : title (std::move (t)), onText (std::move (on)), offText (std::move (off)), dot (d)
{
    setPaintingIsUnclipped (true);
}

void LaEditor::Pull::paintButton (juce::Graphics& g, bool over, bool)
{
    const int w = getWidth();
    const bool on = getToggleState();
    const juce::Point<float> c ((float) w / 2.0f, 66.0f);

    // embase, puis la pastille : tirée, elle est plus grande et entourée d'ambre
    g.setColour (juce::Colour (0xff0c0d10));
    g.fillEllipse (juce::Rectangle<float> (30, 30).withCentre (c));
    const float r = on ? 22.0f : 16.0f;
    if (on)
    {
        g.setColour (accent.withAlpha (0.25f));
        g.fillEllipse (juce::Rectangle<float> (r + 12, r + 12).withCentre (c));
    }
    g.setColour (on ? dot : dot.darker (0.6f));
    g.fillEllipse (juce::Rectangle<float> (r, r).withCentre (c));
    g.setColour (juce::Colours::white.withAlpha (on ? 0.45f : 0.2f));
    g.fillEllipse (juce::Rectangle<float> (r * 0.45f, r * 0.3f).withCentre (c.translated (-r * 0.12f, -r * 0.2f)));
    if (over)
    {
        g.setColour (accent.withAlpha (0.5f));
        g.drawEllipse (juce::Rectangle<float> (36, 36).withCentre (c), 1.0f);
    }
    g.setColour (dimText);
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    g.drawText (on ? u ("TIR\xc3\x89" "E") : "PULL", 0, 92, w, 12, juce::Justification::centred);
    drawCaption (g, w, title, on ? onText : offText);
}

//==============================================================================
void LaEditor::Meter::paint (juce::Graphics& g)
{
    // cadran de VU-mètre : -20 à +3 VU, zone rouge au-dessus de 0 (éclairé ou non selon le commutateur)
    const auto r = getLocalBounds().toFloat();
    g.setColour (lit ? juce::Colour (0xffeee3c4) : juce::Colour (0xff8f897a));
    g.fillRoundedRectangle (r.reduced (2), 6.0f);
    g.setColour (juce::Colour (0xff8d9096));
    g.drawRoundedRectangle (r.reduced (2), 6.0f, 2.0f);

    const juce::Point<float> pivot (r.getCentreX(), r.getBottom() + 40.0f);
    const float radius = r.getHeight() + 6.0f;
    auto toPos = [] (float v)   // position non linéaire du vrai cadran VU (tension)
    {
        const float lin = std::pow (10.0f, v / 20.0f), lo = std::pow (10.0f, -20.0f / 20.0f), hi = std::pow (10.0f, 3.0f / 20.0f);
        return (lin - lo) / (hi - lo);
    };
    const float a0 = -0.78f, a1 = 0.78f;
    auto angleOf = [&] (float v) { return a0 + (a1 - a0) * toPos (juce::jlimit (-22.0f, 4.0f, v)); };

    juce::Path redArc;
    redArc.addCentredArc (pivot.x, pivot.y, radius - 24, radius - 24, 0.0f, angleOf (0.0f), angleOf (3.0f), true);
    g.setColour (juce::Colour (0xffb8412f));
    g.strokePath (redArc, juce::PathStrokeType (5.0f));
    juce::Path blackArc;
    blackArc.addCentredArc (pivot.x, pivot.y, radius - 24, radius - 24, 0.0f, angleOf (-20.0f), angleOf (0.0f), true);
    g.setColour (juce::Colour (0xff2b2b2e));
    g.strokePath (blackArc, juce::PathStrokeType (1.5f));

    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    for (float v : { -20.0f, -10.0f, -7.0f, -5.0f, -3.0f, -2.0f, -1.0f, 0.0f, 1.0f, 2.0f, 3.0f })
    {
        const float a = angleOf (v), sx = std::sin (a), cy = -std::cos (a);
        g.setColour (v > 0 ? juce::Colour (0xffb8412f) : juce::Colour (0xff2b2b2e));
        g.drawLine (pivot.x + sx * (radius - 28), pivot.y + cy * (radius - 28), pivot.x + sx * (radius - 18), pivot.y + cy * (radius - 18), 1.5f);
        const juce::String t = v > 0 ? "+" + juce::String ((int) v) : juce::String ((int) std::abs (v));
        g.drawText (t, juce::Rectangle<float> (26, 12).withCentre ({ pivot.x + sx * (radius - 8), pivot.y + cy * (radius - 8) }), juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xffb8412f));
    g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    g.drawText ("VU", juce::Rectangle<float> (60, 18).withCentre ({ r.getCentreX() - 40, r.getBottom() - 52 }), juce::Justification::centred);
    g.setColour (juce::Colour (0xff2b2b2e));
    g.drawText ("dB", juce::Rectangle<float> (60, 18).withCentre ({ r.getCentreX() + 40, r.getBottom() - 52 }), juce::Justification::centred);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("JLM AUDIO", juce::Rectangle<float> (r.getWidth(), 14).withCentre ({ r.getCentreX(), r.getBottom() - 34 }), juce::Justification::centred);
    g.setFont (juce::FontOptions (10.0f));
    g.drawText (caption, juce::Rectangle<float> (r.getWidth(), 14).withCentre ({ r.getCentreX(), r.getBottom() - 16 }), juce::Justification::centred);

    const float a = angleOf (vu);
    g.reduceClipRegion (r.reduced (4).toNearestInt());
    g.setColour (juce::Colour (0xff111111));
    g.drawLine (pivot.x + std::sin (a) * (radius - 45.0f), pivot.y - std::cos (a) * (radius - 45.0f), pivot.x + std::sin (a) * (radius - 6), pivot.y - std::cos (a) * (radius - 6), 1.6f);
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

    meterSw = std::make_unique<Toggle3> ("METER", juce::StringArray { "GR", "OFF", "VU" });
    ratio   = std::make_unique<Toggle3> ("RATIO", la500a::ratioNames());
    hpf     = std::make_unique<Toggle3> ("SC HPF", juce::StringArray { "FLAT", "200 Hz", "100 Hz" });
    thres   = std::make_unique<Knob> ("THRES  (seuil)", Kind::Thres);
    makeup  = std::make_unique<Knob> ("MAKEUP  (gain)", Kind::Makeup);
    slow    = std::make_unique<Pull> ("ATTACK SLOW", juce::Colour (0xffe8861f), u ("attaque lente"), "attaque normale");
    link    = std::make_unique<Pull> ("STEREO LINK", juce::Colour (0xff3d6fd6), u ("st\xc3\xa9" "r\xc3\xa9" "o li\xc3\xa9" "e"), u ("canaux s\xc3\xa9" "par\xc3\xa9" "s"));
    transfo = std::make_unique<Pull> ("TRANSFO", juce::Colour (0xff9a968e), u ("mont\xc3\xa9"), "absent (cavalier)");

    attachSlider (*meterSw, "meter");
    attachSlider (*ratio, "ratio");
    attachSlider (*hpf, "schpf");
    attachSlider (*thres, "seuil");
    attachSlider (*makeup, "gain");
    attachButton (*slow, "lent");
    attachButton (*link, "liee");
    attachButton (*transfo, "transfo");

    panels = { { u ("VU-M\xc3\x88" "TRE"), {} }, { "COMMUTATEURS", {} }, { "SEUIL", {} }, { "GAIN", {} }, { "INTERNE", {} } };

    setResizable (true, true);
    setResizeLimits (baseW * 6 / 10, baseH * 6 / 10, baseW * 2, baseH * 2);
    getConstrainer()->setFixedAspectRatio ((double) baseW / baseH);
    setSize (baseW, baseH);
    startTimerHz (30);
}

LaEditor::~LaEditor() = default;

void LaEditor::timerCallback()
{
    const int mode = juce::roundToInt (processor.getState().getRawParameterValue ("meter")->load());
    float target;
    bool lit = true;
    if (mode == 0)      { target = -processor.grDb.load(); meter.caption = u ("r\xc3\xa9" "duction de gain (dB)"); }
    else if (mode == 2) { target = processor.vuOut.load(); meter.caption = "sortie  (0 VU = +4 dBu)"; }
    else                { target = -25.0f; lit = false; meter.caption = u ("arr\xc3\xaa" "t"); }
    if (! std::isfinite (target)) target = -20.0f;
    needle += 0.5f * (target - needle);   // inertie de l'aiguille
    if (std::abs (meter.vu - needle) > 0.01f || meter.lit != lit) { meter.vu = needle; meter.lit = lit; meter.repaint(); }
}

void LaEditor::paint (juce::Graphics& g)
{
    g.fillAll (bg);
}

void LaEditor::resized()
{
    content.setBounds (0, 0, baseW, baseH);
    content.setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) baseW));

    const int y = headerH, h = titleH + cellH + 2 * pad;
    std::vector<std::vector<std::pair<juce::Component*, int>>> items {
        { { &meter, meterW + 6 }, { meterSw.get(), toggleW } },
        { { ratio.get(), toggleW }, { hpf.get(), toggleW } },
        { { thres.get(), knobW }, { slow.get(), pullW } },
        { { makeup.get(), knobW }, { link.get(), pullW } },
        { { transfo.get(), pullW + 24 } } };
    int x = margin;
    for (size_t i = 0; i < panels.size(); ++i)
    {
        int w = 2 * pad;
        for (auto& it : items[i]) w += it.second;
        panels[i].bounds = { x, y, w, h };
        int cx = x + pad;
        for (auto& it : items[i])
        {
            if (it.first == &meter) meter.setBounds (cx, y + titleH + 8, meterW, cellH - 22);
            else it.first->setBounds (cx, y + titleH, it.second, cellH);
            cx += it.second;
        }
        x += w + gap;
    }
}

void LaEditor::paintContent (juce::Graphics& g)
{
    g.fillAll (bg);

    g.setColour (accent);
    g.setFont (juce::FontOptions (26.0f, juce::Font::bold));
    g.drawText ("LA500A", margin + 4, 12, 110, 30, juce::Justification::centredLeft);
    g.setColour (textCol);
    g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
    g.drawText ("LEVELLING AMPLIFIER", margin + 116, 12, 200, 30, juce::Justification::centredLeft);
    g.setColour (dimText);
    g.setFont (juce::FontOptions (12.5f));
    g.drawText (u ("simulation \xc2\xb7 JLM Audio \xc2\xb7 cellule optique \xc2\xb7 carte BIO500v2 (ampli discret JLM99V, transfo optionnel) \xc2\xb7 v") + JucePlugin_VersionString,
                margin + 320, 12, 760, 30, juce::Justification::centredLeft);

    for (auto& p : panels)
    {
        g.setColour (panelC);
        g.fillRoundedRectangle (p.bounds.toFloat(), 8.0f);
        g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
        const float tw = juce::jmin ((float) p.bounds.getWidth() - 16.0f,
                                     juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), p.name) + 16.0f);
        auto t = juce::Rectangle<float> ((float) p.bounds.getX() + 8, (float) p.bounds.getY() + 6, tw, 17);
        g.setColour (textCol.withAlpha (0.9f));
        g.fillRoundedRectangle (t, 2.5f);
        g.setColour (panelC);
        g.drawText (p.name, t, juce::Justification::centred);
    }
}
