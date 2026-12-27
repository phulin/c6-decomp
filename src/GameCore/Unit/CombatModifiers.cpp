#include "AutoVariableString.hpp"
#include "GameCore/Unit/WMDBlastResistance.inl"
#include "GameCore/Unit/DamageReduction.inl"
#include "GameCore/Unit/ForceRetreat.inl"
#include "GameCore/Unit/EnvironmentalResistance.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "au/GameCore/Unit/CombatModifiers.cpp.h"

#include <algorithm>
#include <cstdint>

namespace GameCore::Unit {



// Linux XP2 RVA 0x2c2c780
AutoVariableString CombatModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iVersusBarbarians: %i, m_bBypassWalls: %i, m_bEnableWallAttack: %i, m_iFriendlyTerritoryCombatMod: %i m_bCannotAtack: %i m_iFlankingBonusModifier: %i m_iSupportBonusModifier: i% m_iPerLuxuryAttackModifier: %i m_bAdvancedPillaging: %i m_iPlunderYieldModifier: %i m_bBypassCombatUnits: %i, m_iPostCombatHeal: %i, m_bNoReductionForDamage=%i, m_bCaptureCombatUnits=%i, m_eCapturedCombatUnitType=%i, m_iBonusAttacks: %i, m_bConductRaid: %i, m_iRaidBonus: %i, m_iStrengthReductionForDamageModifier: %i, m_bCanForceRetreat: %i, m_iNumberHolyCitiesCombatModifier: %i, m_iNumberMilitaryPoliciesCombatModifier: %i, m_iNumberNeighborCombatModifier: %i, m_iHigherDiploVizCombatMod: %i, m_iEachDiploVizCombatMod: %i, m_iAdjacentLevyCombatModifier: %i, m_iNumberAlliesCombatModifier: %i, m_iStrengthReductionInsufficientFuel: %i, m_iPerUnusedMovementCombatModifier: %i, m_iAdvancedCoastalRaid: %i, m_iCombatBonusAgainstDistrict: %i, m_bIgnoreRangedVsDistrictPenalty: %i, m_iWMDBlastResistance: %i, m_iWMDFalloutResistance: %i, m_bFightWhileEmbarked: %i, m_iCombatStrengthModifier: %i, m_iRangedStrengthModifier: %i, m_iBombardStrengthModifier: %i, m_iAntiAirStrengthModifier: %i, m_iDirectLoyaltyDamage: %i",
        m_iVersusBarbarians, m_bBypassWalls, m_bEnableWallAttack, m_iFriendlyTerritoryCombatMod,
        m_bCannotAttack, m_iFlankingBonusModifier, m_iSupportBonusModifier,
        m_iPerLuxuryAttackModifier, m_bAdvancedPillaging, m_iPlunderYieldModifier,
        m_bBypassCombatUnits, m_iPostCombatHeal, m_bNoReductionForDamage, m_bCaptureCombatUnits,
        m_eCapturedCombatUnitType, m_iBonusAttacks, m_bConductRaid, m_iRaidBonus,
        m_iStrengthReductionForDamageModifier, m_bCanForceRetreat,
        m_iNumberHolyCitiesCombatModifier, m_iNumberMilitaryPoliciesCombatModifier,
        m_iNumberNeighborCombatBonus, m_iHigherDiploVizCombatMod, m_iEachDiploVizCombatMod,
        m_iAdjacentLevyCombatModifier, m_iNumberAlliesCombatModifier,
        m_iStrengthReductionInsufficientFuel, m_iPerUnusedMovementCombatModifier,
        m_iAdvancedCoastalRaid, m_iCombatBonusAgainstDistrict, m_bIgnoreRangedVsDistrictPenalty,
        m_iWMDBlastResistance, m_iWMDFalloutResistance, m_bFightWhileEmbarked,
        m_iCombatStrengthModifier, m_iRangedStrengthModifier, m_iBombardStrengthModifier,
        m_iAntiAirStrengthModifier, m_iDirectLoyaltyDamage);
    return text;
}

} // namespace GameCore::Unit































































































































// Linux XP2 RVA 0x2428f80
void GameCore::Unit::CombatModifiers::ChangeDirectLoyaltyDamage(int iDelta) {
    m_iDirectLoyaltyDamage = static_cast<int>(static_cast<std::uint32_t>(m_iDirectLoyaltyDamage) + static_cast<std::uint32_t>(iDelta));
    const int maximum = GameCore::Context::Globals::GetParameters()->UNIT_MAX_DIRECT_LOYALTY_DAMAGE();
    m_iDirectLoyaltyDamage = m_iDirectLoyaltyDamage < 0 ? 0 :
        (m_iDirectLoyaltyDamage <= maximum ? m_iDirectLoyaltyDamage : maximum);
}

















// Linux XP2 RVA 0x2c29b70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::CombatModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
