#pragma once

class IHasThresholdDb
{
public:
    virtual ~IHasThresholdDb() = default;

    virtual void setThresholdDb(float db) = 0;
    [[nodiscard]] virtual float getThresholdDb() const = 0;
};
