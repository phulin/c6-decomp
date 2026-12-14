#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerDiplomacy2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f150
    IPlayerDiplomacy2();
    // XP2 declaration 0x2c8f1a0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
