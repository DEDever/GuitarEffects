#include "Distortion.h"

#include <cmath>


juce::String Distortion::getName() const
{
    return "Distortion";
}

void Distortion::prepare(double sampleRate, int samplesPerBlock, int numChannels)
{
    const juce::dsp::ProcessSpec processSpec {
        .sampleRate = sampleRate,
        .maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock),
        .numChannels = static_cast<juce::uint32>(numChannels),
      };

    juce::ignoreUnused(processSpec);
}

void Distortion::reset()
{
}

void Distortion::setDrive(float newDrive)
{
    drive = juce::jlimit(1.0f, 20.0f, newDrive);
}

void Distortion::setMix(float newMix)
{
    mix = juce::jlimit(0.0f, 1.0f, newMix);
}

void Distortion::process(juce::AudioBuffer<float>& buffer)
{
    for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels()))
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
