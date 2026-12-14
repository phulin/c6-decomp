#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d710
    IPlayerCities1();
    // XP2 declaration 0x2c8d730
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
