#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28791d0 (implicit default constructor)
// Linux XP2 RVA 0x287bec0 (implicit move constructor)
// Linux XP2 RVA 0x287c030 (implicit move assignment)
// Linux XP2 RVA 0x287e720 (implicit copy assignment)
// Linux XP2 RVA 0x287e7e0 (implicit copy constructor)
struct PlayerIdentityPresence {
    // XP2 declaration 0x28793f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    GameCore::PlayerTypes ePlayer;  // 0x0
    GameCore::FixedPoint xIdentityTotal;  // 0x4
    bool bRejectedCity;  // 0x8
};

} // namespace GameCore::City
