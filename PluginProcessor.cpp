#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    std::unique_ptr<juce::AudioParameterFloat> floatParam(const char* id, const char* name,
        float min, float max, float def, const juce::String& suffix = {})
    {
        return std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { id, 1 }, name,
            juce::NormalisableRange<float>(min, max), def, suffix);
    }
    std::unique_ptr<juce::AudioParameterBool> boolParam(const char* id, const char* name, bool def)
    {
        return std::make_unique<juce::AudioParameterBool>(juce::ParameterID { id, 1 }, name, def);
    }
}

YARTAudioProcessor::YARTAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "YART_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout YARTAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add(boolParam("reverbOn", "Reverb On", false));
    p.add(floatParam("reverbMix", "Reverb Mix", 0.0f, 1.0f, 0.25f));
    p.add(floatParam("reverbDecay", "Reverb Decay", 0.1f, 0.95f, 0.55f));
    p.add(floatParam("roomSize", "Room Size", 0.0f, 1.0f, 0.55f));
    p.add(boolParam("delayOn", "Delay On", false));
    p.add(floatParam("delayTime", "Delay Time", 30.0f, 900.0f, 280.0f, " ms"));
    p.add(floatParam("feedback", "Feedback", 0.0f, 0.9f, 0.28f));
    p.add(floatParam("delayMix", "Delay Mix", 0.0f, 1.0f, 0.2f));
    p.add(boolParam("distOn", "Distortion On", false));
    p.add(floatParam("distDrive", "Drive", 1.0f, 12.0f, 2.0f));
    p.add(floatParam("distMix", "Distortion Mix", 0.0f, 1.0f, 0.35f));
    p.add(boolParam("chorusOn", "Chorus On", false));
    p.add(floatParam("chorusDepth", "Chorus Depth", 0.0f, 1.0f, 0.35f));
    p.add(floatParam("chorusRate", "Chorus Rate", 0.1f, 5.0f, 0.8f, " Hz"));
    p.add(floatParam("chorusMix", "Chorus Mix", 0.0f, 1.0f, 0.25f));
    p.add(floatParam("blinkerMs", "Blinker Length", 250.0f, 6000.0f, 1800.0f, " ms"));
    return p;
}

void YARTAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32>(samplesPerBlock), 2 };
    reverb.reset();
    reverb.setSampleRate(sampleRate);
    dryBuffer.setSize(2, samplesPerBlock, false, false, true);
    delay.setMaximumDelayInSamples(static_cast<int>(sampleRate * 1.8));
    delay.prepare(spec);
    delay.reset();
    chorus.prepare(spec);
    chorus.reset();
    chorus.setCentreDelay(12.0f);
    outputGain.reset(sampleRate, 0.02);
    drive.reset(sampleRate, 0.02);
    outputGain.setCurrentAndTargetValue(1.0f);
    drive.setCurrentAndTargetValue(2.0f);
}

void YARTAudioProcessor::releaseResources()
{
    delay.reset();
    chorus.reset();
    reverb.reset();
}

