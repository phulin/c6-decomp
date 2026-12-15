#include "GameEffects/Effects/UnitCombat.hpp"
#include "GameEffects/Effects/Movement.hpp"

#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <algorithm>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int negate(Int value) {
    return Int(0u - std::uint32_t(value));
}
} // namespace
} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23599b0
bool AdjustUnitMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2359a30
bool AdjustUnitMovement::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeExtraMoves(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2359a50
bool AdjustUnitMovement::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeExtraMoves(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2355c00
bool AdjustUnitClearTerrainStartMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2355c80
bool AdjustUnitClearTerrainStartMovement::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeClearTerrainStartMovement(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2355ca0
bool AdjustUnitClearTerrainStartMovement::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeClearTerrainStartMovement(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2357af0
bool AdjustUnitFriendlyTerritoryStartMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2357b70
bool AdjustUnitFriendlyTerritoryStartMovement::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeFriendlyTerritoryStartMovement(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2357b90
bool AdjustUnitFriendlyTerritoryStartMovement::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeFriendlyTerritoryStartMovement(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d7d90
bool AdjustUnitEnemyTerritoryStartMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7e10
bool AdjustUnitEnemyTerritoryStartMovement::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeEnemyTerritoryStartMovement(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7e30
bool AdjustUnitEnemyTerritoryStartMovement::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().ChangeEnemyTerritoryStartMovement(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2357060
bool AdjustUnitEnterForeignLands::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enter = args.GetBooleanValue("Enter", false);
    return true;
}

// Linux XP2 RVA 0x23570c0
bool AdjustUnitEnterForeignLands::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetEnterForeignLands(m_Enter);
    return true;
}

// Linux XP2 RVA 0x23570e0
bool AdjustUnitEnterForeignLands::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetEnterForeignLands(!m_Enter);
    return true;
}

// Linux XP2 RVA 0x2357240
bool AdjustUnitEscortMobility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEscortMobility = args.GetBooleanValue("EscortMobility", false);
    return true;
}

// Linux XP2 RVA 0x23572a0
bool AdjustUnitEscortMobility::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetEscortMobility(m_bEscortMobility);
    return true;
}

// Linux XP2 RVA 0x23572c0
bool AdjustUnitEscortMobility::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetEscortMobility(!m_bEscortMobility);
    return true;
}

// Linux XP2 RVA 0x2358870
bool AdjustUnitIgnoreCliffWalls::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23588d0
bool AdjustUnitIgnoreCliffWalls::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreCliffs(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x23588f0
bool AdjustUnitIgnoreCliffWalls::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreCliffs(!m_Ignore);
    return true;
}

// Linux XP2 RVA 0x2358a60
bool AdjustUnitIgnoreRivers::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358ad0
bool AdjustUnitIgnoreRivers::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreRivers(m_Ignore != 0);
    return true;
}

// Linux XP2 RVA 0x2358b00
bool AdjustUnitIgnoreRivers::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreRivers(m_Ignore == 0);
    return true;
}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358bb0
bool AdjustUnitIgnoreShores::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreShores(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x2358bd0
bool AdjustUnitIgnoreShores::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreShores(!m_Ignore);
    return true;
}

// Linux XP2 RVA 0x2359e00
bool AdjustUnitNumAttacks::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iNumAttacks = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2359e80
bool AdjustUnitNumAttacks::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeBonusAttacks(m_iNumAttacks);
    return true;
}

// Linux XP2 RVA 0x2359ea0
bool AdjustUnitNumAttacks::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeBonusAttacks(Simulation::negate(m_iNumAttacks));
    return true;
}

