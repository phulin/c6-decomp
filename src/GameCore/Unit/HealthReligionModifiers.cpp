#include "AutoVariableString.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "au/GameCore/Unit/HealthReligionModifiers.cpp.h"

namespace GameCore::Unit {

















// Linux XP2 RVA 0x2c2ca60
AutoVariableString HealthReligionModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iExtraEnemyHealReligion: %i, m_iExtraNeutralHealReligion: %i, m_iExtraFriendlyHealReligion: %i, m_bCanHealAfterActionReligion: %i",
        m_iExtraEnemyHealReligion, m_iExtraNeutralHealReligion, m_iExtraFriendlyHealReligion,
        m_bCanHealAfterActionReligion);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29c10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
