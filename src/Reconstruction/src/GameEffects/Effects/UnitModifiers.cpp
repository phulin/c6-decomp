#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustBoostAllSpies.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityReligionOnCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustTourismBombConvertCity.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustTourismBombRange.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitAdvancedCoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitBuildCharges.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitBypassCombatUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitConvertsBarbarians.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitDiploVizCombatModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitDisasterCharges.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEraStrengthModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitExperienceLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitFightWhileEmbarked.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreRivers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreZoc.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitInitiationYield.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMilitaryFormation.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPromoteNoFinishMoves.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitRaiding.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSeaMovement.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSeeHidden.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSeeThroughFeatures.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSeeThroughTerrain.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSpreadCharges.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitValidTerrain.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitWMDProtection.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantHealAfterAction.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(GameEffects::UnitReference object) {
    if (m_bDefense) object->EditEspionage().ChangeNerfAllEnemySpies(m_iAmount);
    else object->EditEspionage().ChangeBoostAllSpies(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(GameEffects::UnitReference object) {
    if (m_bDefense) object->EditEspionage().ChangeNerfAllEnemySpies(static_cast<int>(0u - m_iAmount));
    else object->EditEspionage().ChangeBoostAllSpies(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2347af0
bool AdjustCityReligionOnCapture::Apply(GameEffects::UnitReference object) {
    object->SetDominantOnConquer(m_bReligionCapture != 0);
    return false;
}

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombPlayerRange(m_iRange);
    object->EditRockBand().ChangeModifiedTourismBombValueAtRange(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombPlayerRange(int(0u - unsigned(m_iRange)));
    object->EditRockBand().ChangeModifiedTourismBombValueAtRange(int(0u - unsigned(m_iModifier)));
    return true;
}

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(GameEffects::UnitReference object) {
    const bool useAdvancedCoastalRaid = m_UseAdvancedCoastalRaid;
    auto& modifiers = object->EditCombatModifiers();
    if (useAdvancedCoastalRaid) modifiers.ChangeAdvancedCoastalRaid(1);
    else modifiers.ChangeAdvancedCoastalRaid(-1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(GameEffects::UnitReference object) {
    const bool useAdvancedCoastalRaid = m_UseAdvancedCoastalRaid;
    auto& modifiers = object->EditCombatModifiers();
    if (useAdvancedCoastalRaid) modifiers.ChangeAdvancedCoastalRaid(-1);
    else modifiers.ChangeAdvancedCoastalRaid(1);
    return true;
}

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassCombatUnits(m_Bypass != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassCombatUnits(m_Bypass == 0);
    return true;
}

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(GameEffects::UnitReference object) {
    object->EditReligion().SetConvertsBarbarians(m_Converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(GameEffects::UnitReference object) {
    object->EditReligion().SetConvertsBarbarians(m_Converts == 0);
    return true;
}

// Linux XP2 RVA 0x23a92d0
bool AdjustUnitDiploVizCombatModifier::Apply(GameEffects::UnitReference object) {
    if (m_bDeltaWithOpponent) object->EditCombatModifiers().ChangeHigherDiploVizCombatModifier(m_iAmount);
    else object->EditCombatModifiers().ChangeEachDiploVizCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9310
bool AdjustUnitDiploVizCombatModifier::Remove(GameEffects::UnitReference object) {
    if (m_bDeltaWithOpponent) object->EditCombatModifiers().ChangeHigherDiploVizCombatModifier(-m_iAmount);
    else object->EditCombatModifiers().ChangeEachDiploVizCombatModifier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2356e90
bool AdjustUnitEnableWallAttack::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetEnableWallAttack(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x23571b0
bool AdjustUnitEraStrengthModifier::Apply(GameEffects::UnitReference object) {
    if (object->GetCombat(false) > 0) object->ChangeEraStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23571e0
bool AdjustUnitEraStrengthModifier::Remove(GameEffects::UnitReference object) {
    if (object->GetCombat(false) > 0) object->ChangeEraStrengthModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357530
bool AdjustUnitExperienceLevel::Apply(GameEffects::UnitReference object) {
    if (!object) return false;
    const int level = object->GetExperience().GetLevel();
    object->EditExperience().SetLevel(level + m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d7ee0
bool AdjustUnitFightWhileEmbarked::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetFightWhileEmbarked(m_bCanFight != 0);
    return true;
}

// Linux XP2 RVA 0x23d7f10
bool AdjustUnitFightWhileEmbarked::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetFightWhileEmbarked(m_bCanFight == 0);
    return true;
}

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(GameEffects::UnitReference object) {
    if (object->GetDamage() > 0) {
        const int damage = object->GetDamage() - m_Amount;
        object->SetDamage(damage < 0 ? 0 : damage);
    }
    return false;
}

// Linux XP2 RVA 0x2358ad0
bool AdjustUnitIgnoreRivers::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreRivers(m_Ignore != 0);
    return true;
}

// Linux XP2 RVA 0x2358b00
bool AdjustUnitIgnoreRivers::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreRivers(m_Ignore == 0);
    return true;
}

// Linux XP2 RVA 0x23592d0
bool AdjustUnitIgnoreZoc::Apply(GameEffects::UnitReference object) {
    object->SetIgnoreZOC(m_Ignore != 0);
    return true;
}

// Linux XP2 RVA 0x23592f0
bool AdjustUnitIgnoreZoc::Remove(GameEffects::UnitReference object) {
    object->SetIgnoreZOC(m_Ignore == 0);
    return true;
}

// Linux XP2 RVA 0x23593f0
bool AdjustUnitInitiationYield::Apply(GameEffects::UnitReference object) {
    object->EditReligion().SetInitiationYield(m_Yield);
    object->EditReligion().SetInitiationAmount(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2359430
bool AdjustUnitInitiationYield::Remove(GameEffects::UnitReference object) {
    object->EditReligion().SetInitiationYield(GameCore::YieldTypes(-1));
    object->EditReligion().SetInitiationAmount(0);
    return true;
}

// Linux XP2 RVA 0x23597b0
bool AdjustUnitMilitaryFormation::Apply(GameEffects::UnitReference object) {
    if (!object) return false;
    object->SetMilitaryFormation(m_eFormationType);
    return true;
}

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(GameEffects::UnitReference object) {
    const bool noFinishMoves = m_NoFinishMoves;
    auto& experience = object->EditExperience();
    if (noFinishMoves) experience.ChangePromoteNoFinishMoves(1);
    else experience.ChangePromoteNoFinishMoves(-1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(GameEffects::UnitReference object) {
    const bool noFinishMoves = m_NoFinishMoves;
    auto& experience = object->EditExperience();
    if (noFinishMoves) experience.ChangePromoteNoFinishMoves(-1);
    else experience.ChangePromoteNoFinishMoves(1);
    return true;
}

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetConductRaid(m_bCanRaid);
    object->EditCombatModifiers().ChangeRaidBonus(m_iRaidBonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetConductRaid(!m_bCanRaid);
    object->EditCombatModifiers().ChangeRaidBonus(-m_iRaidBonus);
    return true;
}

// Linux XP2 RVA 0x235b1a0
bool AdjustUnitSeaMovement::Apply(GameEffects::UnitReference object) {
    if (object->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) object->EditMovementModifiers().ChangeExtraMoves(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b1e0
bool AdjustUnitSeaMovement::Remove(GameEffects::UnitReference object) {
    if (object->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) object->EditMovementModifiers().ChangeExtraMoves(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b2a0
bool AdjustUnitSeeHidden::Apply(GameEffects::UnitReference object) {
    object->SetSeeHiddenType(GameCore::HiddenVisibilityTypes::HIDDEN_VISIBILITY_1);
    return true;
}

// Linux XP2 RVA 0x235b2c0
bool AdjustUnitSeeHidden::Remove(GameEffects::UnitReference object) {
    object->SetSeeHiddenType(GameCore::HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY);
    return true;
}

// Linux XP2 RVA 0x235b370
bool AdjustUnitSeeThroughFeatures::Apply(GameEffects::UnitReference object) {
    object->SetCanSeeThroughFeatures(m_bCanSee != 0);
    return true;
}

// Linux XP2 RVA 0x235b390
bool AdjustUnitSeeThroughFeatures::Remove(GameEffects::UnitReference object) {
    object->SetCanSeeThroughFeatures(m_bCanSee == 0);
    return true;
}

// Linux XP2 RVA 0x235b440
bool AdjustUnitSeeThroughTerrain::Apply(GameEffects::UnitReference object) {
    object->SetCanSeeThroughTerrain(m_bCanSee != 0);
    return true;
}

// Linux XP2 RVA 0x235b460
bool AdjustUnitSeeThroughTerrain::Remove(GameEffects::UnitReference object) {
    object->SetCanSeeThroughTerrain(m_bCanSee == 0);
    return true;
}

// Linux XP2 RVA 0x23a9e10
bool AdjustUnitValidTerrain::Apply(GameEffects::UnitReference object) {
    if (m_Valid) object->RemoveInvalidTerrain(m_Terrain);
    else object->SetInvalidTerrain(m_Terrain);
    return true;
}

// Linux XP2 RVA 0x23a9e30
bool AdjustUnitValidTerrain::Remove(GameEffects::UnitReference object) {
    if (object->GetInvalidTerrain(m_Terrain)) object->RemoveInvalidTerrain(m_Terrain);
    else object->SetInvalidTerrain(m_Terrain);
    return true;
}

// Linux XP2 RVA 0x235c0b0
bool AdjustUnitWMDProtection::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWMDBlastResistance(m_iBlastResistance);
    object->EditCombatModifiers().ChangeWMDFalloutResistance(m_iFalloutResistance);
    return true;
}

// Linux XP2 RVA 0x235c0f0
bool AdjustUnitWMDProtection::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWMDBlastResistance(-m_iBlastResistance);
    object->EditCombatModifiers().ChangeWMDFalloutResistance(-m_iFalloutResistance);
    return true;
}

// Linux XP2 RVA 0x236b9c0
bool GrantHealAfterAction::Apply(GameEffects::UnitReference object) {
    object->EditHealthModifiers().SetHealAfterAction(true);
    return true;
}

// Linux XP2 RVA 0x236b9e0
bool GrantHealAfterAction::Remove(GameEffects::UnitReference object) {
    object->EditHealthModifiers().SetHealAfterAction(false);
    return true;
}

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(GameEffects::UnitReference object) {
    if (m_bConvert) object->EditRockBand().AddTourismBombCityConvertCity();
    else object->EditRockBand().RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(GameEffects::UnitReference object) {
    if (m_bConvert) object->EditRockBand().RemoveTourismBombCityConvertCity();
    else object->EditRockBand().AddTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23558b0
bool AdjustUnitBuildCharges::Apply(GameEffects::UnitReference object) {
    object->ChangeBuildCharges(m_Amount);
    if (object->GetBuildCharges() == 0 && object->GetCombat(true) == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x2355900
bool AdjustUnitBuildCharges::Remove(GameEffects::UnitReference object) {
    object->ChangeBuildCharges(-m_Amount);
    if (object->GetBuildCharges() == 0 && object->GetCombat(true) == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x23d7a60
bool AdjustUnitDisasterCharges::Apply(GameEffects::UnitReference object) {
    if (object->GetDisasterCharges() <= 0) return true;
    object->ChangeDisasterCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d7a90
bool AdjustUnitDisasterCharges::Remove(GameEffects::UnitReference object) {
    if (object->GetDisasterCharges() <= 0) return true;
    object->ChangeDisasterCharges(-m_Amount);
    if (object->GetDisasterCharges() == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x235b6c0
bool AdjustUnitSpreadCharges::Apply(GameEffects::UnitReference object) {
    if (object->GetReligion().GetSpreadCharges() <= 0) return true;
    object->EditReligion().ChangeSpreadCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b700
bool AdjustUnitSpreadCharges::Remove(GameEffects::UnitReference object) {
    if (object->GetReligion().GetSpreadCharges() <= 0) return true;
    object->EditReligion().ChangeSpreadCharges(-m_Amount);
    if (object->GetReligion().GetSpreadCharges() == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

} // namespace GameEffects::Effects
