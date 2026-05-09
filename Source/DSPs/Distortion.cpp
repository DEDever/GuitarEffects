#include "Distortion.h"

#include <cmath>


void Distortion::prepare(double sampleRate, int samplesPerBlock)
{
    const juce::dsp::ProcessSpec processSpec {
        .sampleRate = sampleRate,
        .maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock),
        .numChannels = 1u,
      };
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