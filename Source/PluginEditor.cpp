#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    processorRef.addChangeListener (this);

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
    setSize (480, 560);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
    processorRef.removeChangeListener (this);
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
    constexpr auto waveformLabelWidth = 72;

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

        if (effectSlotState.slotHasLfoWaveform (index)
            && (effectSlotState.slotHasDepth (index) || effectSlotState.slotHasMix (index)
                || effectSlotState.slotHasDrive (index) || effectSlotState.slotHasGain (index)))
        {
            area.removeFromTop (parameterGap);
        }

        if (effectSlotState.slotHasLfoWaveform (index))
        {
            auto waveformRow = area.removeFromTop (parameterRowHeight);
            waveformRow.removeFromLeft (labelWidth + 12);
            lfoWaveformLabels[static_cast<size_t> (index)].setBounds (waveformRow.removeFromLeft (waveformLabelWidth));
            lfoWaveformSelectors[static_cast<size_t> (index)].setBounds (waveformRow);
        }
        else
        {
            lfoWaveformLabels[static_cast<size_t> (index)].setBounds ({});
            lfoWaveformSelectors[static_cast<size_t> (index)].setBounds ({});
        }

        if (effectSlotState.slotHasThresholdDb (index)
            && (effectSlotState.slotHasLfoWaveform (index) || effectSlotState.slotHasDepth (index)
                || effectSlotState.slotHasMix (index) || effectSlotState.slotHasDrive (index)
                || effectSlotState.slotHasGain (index)))
        {
            area.removeFromTop (parameterGap);
        }

        if (effectSlotState.slotHasThresholdDb (index))
        {
            auto thresholdRow = area.removeFromTop (parameterRowHeight);
            thresholdRow.removeFromLeft (labelWidth + 12);
            thresholdDbLabels[static_cast<size_t> (index)].setBounds (thresholdRow.removeFromLeft (parameterLabelWidth + 24));
            thresholdDbSliders[static_cast<size_t> (index)].setBounds (thresholdRow);
        }
        else
        {
            thresholdDbLabels[static_cast<size_t> (index)].setBounds ({});
            thresholdDbSliders[static_cast<size_t> (index)].setBounds ({});
        }

        if (effectSlotState.slotHasHoldSamples (index)
            && (effectSlotState.slotHasThresholdDb (index) || effectSlotState.slotHasLfoWaveform (index)
                || effectSlotState.slotHasDepth (index) || effectSlotState.slotHasMix (index)
                || effectSlotState.slotHasDrive (index) || effectSlotState.slotHasGain (index)))
        {
            area.removeFromTop (parameterGap);
        }

        if (effectSlotState.slotHasHoldSamples (index))
        {
            auto holdRow = area.removeFromTop (parameterRowHeight);
            holdRow.removeFromLeft (labelWidth + 12);
            holdSamplesLabels[static_cast<size_t> (index)].setBounds (holdRow.removeFromLeft (parameterLabelWidth + 24));
            holdSamplesSliders[static_cast<size_t> (index)].setBounds (holdRow);
        }
        else
        {
            holdSamplesLabels[static_cast<size_t> (index)].setBounds ({});
            holdSamplesSliders[static_cast<size_t> (index)].setBounds ({});
        }

        area.removeFromTop (slotGap);
    }
}

