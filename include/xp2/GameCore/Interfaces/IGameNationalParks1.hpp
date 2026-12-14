#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameNationalParks1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88a40
    IGameNationalParks1();
    // XP2 declaration 0x2c88a60
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
