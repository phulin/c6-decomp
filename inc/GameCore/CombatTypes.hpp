#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class CombatTypes : uint { NO_COMBAT = static_cast<uint>(-1), COMBAT_MELEE = 748940753, COMBAT_RANGED = 784649805, COMBAT_BOMBARD = 1338578493, COMBAT_AIR = 1184946373, COMBAT_ICBM = 1640240290, COMBAT_RELIGIOUS = 1580168296, };

} // namespace GameCore
