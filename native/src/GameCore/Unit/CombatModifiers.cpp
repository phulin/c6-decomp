#include "GameCore/Unit/CombatModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c000
void CombatModifiers::Reset() {
    *this = {};
    m_eCapturedCombatUnitType = UnitTypes::NO_UNIT;
}

} // namespace GameCore::Unit
