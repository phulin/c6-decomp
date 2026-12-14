#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameEras1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ac0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c882b0
    IGameEras1();
};

} // namespace xp2::GameCore::Interfaces
