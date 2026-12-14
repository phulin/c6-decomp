#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8ec10
    IPlayerCulture1();
    // XP2 declaration 0x2c8ec30
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
