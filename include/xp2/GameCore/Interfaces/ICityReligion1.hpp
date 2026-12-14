#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICvUnknown.hpp"

namespace xp2::GameCore::Interfaces {

class ICityReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c610
    ICityReligion1();
    // XP2 declaration 0x2c7c630
    static Types::GUID GetInterfaceId();
};

} // namespace xp2::GameCore::Interfaces
