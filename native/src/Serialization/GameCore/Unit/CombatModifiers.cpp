#include "GameCore/Unit/CombatModifiers.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CombatModifiers_CurrentVersion = 28;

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

} // namespace Serialization