// Linux XP2 RVA 0x23555d0
bool AdjustUnitBarbarianCombat::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2355650
bool AdjustUnitBarbarianCombat::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeVersusBarbarian(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2355670
bool AdjustUnitBarbarianCombat::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeVersusBarbarian(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2357a10
bool AdjustUnitFriendlyTerritoryCombat::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2357a90
bool AdjustUnitFriendlyTerritoryCombat::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeFriendlyTerritoryCombatMod(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357ab0
bool AdjustUnitFriendlyTerritoryCombat::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeFriendlyTerritoryCombatMod(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2358790
bool AdjustUnitHolyCitiesCombatModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2358810
bool AdjustUnitHolyCitiesCombatModifier::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2358830
bool AdjustUnitHolyCitiesCombatModifier::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2359810
bool AdjustUnitMilitaryPoliciesCombatModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2359890
bool AdjustUnitMilitaryPoliciesCombatModifier::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberMilitaryPoliciesCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23598b0
bool AdjustUnitMilitaryPoliciesCombatModifier::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberMilitaryPoliciesCombatModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2359b70
bool AdjustUnitNeighborCombatModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2359bf0
bool AdjustUnitNeighborCombatModifier::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberNeighborCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2359c10
bool AdjustUnitNeighborCombatModifier::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberNeighborCombatModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2359f90
bool AdjustUnitPerLuxuryAttackModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235a010
bool AdjustUnitPerLuxuryAttackModifier::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangePerLuxuryAttackModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235a030
bool AdjustUnitPerLuxuryAttackModifier::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangePerLuxuryAttackModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x235a070
bool AdjustUnitPlunderYields::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235a0f0
bool AdjustUnitPlunderYields::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangePlunderYieldModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235a110
bool AdjustUnitPlunderYields::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangePlunderYieldModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x235b790
bool AdjustUnitStrengthReductionForDamageModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235b810
bool AdjustUnitStrengthReductionForDamageModifier::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235b830
bool AdjustUnitStrengthReductionForDamageModifier::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x235c1a0
bool AdjustUnitWaterProtection::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iWaterResistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("WaterDamage", 0));
    return true;
}

// Linux XP2 RVA 0x235c220
bool AdjustUnitWaterProtection::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeWaterDamageResistance(m_iWaterResistance);
    return true;
}

// Linux XP2 RVA 0x235c240
bool AdjustUnitWaterProtection::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeWaterDamageResistance(Simulation::negate(m_iWaterResistance));
    return true;
}

// Linux XP2 RVA 0x23cd070
bool AdjustAdjacentLevyCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cd0f0
bool AdjustAdjacentLevyCombatBonus::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd110
bool AdjustAdjacentLevyCombatBonus::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d2380
bool AdjustNumberAlliesCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d2400
bool AdjustNumberAlliesCombatBonus::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberAlliesCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d2420
bool AdjustNumberAlliesCombatBonus::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeNumberAlliesCombatModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d76f0
bool AdjustUnitAgainstDistrictCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7770
bool AdjustUnitAgainstDistrictCombatBonus::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeCombatBonusAgainstDistrict(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d7790
bool AdjustUnitAgainstDistrictCombatBonus::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeCombatBonusAgainstDistrict(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d77d0
bool AdjustUnitAntiAirStrength::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d7850
bool AdjustUnitAntiAirStrength::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7870
bool AdjustUnitAntiAirStrength::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeAntiAirStrengthModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d8320
bool AdjustUnitPerUnusedMovementCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d83a0
bool AdjustUnitPerUnusedMovementCombatBonus::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangePerUnusedMovementCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d83c0
bool AdjustUnitPerUnusedMovementCombatBonus::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangePerUnusedMovementCombatModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2355280
bool AdjustUnitAdvancedPillaging::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedPillaging = args.GetBooleanValue("UseAdvancedPillaging", false);
    return true;
}

// Linux XP2 RVA 0x23552e0
bool AdjustUnitAdvancedPillaging::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetAdvancedPillaging(m_UseAdvancedPillaging);
    return true;
}

// Linux XP2 RVA 0x2355300
bool AdjustUnitAdvancedPillaging::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetAdvancedPillaging(!m_UseAdvancedPillaging);
    return true;
}

// Linux XP2 RVA 0x2355a60
bool AdjustUnitBypassWalls::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2355ac0
bool AdjustUnitBypassWalls::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetBypassWalls(m_Enable);
    return true;
}

// Linux XP2 RVA 0x2355ae0
bool AdjustUnitBypassWalls::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetBypassWalls(!m_Enable);
    return true;
}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x2355b90
bool AdjustUnitCannotAttack::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetCannotAttack(m_Disable);
    return true;
}

// Linux XP2 RVA 0x2355bb0
bool AdjustUnitCannotAttack::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetCannotAttack(!m_Disable);
    return true;
}

// Linux XP2 RVA 0x2356e20
bool AdjustUnitEnableWallAttack::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2356e90
bool AdjustUnitEnableWallAttack::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetEnableWallAttack(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x2356ec0
bool AdjustUnitEnableWallAttack::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetEnableWallAttack(!m_Enable);
    return true;
}

// Linux XP2 RVA 0x2357860
bool AdjustUnitForceRetreat::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bForceRetreat = args.GetBooleanValue("ForceRetreat", false);
    return true;
}

// Linux XP2 RVA 0x23578c0
bool AdjustUnitForceRetreat::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetForceRetreat(m_bForceRetreat);
    return true;
}

// Linux XP2 RVA 0x23578e0
bool AdjustUnitForceRetreat::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetForceRetreat(!m_bForceRetreat);
    return true;
}

