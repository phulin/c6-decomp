#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityPower1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityPower1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint GetFreePower() const = 0;
    virtual GameCore::FixedPoint GetTemporaryPower() const = 0;
    virtual GameCore::FixedPoint GetRequiredPower() const = 0;
    virtual GameCore::FixedPoint GetMissingPower() const = 0;
    virtual bool IsFullyPowered() const = 0;
};

} // namespace GameCore::Interfaces
