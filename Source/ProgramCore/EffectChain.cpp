#include "EffectChain.h"

#include "../DSPs/DAFXdistortion.h"
#include "../DSPs/DistortionBase.h"
#include "../DSPs/FuzeFace.h"
#include "../DSPs/NoiseGate.h"
#include "../DSPs/Tremolo.h"
#include "../DSPs/Empty.h"
#include "../DSPs/Interfaces/IHasLfoWaveform.h"

namespace
{
constexpr auto defaultDrive = 5.0f;
constexpr auto defaultMix = 1.0f;
}

EffectChain::EffectChain() {
    addEffect(EffectType::Empty);
    addEffect(EffectType::Empty);
    addEffect(EffectType::Empty);

}

void EffectChain::prepare(double sampleRate, int samplesPerBlock, int numChannels)
{
    currentSampleRate = sampleRate;
    currentSamplesPerBlock = samplesPerBlock;
    currentNumChannels = juce::jmax(1, numChannels);

    for (auto& effect : effects)
        prepareEffect(*effect.module);
}

void EffectChain::process(juce::AudioBuffer<float>& buffer)
{
    for (auto& effect : effects)
    {
        if (effect.bypassed)
            continue;

        effect.module->process(buffer);
    }
}

void EffectChain::reset()
{
    for (auto& effect : effects)
        effect.module->reset();
}

void EffectChain::addEffect(EffectType type)
{
    auto module = createEffect(type);

    if (module == nullptr)
        return;

    prepareEffect(*module);
    effects.push_back({ type, std::move(module) });
}

void EffectChain::addEffect(EffectType type, int index)
{
    auto module = createEffect(type);

    if (module == nullptr)
        return;

    prepareEffect(*module);
    effects.at(index) = {type, std::move(module)};
}

void EffectChain::removeEffect(int index)
{
    if (! juce::isPositiveAndBelow(index, getNumEffects()))
        return;

    effects.erase(effects.begin() + index);
}

void EffectChain::moveEffect(int fromIndex, int toIndex)
{
    if (! juce::isPositiveAndBelow(fromIndex, getNumEffects())
        || ! juce::isPositiveAndBelow(toIndex, getNumEffects())
        || fromIndex == toIndex)
    {
        return;
    }

    auto movedEffect = std::move(effects[static_cast<size_t>(fromIndex)]);
    effects.erase(effects.begin() + fromIndex);
    effects.insert(effects.begin() + toIndex, std::move(movedEffect));
}

void EffectChain::setBypassed(int index, bool shouldBeBypassed)
{
    if (! juce::isPositiveAndBelow(index, getNumEffects()))
        return;

    effects[static_cast<size_t>(index)].bypassed = shouldBeBypassed;
}

int EffectChain::getNumEffects() const
{
    return static_cast<int>(effects.size());
}

std::vector<EffectChain::EffectSlot>& EffectChain::getEffects()
{
    return effects;
}

const std::vector<EffectChain::EffectSlot>& EffectChain::getEffects() const
{
    return effects;
}

std::unique_ptr<IEffectModule> EffectChain::createEffect(EffectType type) const
{
    switch (type)
    {
        case EffectType::distortionBase:
        {
            auto distortion = std::make_unique<DistortionBase>();
            distortion->setDrive(defaultDrive);
            distortion->setMix(defaultMix);
            return distortion;
        }

        case EffectType::tremolo: {
            auto tremolo = std::make_unique<Tremolo>();
            tremolo->setModulationRate(5.0f);
            tremolo->setDepth(0.6f);
            tremolo->setGain(10.f);
            tremolo->setLfoWaveform(IHasLfoWaveform::LfoWaveform::sine);
            return tremolo;
        }

        case EffectType::DAFXdistortion: {
            auto distortion = std::make_unique<DAFXdistortion>();
            return distortion;
        }

        case EffectType::Fuze: {
            auto fuze = std::make_unique<FuzeFace>();
            return fuze;
        }

        case EffectType::NoiseGate: {
            auto gate = std::make_unique<NoiseGate>();
            gate->setThresholdDb(-50.0f);
            gate->setHoldSamples(2205);
            return gate;
        }
        case EffectType::Empty: {
            auto emptySlot = std::make_unique<Empty>();
            return emptySlot;
        }
    }

    jassertfalse;
    return {};
}

void EffectChain::prepareEffect(IEffectModule& effect) const
{
    effect.prepare(currentSampleRate, currentSamplesPerBlock, currentNumChannels);
}
