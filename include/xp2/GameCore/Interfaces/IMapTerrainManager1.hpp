#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IMapTerrainManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a7f0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8bfa0
    IMapTerrainManager1();
};

} // namespace xp2::GameCore::Interfaces
