#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameClimateManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b60
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c87af0
    IGameClimateManager1();
};

} // namespace xp2::GameCore::Interfaces
