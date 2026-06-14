#pragma once

#include "ProgramCore/EffectSlotState.h"

class PluginStateSerializer
{
public:
    static void serialise(juce::OutputStream& output, const EffectSlotState& state);
    static bool deserialise(const juce::String& json, EffectSlotState& state);
};
