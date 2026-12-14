#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameSummary1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c89180
    IGameSummary1();
    // XP2 declaration 0x2c891a0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
