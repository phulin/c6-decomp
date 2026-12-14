#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityPower1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c370
    ICityPower1();
    // XP2 declaration 0x2c7c390
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
