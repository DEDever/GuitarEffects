#pragma once

class IHasDepth
{
public:
    virtual ~IHasDepth() = default;

    virtual void setDepth(float newDrive) = 0;
    virtual float getDepth() const = 0;
};
