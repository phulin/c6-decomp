#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddDiploVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AddSequesteredCarbon.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAutoThemedBuildingsWithXSlots.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustBannedDiplomaticActions.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCorpsArmyModifiedStrength.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCorpsArmyPrereq.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDisableHealing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictPrereq.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDuplicateFirstInfluenceToken.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFeaturePrereq.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFlatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustForbidLandRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustGainsAllFollowerBeliefs.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustGoldDispersal.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustGovernmentSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGovernmentSlotTypeGrantFavor.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustGreatPersonGuarantee.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerAllianceFavorMultiplier.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerAlwaysAllowCommemorationQuestCount.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerAutoThemedBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanChop.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanPolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBidCostModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBuffUnitProductionYield.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBuildingFavor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerCapital.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerAerodromeBuildingConstructed.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerArmyKilled.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerArtifactExtracted.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCityReligionConversion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCivicBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerContinentDiscovered.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCorpsKilled.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCultureBuildingConstructed.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCurrentCivic.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerCurrentTech.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerDistrictConstructed.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerGreatPersonEarned.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerIndustrialBuildingConstructed.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerNaturalWonderDiscovered.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerScienceBuildingConstructed.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerSpySuccessfulMission.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerTechBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerTradeRouteCompleted.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerUnitPromotionEarned.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerExtraFavorPerTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerFavorRefundForSuccessfulResolution.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerGovernorPoints.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerGreatPersonFavorModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerOtherGovernmentIntolerance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerPolicyFavor.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerPostCombatLoyalty.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerPostPillageLoyalty.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerPreventHarvestResource.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSendInfluenceTokenFavorByBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSendTradeRouteFavorByBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSkipFreeCityStepModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerSpyBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSuzerainFavorByBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSuzerainFavorMultiplier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerTerrainWorkImpassableModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerTokenOnFirstMeeting.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerTokenOnTradeRouteStarted.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerTradeRouteByBonusTypeModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerTradeRouteReligiousPressure.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerValidBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustRandomEventNoUnitDamage.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttackWholeGame.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitIgnoreStrategicResourceLevied.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerCultureSharingWithAlly.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerEnvoyPointsPerAllyTributary.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerYieldIncomeFromAllyReligion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerReligiousPressure.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerResearchAgreement.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerScienceForAllyTechs.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayerTourismSharingWithAlly.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantAllTechnologyBoostByEra.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantInfluenceToken.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPlayerSpecificTechnology.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantRandomCivicBoostByEra.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantRandomTechnologyBoostByEra.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantSpy.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerDistrictCreateUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerDistrictCreateYield.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_PlayerUnitBuildDisabled.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_ReplaceGovernmentSlotType.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.parts/HeroesManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.parts/Instance.auto.inl"
#endif
#include "au/GameEffects/Effects/PlayerModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ccc70
bool AddSequesteredCarbon::Apply(GameEffects::PlayerReference object) {
    GameCore::Game::Climate::Manager::Edit().SequesterCarbon(object->GetID(), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cddb0
bool AdjustAutoThemedBuildingsWithXSlots::Apply(GameEffects::PlayerReference object) {
    if (m_bIsWonder) object->EditCulture().ChangeAutoThemedWondersWithXSlots(m_Amount);
    else object->EditCulture().ChangeAutoThemedBuildingsWithXSlots(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cddf0
bool AdjustAutoThemedBuildingsWithXSlots::Remove(GameEffects::PlayerReference object) {
    if (m_bIsWonder) object->EditCulture().ChangeAutoThemedWondersWithXSlots(-m_Amount);
    else object->EditCulture().ChangeAutoThemedBuildingsWithXSlots(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cdef0
bool AdjustBannedDiplomaticActions::Apply(GameEffects::PlayerReference object) {
    const bool banned = m_Banned;
    auto& diplomacy = object->EditDiplomacy();
    if (banned) diplomacy.ChangeBannedDiploActions(m_DiploAction, 1);
    else diplomacy.ChangeBannedDiploActions(m_DiploAction, -1);
    return true;
}

// Linux XP2 RVA 0x23cdf30
bool AdjustBannedDiplomaticActions::Remove(GameEffects::PlayerReference object) {
    const bool banned = m_Banned;
    auto& diplomacy = object->EditDiplomacy();
    if (banned) diplomacy.ChangeBannedDiploActions(m_DiploAction, -1);
    else diplomacy.ChangeBannedDiploActions(m_DiploAction, 1);
    return true;
}

// Linux XP2 RVA 0x23d0150
bool AdjustDistrictPrereq::Apply(GameEffects::PlayerReference object) {
    if (m_eCivic != GameCore::CivicTypes(-1)) object->EditDistricts().SetDistrictUnlockCivic(m_eDistrict, m_eCivic);
    if (m_eTech != GameCore::TechTypes(-1)) object->EditDistricts().SetDistrictUnlockTech(m_eDistrict, m_eTech);
    return true;
}

// Linux XP2 RVA 0x234b2a0
bool AdjustDuplicateFirstInfluenceToken::Apply(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeDuplicateFirstTokens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b2e0
bool AdjustDuplicateFirstInfluenceToken::Remove(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeDuplicateFirstTokens(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c240
bool AdjustFeaturePrereq::Apply(GameEffects::PlayerReference object) {
    if (m_eCivic != GameCore::CivicTypes(-1)) object->EditCulture().SetFeatureModifiedUnlock(m_eFeature, m_eCivic);
    return true;
}

// Linux XP2 RVA 0x234ca40
bool AdjustGainsAllFollowerBeliefs::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetGainsAllFollowerBeliefs(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x234ce00
bool AdjustGoldDispersal::Apply(GameEffects::PlayerReference object) {
    if (m_improvement != GameCore::ImprovementTypes(-1))
        object->EditTreasury().ChangeGoldDispersalForImprovement(m_improvement, GameCore::FixedPoint(m_amount));
    return true;
}

// Linux XP2 RVA 0x234ce50
bool AdjustGoldDispersal::Remove(GameEffects::PlayerReference object) {
    if (m_improvement != GameCore::ImprovementTypes(-1))
        object->EditTreasury().ChangeGoldDispersalForImprovement(m_improvement, GameCore::FixedPoint(-m_amount));
    return true;
}

// Linux XP2 RVA 0x234cf30
bool AdjustGovernmentSlotType::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetModifiedPolicySlot(m_GovernmentSlotType, true);
    return true;
}

// Linux XP2 RVA 0x234cf50
bool AdjustGovernmentSlotType::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().RemoveModifiedPolicySlot(m_GovernmentSlotType, true);
    return true;
}

// Linux XP2 RVA 0x23d09d0
bool AdjustGovernmentSlotTypeGrantFavor::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeFavorFromGovernmentSlots(m_Amount, m_GovernmentSlotType);
    return true;
}

// Linux XP2 RVA 0x23d0a00
bool AdjustGovernmentSlotTypeGrantFavor::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeFavorFromGovernmentSlots(-m_Amount, m_GovernmentSlotType);
    return true;
}

// Linux XP2 RVA 0x234d040
bool AdjustGreatPersonGuarantee::Apply(GameEffects::PlayerReference object) {
    GameCore::Game::GreatPeople::Edit().AddGuarantee(object->GetID(), m_GreatPersonClass, m_Era);
    return true;
}

// Linux XP2 RVA 0x23d2640
bool AdjustPlayerAllianceFavorMultiplier::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeAllianceFavorMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2670
bool AdjustPlayerAllianceFavorMultiplier::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeAllianceFavorMultiplier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a5b10
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerAlwaysAllowedCommemorationQuestCount(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a5b50
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerAlwaysAllowedCommemorationQuestCount(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d2ab0
bool AdjustPlayerBanPolicy::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetPolicyBanned(m_ePolicy, true);
    return true;
}

// Linux XP2 RVA 0x23d2ad0
bool AdjustPlayerBanPolicy::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetPolicyBanned(m_ePolicy, false);
    return true;
}

// Linux XP2 RVA 0x23d2da0
bool AdjustPlayerBidCostModifier::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeBidCostModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2dd0
bool AdjustPlayerBidCostModifier::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeBidCostModifier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2f80
bool AdjustPlayerBuffUnitProductionYield::Apply(GameEffects::PlayerReference object) {
    auto& units = object->EditUnits();
    units.SetFavoredProductionYield(m_eProductionYield);
    units.ChangeFavoredProductionYieldModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2fc0
bool AdjustPlayerBuffUnitProductionYield::Remove(GameEffects::PlayerReference object) {
    auto& units = object->EditUnits();
    units.SetFavoredProductionYield(GameCore::YieldTypes(-1));
    units.ChangeFavoredProductionYieldModifier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d30f0
bool AdjustPlayerBuildingFavor::Apply(GameEffects::PlayerReference object) {
    const int current = object->GetCulture().GetFavorPerTurnFromBuilding(m_eBuilding);
    object->EditCulture().SetFavorPerTurnFromBuilding(m_eBuilding, current + m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d3130
bool AdjustPlayerBuildingFavor::Remove(GameEffects::PlayerReference object) {
    const int current = object->GetCulture().GetFavorPerTurnFromBuilding(m_eBuilding);
    object->EditCulture().SetFavorPerTurnFromBuilding(m_eBuilding, current - m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d3250
bool AdjustPlayerCapital::Apply(GameEffects::PlayerReference object) {
    if (m_MoveCapitalDistrict != GameCore::DistrictTypes(-1)) object->SetMoveCapitalDistrict(m_MoveCapitalDistrict);
    if (m_MoveCapitalProject != GameCore::ProjectTypes(-1)) object->SetMoveCapitalProject(m_MoveCapitalProject);
    return true;
}

// Linux XP2 RVA 0x23d3290
bool AdjustPlayerCapital::Remove(GameEffects::PlayerReference object) {
    if (m_MoveCapitalDistrict != GameCore::DistrictTypes(-1)) object->SetMoveCapitalDistrict(GameCore::DistrictTypes(-1));
    if (m_MoveCapitalProject != GameCore::ProjectTypes(-1)) object->SetMoveCapitalProject(GameCore::ProjectTypes(-1));
    return true;
}

// Linux XP2 RVA 0x23a5ec0
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerAerodromeBuildingConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a5f00
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerAerodromeBuildingConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a5ff0
bool AdjustPlayerEraScorePerArmyKilled::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerArmyKilled(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6030
bool AdjustPlayerEraScorePerArmyKilled::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerArmyKilled(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6120
bool AdjustPlayerEraScorePerArtifactExtracted::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerArtifactExtracted(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6160
bool AdjustPlayerEraScorePerArtifactExtracted::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerArtifactExtracted(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6250
bool AdjustPlayerEraScorePerCityReligionConversion::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCityReligionConversion(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6290
bool AdjustPlayerEraScorePerCityReligionConversion::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCityReligionConversion(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6380
bool AdjustPlayerEraScorePerCivicBoost::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCivicBoost(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a63c0
bool AdjustPlayerEraScorePerCivicBoost::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCivicBoost(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a64b0
bool AdjustPlayerEraScorePerContinentDiscovered::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerContinentDiscovered(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a64f0
bool AdjustPlayerEraScorePerContinentDiscovered::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerContinentDiscovered(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a65e0
bool AdjustPlayerEraScorePerCorpsKilled::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCorpsKilled(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6620
bool AdjustPlayerEraScorePerCorpsKilled::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCorpsKilled(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6710
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCultureBuildingConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6750
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCultureBuildingConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6840
bool AdjustPlayerEraScorePerCurrentCivic::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCurrentCivic(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6880
bool AdjustPlayerEraScorePerCurrentCivic::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCurrentCivic(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6970
bool AdjustPlayerEraScorePerCurrentTech::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCurrentTech(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a69b0
bool AdjustPlayerEraScorePerCurrentTech::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerCurrentTech(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6aa0
bool AdjustPlayerEraScorePerDistrictConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerDistrictConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6ae0
bool AdjustPlayerEraScorePerDistrictConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerDistrictConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6bd0
bool AdjustPlayerEraScorePerGreatPersonEarned::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerGreatPersonEarned(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6c10
bool AdjustPlayerEraScorePerGreatPersonEarned::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerGreatPersonEarned(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6d00
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerIndustrialBuildingConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6d40
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerIndustrialBuildingConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6e30
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNaturalWonderDiscovered(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6e70
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNaturalWonderDiscovered(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d3680
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d36c0
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6f60
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6fa0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7090
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerScienceBuildingConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a70d0
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerScienceBuildingConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a71c0
bool AdjustPlayerEraScorePerSpySuccessfulMission::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerSpySuccessfulMission(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7200
bool AdjustPlayerEraScorePerSpySuccessfulMission::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerSpySuccessfulMission(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a72f0
bool AdjustPlayerEraScorePerTechBoost::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerTechBoost(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7330
bool AdjustPlayerEraScorePerTechBoost::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerTechBoost(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7420
bool AdjustPlayerEraScorePerTradeRouteCompleted::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerTradeRouteCompleted(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7460
bool AdjustPlayerEraScorePerTradeRouteCompleted::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerTradeRouteCompleted(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7550
bool AdjustPlayerEraScorePerUnitPromotionEarned::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerUnitPromotionEarned(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a7590
bool AdjustPlayerEraScorePerUnitPromotionEarned::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerUnitPromotionEarned(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d37b0
bool AdjustPlayerExtraFavorPerTurn::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeExtraFavorPerTurn(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d37e0
bool AdjustPlayerExtraFavorPerTurn::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeExtraFavorPerTurn(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d39c0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeResolutionEffectRefundPercent(m_eResolution, m_iWhichEffect, m_iPercent);
    return true;
}

// Linux XP2 RVA 0x23d39f0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeResolutionEffectRefundPercent(m_eResolution, m_iWhichEffect, -m_iPercent);
    return true;
}

// Linux XP2 RVA 0x23a7760
bool AdjustPlayerGovernorPoints::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Governors::Edit(object).ChangeGovernorPoints(m_iGovernorPointDelta);
    return true;
}

// Linux XP2 RVA 0x23a7780
bool AdjustPlayerGovernorPoints::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Governors::Edit(object).ChangeGovernorPoints(-m_iGovernorPointDelta);
    return true;
}

// Linux XP2 RVA 0x23d3bf0
bool AdjustPlayerGreatPersonFavorModifier::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangGreatPersonFavorModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d3c20
bool AdjustPlayerGreatPersonFavorModifier::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangGreatPersonFavorModifier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234f760
bool AdjustPlayerOtherGovernmentIntolerance::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeOtherGovernmentIntoleranceMultiplier(m_iOtherGovernmentIntoleranceMod1);
    object->EditCulture().ChangeOtherGovernmentIntoleranceModifier(m_iOtherGovernmentIntoleranceMod2);
    return true;
}

// Linux XP2 RVA 0x234f7a0
bool AdjustPlayerOtherGovernmentIntolerance::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeOtherGovernmentIntoleranceMultiplier(-m_iOtherGovernmentIntoleranceMod1);
    object->EditCulture().ChangeOtherGovernmentIntoleranceModifier(-m_iOtherGovernmentIntoleranceMod2);
    return true;
}

// Linux XP2 RVA 0x23d40b0
bool AdjustPlayerPolicyFavor::Apply(GameEffects::PlayerReference object) {
    const int current = object->GetCulture().GetFavorPerTurnFromPolicy(m_ePolicy);
    object->EditCulture().SetFavorPerTurnFromPolicy(m_ePolicy, current + m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d40f0
bool AdjustPlayerPolicyFavor::Remove(GameEffects::PlayerReference object) {
    const int current = object->GetCulture().GetFavorPerTurnFromPolicy(m_ePolicy);
    object->EditCulture().SetFavorPerTurnFromPolicy(m_ePolicy, current - m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23a7c80
bool AdjustPlayerPostCombatLoyalty::Apply(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostCombatLocalLoyalty(m_iDelta);
    else object->EditCulturalIdentity().ChangePostCombatForeignLoyalty(m_iDelta);
    object->EditCulturalIdentity().ChangeAdditionalGoldenAgePostCombatLoyalty(m_iAdditionalGoldenAge);
    return true;
}

// Linux XP2 RVA 0x23a7cd0
bool AdjustPlayerPostCombatLoyalty::Remove(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostCombatLocalLoyalty(-m_iDelta);
    else object->EditCulturalIdentity().ChangePostCombatForeignLoyalty(-m_iDelta);
    object->EditCulturalIdentity().ChangeAdditionalGoldenAgePostCombatLoyalty(-m_iAdditionalGoldenAge);
    return true;
}

// Linux XP2 RVA 0x23a7e80
bool AdjustPlayerPostPillageLoyalty::Apply(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostPillageLocalLoyalty(m_iDelta);
    else object->EditCulturalIdentity().ChangePostPillageForeignLoyalty(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23a7ec0
bool AdjustPlayerPostPillageLoyalty::Remove(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostPillageLocalLoyalty(-m_iDelta);
    else object->EditCulturalIdentity().ChangePostPillageForeignLoyalty(-m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23d41c0
bool AdjustPlayerPreventHarvestResource::Apply(GameEffects::PlayerReference object) {
    const bool enable = m_bEnable;
    auto& resources = object->EditResources();
    if (enable) resources.ChangePreventHarvestResource(1);
    else resources.ChangePreventHarvestResource(-1);
    return true;
}

// Linux XP2 RVA 0x23d41f0
bool AdjustPlayerPreventHarvestResource::Remove(GameEffects::PlayerReference object) {
    const bool enable = m_bEnable;
    auto& resources = object->EditResources();
    if (enable) resources.ChangePreventHarvestResource(-1);
    else resources.ChangePreventHarvestResource(1);
    return true;
}

// Linux XP2 RVA 0x23d4e70
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendInfluenceTokenFavorByBonusType(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d4ea0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendInfluenceTokenFavorByBonusType(m_eMinorCivType, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d4fc0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendTradeRouteFavorByBonusType(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d4ff0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendTradeRouteFavorByBonusType(m_eMinorCivType, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d50b0
bool AdjustPlayerSkipFreeCityStepModifier::Apply(GameEffects::PlayerReference object) {
    const bool skip = m_Skip;
    auto& identity = object->EditCulturalIdentity();
    if (skip) identity.ChangeGetSkipFreeCityStep(1);
    else identity.ChangeGetSkipFreeCityStep(-1);
    return true;
}

// Linux XP2 RVA 0x23d50e0
bool AdjustPlayerSkipFreeCityStepModifier::Remove(GameEffects::PlayerReference object) {
    const bool skip = m_Skip;
    auto& identity = object->EditCulturalIdentity();
    if (skip) identity.ChangeGetSkipFreeCityStep(-1);
    else identity.ChangeGetSkipFreeCityStep(1);
    return true;
}

// Linux XP2 RVA 0x2350120
bool AdjustPlayerSpyBonus::Apply(GameEffects::PlayerReference object) {
    if (m_bOffense) object->EditEspionage().ChangeGlobalOffenseBonus(m_iAmount);
    else object->EditEspionage().ChangeGlobalDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2350160
bool AdjustPlayerSpyBonus::Remove(GameEffects::PlayerReference object) {
    if (m_bOffense) object->EditEspionage().ChangeGlobalOffenseBonus(-m_iAmount);
    else object->EditEspionage().ChangeGlobalDefenseBonus(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d5270
bool AdjustPlayerSuzerainFavorByBonusType::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSuzerainFavorByBonusType(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d52a0
bool AdjustPlayerSuzerainFavorByBonusType::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSuzerainFavorByBonusType(m_eMinorCivType, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d5380
bool AdjustPlayerSuzerainFavorMultiplier::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSuzerainFavorMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d53b0
bool AdjustPlayerSuzerainFavorMultiplier::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSuzerainFavorMultiplier(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d54b0
bool AdjustPlayerTerrainWorkImpassableModifier::Apply(GameEffects::PlayerReference object) {
    const auto valid = m_bValid;
    if (valid) object->ChangeTerrainWorkImpassable(1, m_eTerrain);
    else object->ChangeTerrainWorkImpassable(-1, m_eTerrain);
    return true;
}

// Linux XP2 RVA 0x23d54e0
bool AdjustPlayerTerrainWorkImpassableModifier::Remove(GameEffects::PlayerReference object) {
    const auto valid = m_bValid;
    if (valid) object->ChangeTerrainWorkImpassable(-1, m_eTerrain);
    else object->ChangeTerrainWorkImpassable(1, m_eTerrain);
    return true;
}

// Linux XP2 RVA 0x2350b50
bool AdjustPlayerTokenOnFirstMeeting::Apply(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeTokensOnFirstToMeet(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350b90
bool AdjustPlayerTokenOnFirstMeeting::Remove(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeTokensOnFirstToMeet(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350c70
bool AdjustPlayerTokenOnTradeRouteStarted::Apply(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeTokensOnTradeRouteStarted(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350cb0
bool AdjustPlayerTokenOnTradeRouteStarted::Remove(GameEffects::PlayerReference object) {
    if (!object->GetInfluence().CanGiveInfluence()) return false;
    object->EditInfluence().ChangeTokensOnTradeRouteStarted(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d5730
bool AdjustPlayerTradeRouteByBonusTypeModifier::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendTradeRouteByBonusTypeModifier(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d5760
bool AdjustPlayerTradeRouteByBonusTypeModifier::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Congress::Edit(object->GetID()).ChangeSendTradeRouteByBonusTypeModifier(m_eMinorCivType, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d58a0
bool AdjustPlayerTradeRouteReligiousPressure::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination) object->EditReligion().ChangeSpreadTradeRoutePressureDestinationModifier(m_Amount);
    if (b_AffectsOrigin) object->EditReligion().ChangeSpreadTradeRoutePressureOriginModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d58f0
bool AdjustPlayerTradeRouteReligiousPressure::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditReligion().ChangeSpreadTradeRoutePressureDestinationModifier(-m_Amount);
    if (b_AffectsOrigin)
        object->EditReligion().ChangeSpreadTradeRoutePressureOriginModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2352110
bool AdjustPlayerValidBuilding::Apply(GameEffects::PlayerReference object) {
    object->EditCities().AddBuildingReplacementOverride(m_BuildingToReplace, m_Building);
    return true;
}

// Linux XP2 RVA 0x2352130
bool AdjustPlayerValidBuilding::Remove(GameEffects::PlayerReference object) {
    object->EditCities().RemoveBuildingReplacementOverride(m_BuildingToReplace, m_Building);
    return true;
}

// Linux XP2 RVA 0x23d6490
bool AdjustRandomEventNoUnitDamage::Apply(GameEffects::PlayerReference object) {
    const bool noDamage = m_NoDamage;
    const auto event = m_Event;
    if (noDamage) object->ChangeRandomEventNoUnitDamage(1, event);
    else object->ChangeRandomEventNoUnitDamage(-1, event);
    return true;
}

// Linux XP2 RVA 0x23d64c0
bool AdjustRandomEventNoUnitDamage::Remove(GameEffects::PlayerReference object) {
    const bool noDamage = m_NoDamage;
    const auto event = m_Event;
    if (noDamage) object->ChangeRandomEventNoUnitDamage(-1, event);
    else object->ChangeRandomEventNoUnitDamage(1, event);
    return true;
}

// Linux XP2 RVA 0x23d7c40
bool AdjustUnitEnableWallAttackWholeGame::Apply(GameEffects::PlayerReference object) {
    const bool enable = m_Enable;
    auto& units = object->EditUnits();
    if (enable) units.ChangeEnableWallAttackWholeGame(1);
    else units.ChangeEnableWallAttackWholeGame(-1);
    return true;
}

// Linux XP2 RVA 0x23d7c70
bool AdjustUnitEnableWallAttackWholeGame::Remove(GameEffects::PlayerReference object) {
    const bool enable = m_Enable;
    auto& units = object->EditUnits();
    if (enable) units.ChangeEnableWallAttackWholeGame(-1);
    else units.ChangeEnableWallAttackWholeGame(1);
    return true;
}

// Linux XP2 RVA 0x23d8090
bool AdjustUnitIgnoreStrategicResourceLevied::Apply(GameEffects::PlayerReference object) {
    const bool ignore = m_Ignore;
    if (ignore == true) object->ChangeIgnoreStrategicResourceLevied(1);
    else object->ChangeIgnoreStrategicResourceLevied(-1);
    return true;
}

// Linux XP2 RVA 0x23d80c0
bool AdjustUnitIgnoreStrategicResourceLevied::Remove(GameEffects::PlayerReference object) {
    const bool ignore = m_Ignore;
    if (ignore == true) object->ChangeIgnoreStrategicResourceLevied(-1);
    else object->ChangeIgnoreStrategicResourceLevied(1);
    return true;
}

// Linux XP2 RVA 0x23aa2d0
bool AlliancePlayerCultureSharingWithAlly::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceCultureMultiplier(m_Amount);
    playerb->EditDiplomacy().SetAllianceCultureMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa310
bool AlliancePlayerCultureSharingWithAlly::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceCultureMultiplier(0);
    playerb->EditDiplomacy().SetAllianceCultureMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x23aa440
bool AlliancePlayerEnvoyPointsPerAllyTributary::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceEnvoysIncrease(m_Amount);
    playerb->EditDiplomacy().SetAllianceEnvoysIncrease(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa480
bool AlliancePlayerEnvoyPointsPerAllyTributary::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceEnvoysIncrease(0);
    playerb->EditDiplomacy().SetAllianceEnvoysIncrease(0);
    return true;
}

// Linux XP2 RVA 0x23aab80
bool AlliancePlayerFaithIncomeFromAllyReligion::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceFaithFromCitizens(m_Amount);
    playerb->EditDiplomacy().SetAllianceFaithFromCitizens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aabc0
bool AlliancePlayerFaithIncomeFromAllyReligion::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceFaithFromCitizens(0);
    playerb->EditDiplomacy().SetAllianceFaithFromCitizens(0);
    return true;
}

// Linux XP2 RVA 0x23aa5b0
bool AlliancePlayerReligiousPressure::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceReligiousPressureIncrease(m_Amount);
    playerb->EditDiplomacy().SetAllianceReligiousPressureIncrease(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa5f0
bool AlliancePlayerReligiousPressure::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceReligiousPressureIncrease(0);
    playerb->EditDiplomacy().SetAllianceReligiousPressureIncrease(0);
    return true;
}

// Linux XP2 RVA 0x23aa730
bool AlliancePlayerResearchAgreement::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceResearchTurns(m_Amount);
    playerb->EditDiplomacy().SetAllianceResearchTurns(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa770
bool AlliancePlayerResearchAgreement::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceResearchTurns(0);
    playerb->EditDiplomacy().SetAllianceResearchTurns(0);
    return true;
}

// Linux XP2 RVA 0x23aa8a0
bool AlliancePlayerScienceForAllyTechs::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceScienceMultiplier(m_Amount);
    playerb->EditDiplomacy().SetAllianceScienceMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa8e0
bool AlliancePlayerScienceForAllyTechs::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceScienceMultiplier(0);
    playerb->EditDiplomacy().SetAllianceScienceMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x23aaa10
bool AlliancePlayerTourismSharingWithAlly::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceTourismMultiplier(m_Amount);
    playerb->EditDiplomacy().SetAllianceTourismMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aaa50
bool AlliancePlayerTourismSharingWithAlly::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    playera->EditDiplomacy().SetAllianceTourismMultiplier(0);
    playerb->EditDiplomacy().SetAllianceTourismMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x2369b90
bool GrantAllTechnologyBoostByEra::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().GrantAllBoostsByEra(m_StartEra, m_EndEra);
    return false;
}

// Linux XP2 RVA 0x236bad0
bool GrantInfluenceToken::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeTokensToGive(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236cac0
bool GrantRandomCivicBoostByEra::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().GrantRandomBoostsByEra(m_Amount, m_StartEra, m_EndEra);
    return false;
}

// Linux XP2 RVA 0x236cdc0
bool GrantRandomTechnologyBoostByEra::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().GrantRandomBoostsByEra(m_Amount, m_StartEra, m_EndEra);
    return false;
}

// Linux XP2 RVA 0x236d230
bool GrantSpy::Apply(GameEffects::PlayerReference object) {
    if (object->IsMajor()) object->EditEspionage().ChangeSpyCapacity(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2370ad0
bool PlayerDistrictCreateUnit::Apply(GameEffects::PlayerReference object) {
    m_UnitType = object->GetUnits().GetBuildUnit(m_UnitType);
    if (m_UnitType != GameCore::UnitTypes(-1)) object->EditDistricts().AddDistrictCreateUnit(m_DistrictType, m_UnitType);
    return false;
}

// Linux XP2 RVA 0x2370b20
bool PlayerDistrictCreateUnit::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().RemoveDistrictCreateUnit(m_DistrictType);
    return false;
}

// Linux XP2 RVA 0x2370d60
bool PlayerDistrictCreateYield::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().AddDistrictCreateYield(m_Yield, m_DistrictType, m_Amount,
        m_YieldBasedOnAppeal, m_MustReplaceImprovement, m_ImprovementType);
    return false;
}

// Linux XP2 RVA 0x2370da0
bool PlayerDistrictCreateYield::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().RemoveDistrictCreateYield(m_Yield, m_DistrictType);
    return false;
}

// Linux XP2 RVA 0x23aed40
bool PlayerUnitBuildDisabled::Apply(GameEffects::PlayerReference object) {
    if (m_UnitType != GameCore::UnitTypes(-1)) object->EditUnits().SetBuildDisabled(m_UnitType, true);
    return true;
}

// Linux XP2 RVA 0x23aed70
bool PlayerUnitBuildDisabled::Remove(GameEffects::PlayerReference object) {
    if (m_UnitType != GameCore::UnitTypes(-1)) object->EditUnits().SetBuildDisabled(m_UnitType, false);
    return true;
}

// Linux XP2 RVA 0x2343d10
bool AddDiploVisibility::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDynamicVisibility(m_iAmount, m_eSource, m_eSourceType);
    object->EditDiplomacy().RecheckVisibilityOnAll();
    return true;
}

// Linux XP2 RVA 0x23a42e0
bool AdjustCorpsArmyModifiedStrength::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().SetModifiedArmyCorpsStrength(m_eDomain == GameCore::DomainTypes::DOMAIN_LAND, m_bCorps, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a4310
bool AdjustCorpsArmyModifiedStrength::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().SetModifiedArmyCorpsStrength(m_eDomain == GameCore::DomainTypes::DOMAIN_LAND, m_bCorps, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2349d20
bool AdjustCorpsArmyPrereq::Apply(GameEffects::PlayerReference object) {
    if (m_eCivic != GameCore::CivicTypes(-1))
        object->EditUnits().SetCorpsArmyUnlockCivic(m_eDomain == GameCore::DomainTypes::DOMAIN_LAND, m_bCorps, m_eCivic);
    if (m_eTech != GameCore::TechTypes(-1))
        object->EditUnits().SetCorpsArmyUnlockTech(m_eDomain == GameCore::DomainTypes::DOMAIN_LAND, m_bCorps, m_eTech);
    return true;
}

// Linux XP2 RVA 0x23a4690
bool AdjustDisableHealing::Apply(GameEffects::PlayerReference object) {
    if (m_bForeign) object->EditUnits().SetNoForeignHeal(m_bDisable);
    else object->EditUnits().SetNoNeutralHeal(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a46d0
bool AdjustDisableHealing::Remove(GameEffects::PlayerReference object) {
    if (m_bForeign) object->EditUnits().SetNoForeignHeal(!m_bDisable);
    else object->EditUnits().SetNoNeutralHeal(!m_bDisable);
    return true;
}

// Linux XP2 RVA 0x234c3a0
bool AdjustFlatBonus::Apply(GameEffects::PlayerReference object) {
    GameCore::Player::Bonuses::Edit(object).ChangeFlatBonus(m_eBonus, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234c3c0
bool AdjustFlatBonus::Remove(GameEffects::PlayerReference object) {
    GameCore::Player::Bonuses::Edit(object).ChangeFlatBonus(m_eBonus, -m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234c580
bool AdjustForbidLandRoute::Apply(GameEffects::PlayerReference object) {
    if (m_Domestic) object->EditTrade().AddForbidLandRouteDomestic();
    else object->EditTrade().AddForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5b0
bool AdjustForbidLandRoute::Remove(GameEffects::PlayerReference object) {
    if (m_Domestic) object->EditTrade().RemoveForbidLandRouteDomestic();
    else object->EditTrade().RemoveForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234e210
bool AdjustPlayerAutoThemedBuilding::Apply(GameEffects::PlayerReference object) {
    m_eBuilding = object->GetCities().GetBuildBuilding(m_eBuilding);
    if (m_eBuilding != GameCore::BuildingTypes(-1)) object->EditCulture().SetAutoThemedBuilding(m_eBuilding);
    return true;
}

// Linux XP2 RVA 0x23d27b0
bool AdjustPlayerBanChop::Apply(GameEffects::PlayerReference object) {
    object->AddChopFeatureBehavior(m_eFeature, true, GameCore::YieldTypes::NO_YIELD, 0);
    return true;
}

// Linux XP2 RVA 0x23d27d0
bool AdjustPlayerBanChop::Remove(GameEffects::PlayerReference object) {
    object->RemoveChopFeatureBehavior(m_eFeature, true, GameCore::YieldTypes::NO_YIELD);
    return true;
}

// Linux XP2 RVA 0x236c280
bool GrantPlayerSpecificTechnology::Apply(GameEffects::PlayerReference object) {
    if (!object->GetTechs().HasTech(m_TechType)) object->EditTechs().SetTech(m_TechType, true);
    return false;
}

// Linux XP2 RVA 0x23aeef0
bool ReplaceGovernmentSlotType::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetReplacedPolicySlot(m_eReplacedGovernmentSlotType, m_eAddedGovernmentSlotType, m_bReplacesAll);
    return true;
}

// Linux XP2 RVA 0x23aef20
bool ReplaceGovernmentSlotType::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().RemoveReplacedPolicySlot(m_eReplacedGovernmentSlotType, m_eAddedGovernmentSlotType);
    return true;
}

} // namespace GameEffects::Effects
