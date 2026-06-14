#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "Interfaces/IEffectModule.h"
#include "Interfaces/IHasHoldSamples.h"
#include "Interfaces/IHasThresholdDb.h"
#include "../../ProjectIncludes.h"
#include <cmath>
#include <vector>

class NoiseGate final : public IEffectModule, public IHasHoldSamples, public IHasThresholdDb
{
public:
    juce::String getName() const override
    {
        return "NoiseGate";
    }

    void prepare(double sampleRate, int maxBlockSize, int numChannels) override
    {
        juce::ignoreUnused(maxBlockSize);

        this->sampleRate = sampleRate;

        envelope.assign(numChannels, 0.0f);
        gain.assign(numChannels, 1.0f);
        holdCounter.assign(numChannels, 0);

        updateTimes();
    }

    void reset() override
    {
        std::fill(envelope.begin(), envelope.end(), 0.0f);
        std::fill(gain.begin(), gain.end(), 1.0f);
        std::fill(holdCounter.begin(), holdCounter.end(), 0);
    }

    void setThresholdDb(float db) override
    {
        thresholdDb = db;
        thresholdLinear = juce::Decibels::decibelsToGain(db);
    }

    [[nodiscard]] float getThresholdDb() const override
    {
        return thresholdDb;
    }

    void setAttackMs(float ms)
    {
        attackMs = ms;
        updateTimes();
    }

    void setReleaseMs(float ms)
    {
        releaseMs = ms;
        updateTimes();
    }

    void setHoldMs(float ms)
    {
        holdMs = ms;
        updateTimes();
    }

    void setHoldSamples(int samples) override
    {
        holdSamples = juce::jmax(0, samples);
        holdMs = static_cast<float>(holdSamples) * 1000.0f / static_cast<float>(sampleRate);
    }

    [[nodiscard]] int getHoldSamples() const override
    {
        return holdSamples;
    }

    void setEnvelopeSmoothing(float value)
    {
        // ближче до 1.0 = повільніше реагує envelope
        envelopeSmoothing = juce::jlimit(0.0f, 0.9999f, value);
    }

    void process(juce::AudioBuffer<float>& buffer) override
    {
        const int numChannels = buffer.getNumChannels();
        const int numSamples = buffer.getNumSamples();

        ensureSize(numChannels);

        for (const auto channelIndex : std::views::iota(0, buffer.getNumChannels()))
        {
            auto* data = buffer.getWritePointer(channelIndex);

            for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples()))
            {
                const float x = data[frameIndex];

                // 1. Envelope detector
                const float inputLevel = std::abs(x);
                envelope[channelIndex] = envelopeSmoothing * envelope[channelIndex]
                             + (1.0f - envelopeSmoothing) * inputLevel;

                // 2. Gate logic
                const bool signalAboveThreshold = envelope[channelIndex] >= thresholdLinear;

                if (signalAboveThreshold)
                {
                    holdCounter[channelIndex] = holdSamples;
                }
                else
                {
                    if (holdCounter[channelIndex] > 0)
                        --holdCounter[channelIndex];
                }

                const bool gateShouldBeOpen = signalAboveThreshold || holdCounter[channelIndex] > 0;

                // 3. Attack / release gain
                const float targetGain = gateShouldBeOpen ? 1.0f : 0.0f;

                if (targetGain > gain[channelIndex])
                {
                    gain[channelIndex] += attackStep;

                    if (gain[channelIndex] > 1.0f)
                        gain[channelIndex] = 1.0f;
                }
                else if (targetGain < gain[channelIndex])
                {
                    gain[channelIndex] -= releaseStep;

                    if (gain[channelIndex] < 0.0f)
                        gain[channelIndex] = 0.0f;
                }

                // 4. Apply gate gain
                data[frameIndex] = x * gain[channelIndex];
            }
        }
    }

private:
    double sampleRate = 44100.0;

    float thresholdDb = -50.0f;
    float thresholdLinear = juce::Decibels::decibelsToGain(-50.0f);

    float attackMs = 5.0f;
    float releaseMs = 100.0f;
    float holdMs = 50.0f;

    float envelopeSmoothing = 0.99f;

    int holdSamples = 0;

    float attackStep = 0.001f;
    float releaseStep = 0.001f;

    std::vector<float> envelope;
    std::vector<float> gain;
    std::vector<int> holdCounter;

    void updateTimes()
    {
        holdSamples = static_cast<int>((holdMs / 1000.0f) * static_cast<float>(sampleRate));

        const float attackSamples = std::max(1.0f, (attackMs / 1000.0f) * static_cast<float>(sampleRate));
        const float releaseSamples = std::max(1.0f, (releaseMs / 1000.0f) * static_cast<float>(sampleRate));

        attackStep = 1.0f / attackSamples;
        releaseStep = 1.0f / releaseSamples;
    }

    void ensureSize(int numChannels)
    {
        if ((int) envelope.size() != numChannels)
        {
            envelope.assign(numChannels, 0.0f);
            gain.assign(numChannels, 1.0f);
            holdCounter.assign(numChannels, 0);
        }
    }
};
