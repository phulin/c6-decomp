#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnit2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ce0
    IUnit2();
    // XP2 declaration 0x2c93d30
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93dc0
    // XP2 declaration 0x2c93dd0
    virtual ~IUnit2();
};

} // namespace GameCore::Interfaces
