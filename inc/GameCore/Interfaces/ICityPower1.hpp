#pragma once

#include "Libraries.hpp"

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class ICityPower1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c390
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetFreePower() const = 0;
    virtual GameCore::FixedPoint GetTemporaryPower() const = 0;
    virtual GameCore::FixedPoint GetRequiredPower() const = 0;
    virtual GameCore::FixedPoint GetMissingPower() const = 0;
    virtual bool IsFullyPowered() const = 0;
};

} // namespace GameCore::Interfaces
