#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7bc40
    ICityGold1();
    // XP2 declaration 0x2c7bc60
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
