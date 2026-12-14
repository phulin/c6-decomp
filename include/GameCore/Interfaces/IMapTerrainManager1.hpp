#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapTerrainManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a7f0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8bfa0
    IMapTerrainManager1();
};

} // namespace GameCore::Interfaces
