#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91430
    IPlayerUnits1();
    // XP2 declaration 0x2c91450
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
