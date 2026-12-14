#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IContext1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7e520
    IContext1();
    // XP2 declaration 0x2c7e540
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
