#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IUnitCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ed0
    IUnitCommands1();
    // XP2 declaration 0x2c93ef0
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