void AudioPluginAudioProcessorEditor::changeListenerCallback (juce::ChangeBroadcaster* source)
{
    if (source != &processorRef)
        return;

    updateEffectSlotSelectors();
    updateControls();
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

    auto& lfoWaveformLabel = lfoWaveformLabels[static_cast<size_t> (index)];
    lfoWaveformLabel.setText ("Waveform", juce::dontSendNotification);
    lfoWaveformLabel.setJustificationType (juce::Justification::centredLeft);
    lfoWaveformLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (lfoWaveformLabel);

    auto& lfoWaveformSelector = lfoWaveformSelectors[static_cast<size_t> (index)];
    lfoWaveformSelector.addItem ("Sine", static_cast<int> (IHasLfoWaveform::LfoWaveform::sine) + 1);
    lfoWaveformSelector.addItem ("Triangle", static_cast<int> (IHasLfoWaveform::LfoWaveform::triangle) + 1);
    lfoWaveformSelector.onChange = [this, index]
    {
        const auto selectedId = lfoWaveformSelectors[static_cast<size_t> (index)].getSelectedId();

        if (selectedId <= 0)
            return;

        processorRef.getEffectSlotState().setLfoWaveform (
            index,
            static_cast<IHasLfoWaveform::LfoWaveform> (selectedId - 1));
    };
    addAndMakeVisible (lfoWaveformSelector);

    auto& thresholdDbLabel = thresholdDbLabels[static_cast<size_t> (index)];
    thresholdDbLabel.setText ("Thresh", juce::dontSendNotification);
    thresholdDbLabel.setJustificationType (juce::Justification::centredLeft);
    thresholdDbLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (thresholdDbLabel);

    auto& thresholdDbSlider = thresholdDbSliders[static_cast<size_t> (index)];
    thresholdDbSlider.setSliderStyle (juce::Slider::SliderStyle::LinearHorizontal);
    thresholdDbSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    thresholdDbSlider.setRange (-80.0, 0.0, 0.5);
    thresholdDbSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setThresholdDb (
            index,
            static_cast<float> (thresholdDbSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (thresholdDbSlider);

    auto& holdSamplesLabel = holdSamplesLabels[static_cast<size_t> (index)];
    holdSamplesLabel.setText ("Hold", juce::dontSendNotification);
    holdSamplesLabel.setJustificationType (juce::Justification::centredLeft);
    holdSamplesLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (holdSamplesLabel);

    auto& holdSamplesSlider = holdSamplesSliders[static_cast<size_t> (index)];
    holdSamplesSlider.setSliderStyle (juce::Slider::SliderStyle::LinearHorizontal);
    holdSamplesSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    holdSamplesSlider.setRange (0.0, 96000.0, 1.0);
    holdSamplesSlider.onValueChange = [this, index]
    {
        processorRef.getEffectSlotState().setHoldSamples (
            index,
            static_cast<int> (holdSamplesSliders[static_cast<size_t> (index)].getValue()));
    };
    addAndMakeVisible (holdSamplesSlider);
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
        const auto lfoWaveformVisible = effectSlotState.slotHasLfoWaveform (index);
        const auto thresholdDbVisible = effectSlotState.slotHasThresholdDb (index);
        const auto holdSamplesVisible = effectSlotState.slotHasHoldSamples (index);

        driveLabels[static_cast<size_t> (index)].setVisible (driveVisible);
        driveSliders[static_cast<size_t> (index)].setVisible (driveVisible);
        mixLabels[static_cast<size_t> (index)].setVisible (mixVisible);
        mixSliders[static_cast<size_t> (index)].setVisible (mixVisible);
        gainLabels[static_cast<size_t> (index)].setVisible (gainVisible);
        gainSliders[static_cast<size_t> (index)].setVisible (gainVisible);
        depthLabels[static_cast<size_t> (index)].setVisible (depthVisible);
        depthSliders[static_cast<size_t> (index)].setVisible (depthVisible);
        lfoWaveformLabels[static_cast<size_t> (index)].setVisible (lfoWaveformVisible);
        lfoWaveformSelectors[static_cast<size_t> (index)].setVisible (lfoWaveformVisible);
        thresholdDbLabels[static_cast<size_t> (index)].setVisible (thresholdDbVisible);
        thresholdDbSliders[static_cast<size_t> (index)].setVisible (thresholdDbVisible);
        holdSamplesLabels[static_cast<size_t> (index)].setVisible (holdSamplesVisible);
        holdSamplesSliders[static_cast<size_t> (index)].setVisible (holdSamplesVisible);

        if (driveVisible)
            driveSliders[static_cast<size_t> (index)].setValue (effectSlotState.getDrive (index), juce::dontSendNotification);

        if (mixVisible)
            mixSliders[static_cast<size_t> (index)].setValue (effectSlotState.getMix (index), juce::dontSendNotification);

        if (gainVisible)
            gainSliders[static_cast<size_t> (index)].setValue(effectSlotState.getGain(index), juce::dontSendNotification);

        if (depthVisible)
            depthSliders[static_cast<size_t> (index)].setValue(effectSlotState.getDepth(index), juce::dontSendNotification);

        if (lfoWaveformVisible)
            lfoWaveformSelectors[static_cast<size_t> (index)].setSelectedId (
                static_cast<int> (effectSlotState.getLfoWaveform (index)) + 1,
                juce::dontSendNotification);

        if (thresholdDbVisible)
            thresholdDbSliders[static_cast<size_t> (index)].setValue (
                effectSlotState.getThresholdDb (index),
                juce::dontSendNotification);

        if (holdSamplesVisible)
            holdSamplesSliders[static_cast<size_t> (index)].setValue (
                effectSlotState.getHoldSamples (index),
                juce::dontSendNotification);
    }

    resized();
}
