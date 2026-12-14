#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameHistoryManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ae0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c886d0
    IGameHistoryManager1();
};

} // namespace xp2::GameCore::Interfaces
