#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"

#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace GameCore::Definition;

void check_catalog_rows() {
    const std::string text(128, 'x');
    auto building = std::make_unique<Building_XP2>();
    auto improvement = std::make_unique<Improvement_XP2>();
    auto consumption = std::make_unique<Resource_Consumption>();
    auto operation = std::make_unique<UnitOperation>();
    if (!building->m_BuildingType.empty() || building->resource_type_converted_to_power ||
        building->building_reference || building->GetResourceTypeConvertedToPowerReference() ||
        !improvement->m_ImprovementType.empty() || improvement->IsDisasterResistant() ||
        !consumption->type_name.empty() || consumption->obsolete_tech_name || consumption->GetTechnologyReference() ||
        consumption->GetResourceReference() || consumption->IsAccumulate() ||
        !operation->operation_type.empty() || !operation->description.empty() || !operation->icon.empty() ||
        operation->category_in_ui || operation->disabled_help || operation->help || operation->hotkey_id ||
        operation->interface_mode || operation->prereq_civic || operation->prereq_tech ||
        operation->sound || operation->target_district_name || operation->GetTargetDistrictReference())
        throw std::runtime_error("catalog defaults");

    Resource fuel;
    District target;
    building->SetBuildingType(text.c_str());
    building->SetResourceTypeConvertedToPower(text.c_str());
    building->SetResourceTypeConvertedToPowerReference(&fuel);
    improvement->SetImprovementType(text.c_str());
    consumption->SetResourceReference(&fuel);
    consumption->SetObsoleteTech(text.c_str());
    operation->SetOperationType(text.c_str());
    operation->SetTargetDistrict(text.c_str());
    operation->SetTargetDistrictReference(&target);
    auto copy = *operation;
    std::unique_ptr<IProperties> owner = std::move(operation);
    owner = std::move(building);
    owner = std::move(improvement);
    owner = std::move(consumption);
    owner.reset();
    if (copy.GetTargetDistrictReference() != &target || copy.target_district_name != text ||
        copy.operation_type != text)
        throw std::runtime_error("borrowed district and owned operation strings");
}