// Linux XP2 RVA 0x2359d20
bool AdjustUnitNoReductionForDamage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bNoReduction = args.GetBooleanValue("NoReduction", true);
    return true;
}

// Linux XP2 RVA 0x2359d90
bool AdjustUnitNoReductionForDamage::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetNoReductionForDamage(m_bNoReduction);
    return true;
}

// Linux XP2 RVA 0x2359db0
bool AdjustUnitNoReductionForDamage::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetNoReductionForDamage(!m_bNoReduction);
    return true;
}

// Linux XP2 RVA 0x23d7f60
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bIgnore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23d7fc0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Apply(UnitReference unit) {
    unit->EditCombatModifiers().SetIgnoreRangedVsDistrictPenalty(m_bIgnore);
    return true;
}

// Linux XP2 RVA 0x23d7fe0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Remove(UnitReference unit) {
    unit->EditCombatModifiers().SetIgnoreRangedVsDistrictPenalty(!m_bIgnore);
    return true;
}

// Linux XP2 RVA 0x235bfe0
bool AdjustUnitWMDProtection::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iBlastResistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("Blast", 0));
    m_iFalloutResistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("Fallout", 0));
    return true;
}

// Linux XP2 RVA 0x235c0b0
bool AdjustUnitWMDProtection::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeWMDBlastResistance(m_iBlastResistance);
    unit->EditCombatModifiers().ChangeWMDFalloutResistance(m_iFalloutResistance);
    return true;
}

// Linux XP2 RVA 0x235c0f0
bool AdjustUnitWMDProtection::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeWMDBlastResistance(Simulation::negate(m_iBlastResistance));
    unit->EditCombatModifiers().ChangeWMDFalloutResistance(Simulation::negate(m_iFalloutResistance));
    return true;
}

// Linux XP2 RVA 0x23a9220
bool AdjustUnitDiploVizCombatModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bDeltaWithOpponent = args.GetBooleanValue("DeltaWithOpponent", false);
    return true;
}

