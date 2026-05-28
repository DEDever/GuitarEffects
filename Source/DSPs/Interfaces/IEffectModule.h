#pragma once

#include "../../../ProjectIncludes.h"

class IEffectModule
{
public:
    virtual ~IEffectModule() = default;

    virtual juce::String getName() const = 0;
    virtual void prepare(double sampleRate, int samplesPerBlock, int numChannels) = 0;
    virtual void process(juce::AudioBuffer<float>& buffer) = 0;
    virtual void reset() = 0;
};
