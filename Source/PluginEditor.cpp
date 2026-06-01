#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    for (auto index = 0; index < static_cast<int> (effectSlotLabels.size()); ++index)
    {
        auto& label = effectSlotLabels[static_cast<size_t> (index)];
        label.setJustificationType (juce::Justification::centredLeft);
        label.setColour (juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible (label);
    }

    updateEffectSlotLabels();
    setSize (400, 220);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (20.0f);
    g.drawText ("Effect Chain", 20, 16, getWidth() - 40, 30, juce::Justification::centredLeft);
}

void AudioPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (52);

    constexpr auto slotHeight = 44;
    constexpr auto slotGap = 8;

    for (auto& label : effectSlotLabels)
    {
        label.setBounds (area.removeFromTop (slotHeight));
        area.removeFromTop (slotGap);
    }
}

void AudioPluginAudioProcessorEditor::updateEffectSlotLabels()
{
    for (auto index = 0; index < static_cast<int> (effectSlotLabels.size()); ++index)
    {
        auto slotText = juce::String ("Slot ") + juce::String (index + 1) + ": ";

        if (index < processorRef.getEffectSlotCount())
            slotText += processorRef.getEffectSlotName (index);
        else
            slotText += "Empty";

        effectSlotLabels[static_cast<size_t> (index)].setText (slotText, juce::dontSendNotification);
    }
}
