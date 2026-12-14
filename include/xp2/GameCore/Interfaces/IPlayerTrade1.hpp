#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerTrade1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90d40
    IPlayerTrade1();
    // XP2 declaration 0x2c90d60
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
