#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameCapabilities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x293b2d0
    IGameCapabilities1();
    // XP2 declaration 0x293b310
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
