#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerInfluence1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fec0
    IPlayerInfluence1();
    // XP2 declaration 0x2c8fee0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
