#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayer1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d150
    IPlayer1();
    // XP2 declaration 0x2c8d170
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
