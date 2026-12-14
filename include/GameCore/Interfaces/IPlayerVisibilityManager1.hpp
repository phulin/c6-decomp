#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerVisibilityManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91e30
    IPlayerVisibilityManager1();
    // XP2 declaration 0x2c91e50
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
