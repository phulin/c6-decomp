#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerTreasury1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91080
    IPlayerTreasury1();
    // XP2 declaration 0x2c910a0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
