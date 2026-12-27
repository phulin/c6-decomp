#include "AutoVariableString.hpp"
#include "GameCore/Unit/WMDBlastResistance.inl"
#include "GameCore/Unit/DamageReduction.inl"
#include "GameCore/Unit/ForceRetreat.inl"
#include "GameCore/Unit/EnvironmentalResistance.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"

#include <algorithm>
#include <cstdint>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c000
void CombatModifiers::Reset() {
    m_iPerLuxuryAttackModifier = 0;
    m_iPlunderYieldModifier = 0;
    m_iRaidBonus = 0;
    m_iPostCombatHeal = 0;
    m_iVersusBarbarians = 0;
    m_iFriendlyTerritoryCombatMod = 0;
    m_iFlankingBonusModifier = 0;
    m_iSupportBonusModifier = 0;
    m_bBypassWalls = false;
    m_bEnableWallAttack = false;
    m_bCannotAttack = false;
    m_bAdvancedPillaging = false;
    m_bBypassCombatUnits = false;
    m_bConductRaid = false;
    m_bNoReductionForDamage = false;
    m_bCaptureCombatUnits = false;
    m_eCapturedCombatUnitType = UnitTypes::NO_UNIT;
    m_iBonusAttacks = 0;
    m_bCanForceRetreat = false;
    m_bIgnoreRangedVsDistrictPenalty = false;
    m_bFightWhileEmbarked = false;
    m_iCombatStrengthModifier = 0;
    m_iRangedStrengthModifier = 0;
    m_iBombardStrengthModifier = 0;
    m_iAntiAirStrengthModifier = 0;
    m_iNumberHolyCitiesCombatModifier = 0;
    m_iNumberMilitaryPoliciesCombatModifier = 0;
    m_iNumberNeighborCombatBonus = 0;
    m_iDirectLoyaltyDamage = 0;
    m_iCombatBonusAgainstDistrict = 0;
    m_iWMDBlastResistance = 0;
    m_iWMDFalloutResistance = 0;
    m_iWaterDamageResistance = 0;
    m_iNumberAlliesCombatModifier = 0;
    m_iStrengthReductionInsufficientFuel = 0;
    m_iPerUnusedMovementCombatModifier = 0;
    m_iAdvancedCoastalRaid = 0;
    m_iStrengthReductionForDamageModifier = 0;
    m_iHigherDiploVizCombatMod = 0;
    m_iEachDiploVizCombatMod = 0;
    m_iAdjacentLevyCombatModifier = 0;
}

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

// Linux XP2 RVA 0x2c2c490
int GameCore::Unit::CombatModifiers::GetBonusAttacks() const { return m_iBonusAttacks; }

// Linux XP2 RVA 0x2422d60
void GameCore::Unit::CombatModifiers::ChangeBonusAttacks(int value) { this->m_iBonusAttacks += value; }

// Linux XP2 RVA 0x2be22c0
int GameCore::Unit::CombatModifiers::GetVersusBarbarian() const { return m_iVersusBarbarians; }

// Linux XP2 RVA 0x2422530
void GameCore::Unit::CombatModifiers::ChangeVersusBarbarian(int value) { this->m_iVersusBarbarians += value; }

// Linux XP2 RVA 0x2be22d0
int GameCore::Unit::CombatModifiers::GetFriendlyTerritoryCombatMod() const { return m_iFriendlyTerritoryCombatMod; }

// Linux XP2 RVA 0x2422940
void GameCore::Unit::CombatModifiers::ChangeFriendlyTerritoryCombatMod(int value) { this->m_iFriendlyTerritoryCombatMod += value; }

// Linux XP2 RVA 0x24225f0
void GameCore::Unit::CombatModifiers::SetBypassWalls(bool value) { this->m_bBypassWalls = value; }

// Linux XP2 RVA 0x2422740
void GameCore::Unit::CombatModifiers::SetEnableWallAttack(bool value) { this->m_bEnableWallAttack = value; }

// Linux XP2 RVA 0x213ceb0
bool GameCore::Unit::CombatModifiers::IsCannotAttack() const { return m_bCannotAttack; }

// Linux XP2 RVA 0x2422610
void GameCore::Unit::CombatModifiers::SetCannotAttack(bool value) { this->m_bCannotAttack = value; }

