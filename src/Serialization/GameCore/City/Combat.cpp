#include "Serialization/FieldStreams.inl"
#include "GameCore/City/Combat.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/City/Combat.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Combat = 7;

// Linux XP2 RVA 0x2871980
OStream& operator<<(OStream& stream, const GameCore::City::Combat& value) {
    stream << CurrentVersion_City_Combat;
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

namespace Serialization {

// Linux XP2 RVA 0x2871a10
IStream& operator>>(IStream& stream, GameCore::City::Combat& value) {
    int version;
    stream >> version;
    stream >> value.m_iOuterDefenseStrengthModifier;
    stream >> value.m_iInnerDefenseStrengthModifier;
    stream >> value.m_iRangedStrikeStrengthModifier;
    ReadVersioned(stream, value.m_bSiegeProtection, version, 2, false);
    ReadVersioned(stream, value.m_iAntiAirDefenseBonus, version, 3, 0);
    ReadVersioned(stream, value.m_iCityCombatBonus, version, 4, 0);
    ReadVersioned(stream, value.m_iCityFriendlyCombatBonus, version, 5, 0);
    ReadVersioned(stream, value.m_iAttackRangeModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iHitPointsModifier, version, 7, 0);
    return stream;
}

} // namespace Serialization
