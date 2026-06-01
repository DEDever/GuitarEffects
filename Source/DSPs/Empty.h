#pragma once

#include "Interfaces/IEffectModule.h"
#include "../../ProjectIncludes.h"

class Empty final : public IEffectModule
{
public:
    juce::String getName() const override
    {
        return "Empty";
    }

    void prepare(double sampleRate, int samplesPerBlock, int numChannels) override
    {
    }

    void process(juce::AudioBuffer<float>& buffer) override
    {
        for (const auto channelIndex : std::views::iota(0, buffer.getNumChannels()))
        {
            auto* data = buffer.getWritePointer(channelIndex);

            for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples()))
            {
                data[frameIndex] = data[frameIndex] ;
            }
        }
    }

    void reset() override
    {
    }

private:
};
