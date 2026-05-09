#pragma once

#include "../ProjectIncludes.h"

class Distortion
{
public:
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);

    void setDrive(float newDrive);
    void setMix(float newMix);

private:
    float drive = 3.0f; // сила перевантаження
    float mix = 1.0f;   // 0 = clean, 1 = full distortion
};
