#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b700
    ICityCulture1();
    // XP2 declaration 0x2c7b720
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
