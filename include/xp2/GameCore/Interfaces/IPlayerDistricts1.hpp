#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IPlayerDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f520
    IPlayerDistricts1();
    // XP2 declaration 0x2c8f540
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
