cmake_minimum_required(VERSION 3.22)

project(GuitarEffects VERSION 0.1.0)

# =========================
# C++ Standard
# =========================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(libs/juce)

# =========================
# Plugin target
# =========================
juce_add_plugin(GuitarEffects
        PRODUCT_NAME "GuitarEffects"

        VERSION "0.1.0"
        COMPANY_NAME "Artem"

        PLUGIN_MANUFACTURER_CODE YNAM
        PLUGIN_CODE GFX1

        FORMATS Standalone VST3

        IS_SYNTH FALSE
        NEEDS_MIDI_INPUT FALSE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE

        COPY_PLUGIN_AFTER_BUILD TRUE
)

# =========================
# Source files
# =========================
target_sources(GuitarEffects
        PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/PluginStateSerializer.cpp
        Source/PluginStateSerializer.h
        Source/ProgramCore/EffectChain.cpp
        Source/ProgramCore/EffectChain.h
        Source/ProgramCore/EffectSlotState.cpp
        Source/ProgramCore/EffectSlotState.h
        Source/DSPs/Interfaces/IEffectModule.h
        Source/DSPs/Interfaces/IHasHoldSamples.h
        Source/DSPs/Interfaces/IHasDrive.h
        Source/DSPs/Interfaces/IHasMix.h
        Source/DSPs/Interfaces/IHasGain.h
        Source/DSPs/Interfaces/IHasLfoWaveform.h
        Source/DSPs/Interfaces/IHasThresholdDb.h
        Source/DSPs/Tremolo.h
        Source/DSPs/DistortionBase.h
        Source/DSPs/DAFXdistortion.h
        Source/DSPs/FuzeFace.h
        Source/DSPs/NoiseGate.h
)

# =========================
# Compile definitions
# =========================
target_compile_definitions(GuitarEffects
        PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# =========================
# JUCE modules
# =========================
target_link_libraries(GuitarEffects
        PRIVATE
        juce::juce_audio_processors
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra

        PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
