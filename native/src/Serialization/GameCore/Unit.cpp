#include "GameCore/Unit/AttackRangeModifiers.hpp"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c15aa0
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageBonus& value) {
    const int version = 7;
    stream << version;
    stream << value.m_eOperationType;
    stream << value.m_bOffensive;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15af0
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageBonus& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_bOffensive;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15b40
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageTimeReduction& value) {
    const int version = 7;
    stream << version;
    stream << value.m_eOperationType;
    stream << value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c15b80
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageTimeReduction& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c194b0
OStream& operator<<(OStream& stream, const GameCore::Unit::GreatPerson& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_iActionCharges;
    return stream;
}

// Linux XP2 RVA 0x2c19500
IStream& operator>>(IStream& stream, GameCore::Unit::GreatPerson& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_iActionCharges;
    return stream;
}

// Linux XP2 RVA 0x2c1bb20
OStream& operator<<(OStream& stream, const GameCore::Unit::Hero& value) {
    const int version = 5;
    stream << version;
    stream << value.m_eClass;
    stream << value.m_kOriginCityID;
    return stream;
}

// Linux XP2 RVA 0x2c241d0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthModifiers& value) {
    const int version = 2;
    stream << version;
    stream << value.m_iExtraEnemyHeal;
    stream << value.m_iExtraNeutralHeal;
    stream << value.m_iExtraFriendlyHeal;
    stream << value.m_bCanHealAfterAction;
    return stream;
}

// Linux XP2 RVA 0x2c242a0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthReligionModifiers& value) {
    const int version = 1;
    stream << version;
    stream << value.m_iExtraEnemyHealReligion;
    stream << value.m_iExtraNeutralHealReligion;
    stream << value.m_iExtraFriendlyHealReligion;
    stream << value.m_bCanHealAfterActionReligion;
    return stream;
}

// Linux XP2 RVA 0x2c24bd0
OStream& operator<<(OStream& stream, const GameCore::Unit::MovementModifiers& value) {
    const int version = 8;
    stream << version;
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
    const int version = 1;
    stream << version;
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
    const int version = 1;
    stream << version;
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

// Linux XP2 RVA 0x2c43db0
OStream& operator<<(OStream& stream, const GameCore::Unit::InitiationYieldPopulation& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eYieldType;
    stream << value.m_iPopulationAmount;
    return stream;
}

// Linux XP2 RVA 0x2c43df0
IStream& operator>>(IStream& stream, GameCore::Unit::InitiationYieldPopulation& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPopulationAmount;
    return stream;
}

// Linux XP2 RVA 0x2c458e0
OStream& operator<<(OStream& stream, const GameCore::Unit::Sight::PlotEntry& value) {
    stream << value.m_iRing;
    stream << value.m_uiIndex;
    return stream;
}

// Linux XP2 RVA 0x2c45910
IStream& operator>>(IStream& stream, GameCore::Unit::Sight::PlotEntry& value) {
    stream >> value.m_iRing;
    stream >> value.m_uiIndex;
    return stream;
}

} // namespace Serialization
