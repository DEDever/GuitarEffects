#include "../EffectModuleProcessor.h"

EffectModuleProcessor::EffectModuleProcessor(std::unique_ptr<IEffectModule> moduleToWrap)
    : juce::AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      module(std::move(moduleToWrap))
{
    jassert(module != nullptr);
}

void EffectModuleProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    module->prepare(sampleRate, samplesPerBlock, getTotalNumInputChannels());
}

void EffectModuleProcessor::releaseResources()
{
    module->reset();
}

bool EffectModuleProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& mainInput = layouts.getMainInputChannelSet();
    const auto& mainOutput = layouts.getMainOutputChannelSet();

    if (mainInput != mainOutput)
        return false;

    return mainOutput == juce::AudioChannelSet::mono()
        || mainOutput == juce::AudioChannelSet::stereo();
}

void EffectModuleProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    module->process(buffer);
}

juce::AudioProcessorEditor* EffectModuleProcessor::createEditor()
{
    return nullptr;
}

bool EffectModuleProcessor::hasEditor() const
{
    return false;
}

const juce::String EffectModuleProcessor::getName() const
{
    return module->getName();
}

bool EffectModuleProcessor::acceptsMidi() const
{
    return false;
}

bool EffectModuleProcessor::producesMidi() const
{
    return false;
}

bool EffectModuleProcessor::isMidiEffect() const
{
    return false;
}

double EffectModuleProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int EffectModuleProcessor::getNumPrograms()
{
    return 1;
}

int EffectModuleProcessor::getCurrentProgram()
{
    return 0;
}

void EffectModuleProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String EffectModuleProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void EffectModuleProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void EffectModuleProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::ignoreUnused(destData);
}

void EffectModuleProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::ignoreUnused(data, sizeInBytes);
}
