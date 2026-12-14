#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitGreatPerson1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94210
    IUnitGreatPerson1();
    // XP2 declaration 0x2c94230
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