bool YARTAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void YARTAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = getTotalNumOutputChannels();
    const int samples = buffer.getNumSamples();
    for (int ch = getTotalNumInputChannels(); ch < channels; ++ch)
        buffer.clear(ch, 0, samples);

    const bool rvOn = parameters.getRawParameterValue("reverbOn")->load() > 0.5f;
    const bool dlOn = parameters.getRawParameterValue("delayOn")->load() > 0.5f;
    const bool dsOn = parameters.getRawParameterValue("distOn")->load() > 0.5f;
    const bool chOn = parameters.getRawParameterValue("chorusOn")->load() > 0.5f;

    const float rvMix = parameters.getRawParameterValue("reverbMix")->load();
    const float decay = parameters.getRawParameterValue("reverbDecay")->load();
    const float room = parameters.getRawParameterValue("roomSize")->load();
    const float delayMs = parameters.getRawParameterValue("delayTime")->load();
    const float feedback = parameters.getRawParameterValue("feedback")->load();
    const float delayMix = parameters.getRawParameterValue("delayMix")->load();
    const float targetDrive = parameters.getRawParameterValue("distDrive")->load();
    const float distMix = parameters.getRawParameterValue("distMix")->load();
    const float depth = parameters.getRawParameterValue("chorusDepth")->load();
    const float rate = parameters.getRawParameterValue("chorusRate")->load();
    const float chorusMix = parameters.getRawParameterValue("chorusMix")->load();

    juce::dsp::Reverb::Parameters rp;
    rp.roomSize = room;
    rp.damping = 0.45f;
    rp.wetLevel = rvMix;
    rp.dryLevel = 1.0f - rvMix;
    rp.width = 1.0f;
    rp.freezeMode = 0.0f;
    reverb.setParameters(rp);

    delay.setDelay(static_cast<float>(juce::jlimit(1.0, currentSampleRate * 1.8,
        currentSampleRate * (static_cast<double>(delayMs) / 1000.0))));
    chorus.setDepth(depth);
    chorus.setRate(rate);

    // Scratch storage is allocated in prepareToPlay, not in the real-time callback.
    for (int ch = 0; ch < channels; ++ch)
        dryBuffer.copyFrom(ch, 0, buffer, ch, 0, samples);

    if (dsOn)
    {
        const float norm = std::tanh(targetDrive);
        for (int ch = 0; ch < channels; ++ch)
        {
            auto* x = buffer.getWritePointer(ch);
            const auto* d = dryBuffer.getReadPointer(ch);
            for (int i = 0; i < samples; ++i)
            {
                const float shaped = std::tanh(d[i] * targetDrive) / juce::jmax(0.001f, norm);
                x[i] = d[i] + (shaped - d[i]) * distMix;
            }
        }
        for (int ch = 0; ch < channels; ++ch)
            dryBuffer.copyFrom(ch, 0, buffer, ch, 0, samples);
    }

    if (chOn)
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        chorus.process(context);
        for (int ch = 0; ch < channels; ++ch)
        {
            auto* x = buffer.getWritePointer(ch);
            const auto* d = dryBuffer.getReadPointer(ch);
            for (int i = 0; i < samples; ++i)
                x[i] = d[i] + (x[i] - d[i]) * chorusMix;
        }
        for (int ch = 0; ch < channels; ++ch)
            dryBuffer.copyFrom(ch, 0, buffer, ch, 0, samples);
    }

    if (dlOn)
    {
        for (int i = 0; i < samples; ++i)
        {
            for (int ch = 0; ch < channels; ++ch)
            {
                const float input = buffer.getSample(ch, i);
                const float delayed = delay.popSample(ch);
                delay.pushSample(ch, input + delayed * feedback);
                buffer.setSample(ch, input + delayed * delayMix);
            }
        }
        for (int ch = 0; ch < channels; ++ch)
            dryBuffer.copyFrom(ch, 0, buffer, ch, 0, samples);
    }

    if (rvOn)
    {
        if (channels == 2)
            reverb.processStereo(buffer.getWritePointer(0), buffer.getWritePointer(1), samples);
        else
            reverb.processMono(buffer.getWritePointer(0), samples);
        for (int ch = 0; ch < channels; ++ch)
        {
            auto* x = buffer.getWritePointer(ch);
            const auto* d = dryBuffer.getReadPointer(ch);
            for (int i = 0; i < samples; ++i)
                x[i] = d[i] + (x[i] - d[i]) * (rvMix > 0.0f ? 1.0f : 0.0f);
        }
    }
}

juce::AudioProcessorEditor* YARTAudioProcessor::createEditor()
{
    return new YARTAudioProcessorEditor(*this);
}

void YARTAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void YARTAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new YARTAudioProcessor();
}
