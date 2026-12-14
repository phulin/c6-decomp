#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityBuildQueue1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7ac80
    ICityBuildQueue1();
    // XP2 declaration 0x2c7aca0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
