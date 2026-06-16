#include "PluginStateSerializer.h"

namespace
{
constexpr int stateVersion = 1;

juce::String effectTypeToToken(EffectChain::EffectType type)
{
    switch (type)
    {
        case EffectChain::EffectType::distortionBase: return "distortion_base";
        case EffectChain::EffectType::tremolo: return "tremolo";
        case EffectChain::EffectType::DAFXdistortion: return "dafx_distortion";
        case EffectChain::EffectType::Fuze: return "fuze";
        case EffectChain::EffectType::NoiseGate: return "noise_gate";
        case EffectChain::EffectType::Empty: return "empty";
    }

    jassertfalse;
    return "empty";
}

EffectChain::EffectType tokenToEffectType(const juce::String& token)
{
    if (token == "distortion_base") return EffectChain::EffectType::distortionBase;
    if (token == "tremolo") return EffectChain::EffectType::tremolo;
    if (token == "dafx_distortion") return EffectChain::EffectType::DAFXdistortion;
    if (token == "fuze") return EffectChain::EffectType::Fuze;
    if (token == "noise_gate") return EffectChain::EffectType::NoiseGate;
    return EffectChain::EffectType::Empty;
}

juce::String waveformToToken(IHasLfoWaveform::LfoWaveform waveform)
{
    switch (waveform)
    {
        case IHasLfoWaveform::LfoWaveform::sine: return "sine";
        case IHasLfoWaveform::LfoWaveform::triangle: return "triangle";
    }

    jassertfalse;
    return "sine";
}

IHasLfoWaveform::LfoWaveform tokenToWaveform(const juce::String& token)
{
    if (token == "triangle")
        return IHasLfoWaveform::LfoWaveform::triangle;

    return IHasLfoWaveform::LfoWaveform::sine;
}

juce::var createSlotState(const EffectSlotState& state, int index)
{
    auto slotObject = std::make_unique<juce::DynamicObject>();
    slotObject->setProperty("type", effectTypeToToken(state.getEffectSlotType(index)));

    auto paramsObject = std::make_unique<juce::DynamicObject>();

    if (state.slotHasDrive(index))
        paramsObject->setProperty("drive", state.getDrive(index));

    if (state.slotHasMix(index))
        paramsObject->setProperty("mix", state.getMix(index));

    if (state.slotHasGain(index))
        paramsObject->setProperty("gain", state.getGain(index));

    if (state.slotHasDepth(index))
        paramsObject->setProperty("depth", state.getDepth(index));

    if (state.slotHasLfoWaveform(index))
        paramsObject->setProperty("lfoWaveform", waveformToToken(state.getLfoWaveform(index)));

    if (state.slotHasThresholdDb(index))
        paramsObject->setProperty("thresholdDb", state.getThresholdDb(index));

    if (state.slotHasHoldSamples(index))
        paramsObject->setProperty("holdSamples", state.getHoldSamples(index));

    slotObject->setProperty("params", juce::var(paramsObject.release()));
    return juce::var(slotObject.release());
}

juce::var createStateTree(const EffectSlotState& state)
{
    auto rootObject = std::make_unique<juce::DynamicObject>();
    rootObject->setProperty("version", stateVersion);

    juce::Array<juce::var> slots;

    for (auto index = 0; index < state.getEffectSlotCount(); ++index)
        slots.add(createSlotState(state, index));

    rootObject->setProperty("slots", juce::var(slots));
    return juce::var(rootObject.release());
}

void applySlotParams(const juce::var& paramsVar, EffectSlotState& state, int index)
{
    auto* paramsObject = paramsVar.getDynamicObject();

    if (paramsObject == nullptr)
        return;

    if (state.slotHasDrive(index) && paramsObject->hasProperty("drive"))
        state.setDrive(index, static_cast<float>(static_cast<double>(paramsObject->getProperty("drive"))));

    if (state.slotHasMix(index) && paramsObject->hasProperty("mix"))
        state.setMix(index, static_cast<float>(static_cast<double>(paramsObject->getProperty("mix"))));

    if (state.slotHasGain(index) && paramsObject->hasProperty("gain"))
        state.setGain(index, static_cast<float>(static_cast<double>(paramsObject->getProperty("gain"))));

    if (state.slotHasDepth(index) && paramsObject->hasProperty("depth"))
        state.setDepth(index, static_cast<float>(static_cast<double>(paramsObject->getProperty("depth"))));

    if (state.slotHasLfoWaveform(index) && paramsObject->hasProperty("lfoWaveform"))
        state.setLfoWaveform(index, tokenToWaveform(paramsObject->getProperty("lfoWaveform").toString()));

    if (state.slotHasThresholdDb(index) && paramsObject->hasProperty("thresholdDb"))
        state.setThresholdDb(index, static_cast<float>(static_cast<double>(paramsObject->getProperty("thresholdDb"))));

    if (state.slotHasHoldSamples(index) && paramsObject->hasProperty("holdSamples"))
        state.setHoldSamples(index, static_cast<int>(paramsObject->getProperty("holdSamples")));
}

void resetSlotsToEmpty(EffectSlotState& state)
{
    for (auto index = 0; index < state.getEffectSlotCount(); ++index)
        state.setEffectSlotType(index, EffectChain::EffectType::Empty);
}

void restoreSlotState(const juce::var& slotVar, EffectSlotState& state, int index)
{
    auto* slotObject = slotVar.getDynamicObject();

    if (slotObject == nullptr)
        return;

    const auto type = tokenToEffectType(slotObject->getProperty("type").toString());
    state.setEffectSlotType(index, type);

    if (slotObject->hasProperty("params"))
        applySlotParams(slotObject->getProperty("params"), state, index);
}
}

void PluginStateSerializer::serialise(juce::OutputStream& output, const EffectSlotState& state)
{
    juce::JSON::writeToStream(output, createStateTree(state));
}

bool PluginStateSerializer::deserialise(const juce::String& json, EffectSlotState& state)
{
    const auto parsed = juce::JSON::parse(json);
    auto* rootObject = parsed.getDynamicObject();

    if (rootObject == nullptr || ! rootObject->hasProperty("slots"))
        return false;

    if (rootObject->hasProperty("version"))
    {
        const auto version = static_cast<int>(rootObject->getProperty("version"));

        if (version > stateVersion)
            return false;
    }

    const auto* slotsArray = rootObject->getProperty("slots").getArray();

    if (slotsArray == nullptr)
        return false;

    resetSlotsToEmpty(state);

    const auto slotsToRestore = juce::jmin(state.getEffectSlotCount(), slotsArray->size());

    for (auto index = 0; index < slotsToRestore; ++index)
        restoreSlotState((*slotsArray)[index], state, index);

    return true;
}
