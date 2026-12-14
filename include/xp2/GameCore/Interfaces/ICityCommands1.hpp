#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class ICityCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b550
    ICityCommands1();
    // XP2 declaration 0x2c7b570
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
