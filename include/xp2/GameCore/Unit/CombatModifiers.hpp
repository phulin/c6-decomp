#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class CombatModifiers {
public:
    // XP2 declaration 0x2c2c780
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iBonusAttacks;  // 0x0
    int m_iVersusBarbarians;  // 0x4
    int m_iFriendlyTerritoryCombatMod;  // 0x8
    int m_iFlankingBonusModifier;  // 0xc
    int m_iSupportBonusModifier;  // 0x10
    int m_iPerLuxuryAttackModifier;  // 0x14
    int m_iPlunderYieldModifier;  // 0x18
    int m_iRaidBonus;  // 0x1c
    int m_iPostCombatHeal;  // 0x20
    GameCore::UnitTypes m_eCapturedCombatUnitType;  // 0x24
    int m_iStrengthReductionForDamageModifier;  // 0x28
    int m_iHigherDiploVizCombatMod;  // 0x2c
    int m_iEachDiploVizCombatMod;  // 0x30
    int m_iAdjacentLevyCombatModifier;  // 0x34
    int m_iNumberAlliesCombatModifier;  // 0x38
    int m_iStrengthReductionInsufficientFuel;  // 0x3c
    int m_iPerUnusedMovementCombatModifier;  // 0x40
    int m_iAdvancedCoastalRaid;  // 0x44
    int m_iCombatBonusAgainstDistrict;  // 0x48
    int m_iWMDBlastResistance;  // 0x4c
    int m_iWMDFalloutResistance;  // 0x50
    int m_iWaterDamageResistance;  // 0x54
    int m_iNumberHolyCitiesCombatModifier;  // 0x58
    int m_iNumberMilitaryPoliciesCombatModifier;  // 0x5c
    int m_iNumberNeighborCombatBonus;  // 0x60
    int m_iDirectLoyaltyDamage;  // 0x64
    int m_iCombatStrengthModifier;  // 0x68
    int m_iRangedStrengthModifier;  // 0x6c
    int m_iBombardStrengthModifier;  // 0x70
    int m_iAntiAirStrengthModifier;  // 0x74
    bool m_bBypassWalls;  // 0x78
    bool m_bEnableWallAttack;  // 0x79
    bool m_bCannotAttack;  // 0x7a
    bool m_bAdvancedPillaging;  // 0x7b
    bool m_bBypassCombatUnits;  // 0x7c
    bool m_bConductRaid;  // 0x7d
    bool m_bNoReductionForDamage;  // 0x7e
    bool m_bCaptureCombatUnits;  // 0x7f
    bool m_bCanForceRetreat;  // 0x80
    bool m_bIgnoreRangedVsDistrictPenalty;  // 0x81
    bool m_bFightWhileEmbarked;  // 0x82
};

} // namespace xp2::GameCore::Unit