// Linux XP2 RVA 0x2be2350
int GameCore::Unit::CombatModifiers::GetFlankingBonusModifier() const { return m_iFlankingBonusModifier; }

// Linux XP2 RVA 0x24228e0
void GameCore::Unit::CombatModifiers::ChangeFlankingBonusModifier(int value) { this->m_iFlankingBonusModifier += value; }

// Linux XP2 RVA 0x2be2370
int GameCore::Unit::CombatModifiers::GetSupportBonusModifier() const { return m_iSupportBonusModifier; }

// Linux XP2 RVA 0x2423150
void GameCore::Unit::CombatModifiers::ChangeSupportBonusModifier(int value) { this->m_iSupportBonusModifier += value; }

// Linux XP2 RVA 0x2907720
int GameCore::Unit::CombatModifiers::GetPerLuxuryAttackModifier() const { return m_iPerLuxuryAttackModifier; }

// Linux XP2 RVA 0x2422d90
void GameCore::Unit::CombatModifiers::ChangePerLuxuryAttackModifier(int value) { this->m_iPerLuxuryAttackModifier += value; }

// Linux XP2 RVA 0x2be2480
bool GameCore::Unit::CombatModifiers::GetAdvancedPillaging() const { return m_bAdvancedPillaging; }

// Linux XP2 RVA 0x24224e0
void GameCore::Unit::CombatModifiers::SetAdvancedPillaging(bool value) { this->m_bAdvancedPillaging = value; }

// Linux XP2 RVA 0x2c0d5e0
int GameCore::Unit::CombatModifiers::GetPlunderYieldModifier() const { return m_iPlunderYieldModifier; }

// Linux XP2 RVA 0x2422db0
void GameCore::Unit::CombatModifiers::ChangePlunderYieldModifier(int value) { this->m_iPlunderYieldModifier += value; }

// Linux XP2 RVA 0x28e04e0
bool GameCore::Unit::CombatModifiers::CanBypassCombatUnits() const { return m_bBypassCombatUnits; }

// Linux XP2 RVA 0x24225d0
void GameCore::Unit::CombatModifiers::SetBypassCombatUnits(bool value) { this->m_bBypassCombatUnits = value; }

// Linux XP2 RVA 0x2423050
void GameCore::Unit::CombatModifiers::SetConductRaid(bool value) { this->m_bConductRaid = value; }

// Linux XP2 RVA 0x2d9af40
int GameCore::Unit::CombatModifiers::GetRaidBonus() const { return m_iRaidBonus; }

// Linux XP2 RVA 0x2423060
void GameCore::Unit::CombatModifiers::ChangeRaidBonus(int value) { this->m_iRaidBonus += value; }

// Linux XP2 RVA 0x28e11c0
int GameCore::Unit::CombatModifiers::GetPostCombatHeal() const { return m_iPostCombatHeal; }

// Linux XP2 RVA 0x2422dd0
void GameCore::Unit::CombatModifiers::ChangePostCombatHeal(int value) { this->m_iPostCombatHeal += value; }

// Linux XP2 RVA 0x2422d40
void GameCore::Unit::CombatModifiers::SetNoReductionForDamage(bool value) { this->m_bNoReductionForDamage = value; }

// Linux XP2 RVA 0x2423120
void GameCore::Unit::CombatModifiers::ChangeStrengthReductionForDamageModifier(int iDelta) {
    m_iStrengthReductionForDamageModifier = std::clamp(m_iStrengthReductionForDamageModifier + iDelta, 0, 100);
}

// Linux XP2 RVA 0x2422900
void GameCore::Unit::CombatModifiers::SetForceRetreat(bool value) { this->m_bCanForceRetreat = value; }

// Linux XP2 RVA 0x28e1430
bool GameCore::Unit::CombatModifiers::CanCaptureCombatUnits() const { return m_bCaptureCombatUnits; }

// Linux XP2 RVA 0x2422660
void GameCore::Unit::CombatModifiers::SetCaptureCombatUnits(bool value) { this->m_bCaptureCombatUnits = value; }

// Linux XP2 RVA 0x2422670
void GameCore::Unit::CombatModifiers::SetCapturedCombatUnitType(GameCore::UnitTypes value) { this->m_eCapturedCombatUnitType = value; }

