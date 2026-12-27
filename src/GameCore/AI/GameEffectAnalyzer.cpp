#include "GameCore/AI/GameCollectionAnalysis.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/GameEffectAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7d60
bool GameEffectAnalyzer::InitializeModifierAnalysis(
    const GameEffects::ModifierDefinitionReference& mod,
    GameCore::AI::ModifierAnalyzer& analyzer) {
    auto* game = GameCore::Context::Globals::GetGame();
    auto* gameEffects = game->GetGameEffects();
    GameEffects::CollectionTypeId collectionTypeId{};
    GameEffects::EffectTypeId effectTypeId{};
    if (gameEffects) {
        const auto& modifierSystem = gameEffects->GetModifierSystem();
        if (modifierSystem.GetDynamicModifierDetails(
                mod->GetTypeId(), collectionTypeId, effectTypeId)) {
            const auto& requirementSystem = gameEffects->GetRequirementSystem();
            using EffectAnalyzers = decltype(m_effectAnalyzers);
            auto& effectAnalyzers = static_cast<EffectAnalyzers::_Mybase&>(m_effectAnalyzers);
            const auto effectFcn = effectAnalyzers.find(effectTypeId);
            const auto effectEnd = effectAnalyzers.end();
            analyzer.EffectAnalyzer = effectFcn != effectEnd ? effectFcn->second : nullptr;

            using CollectionAnalyzers = decltype(m_collectionAnalyzers);
            auto& collectionAnalyzers =
                static_cast<CollectionAnalyzers::_Mybase&>(m_collectionAnalyzers);
            const auto collectionFcn = collectionAnalyzers.find(collectionTypeId);
            const auto collectionEnd = collectionAnalyzers.end();
            analyzer.CollectionAnalyzer = collectionFcn != collectionEnd
                ? collectionFcn->second : nullptr;

            auto subjectRequirementSet =
                requirementSystem.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId());
            if (subjectRequirementSet) {
                auto requirementSetHash =
                    GameCore::Utilities::MakeHash(subjectRequirementSet->GetId().c_str());
                analyzer.SubjectRequirementHash = requirementSetHash;
                using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
                auto& requirementSetAnalyzers =
                    static_cast<RequirementSetAnalyzers::_Mybase&>(m_requirementSetAnalyzers);
                const auto reqSetFcn = requirementSetAnalyzers.find(requirementSetHash);
                if (reqSetFcn == requirementSetAnalyzers.end()) {
                    requirementSetAnalyzers.emplace(
                        requirementSetHash,
                        GameCore::AI::GameRequirementSetAnalyzer(
                            subjectRequirementSet, m_requirementAnalyzers));
                }
            }

            analyzer.ModifierId = mod->GetId();
            if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
                analyzer.EffectAnalyzerData =
                    analyzer.EffectAnalyzer->InitializeData(mod->GetArguments());
                if (analyzer.EffectAnalyzerData) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20e7f70
bool GameEffectAnalyzer::AnalyzeModifier(
    GameCore::AI::GameModifierAnalysis& analysis,
    const GameCore::AI::ModifierAnalyzer& analyzer,
    GameCore::AI::AiMapChanges& changes) {
    if (analysis.AnalysisDepth++ <= 2) {
        bool successfulAnalysis = false;
        if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
            analysis.ExpectedBonusValue = 0;
            analysis.ExpectedTurnsToMeet = 0;
            analyzer.CollectionAnalyzer->Reset(analysis);

            using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
            const auto& reqSetAnalyzers = static_cast<const RequirementSetAnalyzers::_Mybase&>(
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                    .m_requirementSetAnalyzers);
            int collectionCount = 0;
            const int MAX_SUBJECTS_FOR_EFFECT = 50;
            while (analyzer.CollectionAnalyzer->GetNext(analysis) &&
                   collectionCount++ <= MAX_SUBJECTS_FOR_EFFECT) {
                const auto reqSetAnalyzer = reqSetAnalyzers.find(analyzer.SubjectRequirementHash);
                const bool hasFoundMatch = reqSetAnalyzer != reqSetAnalyzers.end();
                if (!hasFoundMatch || reqSetAnalyzer->second.MeetsRequirements(analysis, changes)) {
                    analyzer.EffectAnalyzer->Analyze(analysis, analyzer.EffectAnalyzerData, changes);
                    successfulAnalysis = true;
                }
            }

            if (!successfulAnalysis) {
                analyzer.EffectAnalyzer->AnalyzeDefault(analysis, analyzer.EffectAnalyzerData);
            }
            analyzer.CollectionAnalyzer->ClearCollection(analysis);
            successfulAnalysis = true;
        }
        --analysis.AnalysisDepth;
        return successfulAnalysis;
    }
    return false;
}

} // namespace GameCore::AI

#include "GameCore/AI/AddReligiousBuildingEffect.hpp"
#include "GameCore/AI/AddReligiousBuildingMultEffect.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"
#include "GameCore/AI/AdjustAllianceEnvoysEffect.hpp"
#include "GameCore/AI/AdjustAlliancePlayerStrengthEffect.hpp"
#include "GameCore/AI/AdjustAllianceResearchAgreementEffect.hpp"
#include "GameCore/AI/AdjustAllianceScienceEffect.hpp"
#include "GameCore/AI/AdjustAllianceTourismEffect.hpp"
#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"
#include "GameCore/AI/AdjustBanCityProductionEffect.hpp"
#include "GameCore/AI/AdjustBanResourceEffect.hpp"
#include "GameCore/AI/AdjustBarbarianCombatEffect.hpp"
#include "MSVC2012.inl"

