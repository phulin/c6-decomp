#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a830
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c8acf0
    IMapCityPlots1();
};

} // namespace xp2::GameCore::Interfaces
