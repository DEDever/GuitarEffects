#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    auto& effectSlotState = processorRef.getEffectSlotState();

    for (auto index = 0; index < static_cast<int> (effectSlotLabels.size()); ++index)
    {
        auto& label = effectSlotLabels[static_cast<size_t> (index)];
        label.setJustificationType (juce::Justification::centredLeft);
        label.setColour (juce::Label::textColourId, juce::Colours::white);
        label.setText (juce::String ("Slot ") + juce::String (index + 1), juce::dontSendNotification);
        addAndMakeVisible (label);

        initialiseEffectSlotSelector (index);
        initialiseControls (index);
    }

    updateEffectSlotSelectors();
    updateControls();
    setSize (480, 420);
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
    const auto& effectSlotState = processorRef.getEffectSlotState();
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (52);

    constexpr auto labelWidth = 60;
    constexpr auto slotHeight = 30;
    constexpr auto slotGap = 8;
    constexpr auto parameterLabelWidth = 48;
    constexpr auto parameterRowHeight = 24;
    constexpr auto parameterGap = 6;

    for (auto index = 0; index < static_cast<int> (effectSlotLabels.size()); ++index)
    {
        auto row = area.removeFromTop (slotHeight);
        effectSlotLabels[static_cast<size_t> (index)].setBounds (row.removeFromLeft (labelWidth));
        row.removeFromLeft (12);
        effectSlotSelectors[static_cast<size_t> (index)].setBounds (row);

        if (effectSlotState.slotHasDrive (index))
        {
            auto driveRow = area.removeFromTop (parameterRowHeight);
            driveRow.removeFromLeft (labelWidth + 12);
            driveLabels[static_cast<size_t> (index)].setBounds (driveRow.removeFromLeft (parameterLabelWidth));
            driveSliders[static_cast<size_t> (index)].setBounds (driveRow);
        }
        else
        {
            driveLabels[static_cast<size_t> (index)].setBounds ({});
            driveSliders[static_cast<size_t> (index)].setBounds ({});
        }

        if (effectSlotState.slotHasDrive (index) && effectSlotState.slotHasMix (index))
            area.removeFromTop (parameterGap);

        if (effectSlotState.slotHasMix (index))
        {
            auto mixRow = area.removeFromTop (parameterRowHeight);
            mixRow.removeFromLeft (labelWidth + 12);
            mixLabels[static_cast<size_t> (index)].setBounds (mixRow.removeFromLeft (parameterLabelWidth));
            mixSliders[static_cast<size_t> (index)].setBounds (mixRow);
        }
        else
        {
            mixLabels[static_cast<size_t> (index)].setBounds ({});
            mixSliders[static_cast<size_t> (index)].setBounds ({});
        }

        if (effectSlotState.slotHasGain (index) && effectSlotState.slotHasMix (index)
            || effectSlotState.slotHasDrive (index))
            area.removeFromTop (parameterGap);

        if (effectSlotState.slotHasGain (index))
        {
            auto gainRow = area.removeFromTop (parameterRowHeight);
            gainRow.removeFromLeft (labelWidth + 12);
            gainLabels[static_cast<size_t> (index)].setBounds (gainRow.removeFromLeft (parameterLabelWidth));
            gainSliders[static_cast<size_t> (index)].setBounds (gainRow);
        }
        else
        {
            gainLabels[static_cast<size_t> (index)].setBounds ({});
            gainSliders[static_cast<size_t> (index)].setBounds ({});
        }

        if (effectSlotState.slotHasDepth (index) && effectSlotState.slotHasMix (index)
            || effectSlotState.slotHasDrive (index) || effectSlotState.slotHasGain (index))
            area.removeFromTop (parameterGap);

        if (effectSlotState.slotHasDepth (index))
        {
            auto depthRow = area.removeFromTop (parameterRowHeight);
            depthRow.removeFromLeft (labelWidth + 12);
            depthLabels[static_cast<size_t> (index)].setBounds (depthRow.removeFromLeft (parameterLabelWidth));
            depthSliders[static_cast<size_t> (index)].setBounds (depthRow);
        }
        else
        {
            depthLabels[static_cast<size_t> (index)].setBounds ({});
            depthSliders[static_cast<size_t> (index)].setBounds ({});
        }

        area.removeFromTop (slotGap);
    }
}

