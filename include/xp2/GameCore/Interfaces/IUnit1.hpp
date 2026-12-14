#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IUnit1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93cc0
    IUnit1();
    // XP2 declaration 0x2c93d00
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93da0
    // XP2 declaration 0x2c93db0
    virtual ~IUnit1();
};

} // namespace xp2::GameCore::Interfaces