void check_views() {
    const std::string text(128, 'x');
    auto boost = Boost::Create();
    if (boost->technology != Simulation::Research::no_tech || boost->civic != -1 ||
        boost->percent || boost->requires_resource || boost->technology_name || boost->unit2_type ||
        !boost->trigger_long_description.empty())
        throw std::runtime_error("boost defaults");
    boost->trigger_long_description = boost->unit2_type.emplace(text);
    Technology target;
    target.SetCollectionIndex(19);
    boost->SetTechnologyReference(&target);
    Boost local = *boost;
    std::unique_ptr<IProperties>(std::move(boost)).reset();
    if (local.m_TechnologyReference != &target || local.GetTechnologyReference() != 19)
        throw std::runtime_error("borrowed boost technology");
    if (local.unit2_type != text || local.trigger_long_description != text)
        throw std::runtime_error("boost string ownership");

    Unit unit;
    unit.m_CollectionIndex = 17;
    auto research = [&](auto row) {
        UnitReferenceCollection units;
        units.push_back(nullptr);
        units.push_back(&unit);
        row->SetUnitCollection(std::move(units));
        if (row->GetUnitCollection().At(0) || row->GetUnitCollection().At(1) != &unit ||
            row->units != std::vector<std::int32_t>{-1, 17})
            throw std::runtime_error("nullable unit references");
        row->description = text;
        auto copy = *row;
        std::unique_ptr<IProperties>(std::move(row)).reset();
        if (copy.description != text || copy.GetUnitCollection().At(1) != &unit)
            throw std::runtime_error("research copy lifetime");
    };
    research(std::make_unique<Civic>(Civic::Create()));
    research(std::make_unique<Technology>(Technology::Create()));
    if (unit.m_CollectionIndex != 17) throw std::runtime_error("borrowed research unit");

    GameSpeed_Turn turn;
    auto speed = GameSpeed::Create();
    if (speed->maximum || speed->minimum || speed->per_turn_drop || speed->cost_multiplier ||
        speed->description || speed->name || speed->scaling.GetCount() || speed->turns.GetCount())
        throw std::runtime_error("game speed defaults");
    speed->name = text;
    speed->turns.push_back(&turn);
    std::unique_ptr<IProperties>(std::move(speed)).reset();

    Government_SlotCount slot;
    auto government = std::make_unique<Government>();
    if (government->points_per_turn || government->tokens_per_threshold || government->tier ||
        government->unlock || government->prerequisite || government->slots.GetCount() ||
        government->starting_government_collection.GetCount())
        throw std::runtime_error("government defaults");
    government->tier = text;
    government->slots.push_back(&slot);
    std::unique_ptr<IProperties>(std::move(government)).reset();

    SecretSociety society;
    auto governor = Governor::Create();
    if (governor->pressure || governor->transition_strength || governor->trait_type ||
        governor->city_state || governor->GetSecretSocietyCollection().GetCount())
        throw std::runtime_error("governor defaults");
    GovernorPromotion promotion;
    GovernorPromotionReferenceCollection promotions;
    promotions.push_back(&promotion);
    governor->SetPromotionCollection(std::move(promotions));
    if (governor->m_PromotionCollection.At(0) != &promotion)
        throw std::runtime_error("borrowed governor promotion");
    governor->description = text;
    SecretSocietyReferenceCollection societies;
    societies.push_back(&society);
    governor->SetSecretSocietyCollection(std::move(societies));
    std::unique_ptr<IProperties>(std::move(governor)).reset();

    Building building;
    auto project = Project::Create();
    if (project->GetVisualBuildingReference() || project->visual_building != -1 ||
        project->while_active || project->player_limit || project->visual_building_type ||
        project->great_person_points.GetCount() || project->yield_conversions.GetCount() ||
        project->prereq_projects.GetCount() || project->antecedant_project_collection_reference.GetCount())
        throw std::runtime_error("project defaults");
    project->SetVisualBuildingReference(&building);
    project->visual_building_type = text;
    ProjectPrereq prereq;
    project->prereq_projects.push_back(&prereq);
    auto copy = *project;
    std::unique_ptr<IProperties>(std::move(project)).reset();
    if (copy.GetVisualBuildingReference() != &building || copy.visual_building_type != text ||
        copy.prereq_projects.At(0) != &prereq)
        throw std::runtime_error("project copy lifetime");

    auto era = StartEra::Create();
    if (era->type || era->year || era->starting_housing_capital || era->starting_housing_other_cities ||
        era->starting_population_capital || era->starting_population_other_cities || era->era_reference)
        throw std::runtime_error("start era defaults");
    era->era_type = text;
    std::unique_ptr<IProperties>(std::move(era)).reset();
}

