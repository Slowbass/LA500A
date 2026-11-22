#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Format.h"

using la500a::Kind;

LaProcessor::LaProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  (juce::String::fromUTF8 ("Entr\xc3\xa9" "e"), juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Sortie", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "LA500A", createLayout())
{
    jassert (engine.allZonesFound());
    for (const auto& p : engine.getParams())
        rawValues.push_back (state.getRawParameterValue (juce::String (p.id)));
    lastValues.assign (rawValues.size(), std::numeric_limits<float>::quiet_NaN());
}

juce::AudioProcessorValueTreeState::ParameterLayout LaProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& p : engine.getParams())
    {
        const juce::ParameterID pid { juce::String (p.id), 1 };
        const auto name = juce::String::fromUTF8 (p.name.c_str());
        if (p.kind == Kind::Toggle)
        {
            layout.add (std::make_unique<juce::AudioParameterBool> (pid, name, p.init > 0.5f));
            continue;
        }
        if (p.kind == Kind::MeterMode || p.kind == Kind::Ratio || p.kind == Kind::Hpf)
        {
            layout.add (std::make_unique<juce::AudioParameterChoice> (pid, name, la500a::choicesOf (p.kind), (int) p.init));
            continue;
        }
        const Kind k = p.kind;
        const float step = 0.0f;
        auto attrs = juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction ([k] (float v, int) { return la500a::formatValue (k, v); })
            .withValueFromStringFunction ([k] (const juce::String& t) { return la500a::parseValue (k, t); });
        layout.add (std::make_unique<juce::AudioParameterFloat> (pid, name, juce::NormalisableRange<float> (p.min, p.max, step), p.init, attrs));
    }
    return layout;
}

bool LaProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    if (in != out) return false;
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void LaProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    pushParameters (true);
    engine.prepare ((int) sampleRate);
    monoScratch.setSize (1, juce::jmax (64, samplesPerBlock));
}

void LaProcessor::pushParameters (bool force)
{
    for (size_t i = 0; i < rawValues.size(); ++i)
    {
        const float v = rawValues[i]->load();
        if (! force && juce::exactlyEqual (v, lastValues[i])) continue;
        lastValues[i] = v;
        engine.setParam (i, v);
    }
}

void LaProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    pushParameters (false);

    const int n = buffer.getNumSamples();
    const int nIn = getTotalNumInputChannels();
    for (int ch = nIn; ch < buffer.getNumChannels(); ++ch) buffer.clear (ch, 0, n);

    float* left = buffer.getWritePointer (0);
    if (buffer.getNumChannels() > 1)
    {
        engine.process (left, buffer.getWritePointer (1), n);
    }
    else
    {
        // piste mono : le même signal passe dans les deux moitiés, on garde la première
        if (monoScratch.getNumSamples() < n) monoScratch.setSize (1, n, false, false, true);
        float* tmp = monoScratch.getWritePointer (0);
        juce::FloatVectorOperations::copy (tmp, left, n);
        engine.process (left, tmp, n);
    }
    const auto m = engine.meters();
    grDb.store (m.grDb); vuOut.store (m.vuOut);
}

juce::AudioProcessorEditor* LaProcessor::createEditor()
{
    return new LaEditor (*this);
}

void LaProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = state.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void LaProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (state.state.getType()))
            state.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LaProcessor();
}
