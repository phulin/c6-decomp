#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IGameTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b20
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c895f0
    IGameTechs1();
};

} // namespace xp2::GameCore::Interfaces