void check_plot_rows() {
    static_assert(!std::is_copy_constructible_v<Terrain>);
    static_assert(!std::is_copy_constructible_v<Feature>);
    static_assert(!std::is_copy_constructible_v<Resource>);
    const std::string text(128, 'x');
    Improvement_ValidTerrain improvement;
    TerrainClass terrain_class;
    Feature_AdjacentYield adjacent;
    Feature_YieldChange change;
    Resource_Harvest harvest;
    Resource_YieldChange income;
    auto terrain = std::make_unique<Terrain>();
    auto feature = std::make_unique<Feature>();
    auto resource = std::make_unique<Resource>();
    if (terrain->FindProperty(1) || feature->FindProperty(1) || resource->FindProperty(1) ||
        terrain->GetImprovementCollection().GetCount() || feature->GetAdjacentYields().GetCount() ||
        resource->GetHarvests().GetCount() || feature->custom_placement || resource->prereq_civic)
        throw std::runtime_error("initial plot row storage");
    terrain->SetTerrainType(text.c_str());
    terrain->SetName(text.c_str());
    terrain->terrain_classes.push_back(&terrain_class);
    terrain->improvement_collection.push_back(&improvement);
    feature->SetFeatureType(text.c_str());
    feature->SetName(text.c_str());
    feature->SetAddCivic(text.c_str());
    feature->SetCustomPlacement(text.c_str());
    feature->SetDescription(text.c_str());
    feature->SetQuote(text.c_str());
    feature->SetQuoteAudio(text.c_str());
    feature->SetRemoveTech(text.c_str());
    feature->adjacent_yields.push_back(&adjacent);
    feature->yield_changes.push_back(&change);
    feature->valid_terrain_refs.push_back(terrain.get());
    resource->SetName(text.c_str());
    resource->SetPeakEra(text.c_str());
    resource->SetResourceClassType(text.c_str());
    resource->SetResourceType(text.c_str());
    resource->SetPrereqTech(text.c_str());
    resource->SetPrereqCivic(text.c_str());
    resource->harvests.push_back(&harvest);
    resource->valid_terrain_refs.push_back(terrain.get());
    resource->yield_change_collection.push_back(&income);
    std::unique_ptr<IProperties> owner = std::move(resource);
    const auto& deposit = dynamic_cast<const Resource&>(*owner);
    if (deposit.GetHarvests().At(0) != &harvest || deposit.GetValidTerrains().At(0) != terrain.get() ||
        deposit.GetYieldChangeCollection().At(0) != &income || deposit.GetPrereqTech() != text)
        throw std::runtime_error("resource lifetime");
    owner = std::move(feature);
    const auto& tile = dynamic_cast<const Feature&>(*owner);
    if (tile.GetAdjacentYields().At(0) != &adjacent || tile.GetYieldChanges().At(0) != &change ||
        tile.GetValidTerrains().At(0) != terrain.get() || tile.GetCustomPlacement() != text)
        throw std::runtime_error("feature lifetime");
    owner = std::move(terrain);
    const auto& ground = dynamic_cast<const Terrain&>(*owner);
    if (ground.GetTerrainClasses().At(0) != &terrain_class || ground.GetName() != text ||
        ground.GetImprovementCollection().At(0) != &improvement)
        throw std::runtime_error("terrain lifetime");
    owner.reset();
}

void check_map_rows() {
    static_assert(!std::is_copy_constructible_v<Route>);
    static_assert(!std::is_copy_constructible_v<Route_XP2>);
    static_assert(!std::is_copy_constructible_v<Route_ResourceCost>);
    static_assert(!std::is_copy_constructible_v<Resource_ValidFeature>);
    const std::string text(128, 'x');
    Route_ValidBuildUnit unit;
    unit.SetDatabaseRowId(47);
    auto route = std::make_unique<Route>();
    if (route->FindProperty(42) || route->prereq_era || route->valid_build_units.GetCount() ||
        !route->type.empty() || !route->description.empty() || !route->name.empty())
        throw std::runtime_error("route defaults");
    route->SetRouteType(text.c_str());
    route->SetDescription(text.c_str());
    route->SetName(text.c_str());
    route->SetPrereqEra(text.c_str());
    Route_ValidBuildUnitReferenceCollection units;
    units.push_back(&unit);
    route->SetValidBuildUnits(std::move(units));

    auto xp = std::make_unique<Route_XP2>();
    if (xp->FindProperty(42) || xp->prereq_tech || !xp->m_RouteType.empty())
        throw std::runtime_error("route expansion defaults");
    xp->SetRouteType(text.c_str());
    xp->SetPrereqTech(text.c_str());
    xp->SetRouteReference(route.get());
    std::unique_ptr<IProperties> owner = std::move(xp);
    const auto& expansion = dynamic_cast<const Route_XP2&>(*owner);
    if (expansion.prereq_tech != text || expansion.GetTypeName() != text || expansion.route_reference != route.get())
        throw std::runtime_error("route expansion fields");
    owner.reset();

    auto cost = std::make_unique<Route_ResourceCost>();
    if (cost->FindProperty(42) || !cost->resource_type.empty() || !cost->route_type.empty())
        throw std::runtime_error("route cost defaults");
    cost->SetResourceType(text.c_str());
    cost->SetRouteType(text.c_str());
    cost->SetRouteReference(route.get());
    owner = std::move(cost);
    const auto& charge = dynamic_cast<const Route_ResourceCost&>(*owner);
    if (charge.resource_type != text || charge.route_type != text || charge.GetRouteReference() != route.get())
        throw std::runtime_error("route cost fields");
    owner.reset();

    owner = std::move(route);
    const auto& road = dynamic_cast<const Route&>(*owner);
    if (road.description != text || road.GetName() != text || road.GetTypeName() != text ||
        road.prereq_era != text || road.valid_build_units.At(0) != &unit)
        throw std::runtime_error("borrowed route and build unit");
    owner.reset();
    if (unit.GetDatabaseRowId() != 47) throw std::runtime_error("build unit lifetime");

    auto feature = std::make_unique<Resource_ValidFeature>();
    if (feature->FindProperty(42) || !feature->feature.empty() || !feature->resource.empty())
        throw std::runtime_error("valid feature defaults");
    feature->SetFeatureType(text.c_str());
    feature->SetResourceType(text.c_str());
    owner = std::move(feature);
    const auto& valid = dynamic_cast<const Resource_ValidFeature&>(*owner);
    if (valid.GetFeatureType() != text || valid.GetResourceType() != text)
        throw std::runtime_error("valid feature fields");
}

