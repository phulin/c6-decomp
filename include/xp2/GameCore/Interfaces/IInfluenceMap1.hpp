#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class IInfluenceMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c89880
    IInfluenceMap1();
    // XP2 declaration 0x2c898a0
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
