#pragma once

#include <array>

#include "PluginProcessor.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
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


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
