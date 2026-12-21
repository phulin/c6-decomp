#include "GameCore/City/Combat.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2871980
OStream& operator<<(OStream& stream, const GameCore::City::Combat& value) {
    stream << CurrentVersion;
    stream << value.m_iOuterDefenseStrengthModifier;
    stream << value.m_iInnerDefenseStrengthModifier;
    stream << value.m_iRangedStrikeStrengthModifier;
    stream << value.m_bSiegeProtection;
    stream << value.m_iAntiAirDefenseBonus;
    stream << value.m_iCityCombatBonus;
    stream << value.m_iCityFriendlyCombatBonus;
    stream << value.m_iAttackRangeModifier;
    stream << value.m_iHitPointsModifier;
    return stream;
}

} // namespace Serialization
