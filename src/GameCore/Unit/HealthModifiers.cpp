#include "AutoVariableString.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "au/GameCore/Unit/HealthModifiers.cpp.h"

namespace GameCore::Unit {

















// Linux XP2 RVA 0x2c2ca00
AutoVariableString HealthModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHeal: %i, m_iExtraNeutralHeal: %i, m_iExtraFriendlyHeal: %i, m_bCanHealAfterAction: %i",
        m_iExtraEnemyHeal, m_iExtraNeutralHeal, m_iExtraFriendlyHeal, m_bCanHealAfterAction);
    return text;
}

} // namespace GameCore::Unit





// Linux XP2 RVA 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
