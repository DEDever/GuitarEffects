#pragma once

#include "Interfaces/IEffectModule.h"
#include "Interfaces/IHasDrive.h"
#include "Interfaces/IHasMix.h"
#include "../../ProjectIncludes.h"
#include <cmath>

class DAFXdistortion final : public IEffectModule, public IHasDrive, public IHasMix
{
public:
    juce::String getName() const override
    {
        return "DistortionDAFX";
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

    float fuzzExp(float clean, float gain)
    {
        float q = clean * gain;

        float sign = (q >= 0.f) ? 1.f : -1.f;
        float z = sign * (1.0f - std::exp(-std::abs(q)));

        return z;
    }

    void process(juce::AudioBuffer<float>& buffer) override
    {
        for (const auto channelIndex : std::views::iota(0, buffer.getNumChannels()))
        {
            auto* data = buffer.getWritePointer(channelIndex);

            for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples()))
            {
                const float clean = data[frameIndex];
                const float distorted = fuzzExp(clean, drive);

                data[frameIndex] = mix * distorted + (1.0f - mix) * clean;
            }
        }
    }

    void reset() override
    {
    }

    float getDrive() const override {
        return drive;
    }

    void setDrive(float newDrive) override
    {
        drive = juce::jlimit(1.0f, 20.0f, newDrive);
    }

    float getMix() const override {
        return mix;
    }

    void setMix(float newMix) override
    {
        mix = juce::jlimit(0.0f, 1.0f, newMix);
    }

private:
    float drive = 15.0f;
    float mix = 1.0f;   // 0 = clean, 1 = full distortion
};
