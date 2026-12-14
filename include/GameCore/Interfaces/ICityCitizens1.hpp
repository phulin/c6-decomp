#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityCitizens1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b1e0
    ICityCitizens1();
    // XP2 declaration 0x2c7b200
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
