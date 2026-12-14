#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IYieldManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94b40
    IYieldManager1();
    // XP2 declaration 0x2c94b60
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
