#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IMapImprovement1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8b770
    IMapImprovement1();
    // XP2 declaration 0x2c8b790
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
