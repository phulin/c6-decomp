#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/CombatModifiers.cpp.h"

namespace Serialization {

#ifdef _WIN32
static const int CombatModifiers_CurrentVersion = 29;
#else
static const int CombatModifiers_CurrentVersion = 28;
#endif

// Linux XP2 RVA 0x2c24370
OStream& operator<<(OStream& stream, const GameCore::Unit::CombatModifiers& value) {
    stream << CombatModifiers_CurrentVersion;
    stream << value.m_iVersusBarbarians;
    stream << value.m_iFriendlyTerritoryCombatMod;
    stream << value.m_bBypassWalls;
    stream << value.m_bEnableWallAttack;
    stream << value.m_bCannotAttack;
    stream << value.m_iFlankingBonusModifier;
    stream << value.m_iSupportBonusModifier;
    stream << value.m_iPerLuxuryAttackModifier;
    stream << value.m_bAdvancedPillaging;
    stream << value.m_iPlunderYieldModifier;
    stream << value.m_bBypassCombatUnits;
    stream << value.m_bNoReductionForDamage;
    stream << value.m_bCaptureCombatUnits;
    stream << value.m_eCapturedCombatUnitType;
    stream << value.m_iBonusAttacks;
    stream << value.m_bConductRaid;
    stream << value.m_iRaidBonus;
    stream << value.m_iStrengthReductionForDamageModifier;
    stream << value.m_iPostCombatHeal;
    stream << value.m_bCanForceRetreat;
#ifdef _WIN32
    stream << value.m_bNoBarbXPLimit;
#endif
    stream << value.m_iHigherDiploVizCombatMod;
    stream << value.m_iEachDiploVizCombatMod;
    stream << value.m_iAdjacentLevyCombatModifier;
    stream << value.m_iNumberAlliesCombatModifier;
    stream << value.m_iStrengthReductionInsufficientFuel;
    stream << value.m_iPerUnusedMovementCombatModifier;
    stream << value.m_iAdvancedCoastalRaid;
    stream << value.m_iCombatBonusAgainstDistrict;
    stream << value.m_bIgnoreRangedVsDistrictPenalty;
    stream << value.m_iWMDBlastResistance;
    stream << value.m_iWMDFalloutResistance;
    stream << value.m_iWaterDamageResistance;
    stream << value.m_iNumberHolyCitiesCombatModifier;
    stream << value.m_iNumberMilitaryPoliciesCombatModifier;
    stream << value.m_iNumberNeighborCombatBonus;
    stream << value.m_bFightWhileEmbarked;
    stream << value.m_iAntiAirStrengthModifier;
    stream << value.m_iCombatStrengthModifier;
    stream << value.m_iRangedStrengthModifier;
    stream << value.m_iBombardStrengthModifier;
    stream << value.m_iDirectLoyaltyDamage;
    return stream;
}

// Linux XP2 RVA 0x2c24590
IStream& operator>>(IStream& stream, GameCore::Unit::CombatModifiers& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_iVersusBarbarians;
    stream >> value.m_iFriendlyTerritoryCombatMod;
    stream >> value.m_bBypassWalls;
    stream >> value.m_bEnableWallAttack;
    stream >> value.m_bCannotAttack;
    ReadVersioned(stream, value.m_iFlankingBonusModifier, iVersion, 2, 0);
    ReadVersioned(stream, value.m_iSupportBonusModifier, iVersion, 2, 0);
    ReadVersioned(stream, value.m_iPerLuxuryAttackModifier, iVersion, 6, 0);
    ReadVersioned(stream, value.m_bAdvancedPillaging, iVersion, 2, false);
    ReadVersioned(stream, value.m_iPlunderYieldModifier, iVersion, 3, 0);
    ReadVersioned(stream, value.m_bBypassCombatUnits, iVersion, 4, 0);
    ReadVersioned(stream, value.m_bNoReductionForDamage, iVersion, 7, false);
    ReadVersioned(stream, value.m_bCaptureCombatUnits, iVersion, 5, false);
    ReadVersioned(stream, value.m_eCapturedCombatUnitType, iVersion, 5,
                  static_cast<GameCore::UnitTypes>(-1));
    ReadVersioned(stream, value.m_iBonusAttacks, iVersion, 8, 0);
    ReadVersioned(stream, value.m_bConductRaid, iVersion, 9, false);
    ReadVersioned(stream, value.m_iRaidBonus, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iStrengthReductionForDamageModifier, iVersion, 10, 0);
    ReadVersioned(stream, value.m_iPostCombatHeal, iVersion, 11, 0);
    ReadVersioned(stream, value.m_bCanForceRetreat, iVersion, 12, false);
#ifdef _WIN32
    ReadVersioned(stream, value.m_bNoBarbXPLimit, iVersion, 29, false);
#endif
    ReadVersioned(stream, value.m_iHigherDiploVizCombatMod, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iEachDiploVizCombatMod, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iAdjacentLevyCombatModifier, iVersion, 14, 0);
    ReadVersioned(stream, value.m_iNumberAlliesCombatModifier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_iStrengthReductionInsufficientFuel, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iPerUnusedMovementCombatModifier, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iAdvancedCoastalRaid, iVersion, 17, 0);
    ReadVersioned(stream, value.m_iCombatBonusAgainstDistrict, iVersion, 18, 0);
    ReadVersioned(stream, value.m_bIgnoreRangedVsDistrictPenalty, iVersion, 19, false);
    ReadVersioned(stream, value.m_iWMDBlastResistance, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iWMDFalloutResistance, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iWaterDamageResistance, iVersion, 23, 0);
    ReadVersioned(stream, value.m_iNumberHolyCitiesCombatModifier, iVersion, 25, 0);
    ReadVersioned(stream, value.m_iNumberMilitaryPoliciesCombatModifier, iVersion, 28, 0);
    ReadVersioned(stream, value.m_iNumberNeighborCombatBonus, iVersion, 26, 0);
    ReadVersioned(stream, value.m_bFightWhileEmbarked, iVersion, 21, false);
    ReadVersioned(stream, value.m_iAntiAirStrengthModifier, iVersion, 22, 0);
    ReadVersioned(stream, value.m_iCombatStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iRangedStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iBombardStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iDirectLoyaltyDamage, iVersion, 27, 0);
    return stream;
}

} // namespace Serialization
