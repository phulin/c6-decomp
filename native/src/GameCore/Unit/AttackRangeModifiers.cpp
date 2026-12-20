#include "GameCore/Unit/AttackRangeModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c530
void AttackRangeModifiers::ChangeAttackRange(int iDelta) {
    m_iAttackRange += iDelta;
}

// Linux XP2 RVA 0x2c2c0f0
void AttackRangeModifiers::Reset() {
    m_iAttackRange = 0;
}

} // namespace GameCore::Unit
