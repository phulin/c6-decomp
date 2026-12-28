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
#include "AutoVariableString.hpp"
namespace GameCore::Unit {
inline AutoVariableString AttackRangeModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iAttackRange: %i", m_iAttackRange);
    return text;
}
}
