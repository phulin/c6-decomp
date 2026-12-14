#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8c250
    IMapUnits1();
    // XP2 declaration 0x2c8c270
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
