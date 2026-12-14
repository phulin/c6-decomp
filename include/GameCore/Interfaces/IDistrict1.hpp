#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDistrict1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85aa0
    IDistrict1();
    // XP2 declaration 0x2c85ac0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
