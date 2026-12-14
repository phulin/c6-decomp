#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1e0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c90580
    IPlayerStats1();
};

} // namespace xp2::GameCore::Interfaces
