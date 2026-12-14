#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IScriptSystemUtility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92e10
    IScriptSystemUtility1();
    // XP2 declaration 0x2c92e30
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
