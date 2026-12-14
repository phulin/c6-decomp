#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class ICityOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c100
    ICityOperations1();
    // XP2 declaration 0x2c7c120
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
