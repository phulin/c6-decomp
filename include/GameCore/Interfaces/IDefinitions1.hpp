#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDefinitions1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c10
    IDefinitions1();
    // XP2 declaration 0x2c80c50
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
