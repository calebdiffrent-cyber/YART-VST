#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "CharacterAnimation.h"
#include "BlinkerController.h"

class YARTAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit YARTAudioProcessorEditor(YARTAudioProcessor&);
    ~YARTAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupKnob(juce::Slider&, const juce::String&);
    void setupToggle(juce::TextButton&, const juce::String&);
    void showPanel(int);
    YARTAudioProcessor& processor;
    CharacterAnimation character;
    BlinkerController blinker;
    juce::TextButton reverbButton { "REVERB" }, delayButton { "DELAY" },
        distortionButton { "DISTORTION" }, chorusButton { "CHORUS" }, hitButton { "HIT BLINKER" };
    juce::Slider blinkerSlider, mixSlider, decaySlider, roomSlider,
        delayTimeSlider, feedbackSlider, delayMixSlider, driveSlider, distMixSlider,
        chorusDepthSlider, chorusRateSlider, chorusMixSlider;
    juce::Label title, stateLabel, durationLabel, panelLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> blinkerAttach,
        mixAttach, decayAttach, roomAttach, delayTimeAttach, feedbackAttach, delayMixAttach,
        driveAttach, distMixAttach, chorusDepthAttach, chorusRateAttach, chorusMixAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverbAttach,
        delayAttach, distortionAttach, chorusAttach;
    int activePanel = 0;
    juce::int64 lastTick = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(YARTAudioProcessorEditor)
};
