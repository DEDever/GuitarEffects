#pragma once

#include "IEffectModule.h"
#include "../ProjectIncludes.h"

class Distortion final : public IEffectModule
{
public:
    juce::String getName() const override;
    void prepare(double sampleRate, int samplesPerBlock, int numChannels) override;
    void process(juce::AudioBuffer<float>& buffer) override;
    void reset() override;

    void setDrive(float newDrive);
    void setMix(float newMix);

private:
    float drive = 3.0f; // сила перевантаження
    float mix = 1.0f;   // 0 = clean, 1 = full distortion
};
