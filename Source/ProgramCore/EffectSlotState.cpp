#include "EffectSlotState.h"

#include "../DSPs/DistortionBase.h"
#include "../DSPs/Interfaces/IHasDrive.h"
#include "../DSPs/Interfaces/IHasGain.h"
#include "../DSPs/Interfaces/IHasMix.h"
#include "../DSPs/Interfaces/IHasDepth.h"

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

bool EffectSlotState::isValidSlotIndex(int index) const
{
    return juce::isPositiveAndBelow(index, effectChain.getNumEffects());
}