void check_owned_rows() {
    static_assert(!std::is_copy_constructible_v<ScoringLineItem>);
    static_assert(!std::is_copy_constructible_v<GovernorCannotAssign>);
    const std::string text(128, 'x');
    ScoringCategory category;
    category.SetCategoryType("CATEGORY");
    auto line = std::make_unique<ScoringLineItem>();
    if (line->flags || line->priority || line->multiplier || line->category_reference ||
        !line->category.empty() || !line->name.empty() || !line->m_LineItemType.empty())
        throw std::runtime_error("scoring defaults");
    line->SetCategory(text.c_str());
    line->SetLineItemType(text.c_str());
    line->SetName(text.c_str());
    line->SetCategoryReference(&category);
    std::unique_ptr<IProperties> owner = std::move(line);
    auto* item = dynamic_cast<ScoringLineItem*>(owner.get());
    if (!item || item->category != text || item->m_LineItemType != text ||
        item->name != text || item->category_reference != &category)
        throw std::runtime_error("scoring row ownership");
    owner.reset();
    if (category.m_CategoryType != "CATEGORY") throw std::runtime_error("borrowed category");

    auto rule = std::make_unique<GovernorCannotAssign>();
    if (rule->hash || rule->disabled || !rule->m_GovernorType.empty())
        throw std::runtime_error("governor restriction defaults");
    rule->SetGovernorType(text.c_str());
    rule->SetIsCannotAssign(true);
    owner = std::move(rule);
    auto* restriction = dynamic_cast<GovernorCannotAssign*>(owner.get());
    if (!restriction || restriction->m_GovernorType != text || !restriction->IsCannotAssign())
        throw std::runtime_error("restriction row ownership");
}

template<class Row>
void check_row() {
    static_assert(std::has_virtual_destructor_v<Row>);
    Row local;
    if (local.FindProperty(42)) throw std::runtime_error("bound stack row properties");
    std::unique_ptr<IProperties> heap = std::make_unique<Row>();
    if (heap->FindProperty(42) || dynamic_cast<Row*>(heap.get()) == nullptr)
        throw std::runtime_error("invalid heap row");
    heap.reset();
}
}

