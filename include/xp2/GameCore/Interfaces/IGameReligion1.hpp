#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88c00
    IGameReligion1();
    // XP2 declaration 0x2c88c20
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
