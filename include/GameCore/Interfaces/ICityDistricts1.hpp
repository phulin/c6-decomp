#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b9a0
    ICityDistricts1();
    // XP2 declaration 0x2c7b9c0
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
