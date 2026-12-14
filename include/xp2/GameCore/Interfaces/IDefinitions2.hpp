#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IDefinitions2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c30
    IDefinitions2();
    // XP2 declaration 0x2c80c70
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