#include "GameCore/AI/AdjustBlockUnitEntryEffect.hpp"
#include "GameCore/AI/AdjustBuildingHousingEffect.hpp"
#include "GameCore/AI/AdjustBuildingProductionEffect.hpp"
#include "GameCore/AI/AdjustBuildingYieldEffect.hpp"
#include "GameCore/AI/AdjustBuildingYieldForDistrictEffect.hpp"
#include "GameCore/AI/AdjustBuildingYieldModifier.hpp"
#include "GameCore/AI/AdjustCityAirDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityAmenetiesEffect.hpp"
#include "GameCore/AI/AdjustCityAmenetiesGovEffect.hpp"
#include "GameCore/AI/AdjustCityAttacksEffect.hpp"
#include "GameCore/AI/AdjustCityBorderEffect.hpp"
#include "GameCore/AI/AdjustCityCombatBonusEffect.hpp"
#include "GameCore/AI/AdjustCityCorpsArmyProductionEffect.hpp"
#include "GameCore/AI/AdjustCityDistrictYieldEffect.hpp"
#include "GameCore/AI/AdjustCityEntertainmentEffect.hpp"
#include "GameCore/AI/AdjustCityEraTagUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustCityExtraAccumulationEffect.hpp"
#include "GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.hpp"
#include "GameCore/AI/AdjustCityFreePowerEffect.hpp"
#include "GameCore/AI/AdjustCityGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustCityGrowthEffect.hpp"
#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "GameCore/AI/AdjustCityInnerDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityOuterDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationYieldEffect.hpp"
#include "GameCore/AI/AdjustCityProductionBuilding.hpp"
#include "GameCore/AI/AdjustCityProductionDistrict.hpp"
#include "GameCore/AI/AdjustCityProductionUnit.hpp"
#include "GameCore/AI/AdjustCityPropertyEffect.hpp"
#include "GameCore/AI/AdjustCityRangeStrikeEffect.hpp"
#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"
#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"
#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"
#include "GameCore/AI/AdjustCitySpyYieldEffect.hpp"
#include "GameCore/AI/AdjustCityTourismEffect.hpp"
#include "GameCore/AI/AdjustCityTourismImprovementsEffect.hpp"
#include "GameCore/AI/AdjustCityTourismInEraEffect.hpp"
#include "GameCore/AI/AdjustCityTourismPerFeatureEffect.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestLuxuryInternational.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.hpp"
#include "GameCore/AI/AdjustCityUnitDomainProductionEffect.hpp"
#include "GameCore/AI/AdjustCityUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustCityYieldEffect.hpp"
#include "GameCore/AI/AdjustCityYieldModifierEffect.hpp"
#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "GameCore/AI/AdjustCivicBoostEffect.hpp"
#include "GameCore/AI/AdjustDiplomacyEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticBuildingFavorPerTurnEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.hpp"
#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"
#include "GameCore/AI/AdjustDistrictAmenityEffect.hpp"
#include "GameCore/AI/AdjustDistrictBaseYieldEffect.hpp"
#include "GameCore/AI/AdjustDistrictCreationEffect.hpp"
#include "GameCore/AI/AdjustDistrictFeaturesEffect.hpp"
#include "GameCore/AI/AdjustDistrictGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustDistrictHousingEffect.hpp"
#include "GameCore/AI/AdjustDistrictProductionEffect.hpp"
#include "GameCore/AI/AdjustDistrictPropertyEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldAppealEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldChangeEffect.hpp"
#include "GameCore/AI/AdjustDistrictYieldModifierEffect.hpp"
#include "GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.hpp"
#include "GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.hpp"
#include "GameCore/AI/AdjustEraScoreCivicBoostEffect.hpp"
#include "GameCore/AI/AdjustEraScoreTechBoostEffect.hpp"
#include "GameCore/AI/AdjustExtraUnitEffect.hpp"
#include "GameCore/AI/AdjustFaithDispersalEffect.hpp"
#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"
#include "GameCore/AI/AdjustGamePropertyEffect.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsAllPlayersEffect.hpp"
#include "GameCore/AI/AdjustGovernmentSlotsEffect.hpp"
#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPatronageEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsEffect.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsPercentEffect.hpp"
#include "GameCore/AI/AdjustGrievanceGenerationEffect.hpp"
#include "GameCore/AI/AdjustHappinessEffect.hpp"
#include "GameCore/AI/AdjustHealingFromDispersalEffect.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "GameCore/AI/AdjustImprovementAmenityEffect.hpp"
#include "GameCore/AI/AdjustImprovementHousingEffect.hpp"
#include "GameCore/AI/AdjustImprovementPropertyEffect.hpp"
#include "GameCore/AI/AdjustInfluencePointsPerTurnEffect.hpp"
#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "GameCore/AI/AdjustNoCapResourceEffect.hpp"
#include "GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"
#include "GameCore/AI/AdjustNumberStolenTechsEffect.hpp"
#include "GameCore/AI/AdjustOpenBordersInfluenceEffect.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"
#include "GameCore/AI/AdjustPillageImprovementModEffect.hpp"
#include "GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.hpp"
#include "GameCore/AI/AdjustPlayerDistrictPilliageModEffect.hpp"
#include "GameCore/AI/AdjustPlayerPropertyEffect.hpp"
#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"
#include "GameCore/AI/AdjustPlayerResourceStockpileCapEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteDomesticEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteFavorEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteForeignEffect.hpp"
#include "GameCore/AI/AdjustPlayerTradeRoutePlunderFavorEffect.hpp"
#include "GameCore/AI/AdjustPlayerValidBuildingEffect.hpp"
#include "GameCore/AI/AdjustPlayerWarWearinessModEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerToken.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryEffect.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.hpp"
#include "GameCore/AI/AdjustPlotYieldEffect.hpp"
#include "GameCore/AI/AdjustPolicyAmenityEffect.hpp"
#include "GameCore/AI/AdjustPolicyHousingEffect.hpp"
#include "GameCore/AI/AdjustProjectProductionEffect.hpp"
#include "GameCore/AI/AdjustPurchasePlotEffect.hpp"
#include "GameCore/AI/AdjustResourceAccumulationEffect.hpp"
#include "GameCore/AI/AdjustResourcePowerGovernorEffect.hpp"
#include "GameCore/AI/AdjustRiverDistrictEffect.hpp"
#include "GameCore/AI/AdjustRiverWonderEffect.hpp"
#include "GameCore/AI/AdjustScienceVictoryPointsEffect.hpp"
#include "GameCore/AI/AdjustSeeThroughEffect.hpp"
#include "GameCore/AI/AdjustSpaceRaceProductionEffect.hpp"
#include "GameCore/AI/AdjustSpyBonusEffect.hpp"
#include "GameCore/AI/AdjustTechBoostEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteCapacityEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteDestinationAllyEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteOriginAllyEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteTourismEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldOtherEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "GameCore/AI/AdjustUnitBypassWallEffect.hpp"
#include "GameCore/AI/AdjustUnitCannotAttackEffect.hpp"
#include "GameCore/AI/AdjustUnitChargesEffect.hpp"
#include "GameCore/AI/AdjustUnitExtraMovesEffect.hpp"
#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "GameCore/AI/AdjustUnitLoyaltyDamageEffect.hpp"
#include "GameCore/AI/AdjustUnitMaintenanceDiscount.hpp"
#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "GameCore/AI/AdjustUnitNoForeignSpreadEffect.hpp"
#include "GameCore/AI/AdjustUnitProductionEffect.hpp"
#include "GameCore/AI/AdjustUnitPropertyEffect.hpp"
#include "GameCore/AI/AdjustUnitPurchaseCostEffect.hpp"
#include "GameCore/AI/AdjustUnitRockBandTourismBomValuePeaceEffect.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "GameCore/AI/AdjustUnitSightEffect.hpp"
#include "GameCore/AI/AdjustUnitSpyOperationTimeEffect.hpp"
#include "GameCore/AI/AdjustUnitStrengthReductionEffect.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "GameCore/AI/AdjustWmdCountEffect.hpp"
#include "GameCore/AI/AdjustWonderFeaturesEffect.hpp"
#include "GameCore/AI/AllCapitalCitiesAnalyzer.hpp"
#include "GameCore/AI/AllCapitalDistrictsAnalyzer.hpp"
#include "GameCore/AI/AllCitiesAnalyzer.hpp"
#include "GameCore/AI/AllPlayersAnalyzer.hpp"
#include "GameCore/AI/AllUnitsAnalyzer.hpp"
#include "GameCore/AI/AllianceCitiesAnalyzer.hpp"
#include "GameCore/AI/AllianceCombatsAnalyzer.hpp"
#include "GameCore/AI/AlliancePlayersAnalyzer.hpp"
#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"
#include "GameCore/AI/AllianceTradeRoutesAnalyzer.hpp"
#include "GameCore/AI/AllianceTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/AllianceUnitsAnalyzer.hpp"
#include "GameCore/AI/AlwaysMetRequirement.hpp"
#include "GameCore/AI/AssignCityPropertyEffect.hpp"
#include "GameCore/AI/AssignDistrictPropertyEffect.hpp"
#include "GameCore/AI/AssignGamePropertyEffect.hpp"
#include "GameCore/AI/AssignPlayerPropertyEffect.hpp"
#include "GameCore/AI/AssignUnitPropertyEffect.hpp"
#include "GameCore/AI/AttachModifierEffect.hpp"
#include "GameCore/AI/CityDistrictProductionEffect.hpp"
#include "GameCore/AI/CityDistrictsAnalyzer.hpp"
#include "GameCore/AI/CityHasBuildingRequirement.hpp"
#include "GameCore/AI/CityHasDistrictRequirement.hpp"
#include "GameCore/AI/CityHasDistrictsRequirement.hpp"
#include "GameCore/AI/CityHasGarrisonRequirement.hpp"
#include "GameCore/AI/CityHasGoodDistrictRequirement.hpp"
#include "GameCore/AI/CityHasGovernorRequirement.hpp"
#include "GameCore/AI/CityHasPantheonRequirement.hpp"
#include "GameCore/AI/CityHasPopulationRequirement.hpp"
#include "GameCore/AI/CityHasReligionRequirement.hpp"
#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"
#include "GameCore/AI/CityPlotYieldAnalyzer.hpp"
#include "GameCore/AI/CityTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/CombatTypeMatchesRequirement.hpp"
#include "GameCore/AI/DeclaredFriendRequirement.hpp"
#include "GameCore/AI/DisableGrievanceDecayEffect.hpp"
#include "GameCore/AI/DistrictMatchesRequirement.hpp"
#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"
#include "GameCore/AI/ExploreMapEffect.hpp"
#include "GameCore/AI/FeatureAdjacencyEffect.hpp"
#include "GameCore/AI/GovernorCopyLuxuriesEffect.hpp"
#include "GameCore/AI/GovernorCopyStrategicsEffect.hpp"
#include "GameCore/AI/GovernorGrantEnvoysEffect.hpp"
#include "GameCore/AI/GovernorIncreaseEnvoysEffect.hpp"
#include "GameCore/AI/GrantAbilityEffect.hpp"
#include "GameCore/AI/GrantAllTechBoostByEra.hpp"
#include "GameCore/AI/GrantBuildingEffect.hpp"
#include "GameCore/AI/GrantCityYieldEffect.hpp"
#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"
#include "GameCore/AI/GrantFaithFromFeature.hpp"
#include "GameCore/AI/GrantFaithFromHarvest.hpp"
#include "GameCore/AI/GrantFreeResourceExtractionEffect.hpp"
#include "GameCore/AI/GrantFreeResourceVisibilityEffect.hpp"
#include "GameCore/AI/GrantGreatPersonEffect.hpp"
#include "GameCore/AI/GrantHeroEffect.hpp"
#include "GameCore/AI/GrantInfluenceTokenEffect.hpp"
#include "GameCore/AI/GrantInfluenceWonderEffect.hpp"
#include "GameCore/AI/GrantRandomCivicBoostEffect.hpp"
#include "GameCore/AI/GrantRandomTechBoostEffect.hpp"
#include "GameCore/AI/GrantSpyEffect.hpp"
#include "GameCore/AI/GrantUnitEffect.hpp"
#include "GameCore/AI/GrantYieldEffect.hpp"
#include "GameCore/AI/GrantYieldFromYieldRateEffect.hpp"
#include "GameCore/AI/HadFriendlyMeetingRequirement.hpp"
#include "GameCore/AI/HasDelegationRequirement.hpp"
#include "GameCore/AI/HasDenouncedRequirement.hpp"
#include "GameCore/AI/IsMetRequirement.hpp"
#include "GameCore/AI/IsNotMetRequirement.hpp"
#include "GameCore/AI/MajorMinorPlayersAnalyzer.hpp"
#include "GameCore/AI/MajorPlayersAnalyzer.hpp"
#include "GameCore/AI/MinorPlayersAnalyzer.hpp"
#include "GameCore/AI/MountainTunnelEffect.hpp"
#include "GameCore/AI/NearCultureBorderRequirement.hpp"
#include "GameCore/AI/NeverMetRequirement.hpp"
#include "GameCore/AI/OpponentIsBarbarianRequirement.hpp"
#include "GameCore/AI/OpponentIsDistrictRequirement.hpp"
#include "GameCore/AI/OpponentIsFortifiedRequirement.hpp"
#include "GameCore/AI/OpponentPromotionClassRequirement.hpp"
#include "GameCore/AI/OpponentUnitDomainRequirement.hpp"
#include "GameCore/AI/OpponentUnitTypeRequirement.hpp"
#include "GameCore/AI/OwnerAnalyzer.hpp"
#include "GameCore/AI/PlayerAtPeaceRequirement.hpp"
#include "GameCore/AI/PlayerAttackingRequirement.hpp"
#include "GameCore/AI/PlayerCapitalCityAnalyzer.hpp"
#include "GameCore/AI/PlayerCapitalDistrictsAnalyzer.hpp"
#include "GameCore/AI/PlayerCitiesAnalyzer.hpp"
#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"
#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"
#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"
#include "GameCore/AI/PlayerHasPantheonRequirement.hpp"
#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"
#include "GameCore/AI/PlayerIsBarbarianRequirement.hpp"
#include "GameCore/AI/PlayerIsMinorCivRequirement.hpp"
#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"
#include "GameCore/AI/PlayerPlotYieldsAnalyzer.hpp"
#include "GameCore/AI/PlayerSuzerainFavorMultiplierEffect.hpp"
#include "GameCore/AI/PlayerTokenForTradeRouteEffect.hpp"
#include "GameCore/AI/PlayerTourismEffect.hpp"
#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"
#include "GameCore/AI/PlayerUnitsAnalyzer.hpp"
#include "GameCore/AI/PlotAdjacentToCoastRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToLakeRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"
#include "GameCore/AI/PlotAppealBetween.hpp"
#include "GameCore/AI/PlotDistrictTagRequirement.hpp"
#include "GameCore/AI/PlotDistrictTypeRequirement.hpp"
#include "GameCore/AI/PlotFeatureRequirement.hpp"
#include "GameCore/AI/PlotHasDistrict.hpp"
#include "GameCore/AI/PlotHasImprovement.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"
#include "GameCore/AI/PlotImprovementTagRequirement.hpp"
#include "GameCore/AI/PlotImprovementTypeRequirement.hpp"
#include "GameCore/AI/PlotIsCoastRequirement.hpp"
#include "GameCore/AI/PlotIsHillsRequirement.hpp"
#include "GameCore/AI/PlotResourceClassRequirement.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"
#include "GameCore/AI/PlotResourceTypeRequirement.hpp"
#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"
#include "GameCore/AI/PlotTerrainMatchRequirement.hpp"
#include "GameCore/AI/RecommissionReactorEffect.hpp"
#include "GameCore/AI/SetIsMetRequirement.hpp"
#include "GameCore/AI/SinglePlotYieldsAnalyzer.hpp"
#include "GameCore/AI/TerrainAdjacencyEffect.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/UnitNearestCityAnalyzer.hpp"
#include "GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"
#include "GameCore/AI/UnitTagRequirement.hpp"
#include "GameCore/AI/UnitTypeRequirement.hpp"

