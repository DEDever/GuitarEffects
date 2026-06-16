#pragma once

#include <array>

#include "PluginProcessor.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                              private juce::ChangeListener
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster* source) override;
    void initialiseEffectSlotSelector (int index);
    void updateEffectSlotSelectors();
    void initialiseControls (int index);
    void updateControls();

    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    AudioPluginAudioProcessor& processorRef;
    std::array<juce::Label, 3> effectSlotLabels;
    std::array<juce::ComboBox, 3> effectSlotSelectors;
    std::array<juce::Label, 3> driveLabels;
    std::array<juce::Slider, 3> driveSliders;
    std::array<juce::Label, 3> mixLabels;
    std::array<juce::Slider, 3> mixSliders;
    std::array<juce::Label, 3> gainLabels;
    std::array<juce::Slider, 3> gainSliders;
    std::array<juce::Label, 3> depthLabels;
    std::array<juce::Slider, 3> depthSliders;
    std::array<juce::Label, 3> lfoWaveformLabels;
    std::array<juce::ComboBox, 3> lfoWaveformSelectors;
    std::array<juce::Label, 3> thresholdDbLabels;
    std::array<juce::Slider, 3> thresholdDbSliders;
    std::array<juce::Label, 3> holdSamplesLabels;
    std::array<juce::Slider, 3> holdSamplesSliders;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
