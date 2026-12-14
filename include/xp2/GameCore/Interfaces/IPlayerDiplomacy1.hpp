#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerDiplomacy1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f130
    IPlayerDiplomacy1();
    // XP2 declaration 0x2c8f170
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
