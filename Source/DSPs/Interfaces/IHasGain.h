#pragma once

class IHasGain
{
public:
    virtual ~IHasGain() = default;

    virtual void setGain(float newDrive) = 0;
    virtual float getGain() const = 0;
};