int main() {
    check_catalog_rows();
    check_views();
    check_plot_rows();
    check_map_rows();
    check_owned_rows();
    check_row<Adjacency_YieldChange>();
    check_row<Adjacent_AppealYieldChange>();
    check_row<Agenda>();
    check_row<AgendaPreferredLeader>();
    check_row<AgendaTag>();
    check_row<AiOperationType>();
    check_row<AiScoutUse>();
    check_row<Alliance>();
    check_row<AppealHousingChange>();
    check_row<BarbarianTribe>();
    check_row<BarbarianTribeName>();
    check_row<BarbarianTribe_ExtraUnit>();
    check_row<Belief>();
    check_row<BonusMinorStartingUnit>();
    check_row<BoostName>();
    check_row<Building>();
    check_row<BuildingCondition>();
    check_row<BuildingReplace>();
    check_row<Building_BuildChargeProduction>();
    check_row<Building_CitizenYieldChange>();
    check_row<Building_GreatPersonPoint>();
    check_row<Building_GreatWork>();
    check_row<Building_ResourceCost>();
    check_row<Building_TourismBomb_XP2>();
    check_row<Building_YieldChange>();
    check_row<Building_YieldChangeBonusWithPower>();
    check_row<Building_YieldDistrictCopy>();
    check_row<Building_YieldPerEra>();
    check_row<CivicPrereq>();
    check_row<CivicRandomCost>();
    check_row<Civic_XP2>();
    check_row<Civilization>();
    check_row<CivilizationCitizenName>();
    check_row<CivilizationLevel>();
    check_row<CoastalLowland>();
    check_row<CommemorationType>();
    check_row<Continent>();
    check_row<DealItem>();
    check_row<Defeat>();
    check_row<DeforestationEffect>();
    check_row<DeforestationLevel>();
    check_row<Difficulty>();
    check_row<DiplomaticAction>();
    check_row<DiplomaticAction_XP1>();
    check_row<DiplomaticAction_XP2>();
    check_row<DiplomaticState>();
    check_row<DiplomaticStateAction>();
    check_row<DiplomaticVisibilitySource>();
    check_row<DiplomaticVisibilitySource_XP1>();
    check_row<Discussion>();
    check_row<District>();
    check_row<DistrictReplace>();
    check_row<District_BuildChargeProduction>();
    check_row<District_CitizenGreatPersonPoint>();
    check_row<District_CitizenYieldChange>();
    check_row<District_GreatPersonPoint>();
    check_row<District_TradeRouteYield>();
    check_row<District_XP2>();
    check_row<EmergencyAlliance>();
    check_row<EmergencyAlliance_XP2>();
    check_row<EmergencyBuff>();
    check_row<EmergencyReward>();
    check_row<EmergencyScoreSource>();
    check_row<Era>();
    check_row<Era_XP1>();
    check_row<Era_XP2>();
    check_row<ExcludedAdjacency>();
    check_row<ExcludedDistrict>();
    check_row<ExcludedGreatPersonClass>();
    check_row<Feature_AdjacentYield>();
    check_row<Feature_Floodplain>();
    check_row<Feature_Remove>();
    check_row<Feature_XP2>();
    check_row<Feature_YieldChange>();
    check_row<GameSpeed_Duration>();
    check_row<GameSpeed_Scaling>();
    check_row<GameSpeed_Turn>();
    check_row<GoodyHut>();
    check_row<GoodyHutSubType>();
    check_row<GoodyHutSubType_XP2>();
    check_row<GovernmentBonusName>();
    check_row<GovernmentSlot>();
    check_row<GovernmentTier>();
    check_row<Government_SlotCount>();
    check_row<Government_XP2>();
    check_row<GovernorPromotion>();
    check_row<GovernorPromotionCondition>();
    check_row<GovernorPromotionModifier>();
    check_row<GovernorReplace>();
    check_row<Governor_XP2>();
    check_row<GreatPersonClass>();
    check_row<GreatPersonIndividual>();
    check_row<GreatWork>();
    check_row<GreatWorkObjectType>();
    check_row<GreatWorkSlotType>();
    check_row<GreatWork_MODE>();
    check_row<GreatWork_ValidSubType>();
    check_row<GreatWork_YieldChange>();
    check_row<Happiness>();
    check_row<Happiness_XP1>();
    check_row<Improvement>();
    check_row<Improvement_Adjacency>();
    check_row<Improvement_BonusYieldChange>();
    check_row<Improvement_InvalidAdjacentFeature>();
    check_row<Improvement_MODE>();
    check_row<Improvement_Tourism>();
    check_row<Improvement_ValidAdjacentResource>();
    check_row<Improvement_ValidAdjacentTerrain>();
    check_row<Improvement_ValidBuildUnit>();
    check_row<Improvement_ValidFeature>();
    check_row<Improvement_ValidResource>();
    check_row<Improvement_ValidTerrain>();
    check_row<Improvement_YieldChange>();
    check_row<Improvement_YieldsOutsideTerritory>();
    check_row<Leader>();
    check_row<Leader_XP2>();
    check_row<LoyaltyLevel>();
    check_row<MajorStartingUnit>();
    check_row<Map>();
    check_row<Map_GreatPersonClass>();
    check_row<Map_XP2>();
    check_row<MinorCivBonus>();
    check_row<Moment>();
    check_row<MutuallyExclusiveBuilding>();
    check_row<MutuallyExclusiveDistrict>();
    check_row<NamedDesert>();
    check_row<NamedDesertCivilization>();
    check_row<NamedLake>();
    check_row<NamedLakeCivilization>();
    check_row<NamedMountain>();
    check_row<NamedMountainCivilization>();
    check_row<NamedOcean>();
    check_row<NamedOceanCivilization>();
    check_row<NamedRiver>();
    check_row<NamedRiverCivilization>();
    check_row<NamedSea>();
    check_row<NamedSeaCivilization>();
    check_row<NamedVolcano>();
    check_row<NamedVolcanoCivilization>();
    check_row<Notification>();
    check_row<ObsoletePolicy>();
    check_row<Policy>();
    check_row<Policy_GovernmentExclusive_XP2>();
    check_row<Policy_XP1>();
    check_row<PrevailingWind>();
    check_row<ProjectPrereq>();
    check_row<Project_BuildingCost>();
    check_row<Project_GreatPersonPoint>();
    check_row<Project_MODE>();
    check_row<Project_ResourceCost>();
    check_row<Project_XP1>();
    check_row<Project_XP2>();
    check_row<Project_YieldConversion>();
    check_row<PseudoYield>();
    check_row<Quest>();
    check_row<RandomAgenda>();
    check_row<RandomAgendaForCivic>();
    check_row<RandomAgendaInEra>();
    check_row<RandomAgenda_XP2>();
    check_row<RandomEvent>();
    check_row<RandomEvent_Damage>();
    check_row<RandomEvent_DamagedUnit>();
    check_row<RandomEvent_Feature>();
    check_row<RandomEvent_Frequency>();
    check_row<RandomEvent_ImprovementPlacement>();
    check_row<RandomEvent_Notification>();
    check_row<RandomEvent_PillagedBuilding>();
    check_row<RandomEvent_PillagedDistrict>();
    check_row<RandomEvent_PillagedImprovement>();
    check_row<RandomEvent_Terrain>();
    check_row<RandomEvent_Yield>();
    check_row<RealismSetting>();
    check_row<Religion>();
    check_row<ResolutionEffect>();
    check_row<ResourceIndustry>();
    check_row<Resource_Condition>();
    check_row<Resource_Harvest>();
    check_row<Resource_YieldChange>();
    check_row<Route_ValidBuildUnit>();
    check_row<ScoringCategory>();
    check_row<StartEra_XP2>();
    check_row<StartingBoostedCivic>();
    check_row<StartingBoostedTechnology>();
    check_row<StartingBuilding>();
    check_row<StartingCivic>();
    check_row<StartingGovernment>();
    check_row<TargetType>();
    check_row<TechnologyPrereq>();
    check_row<TechnologyRandomCost>();
    check_row<Technology_XP2>();
    check_row<TerrainClass>();
    check_row<Terrain_YieldChange>();
    check_row<Trait>();
    check_row<Unit>();
    check_row<UnitAbility>();
    check_row<UnitCapture>();
    check_row<UnitCommand>();
    check_row<UnitOperation_XP2>();
    check_row<UnitPromotion>();
    check_row<UnitPromotionClass>();
    check_row<UnitPromotionPrereq>();
    check_row<UnitReplace>();
    check_row<UnitRetreat_XP1>();
    check_row<UnitUpgrade>();
    check_row<Unit_BuildingPrereq>();
    check_row<Unit_MODE>();
    check_row<Unit_RebellionTag>();
    check_row<Unit_RockbandResult_XP2>();
    check_row<Unit_XP2>();
    check_row<Victory>();
    check_row<Visibility>();
    check_row<War>();
    check_row<Yield>();
    check_row<AgendaTrait>();
    check_row<AiBuildSpecialization>();
    check_row<AiEvent>();
    check_row<AiList>();
    check_row<AllianceEffect>();
    check_row<AllowedMove>();
    check_row<BarbarianAttackForce>();
    check_row<BarbarianTribeForce>();
    check_row<BarbarianTribe_MapCondition>();
    check_row<BarbarianTribe_MapConditionSet>();
    check_row<BarbarianTribe_UnitCondition>();
    check_row<BehaviorTree>();
    check_row<BeliefClass>();
    check_row<BoostHandler>();
    check_row<BuildingPrereq>();
    check_row<Calendar>();
    check_row<CityEvent>();
    check_row<CityName>();
    check_row<CivilizationLeader>();
    check_row<CivilizationTrait>();
    check_row<CommemorationModifiers>();
    check_row<ComplimentModifiers>();
    check_row<CongressAiChange>();
    check_row<CorporationName>();
    check_row<DiplomaticStartState>();
    check_row<DiplomaticStateTransition>();
    check_row<DiplomaticTrigger>();
    check_row<DiplomaticTriggeredTransition>();
    check_row<DiplomaticTriggers_RequiredState>();
    check_row<EmergencyGoalText>();
    check_row<EmergencyText>();
    check_row<ExclusiveAgenda>();
    check_row<FavoredReligion>();
    check_row<Feature_UnitMovement>();
    check_row<Flavor>();
    check_row<Gossip>();
    check_row<GovernorModifiers>();
    check_row<GovernorPromotionPrereq>();
    check_row<GovernorPromotionSet>();
    check_row<GreatWorkModifier>();
    check_row<GreatWork_ImprovementType>();
    check_row<HeroClass>();
    check_row<HeroClassProgression>();
    check_row<HeroClassUnitCommand>();
    check_row<Kind>();
    check_row<LeaderTrait>();
    check_row<MapTemperature>();
    check_row<MomentDataType>();
    check_row<MomentIllustration>();
    check_row<MomentIllustrationType>();
    check_row<Month>();
    check_row<NodeDefinition>();
    check_row<PlotEvalCondition>();
    check_row<PolicyModifier>();
    check_row<ProposalBlocker>();
    check_row<ProposalType>();
    check_row<RandomAgendaCivicTag>();
    check_row<RandomAgendaEraTag>();
    check_row<ResourceCorporation>();
    check_row<Resource_Distribution>();
    check_row<Resource_SeaLuxury>();
    check_row<Resource_SeaStrategic>();
    check_row<Resource_TradeRouteYield>();
    check_row<SavingType>();
    check_row<ScenarioSpecificCommand>();
    check_row<Season>();
    check_row<SecretSociety>();
    check_row<SettlementPreference>();
    check_row<StartBiasFeature>();
    check_row<StartBiasResource>();
    check_row<StartBiasRiver>();
    check_row<StartBiasTerrain>();
    check_row<Strategy>();
    check_row<StrategyCondition>();
    check_row<Strategy_Priority>();
    check_row<Strategy_YieldPriority>();
    check_row<TraitModifier>();
    check_row<TriggeredBehaviorTree>();
    check_row<TurnTimer>();
    check_row<Type>();
    check_row<UnitAbilityModifier>();
    check_row<UnitAiInfo>();
    check_row<UnitAiType>();
    check_row<Visibility_XP2>();
    check_row<VotingBlocker>();
    check_row<WMD>();
}