void AudioPluginAudioProcessorEditor::initialiseEffectSlotSelector (int index)
{
    const auto addEffectType = [this, index] (EffectChain::EffectType type)
    {
        effectSlotSelectors[static_cast<size_t> (index)].addItem (EffectSlotState::getEffectTypeName (type), static_cast<int> (type) + 1);
    };

    auto& selector = effectSlotSelectors[static_cast<size_t> (index)];
    addEffectType (EffectChain::EffectType::Empty);
    addEffectType (EffectChain::EffectType::distortionBase);
    addEffectType (EffectChain::EffectType::tremolo);
    addEffectType (EffectChain::EffectType::DAFXdistortion);
    addEffectType (EffectChain::EffectType::Fuze);
    addEffectType (EffectChain::EffectType::NoiseGate);
    selector.onChange = [this, index]
    {
        const auto selectedId = effectSlotSelectors[static_cast<size_t> (index)].getSelectedId();

        if (selectedId <= 0)
            return;

        processorRef.getEffectSlotState().setEffectSlotType (index, static_cast<EffectChain::EffectType> (selectedId - 1));
        updateEffectSlotSelectors();
        updateControls();
    };
    addAndMakeVisible (selector);
}

void AudioPluginAudioProcessorEditor::updateEffectSlotSelectors()
{
    const auto& effectSlotState = processorRef.getEffectSlotState();

    for (auto index = 0; index < static_cast<int> (effectSlotSelectors.size()); ++index)
        effectSlotSelectors[static_cast<size_t> (index)].setSelectedId (static_cast<int> (effectSlotState.getEffectSlotType (index)) + 1,
                                                                        juce::dontSendNotification);
}

void AudioPluginAudioProcessorEditor::initialiseControls (int index)
{

    auto& driveLabel = driveLabels[static_cast<size_t> (index)];
    driveLabel.setText ("Drive", juce::dontSendNotification);
    driveLabel.setJustificationType (juce::Justification::centredLeft);
    driveLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (driveLabel);

    auto& driveSlider = driveSliders[static_cast<size_t> (index)];
    driveSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    driveSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    driveSlider.setRange (1.0, 20.0, 0.1);
    driveSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setDrive (index, static_cast<float> (driveSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (driveSlider);

    auto& mixLabel = mixLabels[static_cast<size_t> (index)];
    mixLabel.setText ("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType (juce::Justification::centredLeft);
    mixLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (mixLabel);

    auto& mixSlider = mixSliders[static_cast<size_t> (index)];
    mixSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    mixSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    mixSlider.setRange (0.0, 1.0, 0.01);
    mixSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setMix (index, static_cast<float> (mixSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (mixSlider);


    auto& gainLabel = gainLabels[static_cast<size_t> (index)];
    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centredLeft);
    gainLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (gainLabel);

    auto& gainSlider = gainSliders[static_cast<size_t> (index)];
    gainSlider.setSliderStyle (juce::Slider::SliderStyle::LinearHorizontal);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    gainSlider.setRange(-12.f, 12.f, 0.1f);
    gainSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setGain (index, static_cast<float> (gainSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (gainSlider);

    auto& depthLabel = depthLabels[static_cast<size_t> (index)];
    depthLabel.setText("Depth", juce::dontSendNotification);
    depthLabel.setJustificationType(juce::Justification::centredLeft);
    depthLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (depthLabel);

    auto& depthSlider = depthSliders[static_cast<size_t> (index)];
    depthSlider.setSliderStyle (juce::Slider::SliderStyle::LinearHorizontal);
    depthSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    depthSlider.setRange(0.f, 1.f, 0.1f);
    depthSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setDepth (index, static_cast<float> (depthSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (depthSlider);
}

void AudioPluginAudioProcessorEditor::updateControls()
{
    const auto& effectSlotState = processorRef.getEffectSlotState();

    for (auto index = 0; index < static_cast<int> (driveSliders.size()); ++index)
    {
        const auto driveVisible = effectSlotState.slotHasDrive (index);
        const auto mixVisible = effectSlotState.slotHasMix (index);
        const auto gainVisible = effectSlotState.slotHasGain (index);
        const auto depthVisible = effectSlotState.slotHasDepth (index);

        driveLabels[static_cast<size_t> (index)].setVisible (driveVisible);
        driveSliders[static_cast<size_t> (index)].setVisible (driveVisible);
        mixLabels[static_cast<size_t> (index)].setVisible (mixVisible);
        mixSliders[static_cast<size_t> (index)].setVisible (mixVisible);
        gainLabels[static_cast<size_t> (index)].setVisible (gainVisible);
        gainSliders[static_cast<size_t> (index)].setVisible (gainVisible);
        depthLabels[static_cast<size_t> (index)].setVisible (depthVisible);
        depthSliders[static_cast<size_t> (index)].setVisible (depthVisible);

        if (driveVisible)
            driveSliders[static_cast<size_t> (index)].setValue (effectSlotState.getDrive (index), juce::dontSendNotification);

        if (mixVisible)
            mixSliders[static_cast<size_t> (index)].setValue (effectSlotState.getMix (index), juce::dontSendNotification);

        if (gainVisible)
            gainSliders[static_cast<size_t> (index)].setValue(effectSlotState.getGain(index), juce::dontSendNotification);

        if (depthVisible)
            depthSliders[static_cast<size_t> (index)].setValue(effectSlotState.getDepth(index), juce::dontSendNotification);
    }

    resized();
}
