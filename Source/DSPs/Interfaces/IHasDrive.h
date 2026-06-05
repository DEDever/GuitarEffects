#pragma once

class IHasDrive
{
public:
    virtual ~IHasDrive() = default;

    virtual void setDrive(float newDrive) = 0;
    virtual float getDrive() const = 0;
};
