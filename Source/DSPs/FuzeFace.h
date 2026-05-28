#pragma once
#include <juce_dsp/juce_dsp.h>
#include <cmath>
#include "Interfaces/IEffectModule.h"
#include "../../ProjectIncludes.h"

class FuzeFace final : public IEffectModule
{
public:
    juce::String getName() const override {
        return "FuzeFace";
    };

    void prepare(double sampleRate, int samplesPerBlock, int numChannels) override
    {
        juce::ignoreUnused(samplesPerBlock);

        sr = sampleRate;

        gainSmoothed.reset(sampleRate, 0.02);
        qSmoothed.reset(sampleRate, 0.02);
        distSmoothed.reset(sampleRate, 0.02);
        mixSmoothed.reset(sampleRate, 0.02);

        gainSmoothed.setCurrentAndTargetValue(5.0f);
        qSmoothed.setCurrentAndTargetValue(0.0f);
        distSmoothed.setCurrentAndTargetValue(5.0f);
        mixSmoothed.setCurrentAndTargetValue(1.0f);

        reset();
    }

    void reset() override
    {
        hpState.clear();
        lpState.clear();
    }

    void setGain(float gain)
    {
        gainSmoothed.setTargetValue(gain);
    }

    void setQ(float q)
    {
        qSmoothed.setTargetValue(q);
    }

    void setDist(float dist)
    {
        distSmoothed.setTargetValue(dist);
    }

    void setMix(float mix)
    {
        mixSmoothed.setTargetValue(juce::jlimit(0.0f, 1.0f, mix));
    }

    void setRh(float rh)
    {
        this->rh = juce::jlimit(-0.99f, 0.99f, rh);
    }

    void setRl(float rl)
    {
        this->rl = juce::jlimit(0.0f, 0.99f, rl);
    }

    void process(juce::AudioBuffer<float>& buffer) override
    {
        const int numChannels = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();

        ensureStateSize(numChannels);

        for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels()))
        {
            auto* data = buffer.getWritePointer(channelIndex);

            for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples()))
            {
                float x = data[frameIndex];

                float gain = gainSmoothed.getNextValue();
                float Q = qSmoothed.getNextValue();
                float dist = distSmoothed.getNextValue();
                float mix = mixSmoothed.getNextValue();

                float driven = x * gain;

                float shaped = tubeShape(driven, Q, dist);

                float mixed = mix * shaped + (1.0f - mix) * x;

                // HP filter з MATLAB:
                // y = filter([1 -2 1], [1 -2*rh rh^2], y)
                float hp = processHighPassLike(channelIndex, mixed);

                // LP filter з MATLAB:
                // y = filter([1-rl], [1 -rl], y)
                float lp = processLowPassLike(channelIndex, hp);

                data[frameIndex] = lp;
            }
        }
    }

private:
    double sr = 44100.0;

    juce::SmoothedValue<float> gainSmoothed;
    juce::SmoothedValue<float> qSmoothed; // Asymmetry of distortion
    juce::SmoothedValue<float> distSmoothed;
    juce::SmoothedValue<float> mixSmoothed;

    float rh = 0.995f;
    float rl = 0.5f;

    struct FilterState
    {
        float x1 = 0.0f;
        float x2 = 0.0f;
        float y1 = 0.0f;
        float y2 = 0.0f;
    };

    std::vector<FilterState> hpState;
    std::vector<float> lpState;

    void ensureStateSize(int channels)
    {
        if ((int) hpState.size() != channels)
            hpState.resize(channels);

        if ((int) lpState.size() != channels)
            lpState.resize(channels);
    }

    // if Q == 0...
    // if Q != 0...
    static float tubeShape(float x, float Q, float dist)
    {
        constexpr float eps = 1.0e-6f;

        if (std::abs(Q) < eps)
        {
            if (std::abs(x) < eps)
                return 1.0f / dist;

            return (1.0f - std::exp(-dist * x)) / x;
        }

        if (std::abs(x - Q) < eps)
        {
            return 1.0f / dist + Q / (1.0f - std::exp(dist * Q));
        }

        return (x - Q) / (1.0f - std::exp(-dist * (x - Q)))
             + Q / (1.0f - std::exp(dist * Q));
    }

    float processHighPassLike(int ch, float x)
    {
        auto& s = hpState[ch];

        float y = x - 2.0f * s.x1 + s.x2
                    + 2.0f * rh * s.y1
                    - rh * rh * s.y2;

        s.x2 = s.x1;
        s.x1 = x;

        s.y2 = s.y1;
        s.y1 = y;

        return y;
    }

    float processLowPassLike(int ch, float x)
    {
        float y = (1.0f - rl) * x + rl * lpState[ch];

        lpState[ch] = y;

        return y;
    }
};