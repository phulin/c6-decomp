#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IMapCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8aa70
    IMapCities1();
    // XP2 declaration 0x2c8aa90
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
