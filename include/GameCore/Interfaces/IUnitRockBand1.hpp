#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitRockBand1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c944f0
    IUnitRockBand1();
    // XP2 declaration 0x2c94510
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