namespace GameCore::AI {

AllCapitalCitiesAnalyzer AI_AllCapitalCities;
AllCapitalDistrictsAnalyzer AI_AllCapitalDistricts;
AllCitiesAnalyzer AI_AllCities;
AllPlayersAnalyzer AI_AllPlayers;
AllUnitsAnalyzer AI_AllUnits;
AllianceCitiesAnalyzer AI_AllianceCities;
AllianceCombatsAnalyzer AI_AllianceCombats;
AlliancePlayersAnalyzer AI_AlliancePlayers;
AllianceTrainedUnitsAnalyzer AI_AllianceTrainedUnits;
AllianceTradeRoutesAnalyzer AI_AllianceTradeRoutes;
AllianceUnitsAnalyzer AI_AllianceUnits;
CityDistrictsAnalyzer AI_CityDistricts;
CityPlotYieldAnalyzer AI_CityPlots;
CityTrainedUnitsAnalyzer AI_CityTrainedUnits;
MajorMinorPlayersAnalyzer AI_MajorMinorPlayers;
MajorPlayersAnalyzer AI_MajorPlayers;
MinorPlayersAnalyzer AI_MinorPlayers;
OwnerAnalyzer AI_Owner;
PlayerCapitalCityAnalyzer AI_PlayerCapitalCity;
PlayerCapitalDistrictsAnalyzer AI_PlayerCapitalDistricts;
PlayerCitiesAnalyzer AI_PlayerCities;
PlayerDistrictsAnalyzer AI_PlayerDistricts;
PlayerPlotYieldsAnalyzer AI_PlayerPlotYields;
PlayerUnitsAnalyzer AI_PlayerUnits;
SinglePlotYieldsAnalyzer AI_SinglePlotYields;
UnitCombatAnalyzer AI_UnitCombat;
UnitNearestCityAnalyzer AI_UnitNearestCity;

AddReligiousBuildingEffect AI_AddReligiousBuilding;
AddReligiousBuildingMultEffect AI_AddReligiousBuildingMult;
AddReligiousUnitEffect AI_AddReligiousUnit;
AdjustBarbarianCombatEffect AI_CombatAdjustment;
AdjustBuildingHousingEffect AI_BuildingHousing;
AdjustBuildingProductionEffect AI_BuildingProduction;
AdjustBuildingYieldEffect AI_BuildingYieldChange;
AdjustBuildingYieldModifier AI_BuildingYieldModifier;
AdjustBuildingYieldForDistrictEffect AI_BuildingYieldForDistrictModifier;
AdjustCityAirDefenseEffect AI_CityAirDefense;
AdjustCityAmenetiesEffect AI_CityAmeneties;
AdjustCityAmenetiesGovEffect AI_CityAmenetiesGov;
AdjustCityAttacksEffect AI_CityAttacks;
AdjustCityCombatBonusEffect AI_CityCombatBonus;
AdjustCityCorpsArmyProductionEffect AI_CityCorpsArmyProduction;
AdjustCityBorderEffect AI_BorderGrowth;
AdjustCityEntertainmentEffect AI_AdjustCityEntertainment;
AdjustCityExtraAccumulationEffect AI_AdjustCityExtraAccumulation;
AdjustCityExtraAmenityForLuxuryDiversityEffect AI_AdjustCityExtraAmenityForLuxuryDiversity;
AdjustCityFreePowerEffect AI_CityFreePower;
AdjustCityGreatPersonEffect AI_CityGreatPersonPoints;
AdjustCityDistrictYieldEffect AI_CityDistrictYield;
AdjustCityPopulationYieldEffect AI_CityPopulationYield;
AdjustCityPopulationGoldEffect AI_CityPopulationGold;
AdjustCityYieldPerTerrainClassEffect AI_CityYieldPerTerrianClass;
AdjustCivicBoostEffect AI_CivicBoost;
AdjustTechBoostEffect AI_TechBoost;
AdjustCityEraTagUnitProductionEffect AI_UnitTagEraProduction;
AdjustCityGrowthEffect AI_CityGrowth;
AdjustCityIgnoreStrategicsEffect AI_IgnoreStrategics;
AdjustCityInnerDefenseEffect AI_InnerDefenses;
AdjustCityOuterDefenseEffect AI_OuterDefenses;
AdjustCityPopulationEffect AI_CityPopulation;
AdjustCityProductionBuilding AI_CityProductionBuilding;
AdjustCityProductionDistrict AI_CityProductionDistrict;
AdjustCityProductionUnit AI_CityProductionUnit;
AdjustCityPropertyEffect AI_CityProperty;
AdjustCityRangeStrikeEffect AI_CityRangeStrike;
AdjustCityReligiousPressureEffect AI_CityReligiousPressure;
AdjustCitySiegeProtectionEffect AI_CitySiegeProtection;
AdjustCitySpyDefenseEffect AI_CitySpyDefense;
AdjustCityTourismEffect AI_CityTourism;
AdjustCityTourismImprovementsEffect AI_CityTourismImprovement;
AdjustCityTourismInEraEffect AI_CityTourismInEra;
AdjustCityTourismPerFeatureEffect AI_CityTourismPerFeature;
AdjustCityTradeYieldPerDestLuxuryInternational AI_CityTradeYieldPerDestLuxuryInternational;
AdjustCityTradeYieldPerDestStrategicInternational AI_CityTradeYieldPerDestStrategicInternational;
AdjustCityUnitProductionEffect AI_CityUnitProduction;
AdjustCityUnitDomainProductionEffect AI_CityUnitDomainProduction;
AdjustCityYieldEffect AI_CityYieldChange;
AdjustCityYieldModifierEffect AI_CityYieldModifier;
AdjustDiplomacyEffect AI_Diplomacy;
AdjustBanCityProductionEffect AI_BanCityProduction;
AdjustBanResourceEffect AI_BanResource;
AdjustBlockUnitEntryEffect AI_PlayerBlockUnitEntry;
AdjustDistrictCreationEffect AI_DistrictCreationBonus;
AdjustDiplomaticBuildingFavorPerTurnEffect AI_PlayerBuildingFavor;
AdjustDiplomaticFavorEffect AI_PlayerFavor;
AdjustDiplomaticFavorPerTurnEffect AI_FavorPerTurn;
AdjustDiplomaticPointsEffect AI_DiplomaticPoints;
AdjustDistrictAmenityEffect AI_DistrictAmenity;
AdjustDistrictFeaturesEffect AI_DistrictFeatures;
AdjustDistrictGreatPersonEffect AI_DistrictGreatPersonPoints;
AdjustDistrictHousingEffect AI_DistrictHousing;
AdjustDistrictProductionEffect AI_DistrictProduction;
AdjustDistrictPropertyEffect AI_DistrictProperty;
AdjustDistrictYieldAppealEffect AI_DistrictYieldAppealChange;
AdjustDistrictBaseYieldEffect AI_DistrictBaseYieldChange;
AdjustDistrictYieldChangeEffect AI_DistrictYieldChange;
AdjustDistrictYieldModifierEffect AI_DistrictYieldModifier;
AdjustDuplicateFirstInfluenceTokenEffect AI_DuplicateFirstInfluenceToken;
AdjustDuplicateInfluenceTokenRivalEffect AI_DuplicateInfluenceTokenWhenRivalGovernment;
AdjustGreatPersonPatronageEffect AI_GreatPersonPatronage;
AdjustPlayerBuffUnitProductionYieldEffect AI_PlayerBuffUnitProductionYield;
AdjustEraScoreCivicBoostEffect AI_EraScorePerCivicBoost;
AdjustEraScoreTechBoostEffect AI_EraScorePerTechBoost;
AdjustPlayerResourceStockpileCapEffect AI_PlayerResourceStockpileCap;
AdjustPlayerValidBuildingEffect AI_PlayerValidBuilding;
AdjustExtraUnitEffect AI_ExtraUnits;
AdjustFullAccessStrategicEffect AI_FullAccessOneStrategic;
AdjustFaithDispersalEffect AI_FaithDispersal;
AdjustGamePropertyEffect AI_GameProperty;
AdjustGovernmentSlotsEffect AI_GovtSlot;
AdjustGovernorPointsEffect AI_GovernorPoints;
AdjustGrievanceGenerationEffect AI_GrievanceGeneration;
AdjustGreatPersonBonusEffect AI_GreatPersonBonus;
AdjustGreatPersonPtsEffect AI_GreatPeoplePts;
AdjustGreatPersonPtsPercentEffect AI_GreatPeoplePtsPercent;
AdjustGovernmentSlotsAllPlayersEffect AI_GovernmentSlots;
AdjustImprovementAmenityEffect AI_ImprovementAmenity;
AdjustHappinessEffect AI_Happiness;
AdjustHealingFromDispersalEffect AI_HealingFromDispersal;
AdjustNoCapResourceEffect AI_NoCapResource;
AdjustIgnoreZocEffect AI_UnitIgnoreZoc;
AdjustParadropEffect AI_UnitParadrop;
AdjustImprovementPropertyEffect AI_ImprovementProperty;
AdjustImprovementHousingEffect AI_ImprovementHousing;
AdjustInfluencePointsPerTurnEffect AI_InfluencePointsPerTurn;
AdjustNoGreatPersonPtsEffect AI_NoGreatPeoplePts;
AdjustMoveAndAttackEffect AI_UnitMoveAndAttack;
AdjustNumberStolenTechsEffect AI_StealTechBoosts;
AdjustOpenBordersInfluenceEffect AI_OpenBordersFromInfluence;
AdjustPillageImprovementModEffect AI_PlayerPillageImprovement;
AdjustPlayerDistrictPilliageModEffect AI_PillageDistrict;
AdjustUnitNoForeignSpreadEffect AI_UnitNoForeignSpread;
AdjustPlayerPropertyEffect AI_PlayerProperty;
AdjustPlayerReligiousTourismEffect AI_PlayerFullReligiousTourism;
AdjustPlayerTradeRouteFavorEffect AI_TradeRouteFavor;
AdjustPlayerTradeRoutePlunderFavorEffect AI_TradeRoutePlunderFavor;
AdjustPlayerTradeRouteDomesticEffect AI_TradeRouteYieldForDomestic;
AdjustPlayerTradeRouteForeignEffect AI_TradeRouteYieldForInternational;
AdjustPlayerWarWearinessModEffect AI_WarWeariness;
AdjustAllianceEnvoysEffect AI_AllianceEnvoys;
AdjustAlliancePlayerStrengthEffect AI_AlliancePlayerStrength;
AdjustAllianceResearchAgreementEffect AI_AllianceResearch;
AdjustAllianceScienceEffect AI_AllianceScience;
AdjustAllianceTourismEffect AI_AllianceTourism;
AdjustAllianceYieldFromReligionEffect AI_AllianceYieldFromReligion;
AdjustPlayerYieldEffect AI_PlayerYieldChange;
AdjustPlayerYieldPerToken AI_PlayerYieldChangePerInfluenceToken;
AdjustPlayerYieldPerGreatPersonEffect AI_PlayerYieldChangePerGreatPerson;
AdjustPlayerYieldPerTributaryEffect AI_PlayerYieldChangePerTributary;
AdjustPlayerYieldPerTributaryModEffect AI_PlayerYieldModifierPerTributary;
AdjustPlotYieldEffect AI_AdjustPlotYield;
AdjustProjectProductionEffect AI_AdjustProjectProduction;
AdjustResourcePowerGovernorEffect AI_AdjustResourcePowerGovernor;
AdjustPolicyAmenityEffect AI_PolicyAmenity;
AdjustPolicyHousingEffect AI_PolicyHousing;
AdjustPurchasePlotEffect AI_PurchasePlot;
AdjustResourceAccumulationEffect AI_PlayerResourceAccumulation;
AdjustScienceVictoryPointsEffect AI_PlayerScienceVp;
AdjustRiverDistrictEffect AI_DistrictsOnRivers;
AdjustRiverWonderEffect AI_WondersOnRivers;
AdjustSeeThroughEffect AI_UnitSeeThrough;
AdjustSpaceRaceProductionEffect AI_SpaceRaceProduction;
AdjustSpyBonusEffect AI_PlayerSpyBonus;
AdjustTradeRouteCapacityEffect AI_TradeRouteCapacity;
AdjustTradeRouteImmunityEffect AI_TradeRouteImmunity;
AdjustTradeRouteDestinationAllyEffect AI_PlayerTradeRouteDestinationYieldForAllyRoute;
AdjustTradeRouteOriginAllyEffect AI_PlayerTradeRouteOriginYieldForAllyRoute;
AdjustCitySpyYieldEffect AI_AdjustCitySpyYield;
AdjustTradeRouteTourismEffect AI_TradeRouteTourism;
AdjustTradeRouteYieldEffect AI_TradeRouteYield;
AdjustTradeRouteYieldOtherEffect AI_TradeRouteYieldForOthers;
AdjustUnitAttackWallEffect AI_UnitWallAttack;
AdjustUnitAttackWallWholeGamePromotionClassEffect AI_UnitAttackWallWholeGamePromotionClass;
AdjustUnitBypassWallEffect AI_UnitBypassWall;
AdjustUnitCannotAttackEffect AI_UnitCannotAttack;
AdjustUnitChargesEffect AI_UnitCharges;
AdjustUnitExtraMovesEffect AI_UnitExtraMoves;
AdjustUnitLoyaltyDamageEffect AI_UnitLoyaltyDamage;
AdjustUnitExtraMovesEffect AI_UnitFriendlyTerritoryMovement;
AdjustUnitGrantExperienceEffect AI_UnitGrantExperience;
AdjustUnitMaintenanceDiscount AI_UnitMaintenanceDiscount;
AdjustUnitProductionEffect AI_UnitProduction;
AdjustUnitPurchaseCostEffect AI_UnitPurchaseCost;
AdjustUnitPropertyEffect AI_UnitProperty;
AdjustUnitRockBandTourismBomValuePeaceEffect AI_UnitRockBandTourismBomValuePeace;
AdjustUnitSeaMovesEffect AI_UnitSeaMoves;
AdjustUnitSightEffect AI_UnitSight;
AdjustUnitSpyOperationTimeEffect AI_UnitSpyOperationTime;
AdjustUnitStrengthReductionEffect AI_UnitStrengthReductionForDamage;
AdjustUnitMovement AI_UnitMovement;
AdjustUnitTerrainEffect AI_UnitIgnoreTerrain;
AdjustUnitUpgradeDiscountEffect AI_UnitUpgradeDiscount;
AdjustUnitXpEffect AI_UnitXp;
AdjustWmdCountEffect AI_WmdCount;
AdjustWonderFeaturesEffect AI_WonderFeatures;
AssignCityPropertyEffect AI_GrantCityProperty;
AssignDistrictPropertyEffect AI_GrantDistrictProperty;
AssignGamePropertyEffect AI_GrantGameProperty;
AssignPlayerPropertyEffect AI_GrantPlayerProperty;
AssignUnitPropertyEffect AI_GrantUnitProperty;
GrantHeroEffect AI_GrantHero;
RecommissionReactorEffect AI_RecommissionReactor;
DisableGrievanceDecayEffect AI_DisableGrievanceDecay;
CityDistrictProductionEffect AI_CityDistrictProduction;
AttachModifierEffect AI_AttachModifier;
EnableUnitFaithPurchaseEffect AI_EnableUnitFaithPurchase;
ExploreMapEffect AI_ExploreMap;
FeatureAdjacencyEffect AI_FeatureAdjacency;
GovernorCopyLuxuriesEffect AI_GovCopyLuxuries;
GovernorCopyStrategicsEffect AI_GovCopyStrategics;
GovernorGrantEnvoysEffect AI_GovGrantEnvoys;
GovernorIncreaseEnvoysEffect AI_GovIncreaseEnvoys;
GrantAbilityEffect AI_GrantAbility;
GrantAllTechBoostByEra AI_GrantAllTechBoost;
GrantBuildingEffect AI_GrantBuilding;
GrantInfluenceWonderEffect AI_GrantInfluenceWonder;
GrantCityYieldEffect AI_GrantCityYield;
GrantCombatAdjacencyEffect AI_GrantCombatAdjacency;
GrantFaithFromFeature AI_GrantFaithFromFeature;
GrantFaithFromHarvest AI_GrantFaithFromHarvest;
GrantGreatPersonEffect AI_GrantGreatPerson;
GrantFreeResourceExtractionEffect AI_GrantFreeResourceExtraction;
GrantFreeResourceVisibilityEffect AI_GrantFreeResourceVisibility;
GrantInfluenceTokenEffect AI_GrantInfluenceToken;
GrantRandomCivicBoostEffect AI_GrantCivicBoost;
GrantRandomTechBoostEffect AI_GrantTechBoost;
GrantSpyEffect AI_GrantSpy;
GrantUnitEffect AI_GrantUnit;
GrantYieldEffect AI_GrantYield;
GrantYieldFromYieldRateEffect AI_GrantYieldFromYieldRate;
PlayerTourismEffect AI_PlayerTourism;
PlayerUnitStrengthEffect AI_UnitCombatStrength;
PlayerSuzerainFavorMultiplierEffect AI_PlayerSuzerainFavorMultiplier;
PlayerTokenForTradeRouteEffect AI_PlayerTokenForTradeRoute;
MountainTunnelEffect AI_MountainTunnel;
TerrainAdjacencyEffect AI_TerrainAdjacency;

AlwaysMetRequirement AI_AlwaysMet;
IsMetRequirement AI_IsMet;
IsNotMetRequirement AI_IsNotMet;
NeverMetRequirement AI_NeverMet;
SetIsMetRequirement AI_SetMet;
CityHasBuildingRequirement AI_CityHasBuilding;
CityHasDistrictRequirement AI_CityHasDistrict;
CityHasDistrictsRequirement AI_CityHasDistricts;
CityHasGarrisonRequirement AI_CityHasGarrison;
CityHasGovernorRequirement AI_CityHasGovernor;
CityHasGoodDistrictRequirement AI_CityHasGoodDistrict;
CityHasPopulationRequirement AI_CityHasPopulation;
CityHasPantheonRequirement AI_CityHasPantheon;
CityHasReligionRequirement AI_CityHasReligion;
CityIsOwnerCapitalContinentRequirement AI_CityIsOwnerCapitalContinent;
CombatTypeMatchesRequirement AI_CombatType;
DeclaredFriendRequirement AI_DeclaredFriend;
HadFriendlyMeetingRequirement AI_FriendlyMeeting;
HasDelegationRequirement AI_Delegation;
DistrictMatchesRequirement AI_DistrictMatches;
HasDenouncedRequirement AI_Denounced;
NearCultureBorderRequirement AI_NearBorder;
OpponentIsBarbarianRequirement AI_OpponentIsBarbarian;
OpponentIsDistrictRequirement AI_OpponentIsDistrict;
OpponentIsFortifiedRequirement AI_OpponentIsFortified;
OpponentPromotionClassRequirement AI_OpponentPromotionClass;
OpponentUnitTypeRequirement AI_OpponentUnit;
OpponentUnitDomainRequirement AI_OpponentDomain;
PlayerAttackingRequirement AI_PlayerAttacking;
PlayerAtPeaceRequirement AI_PlayerAtPeace;
PlayerIsBarbarianRequirement AI_PlayerIsBarbarian;
PlayerIsMinorCivRequirement AI_PlayerIsMinorCiv;
PlayerIsReligionFounderRequirement AI_PlayerFoundedReligion;
PlotAdjacentToDistrictRequirement AI_AdjacentDistrict;
PlotAdjacentToCoastRequirement AI_AdjacentToCoast;
PlotAdjacentToLakeRequirement AI_AdjacentToLake;
PlotAdjacentToFeatureRequirement AI_AdjacentFeature;
PlotAdjacentToImprovementRequirement AI_AdjacentImprovement;
PlotAdjacentToOwnerRequirement AI_AdjacentOwner;
PlotAdjacentToWonderRequirement AI_AdjacentWonder;
PlotAdjacentToResourceRequirement AI_AdjacentResource;
PlotAdjacentToRiverRequirement AI_AdjacentRiver;
PlotDistrictTagRequirement AI_PlotDistrictTag;
PlotDistrictTypeRequirement AI_PlotDistrictType;
PlotFeatureRequirement AI_PlotFeature;
PlayerGaveInfluenceRequirement AI_PlayerGaveInfluence;
PlayerGaveMostInfluenceRequirement AI_PlayerGaveMostInfluence;
PlayerInGoldenAgeRequirement AI_PlayerInGoldenAge;
PlayerHasPantheonRequirement AI_PlayerHasPantheon;
PlotHasDistrict AI_PlotDistrictExists;
PlotHasImprovement AI_PlotImprovementExists;
PlotImprovementTagRequirement AI_PlotImprovementTag;
PlotImprovementTypeRequirement AI_PlotImprovementType;
PlotAppealBetween AI_PlotAppealBetween;
PlotIsCoastRequirement AI_PlotIsCoast;
PlotIsHillsRequirement AI_PlotIsHills;
PlotResourceClassRequirement AI_PlotResourceClass;
PlotImprovedResourceClassRequirement AI_PlotImprovedResourceClass;
PlotResourceTagRequirement AI_PlotResourceTag;
PlotResourceTypeRequirement AI_PlotResourceType;
PlotResourceVisibleRequirement AI_PlotResourceVisible;
PlotTerrainMatchRequirement AI_PlotTerrainMatch;
AllianceTradeRouteRequirement AI_AllianceTradeRoute;
UnitPromotionClassMatchesRequirement AI_UnitPromotionClass;
UnitTagRequirement AI_UnitTag;
UnitTypeRequirement AI_UnitType;

// Linux XP2 RVA 0x20e4650
GameEffectAnalyzer::GameEffectAnalyzer() {
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION")] = &AI_CityDistrictProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ATTACH_MODIFIER")] = &AI_AttachModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE")] = &AI_AttachModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING")] = &AI_AddReligiousBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER")] = &AI_AddReligiousBuildingMult;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_UNIT")] = &AI_AddReligiousUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_HOUSING")] = &AI_BuildingHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_PRODUCTION")] = &AI_BuildingProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_CHANGE")] = &AI_BuildingYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIER")] = &AI_BuildingYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT")] = &AI_BuildingYieldForDistrictModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS")] = &AI_CityAirDefense;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION")] = &AI_CityUnitProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION")] = &AI_CityUnitDomainProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION")] = &AI_CityAmeneties;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS")] = &AI_CityAmenetiesGov;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ATTACKS_PER_TURN")] = &AI_CityAttacks;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_COMBAT_BONUS")] = &AI_CityCombatBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION")] = &AI_CityCorpsArmyProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION")] = &AI_BorderGrowth;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ENTERTAINMENT")] = &AI_AdjustCityEntertainment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION")] = &AI_AdjustCityExtraAccumulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY")] = &AI_AdjustCityExtraAmenityForLuxuryDiversity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_FREE_POWER")] = &AI_CityFreePower;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER")] = &AI_CityGreatPersonPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS")] = &AI_CityPopulationGold;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GROWTH")] = &AI_CityGrowth;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS")] = &AI_IgnoreStrategics;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_INNER_DEFENSE")] = &AI_InnerDefenses;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_OUTER_DEFENSE")] = &AI_OuterDefenses;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_POPULATION")] = &AI_CityPopulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_BUILDING")] = &AI_CityProductionBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT")] = &AI_CityProductionDistrict;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_UNIT")] = &AI_CityProductionUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PROPERTY")] = &AI_CityProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_RANGED_STRIKE")] = &AI_CityRangeStrike;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_RELIGION_PRESSURE")] = &AI_CityReligiousPressure;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_SIEGE_PROTECTION")] = &AI_CitySiegeProtection;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_SPY_BONUS")] = &AI_CitySpyDefense;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM")] = &AI_CityTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM")] = &AI_CityTourismImprovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS")] = &AI_CityTourismInEra;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE")] = &AI_CityTourismPerFeature;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_LUXURY_RESOURCE_FOR_INTERNATIONAL")] = &AI_CityTradeYieldPerDestLuxuryInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL")] = &AI_CityTradeYieldPerDestStrategicInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_CHANGE")] = &AI_CityYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_MODIFIER")] = &AI_CityYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT")] = &AI_CityDistrictYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_POPULATION")] = &AI_CityPopulationYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT")] = &AI_CityYieldPerTerrianClass;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CIVIC_BOOST")] = &AI_CivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TECHNOLOGY_BOOST")] = &AI_TechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DIPLOMATIC_SCORE")] = &AI_Diplomacy;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_AMENITY")] = &AI_DistrictAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS")] = &AI_DistrictGreatPersonPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_HOUSING")] = &AI_DistrictHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PRODUCTION")] = &AI_DistrictProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PROPERTY")] = &AI_DistrictProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL")] = &AI_DistrictYieldAppealChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE")] = &AI_DistrictBaseYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_CHANGE")] = &AI_DistrictYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER")] = &AI_DistrictYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN")] = &AI_DuplicateFirstInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT")] = &AI_DuplicateInfluenceTokenWhenRivalGovernment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT")] = &AI_GreatPersonPatronage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD")] = &AI_PlayerBuffUnitProductionYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST")] = &AI_EraScorePerCivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST")] = &AI_EraScorePerTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP")] = &AI_PlayerResourceStockpileCap;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_VALID_BUILDING")] = &AI_PlayerValidBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_EXTRA_UNIT_COPY")] = &AI_ExtraUnits;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_FLAT_BONUS")] = &AI_GreatPersonBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC")] = &AI_FullAccessOneStrategic;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GAME_PROPERTY")] = &AI_GameProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS")] = &AI_GreatPeoplePts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT")] = &AI_GreatPeoplePtsPercent;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GOVERNMENT_SLOTS")] = &AI_GovernmentSlots;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_AMENITY")] = &AI_ImprovementAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_PROPERTY")] = &AI_ImprovementProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_HOUSING")] = &AI_ImprovementHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN")] = &AI_InfluencePointsPerTurn;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_NO_GREAT_PERSON_POINTS")] = &AI_NoGreatPeoplePts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM")] = &AI_PlayerFullReligiousTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_TO_FAVOR")] = &AI_TradeRoutePlunderFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR")] = &AI_TradeRouteFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION")] = &AI_BanCityProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_RESOURCE")] = &AI_BanResource;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BLOCK_UNIT_ENTRY")] = &AI_PlayerBlockUnitEntry;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUILDING_FAVOR")] = &AI_PlayerBuildingFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD")] = &AI_DistrictCreationBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS")] = &AI_DiplomaticPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_PLAYER_FAVOR")] = &AI_PlayerFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN")] = &AI_FavorPerTurn;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL")] = &AI_FaithDispersal;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE")] = &AI_GovtSlot;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS")] = &AI_GovernorPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION")] = &AI_GrievanceGeneration;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HAPPINESS")] = &AI_Happiness;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL")] = &AI_HealingFromDispersal;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE")] = &AI_NoCapResource;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE")] = &AI_OpenBordersFromInfluence;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_PROPERTY")] = &AI_PlayerProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER")] = &AI_PlayerResourceAccumulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN")] = &AI_PlayerScienceVp;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SPY_BONUS")] = &AI_PlayerSpyBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS")] = &AI_StealTechBoosts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER")] = &AI_UnitCombatStrength;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT")] = &AI_AdjustCitySpyYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER")] = &AI_PlayerSuzerainFavorMultiplier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED")] = &AI_PlayerTokenForTradeRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER")] = &AI_TradeRouteTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE")] = &AI_PlayerTradeRouteDestinationYieldForAllyRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE")] = &AI_PlayerTradeRouteOriginYieldForAllyRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOURISM")] = &AI_PlayerTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE")] = &AI_PlayerYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE")] = &AI_PlayerYieldChangePerGreatPerson;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY")] = &AI_PlayerYieldChangePerTributary;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN")] = &AI_PlayerYieldChangePerInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY")] = &AI_PlayerYieldModifierPerTributary;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLOT_PURCHASE_COST")] = &AI_PurchasePlot;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLOT_YIELD")] = &AI_AdjustPlotYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PROJECT_PRODUCTION")] = &AI_AdjustProjectProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR")] = &AI_AdjustResourcePowerGovernor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER")] = &AI_PillageDistrict;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD")] = &AI_UnitNoForeignSpread;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_POLICY_AMENITY")] = &AI_PolicyAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_POLICY_HOUSING")] = &AI_PolicyHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION")] = &AI_DistrictsOnRivers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RIVER_WONDER_PRODUCTION")] = &AI_WondersOnRivers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION")] = &AI_SpaceRaceProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_CAPACITY")] = &AI_TradeRouteCapacity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY")] = &AI_TradeRouteImmunity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD")] = &AI_TradeRouteYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE")] = &AI_TradeRouteYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC")] = &AI_TradeRouteYieldForDomestic;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL")] = &AI_TradeRouteYieldForInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS")] = &AI_TradeRouteYieldForOthers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT")] = &AI_CombatAdjustment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER")] = &AI_UnitXp;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BUILD_CHARGES")] = &AI_UnitCharges;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BYPASS_WALLS")] = &AI_UnitBypassWall;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_CANNOT_ATTACK")] = &AI_UnitCannotAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT")] = &AI_UnitExtraMoves;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE")] = &AI_UnitLoyaltyDamage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK")] = &AI_UnitWallAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS")] = &AI_UnitAttackWallWholeGamePromotionClass;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT")] = &AI_UnitFriendlyTerritoryMovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE")] = &AI_UnitGrantExperience;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST")] = &AI_UnitIgnoreTerrain;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVEMENT")] = &AI_UnitMovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT")] = &AI_UnitUpgradeDiscount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER")] = &AI_PlayerPillageImprovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES")] = &AI_UnitSeeThrough;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME")] = &AI_UnitSpyOperationTime;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER")] = &AI_UnitStrengthReductionForDamage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION")] = &AI_UnitTagEraProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_ZOC")] = &AI_UnitIgnoreZoc;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT")] = &AI_UnitMaintenanceDiscount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK")] = &AI_UnitMoveAndAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PARADROP_ABILITY")] = &AI_UnitParadrop;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PRODUCTION")] = &AI_UnitProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST")] = &AI_UnitPurchaseCost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PROPERTY")] = &AI_UnitProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE")] = &AI_UnitRockBandTourismBomValuePeace;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEA_MOVEMENT")] = &AI_UnitSeaMoves;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SIGHT")] = &AI_UnitSight;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_WMD_COUNT")] = &AI_WmdCount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_DISTRICTS")] = &AI_DistrictFeatures;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_WONDERS")] = &AI_WonderFeatures;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_WAR_WEARINESS")] = &AI_WarWeariness;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES")] = &AI_AllianceEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER")] = &AI_AlliancePlayerStrength;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_RESEARCH_AGREEMENT")] = &AI_AllianceResearch;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_SCIENCE_SHARING")] = &AI_AllianceScience;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_TOURISM_SHARING")] = &AI_AllianceTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION")] = &AI_AllianceYieldFromReligion;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_CITY_PROPERTY")] = &AI_GrantCityProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_DISTRICT_PROPERTY")] = &AI_GrantDistrictProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_GAME_PROPERTY")] = &AI_GrantGameProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_PLAYER_PROPERTY")] = &AI_GrantPlayerProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_UNIT_PROPERTY")] = &AI_GrantUnitProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_CITY_GRANT_HERO")] = &AI_GrantHero;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_CITY_RECOMMISSION_REACTOR")] = &AI_RecommissionReactor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY")] = &AI_DisableGrievanceDecay;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ENABLE_UNIT_FAITH_PURCHASE")] = &AI_EnableUnitFaithPurchase;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_EXPLORE_ENTIRE_MAP")] = &AI_ExploreMap;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_FEATURE_ADJACENCY")] = &AI_FeatureAdjacency;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT")] = &AI_GovCopyLuxuries;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT")] = &AI_GovCopyStrategics;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED")] = &AI_GovGrantEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER")] = &AI_GovIncreaseEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_ABILITY")] = &AI_GrantAbility;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA")] = &AI_GrantAllTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_BUILDING_IN_CITY")] = &AI_GrantBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER")] = &AI_GrantInfluenceWonder;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST")] = &AI_GrantCityYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_COMBAT_ADJACENCY")] = &AI_GrantCombatAdjacency;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY")] = &AI_GrantGreatPerson;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_EXTRACTED")] = &AI_GrantFreeResourceExtraction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_VISIBILITY")] = &AI_GrantFreeResourceVisibility;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_INFLUENCE_TOKEN")] = &AI_GrantInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST")] = &AI_GrantFaithFromHarvest;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE")] = &AI_GrantFaithFromFeature;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA")] = &AI_GrantTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA")] = &AI_GrantCivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_SPY")] = &AI_GrantSpy;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_UNIT_IN_CITY")] = &AI_GrantUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_YIELD")] = &AI_GrantYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE")] = &AI_GrantYieldFromYieldRate;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_MOUNTAIN_PORTAL")] = &AI_MountainTunnel;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_TERRAIN_ADJACENCY")] = &AI_TerrainAdjacency;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CAPITAL_CITIES")] = &AI_AllCapitalCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CAPITAL_DISTRICTS")] = &AI_AllCapitalDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CITIES")] = &AI_AllCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_PLAYERS")] = &AI_AllPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_UNITS")] = &AI_AllUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_CITIES")] = &AI_AllianceCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_COMBATS")] = &AI_AllianceCombats;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_PLAYERS")] = &AI_AlliancePlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_TRAINED_UNITS")] = &AI_AllianceTrainedUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_TRADEROUTES")] = &AI_AllianceTradeRoutes;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_UNITS")] = &AI_AllianceUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_DISTRICTS")] = &AI_CityDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_PLOT_YIELDS")] = &AI_CityPlots;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_TRAINED_UNITS")] = &AI_CityTrainedUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MAJOR_MINOR_PLAYERS")] = &AI_MajorMinorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MAJOR_PLAYERS")] = &AI_MajorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MINOR_PLAYERS")] = &AI_MinorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_OWNER")] = &AI_Owner;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_CITY")] = &AI_PlayerCapitalCity;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_DISTRICTS")] = &AI_PlayerCapitalDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CITIES")] = &AI_PlayerCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_DISTRICTS")] = &AI_PlayerDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_PLOT_YIELDS")] = &AI_PlayerPlotYields;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_UNITS")] = &AI_PlayerUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_SINGLE_PLOT_YIELDS")] = &AI_SinglePlotYields;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_UNIT_COMBAT")] = &AI_UnitCombat;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_UNIT_NEAREST_CITY")] = &AI_UnitNearestCity;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_ALWAYS_MET")] = &AI_AlwaysMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NEVER_MET")] = &AI_NeverMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_MET")] = &AI_IsMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NOT_MET")] = &AI_IsNotMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENTSET_IS_MET")] = &AI_SetMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_PANTHEON")] = &AI_CityHasPantheon;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_RELIGION")] = &AI_CityHasReligion;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_BUILDING")] = &AI_CityHasBuilding;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_DISTRICT")] = &AI_CityHasDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS")] = &AI_CityHasDistricts;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_GARRISON_UNIT")] = &AI_CityHasGarrison;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_GOVERNOR")] = &AI_CityHasGovernor;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT")] = &AI_CityHasGoodDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_POPULATION")] = &AI_CityHasPopulation;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT")] = &AI_CityIsOwnerCapitalContinent;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_COMBAT_TYPE_MATCHES")] = &AI_CombatType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DECLARED_FRIEND")] = &AI_DeclaredFriend;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DELEGATION")] = &AI_Delegation;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DISTRICT_TYPE_MATCHES")] = &AI_DistrictMatches;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DENOUNCED")] = &AI_Denounced;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_HAD_FRIENDLY_MEETING")] = &AI_FriendlyMeeting;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NEAR_CULTURE_BORDER")] = &AI_NearBorder;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_BARBARIAN")] = &AI_OpponentIsBarbarian;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_DISTRICT")] = &AI_OpponentIsDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_FORTIFIED")] = &AI_OpponentIsFortified;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES")] = &AI_OpponentPromotionClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES")] = &AI_OpponentUnit;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES")] = &AI_OpponentDomain;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_ATTACKING")] = &AI_PlayerAttacking;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_AT_PEACE")] = &AI_PlayerAtPeace;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_BARBARIAN")] = &AI_PlayerIsBarbarian;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_MINOR")] = &AI_PlayerIsMinorCiv;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER")] = &AI_PlayerFoundedReligion;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS")] = &AI_PlayerGaveInfluence;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_MOST_INFLUENCE_TOKENS")] = &AI_PlayerGaveMostInfluence;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GOLDEN_AGE")] = &AI_PlayerInGoldenAge;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_PANTHEON")] = &AI_PlayerHasPantheon;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES")] = &AI_AdjacentDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_COAST")] = &AI_AdjacentToCoast;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_LAKE")] = &AI_AdjacentToLake;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES")] = &AI_AdjacentFeature;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES")] = &AI_AdjacentImprovement;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_AdjacentResource;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_OWNER")] = &AI_AdjacentOwner;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_WONDER")] = &AI_AdjacentWonder;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_RIVER")] = &AI_AdjacentRiver;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES")] = &AI_PlotDistrictTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES")] = &AI_PlotDistrictType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES")] = &AI_PlotFeature;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_DISTRICT")] = &AI_PlotDistrictExists;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT")] = &AI_PlotImprovementExists;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES")] = &AI_PlotImprovementTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES")] = &AI_PlotImprovementType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_APPEAL_BETWEEN")] = &AI_PlotAppealBetween;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_COAST")] = &AI_PlotIsCoast;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_HILLS")] = &AI_PlotIsHills;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_PlotResourceClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_PlotImprovedResourceClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES")] = &AI_PlotResourceTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES")] = &AI_PlotResourceType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_VISIBLE")] = &AI_PlotResourceVisible;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES")] = &AI_PlotTerrainMatch;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS")] = &AI_AllianceTradeRoute;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES")] = &AI_UnitPromotionClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_TAG_MATCHES")] = &AI_UnitTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_TYPE_MATCHES")] = &AI_UnitType;
}

// Linux XP2 RVA 0x20e7c20
GameEffectAnalyzer::~GameEffectAnalyzer() {
    m_effectAnalyzers.clear();
    m_collectionAnalyzers.clear();
}

} // namespace GameCore::AI
