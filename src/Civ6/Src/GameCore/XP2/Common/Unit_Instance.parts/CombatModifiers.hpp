#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit {

class CombatModifiers {
public:
    int m_iBonusAttacks;
    int m_iVersusBarbarians;
    int m_iFriendlyTerritoryCombatMod;
    int m_iFlankingBonusModifier;
    int m_iSupportBonusModifier;
    int m_iPerLuxuryAttackModifier;
    int m_iPlunderYieldModifier;
    int m_iRaidBonus;
    int m_iPostCombatHeal;
    GameCore::UnitTypes m_eCapturedCombatUnitType;
    int m_iStrengthReductionForDamageModifier;
    int m_iHigherDiploVizCombatMod;
    int m_iEachDiploVizCombatMod;
    int m_iAdjacentLevyCombatModifier;
    int m_iNumberAlliesCombatModifier;
    int m_iStrengthReductionInsufficientFuel;
    int m_iPerUnusedMovementCombatModifier;
    int m_iAdvancedCoastalRaid;
    int m_iCombatBonusAgainstDistrict;
    int m_iWMDBlastResistance;
    int m_iWMDFalloutResistance;
    int m_iWaterDamageResistance;
    int m_iNumberHolyCitiesCombatModifier;
    int m_iNumberMilitaryPoliciesCombatModifier;
    int m_iNumberNeighborCombatBonus;
    int m_iDirectLoyaltyDamage;
    int m_iCombatStrengthModifier;
    int m_iRangedStrengthModifier;
    int m_iBombardStrengthModifier;
    int m_iAntiAirStrengthModifier;
    bool m_bBypassWalls;
    bool m_bEnableWallAttack;
    bool m_bCannotAttack;
    bool m_bAdvancedPillaging;
    bool m_bBypassCombatUnits;
    bool m_bConductRaid;
    bool m_bNoReductionForDamage;
    bool m_bCaptureCombatUnits;
    bool m_bCanForceRetreat;
#ifdef _WIN32 // added by the 2024 Windows release; the name is a guess from EFFECT_ADJUST_UNIT_NO_BARB_XP_LIMIT
    bool m_bNoBarbXPLimit;
#endif
    bool m_bIgnoreRangedVsDistrictPenalty;
    bool m_bFightWhileEmbarked;
    // XP2 declaration 0x2c2c490
    int GetBonusAttacks() const;
    // XP2 declaration 0x2422d60
    void ChangeBonusAttacks(int iDelta);
    // XP2 declaration 0x2be22c0
    int GetVersusBarbarian() const;
    // XP2 declaration 0x2422530
    void ChangeVersusBarbarian(int iChange);
    // XP2 declaration 0x2be22d0
    int GetFriendlyTerritoryCombatMod() const;
    // XP2 declaration 0x2422940
    void ChangeFriendlyTerritoryCombatMod(int iDelta);
    // XP2 declaration 0x2167880
    bool IsBypassWalls() const;
    // XP2 declaration 0x24225f0
    void SetBypassWalls(bool bNewValue);
    // XP2 declaration 0x2167890
    bool IsEnableWallAttack() const;
    // XP2 declaration 0x2422740
    void SetEnableWallAttack(bool bNewValue);
    // XP2 declaration 0x213ceb0
    bool IsCannotAttack() const;
    // XP2 declaration 0x2422610
    void SetCannotAttack(bool bNewValue);
    // XP2 declaration 0x2be2350
    int GetFlankingBonusModifier() const;
    // XP2 declaration 0x24228e0
    void ChangeFlankingBonusModifier(int iChange);
    // XP2 declaration 0x2be2370
    int GetSupportBonusModifier() const;
    // XP2 declaration 0x2423150
    void ChangeSupportBonusModifier(int iChange);
    // XP2 declaration 0x2907720
    int GetPerLuxuryAttackModifier() const;
    // XP2 declaration 0x2422d90
    void ChangePerLuxuryAttackModifier(int iChange);
    // XP2 declaration 0x2be2480
    bool GetAdvancedPillaging() const;
    // XP2 declaration 0x24224e0
    void SetAdvancedPillaging(bool bAdvanced);
    // XP2 declaration 0x2c0d5e0
    int GetPlunderYieldModifier() const;
    // XP2 declaration 0x2422db0
    void ChangePlunderYieldModifier(int iChange);
    // XP2 declaration 0x28e04e0
    bool CanBypassCombatUnits() const;
    // XP2 declaration 0x24225d0
    void SetBypassCombatUnits(bool bCanAttack);
    // XP2 declaration 0x21435d0
    bool CanConductRaid() const;
    // XP2 declaration 0x2423050
    void SetConductRaid(bool bCanRaid);
    // XP2 declaration 0x2d9af40
    int GetRaidBonus() const;
    // XP2 declaration 0x2423060
    void ChangeRaidBonus(int iDelta);
    // XP2 declaration 0x28e11c0
    int GetPostCombatHeal() const;
    void SetPostCombatHeal(int);
    // XP2 declaration 0x2422dd0
    void ChangePostCombatHeal(int iPostCombatHeal);
    // XP2 declaration 0x28e07b0
    bool IsNoReductionForDamage() const;
    // XP2 declaration 0x2422d40
    void SetNoReductionForDamage(bool bNewValue);
    // XP2 declaration 0x28e07a0
    int GetStrengthReductionForDamageModifier() const;
    // XP2 declaration 0x2423120
    void ChangeStrengthReductionForDamageModifier(int iDelta);
    // XP2 declaration 0x28e0810
    bool CanForceRetreat() const;
    // XP2 declaration 0x2422900
    void SetForceRetreat(bool bCanForce);
    // XP2 declaration 0x28e1430
    bool CanCaptureCombatUnits() const;
    // XP2 declaration 0x2422660
    void SetCaptureCombatUnits(bool bCanCapture);
    GameCore::UnitTypes GetCapturedCombatUnitType() const;
    // XP2 declaration 0x2422670
    void SetCapturedCombatUnitType(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2be23e0
    int GetHigherDiploVizCombatModifier() const;
    // XP2 declaration 0x2428f30
    void ChangeHigherDiploVizCombatModifier(int iDelta);
    // XP2 declaration 0x2be23d0
    int GetEachDiploVizCombatModifier() const;
    // XP2 declaration 0x2428f50
    void ChangeEachDiploVizCombatModifier(int iDelta);
    // XP2 declaration 0x2be2400
    int GetAdjacentLevyCombatModifier() const;
    // XP2 declaration 0x242ae20
    void ChangeAdjacentLevyCombatModifier(int iChange);
    // XP2 declaration 0x2be2410
    int GetNumberAlliesCombatModifier() const;
    // XP2 declaration 0x242bfe0
    void ChangeNumberAlliesCombatModifier(int iChange);
    // XP2 declaration 0x2be2270
    int GetFuelStrengthReductionModifier() const;
    // XP2 declaration 0x2bab2f0
    void SetFuelStrengthReductionModifier(int iValue);
    // XP2 declaration 0x2be2420
    int GetPerUnusedMovementCombatModifier() const;
    // XP2 declaration 0x242cf90
    void ChangePerUnusedMovementCombatModifier(int iChange);
    // XP2 declaration 0x2be25a0
    bool GetAdvancedCoastalRaid() const;
    // XP2 declaration 0x242cdd0
    void ChangeAdvancedCoastalRaid(int iChange);
    // XP2 declaration 0x2be2440
    int GetCombatBonusAgainstDistrict() const;
    // XP2 declaration 0x242cdf0
    void ChangeCombatBonusAgainstDistrict(int iChange);
    // XP2 declaration 0x2be21c0
    bool GetIgnoreRangedVsDistrictPenalty() const;
    // XP2 declaration 0x242cf10
    void SetIgnoreRangedVsDistrictPenalty(bool bIgnore);
    // XP2 declaration 0x28e0ed0
    int GetWMDBlastResistance() const;
    // XP2 declaration 0x24231b0
    void ChangeWMDBlastResistance(int iDelta);
    // XP2 declaration 0x2bab300
    int GetWMDFalloutResistance() const;
    // XP2 declaration 0x24231c0
    void ChangeWMDFalloutResistance(int iDelta);
    // XP2 declaration 0x2bab310
    int GetWaterDamageResistance() const;
    // XP2 declaration 0x24231e0
    void ChangeWaterDamageResistance(int iDelta);
    // XP2 declaration 0x217a2a0
    int GetNumberHolyCitiesCombatModifier() const;
    // XP2 declaration 0x2422a40
    void ChangeNumberHolyCitiesCombatModifier(int iDelta);
    // XP2 declaration 0x26acd40
    int GetNumberMilitaryPoliciesCombatModifier() const;
    // XP2 declaration 0x2422c70
    void ChangeNumberMilitaryPoliciesCombatModifier(int iDelta);
    // XP2 declaration 0x26acd30
    int GetNumberNeighborCombatModifier() const;
    // XP2 declaration 0x2422d00
    void ChangeNumberNeighborCombatModifier(int iDelta);
    // XP2 declaration 0x28e0500
    bool CanFightWhileEmbarked() const;
    // XP2 declaration 0x242cef0
    void SetFightWhileEmbarked(bool bCanFight);
    // XP2 declaration 0x2d914c0
    int GetDirectLoyaltyDamage() const;
    // XP2 declaration 0x2428f80
    void ChangeDirectLoyaltyDamage(int iDelta);
    // XP2 declaration 0x2c2c4d0
    int GetCombatStrengthModifier() const;
    // XP2 declaration 0x2422690
    void ChangeCombatStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c4e0
    int GetRangedStrengthModifier() const;
    // XP2 declaration 0x24226a0
    void ChangeRangedStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c4f0
    int GetBombardStrengthModifier() const;
    // XP2 declaration 0x24226b0
    void ChangeBombardStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c520
    int GetAntiAirStrengthModifier() const;
    // XP2 declaration 0x24226c0
    void ChangeAntiAirStrengthModifier(int iDelta);
    // XP2 declaration 0x2c2c000
    void Reset();
    // XP2 declaration 0x2c2c780
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
