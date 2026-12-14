#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapRiverManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a810
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8bc90
    IMapRiverManager1();
};

} // namespace GameCore::Interfaces
