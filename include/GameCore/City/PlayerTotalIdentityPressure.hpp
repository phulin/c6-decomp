#pragma once

#include "XP2/Types.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28792a0 (implicit default constructor)
// Linux XP2 RVA 0x287f550 (implicit move constructor)
// Linux XP2 RVA 0x287f580 (implicit copy constructor)
// Linux XP2 RVA 0x287f6c0 (implicit copy assignment)
// Linux XP2 RVA 0x287f760 (implicit move assignment)
struct PlayerTotalIdentityPressure {
    GameCore::PlayerTypes ePlayer;  // 0x0
    GameCore::FixedPoint xIdentityPressure;  // 0x4
};

} // namespace GameCore::City
