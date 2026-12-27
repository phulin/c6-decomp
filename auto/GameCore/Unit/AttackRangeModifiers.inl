#pragma once
#include "GameCore/Unit/AttackRangeModifiers.hpp"
namespace GameCore::Unit {
inline void AttackRangeModifiers::ChangeAttackRange(int iDelta) {
    m_iAttackRange += iDelta;
}
}
namespace GameCore::Unit {
inline void AttackRangeModifiers::Reset() {
    m_iAttackRange = 0;
}
}
