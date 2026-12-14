#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameGreatPeople1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88450
    IGameGreatPeople1();
    // XP2 declaration 0x2c88470
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
