#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a780
    IMap1();
    // XP2 declaration 0x2c8a7a0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
