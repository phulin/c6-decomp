#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b00
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c88d90
    IGameStats1();
};

} // namespace GameCore::Interfaces