// Linux XP2 RVA 0x23a92d0
bool AdjustUnitDiploVizCombatModifier::Apply(UnitReference unit) {
    auto& modifiers = unit->EditCombatModifiers();
    if (m_bDeltaWithOpponent) modifiers.ChangeHigherDiploVizCombatModifier(m_iAmount);
    else modifiers.ChangeEachDiploVizCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9310
bool AdjustUnitDiploVizCombatModifier::Remove(UnitReference unit) {
    auto& modifiers = unit->EditCombatModifiers();
    if (m_bDeltaWithOpponent) modifiers.ChangeHigherDiploVizCombatModifier(Simulation::negate(m_iAmount));
    else modifiers.ChangeEachDiploVizCombatModifier(Simulation::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2355e60
bool AdjustUnitCombatStrength::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    const auto type = args.GetStringValue("Type", "");
    if (type == "RANGED") m_eType = StrengthTypes::RANGED;
    else if (type == "BOMBARD") m_eType = StrengthTypes::BOMBARD;
    else if (type == "ANTIAIR") m_eType = StrengthTypes::ANTIAIR;
    else m_eType = StrengthTypes::MELEE;
    return true;
}

// Linux XP2 RVA 0x23560a0
bool AdjustUnitCombatStrength::Apply(UnitReference unit) {
    switch (m_eType) {
    case StrengthTypes::MELEE: unit->EditCombatModifiers().ChangeCombatStrengthModifier(m_iAmount); break;
    case StrengthTypes::RANGED: unit->EditCombatModifiers().ChangeRangedStrengthModifier(m_iAmount); break;
    case StrengthTypes::BOMBARD: unit->EditCombatModifiers().ChangeBombardStrengthModifier(m_iAmount); break;
    case StrengthTypes::ANTIAIR: unit->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount); break;
    }
    return true;
}

// Linux XP2 RVA 0x2356120
bool AdjustUnitCombatStrength::Remove(UnitReference unit) {
    switch (m_eType) {
    case StrengthTypes::MELEE: unit->EditCombatModifiers().ChangeCombatStrengthModifier(Simulation::negate(m_iAmount)); break;
    case StrengthTypes::RANGED: unit->EditCombatModifiers().ChangeRangedStrengthModifier(Simulation::negate(m_iAmount)); break;
    case StrengthTypes::BOMBARD: unit->EditCombatModifiers().ChangeBombardStrengthModifier(Simulation::negate(m_iAmount)); break;
    case StrengthTypes::ANTIAIR: unit->EditCombatModifiers().ChangeAntiAirStrengthModifier(Simulation::negate(m_iAmount)); break;
    }
    return true;
}

// Linux XP2 RVA 0x23cd050
const char* AdjustAdjacentLevyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_LEVIED_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2360
const char* AdjustNumberAlliesCombatBonus::GetTypeName() { return "EFFECT_ADJUST_NUMBER_ALLIES_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d2370
void AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355260
const char* AdjustUnitAdvancedPillaging::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_PILLAGING"; }

// Linux XP2 RVA 0x2355270
void AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d76d0
const char* AdjustUnitAgainstDistrictCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_AGAINST_DISTRICT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d76e0
void AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d77b0
const char* AdjustUnitAntiAirStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_ANTI_AIR_STRENGTH"; }

// Linux XP2 RVA 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23555b0
const char* AdjustUnitBarbarianCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT"; }

// Linux XP2 RVA 0x23555c0
void AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355a40
const char* AdjustUnitBypassWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS"; }

// Linux XP2 RVA 0x2355a50
void AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355b10
const char* AdjustUnitCannotAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_CANNOT_ATTACK"; }

// Linux XP2 RVA 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355be0
const char* AdjustUnitClearTerrainStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT"; }

// Linux XP2 RVA 0x2355bf0
void AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355e40
const char* AdjustUnitCombatStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_STRENGTH"; }

// Linux XP2 RVA 0x2355e50
void AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9200
const char* AdjustUnitDiploVizCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIPLO_VISIBILITY_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2356e00
const char* AdjustUnitEnableWallAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK"; }

// Linux XP2 RVA 0x2356e10
void AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7d70
const char* AdjustUnitEnemyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENEMY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x23d7d80
void AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357040
const char* AdjustUnitEnterForeignLands::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENTER_FOREIGN_LANDS"; }

// Linux XP2 RVA 0x2357050
void AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357220
const char* AdjustUnitEscortMobility::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCORT_MOBILITY"; }

// Linux XP2 RVA 0x2357230
void AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357840
const char* AdjustUnitForceRetreat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FORCE_RETREAT"; }

// Linux XP2 RVA 0x2357850
void AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23579f0
const char* AdjustUnitFriendlyTerritoryCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_COMBAT"; }

// Linux XP2 RVA 0x2357a00
void AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357ad0
const char* AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x2357ae0
void AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358770
const char* AdjustUnitHolyCitiesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_HOLY_CITIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358850
const char* AdjustUnitIgnoreCliffWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS"; }

// Linux XP2 RVA 0x2358860
void AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7f40
const char* AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RANGED_VS_DISTRICT_PENALTY"; }

// Linux XP2 RVA 0x23d7f50
void AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358a40
const char* AdjustUnitIgnoreRivers::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RIVERS"; }

// Linux XP2 RVA 0x2358a50
void AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358b30
const char* AdjustUnitIgnoreShores::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_SHORES"; }

// Linux XP2 RVA 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23597f0
const char* AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_POLICIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359800
void AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359990
const char* AdjustUnitMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359b50
const char* AdjustUnitNeighborCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_NEIGHBOR_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359b60
void AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359d00
const char* AdjustUnitNoReductionForDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_REDUCTION_DAMAGE"; }

// Linux XP2 RVA 0x2359d10
void AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359de0
const char* AdjustUnitNumAttacks::GetTypeName() { return "EFFECT_ADJUST_UNIT_NUM_ATTACKS"; }

// Linux XP2 RVA 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359f70
const char* AdjustUnitPerLuxuryAttackModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_LUXURY_ATTACK_MODIFIER"; }

// Linux XP2 RVA 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8300
const char* AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_UNUSED_MOVEMENT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d8310
void AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235a050
const char* AdjustUnitPlunderYields::GetTypeName() { return "EFFECT_ADJUST_UNIT_PLUNDER_YIELDS"; }

// Linux XP2 RVA 0x235a060
void AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b770
const char* AdjustUnitStrengthReductionForDamageModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"; }

// Linux XP2 RVA 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235bf30
const char* AdjustUnitWMDProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WMD_PROTECTION"; }

// Linux XP2 RVA 0x235bf40
void AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustUnitWMDProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to WMD detonations and subsequent fallout");
    info.Argument("Blast")
        .Description("The integer percent value of resistance to damage from a WMD blast.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("Fallout")
        .Description("The integer percent value of resistance to damage from WMD fallout.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x235c130
const char* AdjustUnitWaterProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WATER_DAMAGE_PROTECTION"; }

// Linux XP2 RVA 0x235c140
void AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustUnitWaterProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to water damage");
    info.Argument("WaterDamage")
        .Description("The integer percent value of resistance to damage from water")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

} // namespace GameEffects::Effects
