#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerGreatPeoplePoints1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fbc0
    IPlayerGreatPeoplePoints1();
    // XP2 declaration 0x2c8fbe0
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
