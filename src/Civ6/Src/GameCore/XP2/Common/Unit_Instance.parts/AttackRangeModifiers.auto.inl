#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline AutoVariableString AttackRangeModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iAttackRange: %i", m_iAttackRange);
    return text;
}
}
