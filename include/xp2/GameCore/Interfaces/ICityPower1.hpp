#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class ICityPower1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c370
    ICityPower1();
    // XP2 declaration 0x2c7c390
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
