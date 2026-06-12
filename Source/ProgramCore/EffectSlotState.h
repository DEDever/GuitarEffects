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
    // HAS
    [[nodiscard]] bool slotHasDrive(int index) const;
    [[nodiscard]] bool slotHasMix(int index) const;
    [[nodiscard]] bool slotHasGain(int index) const;
    [[nodiscard]] bool slotHasDepth(int index) const;
    // GET
    [[nodiscard]] float getDrive(int index) const;
    [[nodiscard]] float getMix(int index) const;
    [[nodiscard]] float getGain(int index) const;
    [[nodiscard]] float getDepth(int index) const;
    // SET
    void setDrive(int index, float newDrive);
    void setMix(int index, float newMix);
    void setGain(int index, float newGain);
    void setDepth(int index, float newGain);

private:
    [[nodiscard]] bool isValidSlotIndex(int index) const;

    EffectChain& effectChain;
};
