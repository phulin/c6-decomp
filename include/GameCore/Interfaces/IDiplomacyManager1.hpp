#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDiplomacyManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c856e0
    IDiplomacyManager1();
    // XP2 declaration 0x2c85700
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
