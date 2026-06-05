#pragma once

class IHasMix
{
public:
    virtual ~IHasMix() = default;

    virtual void setMix(float newMix) = 0;
    virtual float getMix() const = 0;
};
