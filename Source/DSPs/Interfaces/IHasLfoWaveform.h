#pragma once

class IHasLfoWaveform
{
public:
    enum class LfoWaveform
    {
        sine = 0,
        triangle = 1
    };

    virtual ~IHasLfoWaveform() = default;

    virtual void setLfoWaveform(LfoWaveform waveform) = 0;
    [[nodiscard]] virtual LfoWaveform getLfoWaveform() const = 0;
};
