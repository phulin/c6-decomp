#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerGovernors1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1c0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8f9c0
    IPlayerGovernors1();
};

} // namespace xp2::GameCore::Interfaces
