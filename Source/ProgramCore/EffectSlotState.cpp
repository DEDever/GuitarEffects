#include "EffectSlotState.h"

#include "../DSPs/DistortionBase.h"
#include "../DSPs/Interfaces/IHasDrive.h"
#include "../DSPs/Interfaces/IHasGain.h"
#include "../DSPs/Interfaces/IHasMix.h"
#include "../DSPs/Interfaces/IHasDepth.h"
#include "../DSPs/Interfaces/IHasHoldSamples.h"
#include "../DSPs/Interfaces/IHasLfoWaveform.h"
#include "../DSPs/Interfaces/IHasThresholdDb.h"

EffectSlotState::EffectSlotState(EffectChain& effectChainToControl)
    : effectChain(effectChainToControl)
{
}

juce::String EffectSlotState::getEffectSlotName(int index) const
{
    if (! isValidSlotIndex(index))
        return "Empty";

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];

    if (slot.module == nullptr)
        return "Empty";

    return slot.module->getName();
}

int EffectSlotState::getEffectSlotCount() const
{
    return effectChain.getNumEffects();
}

void EffectSlotState::setEffectSlotType(int index, EffectChain::EffectType type)
{
    if (! isValidSlotIndex(index))
        return;

    effectChain.addEffect(type, index);
}

EffectChain::EffectType EffectSlotState::getEffectSlotType(int index) const
{
    if (! isValidSlotIndex(index))
        return EffectChain::EffectType::Empty;

    return effectChain.getEffects()[static_cast<size_t>(index)].type;
}

juce::String EffectSlotState::getEffectTypeName(EffectChain::EffectType type)
{
    switch (type)
    {
        case EffectChain::EffectType::distortionBase: return "DistortionBase";
        case EffectChain::EffectType::tremolo: return "Tremolo";
        case EffectChain::EffectType::DAFXdistortion: return "DistortionDAFX";
        case EffectChain::EffectType::Fuze: return "FuzeFace";
        case EffectChain::EffectType::NoiseGate: return "NoiseGate";
        case EffectChain::EffectType::Empty: return "Empty";
    }

    jassertfalse;
    return "Empty";
}

bool EffectSlotState::slotUsesDistortionBase(int index) const
{
    return getEffectSlotType(index) == EffectChain::EffectType::distortionBase;
}

// SLOT HAS

bool EffectSlotState::slotHasDrive(int index) const
{
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasDrive*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasMix(int index) const
{
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasMix*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasGain(int index) const {
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasGain*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasDepth(int index) const {
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasDepth*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasLfoWaveform(int index) const
{
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasLfoWaveform*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasThresholdDb(int index) const
{
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasThresholdDb*>(slot.module.get()) != nullptr;
}

bool EffectSlotState::slotHasHoldSamples(int index) const
{
    if (! isValidSlotIndex(index))
        return false;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    return dynamic_cast<const IHasHoldSamples*>(slot.module.get()) != nullptr;
}

// GET
float EffectSlotState::getDrive(int index) const
{
    if (! slotHasDrive(index))
        return 5.0f;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto* driveEffect = dynamic_cast<const IHasDrive*>(slot.module.get());

    if (driveEffect == nullptr)
        return 5.0f;

    return driveEffect->getDrive();
}


float EffectSlotState::getMix(int index) const
{
    if (! slotHasMix(index))
        return 1.0f;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto* mixEffect = dynamic_cast<const IHasMix*>(slot.module.get());

    if (mixEffect == nullptr)
        return 1.0f;

    return mixEffect->getMix();
}

float EffectSlotState::getGain(int index) const {
    if (! slotHasGain(index))
        return 1.0f;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto gain = dynamic_cast<const IHasGain*>(slot.module.get());

    if (gain == nullptr)
        return 1.0f;

    return gain->getGain();
}

float EffectSlotState::getDepth(int index) const {
    if (! slotHasDepth(index))
        return 1.0f;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto depth = dynamic_cast<const IHasDepth*>(slot.module.get());

    if (depth == nullptr)
        return 1.0f;

    return depth->getDepth();
}

IHasLfoWaveform::LfoWaveform EffectSlotState::getLfoWaveform(int index) const
{
    if (! slotHasLfoWaveform(index))
        return IHasLfoWaveform::LfoWaveform::sine;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto* lfoWaveform = dynamic_cast<const IHasLfoWaveform*>(slot.module.get());

    if (lfoWaveform == nullptr)
        return IHasLfoWaveform::LfoWaveform::sine;

    return lfoWaveform->getLfoWaveform();
}

float EffectSlotState::getThresholdDb(int index) const
{
    if (! slotHasThresholdDb(index))
        return -50.0f;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto* threshold = dynamic_cast<const IHasThresholdDb*>(slot.module.get());

    if (threshold == nullptr)
        return -50.0f;

    return threshold->getThresholdDb();
}

int EffectSlotState::getHoldSamples(int index) const
{
    if (! slotHasHoldSamples(index))
        return 0;

    const auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    const auto* hold = dynamic_cast<const IHasHoldSamples*>(slot.module.get());

    if (hold == nullptr)
        return 0;

    return hold->getHoldSamples();
}
// SET

void EffectSlotState::setDrive(int index, float newDrive)
{
    if (! slotHasDrive(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* driveEffect = dynamic_cast<IHasDrive*>(slot.module.get());

    if (driveEffect == nullptr)
        return;

    driveEffect->setDrive(newDrive);
}

void EffectSlotState::setMix(int index, float newMix)
{
    if (! slotHasMix(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* mixEffect = dynamic_cast<IHasMix*>(slot.module.get());

    if (mixEffect == nullptr)
        return;

    mixEffect->setMix(newMix);
}

void EffectSlotState::setGain(int index, float newGain) {
    if (! slotHasGain(index))
        return;
    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* gain = dynamic_cast<IHasGain*>(slot.module.get());

    if (gain == nullptr)
        return;

    gain->setGain(newGain);

}

void EffectSlotState::setDepth(int index, float newDepth) {
    if (! slotHasDepth(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* depth = dynamic_cast<IHasDepth*>(slot.module.get());

    if (depth == nullptr)
        return;

    depth->setDepth(newDepth);
}

void EffectSlotState::setLfoWaveform(int index, IHasLfoWaveform::LfoWaveform waveform)
{
    if (! slotHasLfoWaveform(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* lfoWaveform = dynamic_cast<IHasLfoWaveform*>(slot.module.get());

    if (lfoWaveform == nullptr)
        return;

    lfoWaveform->setLfoWaveform(waveform);
}

void EffectSlotState::setThresholdDb(int index, float thresholdDb)
{
    if (! slotHasThresholdDb(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* threshold = dynamic_cast<IHasThresholdDb*>(slot.module.get());

    if (threshold == nullptr)
        return;

    threshold->setThresholdDb(thresholdDb);
}

void EffectSlotState::setHoldSamples(int index, int holdSamples)
{
    if (! slotHasHoldSamples(index))
        return;

    auto& slot = effectChain.getEffects()[static_cast<size_t>(index)];
    auto* hold = dynamic_cast<IHasHoldSamples*>(slot.module.get());

    if (hold == nullptr)
        return;

    hold->setHoldSamples(holdSamples);
}

bool EffectSlotState::isValidSlotIndex(int index) const
{
    return juce::isPositiveAndBelow(index, effectChain.getNumEffects());
}
