#pragma once

#include "EffectChain.h"

class EffectSlotState
{
public:
    explicit EffectSlotState(EffectChain& effectChainToControl);

    [[nodiscard]] juce::String getEffectSlotName(int index) const;
    [[nodiscard]] int getEffectSlotCount() const;
    void setEffectSlotType(int index, EffectChain::EffectType type);
    [[nodiscard]] EffectChain::EffectType getEffectSlotType(int index) const;
    [[nodiscard]] static juce::String getEffectTypeName(EffectChain::EffectType type);

    [[nodiscard]] bool slotUsesDistortionBase(int index) const;
    [[nodiscard]] bool slotHasDrive(int index) const;
    [[nodiscard]] float getDrive(int index) const;
    void setDrive(int index, float newDrive);
    [[nodiscard]] bool slotHasMix(int index) const;
    [[nodiscard]] float getMix(int index) const;
    void setMix(int index, float newMix);

private:
    [[nodiscard]] bool isValidSlotIndex(int index) const;

    EffectChain& effectChain;
};
