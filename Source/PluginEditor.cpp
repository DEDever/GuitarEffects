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
        label.setText (juce::String ("Slot ") + juce::String (index + 1), juce::dontSendNotification);
        addAndMakeVisible (label);

        initialiseEffectSlotSelector (index);
    }

    updateEffectSlotSelectors();
    setSize (400, 260);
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

    constexpr auto labelWidth = 60;
    constexpr auto slotHeight = 44;
    constexpr auto slotGap = 8;

    for (auto index = 0; index < static_cast<int> (effectSlotLabels.size()); ++index)
    {
        auto row = area.removeFromTop (slotHeight);
        effectSlotLabels[static_cast<size_t> (index)].setBounds (row.removeFromLeft (labelWidth));
        row.removeFromLeft (12);
        effectSlotSelectors[static_cast<size_t> (index)].setBounds (row);
        area.removeFromTop (slotGap);
    }
}

void AudioPluginAudioProcessorEditor::initialiseEffectSlotSelector (int index)
{
    auto& selector = effectSlotSelectors[static_cast<size_t> (index)];
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::Empty), static_cast<int> (EffectChain::EffectType::Empty) + 1);
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::distortionBase), static_cast<int> (EffectChain::EffectType::distortionBase) + 1);
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::tremolo), static_cast<int> (EffectChain::EffectType::tremolo) + 1);
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::DAFXdistortion), static_cast<int> (EffectChain::EffectType::DAFXdistortion) + 1);
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::Fuze), static_cast<int> (EffectChain::EffectType::Fuze) + 1);
    selector.addItem (AudioPluginAudioProcessor::getEffectTypeName (EffectChain::EffectType::NoiseGate), static_cast<int> (EffectChain::EffectType::NoiseGate) + 1);
    selector.onChange = [this, index]
    {
        const auto selectedId = effectSlotSelectors[static_cast<size_t> (index)].getSelectedId();

        if (selectedId <= 0)
            return;

        processorRef.setEffectSlotType (index, static_cast<EffectChain::EffectType> (selectedId - 1));
        updateEffectSlotSelectors();
    };
    addAndMakeVisible (selector);
}

void AudioPluginAudioProcessorEditor::updateEffectSlotSelectors()
{
    for (auto index = 0; index < static_cast<int> (effectSlotSelectors.size()); ++index)
        effectSlotSelectors[static_cast<size_t> (index)].setSelectedId (static_cast<int> (processorRef.getEffectSlotType (index)) + 1,
                                                                        juce::dontSendNotification);
}
