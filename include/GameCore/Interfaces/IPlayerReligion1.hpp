#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c902f0
    IPlayerReligion1();
    // XP2 declaration 0x2c90310
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
