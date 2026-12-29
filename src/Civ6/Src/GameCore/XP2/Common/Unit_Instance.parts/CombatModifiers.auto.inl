#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
namespace GameCore::Unit {
inline void CombatModifiers::Reset() {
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
#ifdef _WIN32
    m_bNoBarbXPLimit = false;
#endif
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
}
inline int GameCore::Unit::CombatModifiers::GetBonusAttacks() const { return m_iBonusAttacks; }
inline void GameCore::Unit::CombatModifiers::ChangeBonusAttacks(int value) { this->m_iBonusAttacks += value; }
inline int GameCore::Unit::CombatModifiers::GetVersusBarbarian() const { return m_iVersusBarbarians; }
inline void GameCore::Unit::CombatModifiers::ChangeVersusBarbarian(int value) { this->m_iVersusBarbarians += value; }
inline int GameCore::Unit::CombatModifiers::GetFriendlyTerritoryCombatMod() const { return m_iFriendlyTerritoryCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeFriendlyTerritoryCombatMod(int value) { this->m_iFriendlyTerritoryCombatMod += value; }
inline void GameCore::Unit::CombatModifiers::SetBypassWalls(bool value) { this->m_bBypassWalls = value; }
inline void GameCore::Unit::CombatModifiers::SetEnableWallAttack(bool value) { this->m_bEnableWallAttack = value; }
inline bool GameCore::Unit::CombatModifiers::IsCannotAttack() const { return m_bCannotAttack; }
inline void GameCore::Unit::CombatModifiers::SetCannotAttack(bool value) { this->m_bCannotAttack = value; }
inline int GameCore::Unit::CombatModifiers::GetFlankingBonusModifier() const { return m_iFlankingBonusModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeFlankingBonusModifier(int value) { this->m_iFlankingBonusModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetSupportBonusModifier() const { return m_iSupportBonusModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeSupportBonusModifier(int value) { this->m_iSupportBonusModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetPerLuxuryAttackModifier() const { return m_iPerLuxuryAttackModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePerLuxuryAttackModifier(int value) { this->m_iPerLuxuryAttackModifier += value; }
inline bool GameCore::Unit::CombatModifiers::GetAdvancedPillaging() const { return m_bAdvancedPillaging; }
inline void GameCore::Unit::CombatModifiers::SetAdvancedPillaging(bool value) { this->m_bAdvancedPillaging = value; }
inline int GameCore::Unit::CombatModifiers::GetPlunderYieldModifier() const { return m_iPlunderYieldModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePlunderYieldModifier(int value) { this->m_iPlunderYieldModifier += value; }
inline bool GameCore::Unit::CombatModifiers::CanBypassCombatUnits() const { return m_bBypassCombatUnits; }
inline void GameCore::Unit::CombatModifiers::SetBypassCombatUnits(bool value) { this->m_bBypassCombatUnits = value; }
inline void GameCore::Unit::CombatModifiers::SetConductRaid(bool value) { this->m_bConductRaid = value; }
inline int GameCore::Unit::CombatModifiers::GetRaidBonus() const { return m_iRaidBonus; }
inline void GameCore::Unit::CombatModifiers::ChangeRaidBonus(int value) { this->m_iRaidBonus += value; }
inline int GameCore::Unit::CombatModifiers::GetPostCombatHeal() const { return m_iPostCombatHeal; }
inline void GameCore::Unit::CombatModifiers::ChangePostCombatHeal(int value) { this->m_iPostCombatHeal += value; }
inline void GameCore::Unit::CombatModifiers::SetNoReductionForDamage(bool value) { this->m_bNoReductionForDamage = value; }
inline void GameCore::Unit::CombatModifiers::ChangeStrengthReductionForDamageModifier(int iDelta) {
    m_iStrengthReductionForDamageModifier = std::clamp(m_iStrengthReductionForDamageModifier + iDelta, 0, 100);
}
inline void GameCore::Unit::CombatModifiers::SetForceRetreat(bool value) { this->m_bCanForceRetreat = value; }
inline bool GameCore::Unit::CombatModifiers::CanCaptureCombatUnits() const { return m_bCaptureCombatUnits; }
inline void GameCore::Unit::CombatModifiers::SetCaptureCombatUnits(bool value) { this->m_bCaptureCombatUnits = value; }
inline void GameCore::Unit::CombatModifiers::SetCapturedCombatUnitType(GameCore::UnitTypes value) { this->m_eCapturedCombatUnitType = value; }
inline int GameCore::Unit::CombatModifiers::GetHigherDiploVizCombatModifier() const { return m_iHigherDiploVizCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeHigherDiploVizCombatModifier(int iDelta) {
    m_iHigherDiploVizCombatMod = std::clamp(m_iHigherDiploVizCombatMod + iDelta, 0, 100);
}
inline int GameCore::Unit::CombatModifiers::GetEachDiploVizCombatModifier() const { return m_iEachDiploVizCombatMod; }
inline void GameCore::Unit::CombatModifiers::ChangeEachDiploVizCombatModifier(int iDelta) {
    m_iEachDiploVizCombatMod = std::clamp(m_iEachDiploVizCombatMod + iDelta, 0, 100);
}
inline int GameCore::Unit::CombatModifiers::GetAdjacentLevyCombatModifier() const { return m_iAdjacentLevyCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeAdjacentLevyCombatModifier(int value) { this->m_iAdjacentLevyCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberAlliesCombatModifier() const { return m_iNumberAlliesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberAlliesCombatModifier(int value) { this->m_iNumberAlliesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetFuelStrengthReductionModifier() const { return m_iStrengthReductionInsufficientFuel; }
inline void GameCore::Unit::CombatModifiers::SetFuelStrengthReductionModifier(int value) { this->m_iStrengthReductionInsufficientFuel = value; }
inline int GameCore::Unit::CombatModifiers::GetPerUnusedMovementCombatModifier() const { return m_iPerUnusedMovementCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangePerUnusedMovementCombatModifier(int value) { this->m_iPerUnusedMovementCombatModifier += value; }
inline bool GameCore::Unit::CombatModifiers::GetAdvancedCoastalRaid() const { return m_iAdvancedCoastalRaid > 0; }
inline void GameCore::Unit::CombatModifiers::ChangeAdvancedCoastalRaid(int value) { this->m_iAdvancedCoastalRaid += value; }
inline int GameCore::Unit::CombatModifiers::GetCombatBonusAgainstDistrict() const { return m_iCombatBonusAgainstDistrict; }
inline void GameCore::Unit::CombatModifiers::ChangeCombatBonusAgainstDistrict(int value) { this->m_iCombatBonusAgainstDistrict += value; }
inline bool GameCore::Unit::CombatModifiers::GetIgnoreRangedVsDistrictPenalty() const { return m_bIgnoreRangedVsDistrictPenalty; }
inline void GameCore::Unit::CombatModifiers::SetIgnoreRangedVsDistrictPenalty(bool value) { this->m_bIgnoreRangedVsDistrictPenalty = value; }
inline void GameCore::Unit::CombatModifiers::ChangeWMDBlastResistance(int value) { this->m_iWMDBlastResistance += value; }
inline void GameCore::Unit::CombatModifiers::ChangeWMDFalloutResistance(int value) { this->m_iWMDFalloutResistance += value; }
inline void GameCore::Unit::CombatModifiers::ChangeWaterDamageResistance(int value) { this->m_iWaterDamageResistance += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberHolyCitiesCombatModifier() const { return m_iNumberHolyCitiesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberHolyCitiesCombatModifier(int value) { this->m_iNumberHolyCitiesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberMilitaryPoliciesCombatModifier() const { return m_iNumberMilitaryPoliciesCombatModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberMilitaryPoliciesCombatModifier(int value) { this->m_iNumberMilitaryPoliciesCombatModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetNumberNeighborCombatModifier() const { return m_iNumberNeighborCombatBonus; }
inline void GameCore::Unit::CombatModifiers::ChangeNumberNeighborCombatModifier(int value) { this->m_iNumberNeighborCombatBonus += value; }
inline bool GameCore::Unit::CombatModifiers::CanFightWhileEmbarked() const { return m_bFightWhileEmbarked; }
inline void GameCore::Unit::CombatModifiers::SetFightWhileEmbarked(bool value) { this->m_bFightWhileEmbarked = value; }
inline int GameCore::Unit::CombatModifiers::GetDirectLoyaltyDamage() const { return m_iDirectLoyaltyDamage; }
inline void GameCore::Unit::CombatModifiers::ChangeDirectLoyaltyDamage(int iDelta) {
    m_iDirectLoyaltyDamage = static_cast<int>(static_cast<std::uint32_t>(m_iDirectLoyaltyDamage) + static_cast<std::uint32_t>(iDelta));
    const int maximum = GameCore::Context::Globals::GetParameters()->UNIT_MAX_DIRECT_LOYALTY_DAMAGE();
    m_iDirectLoyaltyDamage = m_iDirectLoyaltyDamage < 0 ? 0 :
        (m_iDirectLoyaltyDamage <= maximum ? m_iDirectLoyaltyDamage : maximum);
}
inline int GameCore::Unit::CombatModifiers::GetCombatStrengthModifier() const { return m_iCombatStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeCombatStrengthModifier(int value) { this->m_iCombatStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetRangedStrengthModifier() const { return m_iRangedStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeRangedStrengthModifier(int value) { this->m_iRangedStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetBombardStrengthModifier() const { return m_iBombardStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeBombardStrengthModifier(int value) { this->m_iBombardStrengthModifier += value; }
inline int GameCore::Unit::CombatModifiers::GetAntiAirStrengthModifier() const { return m_iAntiAirStrengthModifier; }
inline void GameCore::Unit::CombatModifiers::ChangeAntiAirStrengthModifier(int value) { this->m_iAntiAirStrengthModifier += value; }
namespace GameCore::Unit {
inline AutoVariableString CombatModifiers::toString() const {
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
}
