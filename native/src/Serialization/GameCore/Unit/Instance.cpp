#include "GameCore/Unit/AttackRangeModifiers.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int HealthModifiers_CurrentVersion = 2;
static const int HealthReligionModifiers_CurrentVersion = 1;
static const int MovementModifiers_CurrentVersion = 8;
static const int SightModifiers_CurrentVersion = 1;
static const int AttackRangeModifiers_CurrentVersion = 1;

// Linux XP2 RVA 0x2c241d0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthModifiers& value) {
    stream << HealthModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHeal;
    stream << value.m_iExtraNeutralHeal;
    stream << value.m_iExtraFriendlyHeal;
    stream << value.m_bCanHealAfterAction;
    return stream;
}

// Linux XP2 RVA 0x2c242a0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthReligionModifiers& value) {
    stream << HealthReligionModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHealReligion;
    stream << value.m_iExtraNeutralHealReligion;
    stream << value.m_iExtraFriendlyHealReligion;
    stream << value.m_bCanHealAfterActionReligion;
    return stream;
}

// Linux XP2 RVA 0x2c24bd0
OStream& operator<<(OStream& stream, const GameCore::Unit::MovementModifiers& value) {
    stream << MovementModifiers_CurrentVersion;
    stream << value.m_iExtraMoves;
    stream << value.m_iClearTerrainStartMovement;
    stream << value.m_bEnterForeignLands;
    stream << value.m_bIgnoreRivers;
    stream << value.m_bIgnoreCliffs;
    stream << value.m_bIgnoreShores;
    stream << value.m_bEscortMobility;
    stream << value.m_iFriendlyTerritoryStartMovement;
    stream << value.m_iEnemyTerritoryStartMovement;
    stream << value.m_bCanParadrop;
    stream << value.m_iJumpRange;
    return stream;
}

// Linux XP2 RVA 0x2c24e30
OStream& operator<<(OStream& stream, const GameCore::Unit::SightModifiers& value) {
    stream << SightModifiers_CurrentVersion;
    stream << value.m_iSightRange;
    stream << value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24e70
IStream& operator>>(IStream& stream, GameCore::Unit::SightModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iSightRange;
    stream >> value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24eb0
OStream& operator<<(OStream& stream, const GameCore::Unit::AttackRangeModifiers& value) {
    stream << AttackRangeModifiers_CurrentVersion;
    stream << value.m_iAttackRange;
    return stream;
}

// Linux XP2 RVA 0x2c24ee0
IStream& operator>>(IStream& stream, GameCore::Unit::AttackRangeModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iAttackRange;
    return stream;
}

} // namespace Serialization