// Linux XP2 RVA 0x2be23e0
int GameCore::Unit::CombatModifiers::GetHigherDiploVizCombatModifier() const { return m_iHigherDiploVizCombatMod; }

// Linux XP2 RVA 0x2428f30
void GameCore::Unit::CombatModifiers::ChangeHigherDiploVizCombatModifier(int iDelta) {
    m_iHigherDiploVizCombatMod = std::clamp(m_iHigherDiploVizCombatMod + iDelta, 0, 100);
}

// Linux XP2 RVA 0x2be23d0
int GameCore::Unit::CombatModifiers::GetEachDiploVizCombatModifier() const { return m_iEachDiploVizCombatMod; }

// Linux XP2 RVA 0x2428f50
void GameCore::Unit::CombatModifiers::ChangeEachDiploVizCombatModifier(int iDelta) {
    m_iEachDiploVizCombatMod = std::clamp(m_iEachDiploVizCombatMod + iDelta, 0, 100);
}

// Linux XP2 RVA 0x2be2400
int GameCore::Unit::CombatModifiers::GetAdjacentLevyCombatModifier() const { return m_iAdjacentLevyCombatModifier; }

// Linux XP2 RVA 0x242ae20
void GameCore::Unit::CombatModifiers::ChangeAdjacentLevyCombatModifier(int value) { this->m_iAdjacentLevyCombatModifier += value; }

// Linux XP2 RVA 0x2be2410
int GameCore::Unit::CombatModifiers::GetNumberAlliesCombatModifier() const { return m_iNumberAlliesCombatModifier; }

// Linux XP2 RVA 0x242bfe0
void GameCore::Unit::CombatModifiers::ChangeNumberAlliesCombatModifier(int value) { this->m_iNumberAlliesCombatModifier += value; }

// Linux XP2 RVA 0x2be2270
int GameCore::Unit::CombatModifiers::GetFuelStrengthReductionModifier() const { return m_iStrengthReductionInsufficientFuel; }

// Linux XP2 RVA 0x2bab2f0
void GameCore::Unit::CombatModifiers::SetFuelStrengthReductionModifier(int value) { this->m_iStrengthReductionInsufficientFuel = value; }

// Linux XP2 RVA 0x2be2420
int GameCore::Unit::CombatModifiers::GetPerUnusedMovementCombatModifier() const { return m_iPerUnusedMovementCombatModifier; }

// Linux XP2 RVA 0x242cf90
void GameCore::Unit::CombatModifiers::ChangePerUnusedMovementCombatModifier(int value) { this->m_iPerUnusedMovementCombatModifier += value; }

// Linux XP2 RVA 0x2be25a0
bool GameCore::Unit::CombatModifiers::GetAdvancedCoastalRaid() const { return m_iAdvancedCoastalRaid > 0; }

// Linux XP2 RVA 0x242cdd0
void GameCore::Unit::CombatModifiers::ChangeAdvancedCoastalRaid(int value) { this->m_iAdvancedCoastalRaid += value; }

// Linux XP2 RVA 0x2be2440
int GameCore::Unit::CombatModifiers::GetCombatBonusAgainstDistrict() const { return m_iCombatBonusAgainstDistrict; }

// Linux XP2 RVA 0x242cdf0
void GameCore::Unit::CombatModifiers::ChangeCombatBonusAgainstDistrict(int value) { this->m_iCombatBonusAgainstDistrict += value; }

// Linux XP2 RVA 0x2be21c0
bool GameCore::Unit::CombatModifiers::GetIgnoreRangedVsDistrictPenalty() const { return m_bIgnoreRangedVsDistrictPenalty; }

// Linux XP2 RVA 0x242cf10
void GameCore::Unit::CombatModifiers::SetIgnoreRangedVsDistrictPenalty(bool value) { this->m_bIgnoreRangedVsDistrictPenalty = value; }

// Linux XP2 RVA 0x24231b0
void GameCore::Unit::CombatModifiers::ChangeWMDBlastResistance(int value) { this->m_iWMDBlastResistance += value; }

// Linux XP2 RVA 0x24231c0
void GameCore::Unit::CombatModifiers::ChangeWMDFalloutResistance(int value) { this->m_iWMDFalloutResistance += value; }

