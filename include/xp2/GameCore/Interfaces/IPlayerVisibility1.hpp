#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerVisibility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91800
    IPlayerVisibility1();
    // XP2 declaration 0x2c91820
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
