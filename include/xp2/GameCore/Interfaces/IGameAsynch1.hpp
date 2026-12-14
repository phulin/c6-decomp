#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameAsynch1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86e70
    IGameAsynch1();
    // XP2 declaration 0x2c86e90
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
