#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerCulturalIdentity1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1a0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8e190
    IPlayerCulturalIdentity1();
};

} // namespace xp2::GameCore::Interfaces
