#pragma once

class IHasHoldSamples
{
public:
    virtual ~IHasHoldSamples() = default;

    virtual void setHoldSamples(int samples) = 0;
    [[nodiscard]] virtual int getHoldSamples() const = 0;
};
