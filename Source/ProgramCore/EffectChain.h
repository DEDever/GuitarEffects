#pragma once

#include "../DSPs/Interfaces/IEffectModule.h"
#include "../../ProjectIncludes.h"

class EffectChain
{
public:
    enum class EffectType
    {
        distortionBase,
        tremolo,
        DAFXdistortion,
        Fuze,
        NoiseGate,
        Empty
    };

    struct EffectSlot
    {
        EffectType type;
        std::unique_ptr<IEffectModule> module;
        bool bypassed = false;
    };

    EffectChain();

    void prepare(double sampleRate, int samplesPerBlock, int numChannels);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void addEffect(EffectType type);
    void addEffect(EffectType type, int index);
    void removeEffect(int index);
    void moveEffect(int fromIndex, int toIndex);
    void setBypassed(int index, bool shouldBeBypassed);

    [[nodiscard]] int getNumEffects() const;
    [[nodiscard]] std::vector<EffectSlot>& getEffects();
    [[nodiscard]] const std::vector<EffectSlot>& getEffects() const;

private:
    [[nodiscard]] std::unique_ptr<IEffectModule> createEffect(EffectType type) const;
    void prepareEffect(IEffectModule& effect) const;

    std::vector<EffectSlot> effects;
    double currentSampleRate = 44100.0;
    int currentSamplesPerBlock = 512;
    int currentNumChannels = 2;
};
