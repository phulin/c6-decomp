#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayer1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d150
    IPlayer1();
    // XP2 declaration 0x2c8d170
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