// Linux XP2 RVA 0x24231e0
void GameCore::Unit::CombatModifiers::ChangeWaterDamageResistance(int value) { this->m_iWaterDamageResistance += value; }

// Linux XP2 RVA 0x217a2a0
int GameCore::Unit::CombatModifiers::GetNumberHolyCitiesCombatModifier() const { return m_iNumberHolyCitiesCombatModifier; }

// Linux XP2 RVA 0x2422a40
void GameCore::Unit::CombatModifiers::ChangeNumberHolyCitiesCombatModifier(int value) { this->m_iNumberHolyCitiesCombatModifier += value; }

// Linux XP2 RVA 0x26acd40
int GameCore::Unit::CombatModifiers::GetNumberMilitaryPoliciesCombatModifier() const { return m_iNumberMilitaryPoliciesCombatModifier; }

// Linux XP2 RVA 0x2422c70
void GameCore::Unit::CombatModifiers::ChangeNumberMilitaryPoliciesCombatModifier(int value) { this->m_iNumberMilitaryPoliciesCombatModifier += value; }

// Linux XP2 RVA 0x26acd30
int GameCore::Unit::CombatModifiers::GetNumberNeighborCombatModifier() const { return m_iNumberNeighborCombatBonus; }

// Linux XP2 RVA 0x2422d00
void GameCore::Unit::CombatModifiers::ChangeNumberNeighborCombatModifier(int value) { this->m_iNumberNeighborCombatBonus += value; }

// Linux XP2 RVA 0x28e0500
bool GameCore::Unit::CombatModifiers::CanFightWhileEmbarked() const { return m_bFightWhileEmbarked; }

// Linux XP2 RVA 0x242cef0
void GameCore::Unit::CombatModifiers::SetFightWhileEmbarked(bool value) { this->m_bFightWhileEmbarked = value; }

// Linux XP2 RVA 0x2d914c0
int GameCore::Unit::CombatModifiers::GetDirectLoyaltyDamage() const { return m_iDirectLoyaltyDamage; }

// Linux XP2 RVA 0x2428f80
void GameCore::Unit::CombatModifiers::ChangeDirectLoyaltyDamage(int iDelta) {
    m_iDirectLoyaltyDamage = static_cast<int>(static_cast<std::uint32_t>(m_iDirectLoyaltyDamage) + static_cast<std::uint32_t>(iDelta));
    const int maximum = GameCore::Context::Globals::GetParameters()->UNIT_MAX_DIRECT_LOYALTY_DAMAGE();
    m_iDirectLoyaltyDamage = m_iDirectLoyaltyDamage < 0 ? 0 :
        (m_iDirectLoyaltyDamage <= maximum ? m_iDirectLoyaltyDamage : maximum);
}

// Linux XP2 RVA 0x2c2c4d0
int GameCore::Unit::CombatModifiers::GetCombatStrengthModifier() const { return m_iCombatStrengthModifier; }

// Linux XP2 RVA 0x2422690
void GameCore::Unit::CombatModifiers::ChangeCombatStrengthModifier(int value) { this->m_iCombatStrengthModifier += value; }

// Linux XP2 RVA 0x2c2c4e0
int GameCore::Unit::CombatModifiers::GetRangedStrengthModifier() const { return m_iRangedStrengthModifier; }

// Linux XP2 RVA 0x24226a0
void GameCore::Unit::CombatModifiers::ChangeRangedStrengthModifier(int value) { this->m_iRangedStrengthModifier += value; }

// Linux XP2 RVA 0x2c2c4f0
int GameCore::Unit::CombatModifiers::GetBombardStrengthModifier() const { return m_iBombardStrengthModifier; }

// Linux XP2 RVA 0x24226b0
void GameCore::Unit::CombatModifiers::ChangeBombardStrengthModifier(int value) { this->m_iBombardStrengthModifier += value; }

// Linux XP2 RVA 0x2c2c520
int GameCore::Unit::CombatModifiers::GetAntiAirStrengthModifier() const { return m_iAntiAirStrengthModifier; }

// Linux XP2 RVA 0x24226c0
void GameCore::Unit::CombatModifiers::ChangeAntiAirStrengthModifier(int value) { this->m_iAntiAirStrengthModifier += value; }

// Linux XP2 RVA 0x2c29b70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::CombatModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
