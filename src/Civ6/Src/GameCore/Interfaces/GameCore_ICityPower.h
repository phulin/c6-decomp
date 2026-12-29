#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

inline ::Types::GUID ICityPower1::GetInterfaceId() {
    static const ::Types::GUID id = {0x33409f3d, 0x6912, 0x4830,
            {0x9b, 0x59, 0x2e, 0xe2, 0xaa, 0x68, 0x0c, 0x02}};
    return id;
}
}
