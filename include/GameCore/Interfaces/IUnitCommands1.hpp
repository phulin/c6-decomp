#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ed0
    IUnitCommands1();
    // XP2 declaration 0x2c93ef0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
