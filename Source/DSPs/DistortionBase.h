#pragma once

#include "Interfaces/IEffectModule.h"
#include "Interfaces/IHasDrive.h"
#include "Interfaces/IHasMix.h"
#include "../../ProjectIncludes.h"
#include <cmath>

class DistortionBase final : public IEffectModule, public IHasDrive, public IHasMix
{
public:
    juce::String getName() const override
    {
        return "DistortionBase";
    }

    void prepare(double sampleRate, int samplesPerBlock, int numChannels) override
    {
        const juce::dsp::ProcessSpec processSpec {
            .sampleRate = sampleRate,
            .maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock),
            .numChannels = static_cast<juce::uint32>(numChannels),
        };

        juce::ignoreUnused(processSpec);
    }

    void process(juce::AudioBuffer<float>& buffer) override
    {
        for (const auto channelIndex : std::views::iota(0, buffer.getNumChannels()))
        {
            auto* data = buffer.getWritePointer(channelIndex);

            for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples()))
            {
                const float clean = data[frameIndex];
                const float distorted = std::tanh(clean * drive);

                data[frameIndex] = clean * (1.0f - mix) + distorted * mix;
            }
        }
    }

    void reset() override
    {
    }

    void setDrive(float newDrive) override
    {
        drive = juce::jlimit(1.0f, 20.0f, newDrive);
    }

    float getDrive() const override
    {
        return drive;
    }

    void setMix(float newMix) override
    {
        mix = juce::jlimit(0.0f, 1.0f, newMix);
    }

    float getMix() const override
    {
        return mix;
    }

private:
    float drive = 3.0f;
    float mix = 1.0f;   // 0 = clean, 1 = full distortion
};
