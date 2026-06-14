#pragma once

#include "Interfaces/IEffectModule.h"
#include "../../ProjectIncludes.h"
#include "Interfaces/IHasDepth.h"
#include "Interfaces/IHasGain.h"
#include "Interfaces/IHasLfoWaveform.h"


class Tremolo final : public IEffectModule, public IHasGain, public IHasDepth, public IHasLfoWaveform {
public:
  Tremolo() {
    gainSmoothed.setCurrentAndTargetValue(1.f);
    modulationDepth.setCurrentAndTargetValue(0.4f);
  }
  juce::String getName() const override { return "Tremolo"; }



  void prepare(double sampleRate, int expectedMaxFramesPerBlock, int numChannels) override {
    const juce::dsp::ProcessSpec processSpec {
      .sampleRate = sampleRate,
      .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
      .numChannels = static_cast<juce::uint32>(numChannels),
    };

    for (auto& lfo : lfos) {
      lfo.prepare(processSpec);
    }


  }

  void setLfoWaveform(LfoWaveform waveform) override {
    jassert(waveform == LfoWaveform::sine || waveform == LfoWaveform::triangle);

    lfoToSet = waveform;
  }

  [[nodiscard]] LfoWaveform getLfoWaveform() const override {
    return currentLfoWaveform;
  }

  void setModulationRate(float rate) {
    for (auto& lfo : lfos) {
      lfo.setFrequency(rate);
    }
  }

  void setGain(float gain) override {                                                                          // GAIN SET
    auto newGain = juce::Decibels::decibelsToGain(gain);
    gainSmoothed.setTargetValue(newGain);
  }

  float getGain() const override {
    return juce::Decibels::gainToDecibels(gainSmoothed.getCurrentValue());
  }

  void setDepth(float depth) override {
    modulationDepth.setTargetValue(depth);
  }

  float getDepth() const override {
    return modulationDepth.getCurrentValue();
  }

  void process(juce::AudioBuffer<float>& buffer) override {
    updateLfos();
    // for each frame
    for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples())) {

      const auto lfoValue = getNextLfoValue();  // [0, 1]
      const auto depth = modulationDepth.getNextValue();             // or modulationDepth.getNextValue()

      const auto modulationValue = (1.0f - depth) + depth * lfoValue;
      // const auto modulationValue = modulationDepth.getNextValue() * lfoValue + 1.0f ;
      const auto gain = gainSmoothed.getNextValue();


      // calculate the modulation value

      // for each channel sample in the frame
      for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels())) {
        // get the input sample
        const auto inputSample = buffer.getSample(channelIndex, frameIndex);

        // modulate the sample
        const auto outputSample = inputSample * modulationValue * gain;                            // OUTPUT SAMPLE

        // set the output sample
        buffer.setSample(channelIndex, frameIndex, outputSample);
           }
    }
  }

  void reset() override {
    for (auto& lfo : lfos) {
      lfo.reset();
    }
  }

private:
  // You should put class members and private functions here
  juce::SmoothedValue<float> gainSmoothed;
  juce::SmoothedValue<float> modulationDepth;

  static float triangle(float phase) {
    const auto fl = phase / juce::MathConstants<float>::twoPi;
    return 4.f * std::abs(fl-std::floor(fl+0.5f))-1.f;
  }

  float getNextLfoValue() {
    return lfos[static_cast<size_t>(currentLfoWaveform)].processSample(0.f);
  }
  std::array<juce::dsp::Oscillator<float>, 2u> lfos{
    juce::dsp::Oscillator<float>{[](auto phase) { return std::sin(phase);}},
    juce::dsp::Oscillator<float>{triangle}
  };

  void updateLfos() {
    if (currentLfoWaveform != lfoToSet) {
      currentLfoWaveform = lfoToSet;
    }
  }

  LfoWaveform currentLfoWaveform = LfoWaveform::sine;
  LfoWaveform lfoToSet = currentLfoWaveform;
};
