#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameHistoryManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ae0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c886d0
    IGameHistoryManager1();
};

} // namespace GameCore::Interfaces
