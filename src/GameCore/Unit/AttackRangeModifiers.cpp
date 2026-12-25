#include "AutoVariableString.hpp"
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

// Linux XP2 RVA 0x2c2cbc0
AutoVariableString AttackRangeModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iAttackRange: %i", m_iAttackRange);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29d00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::AttackRangeModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
