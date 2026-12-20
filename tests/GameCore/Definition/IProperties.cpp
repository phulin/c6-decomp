#include "GameCore/Definition/Building_XP2.hpp"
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
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include "Database/Sqlite.hpp"
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Functions.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace {
using namespace GameCore::Definition;

struct TestPropertyMap final : PropertyMap {
    explicit TestPropertyMap(int& count) : PropertyMap(&owner), released(count) {}
    ~TestPropertyMap() override { ++released; }
    PropertyManager owner;
    int& released;
    Property value, fallback;
    const Property* FindProperty(std::uint32_t id) const override { return id == 42 ? &value : nullptr; }
    const Property& GetProperty(std::uint32_t id) const override { return id == 42 ? value : fallback; }
};

struct Row : IProperties {
    using IProperties::m_pkProperties;
};

using Query = Database::IDatabaseQuery1;
using Value = Data::VariantValueType;
constexpr auto row_hash = 0xed684baeu;
constexpr auto test_key = 0x278081f3u;

void check(bool ok) {
    if (!ok) throw std::runtime_error("definition property mismatch");
}

template<class T>
void check_row(Query* query, void (T::*set)(const char*)) {
    T row{};
    (row.*set)("ROW");
    check(std::string_view(row.GetTypeName()) == "ROW");
    row.ResolveProperties(query);
    check(row.GetProperty(test_key).AsInt() == 42);
}

template<class T>
void check_view(T& row, Query* query) {
    check(std::string_view(row.GetTypeName()) == "ROW");
    row.ResolveProperties(query);
    check(row.definition_properties && row.definition_properties->GetProperty(test_key).AsInt() == 42);
}

template<class T>
void check_owned(T& row, Query* query, void (T::*set)(const char*)) {
    check(std::string_view(row.GetTypeName()) == "ROW");
    auto other = std::make_unique<T>();
    ((*other).*set)("ROW");
    row.ResolveProperties(query);
    check(!other->FindProperty(test_key));
    other->ResolveProperties(query);
    std::unique_ptr<IProperties> owner = std::move(other);
    check(owner->GetProperty(test_key).AsInt() == 42 && owner->FindProperty(test_key) != row.FindProperty(test_key));
    owner.reset();
    check(row.GetProperty(test_key).AsInt() == 42);
}

template<class T>
void check_plot_row(Query* query, void (T::*set)(const char*)) {
    T row;
    (row.*set)("ROW");
    check_owned(row, query, set);
    const auto* property = row.FindProperty(test_key);
    T moved(std::move(row));
    check(!row.FindProperty(test_key) && moved.FindProperty(test_key) == property);
    row = std::move(moved);
    check(!moved.FindProperty(test_key) && row.FindProperty(test_key) == property);
}

template<class T>
void check_catalog_row(T& row, Query* query) {
    check(!row.FindProperty(test_key));
    row.ResolveProperties(query);
    const auto* property = row.FindProperty(test_key);
    check(property && property->AsInt() == 42);
    if constexpr (std::is_copy_constructible_v<T>) {
        T copy = row;
        check(copy.FindProperty(test_key) != property && copy.GetProperty(test_key).AsInt() == 42);
        copy = T{};
        check(!copy.FindProperty(test_key));
        copy = row;
        check(copy.FindProperty(test_key) != property && copy.GetProperty(test_key).AsInt() == 42);
    }
    T moved(std::move(row));
    check(!row.FindProperty(test_key) && moved.FindProperty(test_key) == property);
    row = std::move(moved);
    check(!moved.FindProperty(test_key) && row.FindProperty(test_key) == property);
}

void check_rows(Query* query) {
    Adjacency_YieldChange{}.ResolveProperties(nullptr);
    Adjacent_AppealYieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Agenda::SetAgendaType);
    AgendaPreferredLeader{}.ResolveProperties(nullptr);
    check_row(query, &AgendaTag::SetAgendaTagType);
    AgendaTrait{}.ResolveProperties(nullptr);
    AiBuildSpecialization{}.ResolveProperties(nullptr);
    check_row(query, &AiEvent::SetEventType);
    AiList{}.ResolveProperties(nullptr);
    check_row(query, &AiOperationType::SetOperationType);
    check_row(query, &AiScoutUse::SetScoutUseType);
    check_row(query, &Alliance::SetAllianceType);
    AllianceEffect{}.ResolveProperties(nullptr);
    check_row(query, &AllowedMove::SetAllowedMoveType);
    AppealHousingChange{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianAttackForce::SetAttackForceType);
    check_row(query, &BarbarianTribe::SetTribeType);
    BarbarianTribe_ExtraUnit{}.ResolveProperties(nullptr);
    BarbarianTribe_MapCondition{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianTribe_MapConditionSet::SetMapConditionSetType);
    BarbarianTribe_UnitCondition{}.ResolveProperties(nullptr);
    BarbarianTribeForce{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianTribeName::SetTribeNameType);
    BehaviorTree{}.ResolveProperties(nullptr);
    check_row(query, &Belief::SetBeliefType);
    check_row(query, &BeliefClass::SetBeliefClassType);
    BonusMinorStartingUnit{}.ResolveProperties(nullptr);
    Boost{}.ResolveProperties(nullptr);
    BoostHandler{}.ResolveProperties(nullptr);
    check_row(query, &BoostName::SetBoostType);
    check_row(query, &Building::SetBuildingType);
    Building_BuildChargeProduction{}.ResolveProperties(nullptr);
    Building_CitizenYieldChange{}.ResolveProperties(nullptr);
    Building_GreatPersonPoint{}.ResolveProperties(nullptr);
    Building_GreatWork{}.ResolveProperties(nullptr);
    Building_ResourceCost{}.ResolveProperties(nullptr);
    check_row(query, &Building_TourismBomb_XP2::SetBuildingType);
    {
        Building_XP2 row{};
        row.SetBuildingType("ROW");
        check(row.building_type_hash == row_hash);
        check_catalog_row(row, query);
        row.SetBuildingType(nullptr);
        check(!*row.GetTypeName() && row.building_type_hash == 0);
    }
    Building_YieldChange{}.ResolveProperties(nullptr);
    Building_YieldChangeBonusWithPower{}.ResolveProperties(nullptr);
    Building_YieldDistrictCopy{}.ResolveProperties(nullptr);
    Building_YieldPerEra{}.ResolveProperties(nullptr);
    check_row(query, &BuildingCondition::SetBuildingType);
    BuildingPrereq{}.ResolveProperties(nullptr);
    BuildingReplace{}.ResolveProperties(nullptr);
    check_row(query, &Calendar::SetCalendarType);
    check_row(query, &CityEvent::SetEventType);
    CityName{}.ResolveProperties(nullptr);
    {
        Civic row{};
        row.type_name = "ROW";
        check_catalog_row(row, query);
    }
    check_row(query, &Civic_XP2::SetCivicType);
    CivicPrereq{}.ResolveProperties(nullptr);
    CivicRandomCost{}.ResolveProperties(nullptr);
    check_row(query, &Civilization::SetCivilizationType);
    CivilizationCitizenName{}.ResolveProperties(nullptr);
    CivilizationLeader{}.ResolveProperties(nullptr);
    check_row(query, &CivilizationLevel::SetCivilizationLevelType);
    CivilizationTrait{}.ResolveProperties(nullptr);
    check_row(query, &CoastalLowland::SetCoastalLowlandType);
    CommemorationModifiers{}.ResolveProperties(nullptr);
    check_row(query, &CommemorationType::SetCommemorationType);
    ComplimentModifiers{}.ResolveProperties(nullptr);
    CongressAiChange{}.ResolveProperties(nullptr);
    check_row(query, &Continent::SetContinentType);
    CorporationName{}.ResolveProperties(nullptr);
    check_row(query, &DealItem::SetDealItemType);
    check_row(query, &Defeat::SetDefeatType);
    check_row(query, &DeforestationEffect::SetDeforestationEffectType);
    check_row(query, &DeforestationLevel::SetDeforestationType);
    check_row(query, &Difficulty::SetDifficultyType);
    check_row(query, &DiplomaticAction::SetDiplomaticActionType);
    check_row(query, &DiplomaticAction_XP1::SetDiplomaticActionType);
    check_row(query, &DiplomaticAction_XP2::SetDiplomaticActionType);
    DiplomaticStartState{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticState::SetStateType);
    DiplomaticStateAction{}.ResolveProperties(nullptr);
    DiplomaticStateTransition{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticTrigger::SetTriggerType);
    DiplomaticTriggeredTransition{}.ResolveProperties(nullptr);
    DiplomaticTriggers_RequiredState{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticVisibilitySource::SetVisibilitySourceType);
    check_row(query, &DiplomaticVisibilitySource_XP1::SetVisibilitySourceType);
    check_row(query, &Discussion::SetDiscussionType);
    check_row(query, &District::SetDistrictType);
    District_BuildChargeProduction{}.ResolveProperties(nullptr);
    District_CitizenGreatPersonPoint{}.ResolveProperties(nullptr);
    District_CitizenYieldChange{}.ResolveProperties(nullptr);
    District_GreatPersonPoint{}.ResolveProperties(nullptr);
    District_TradeRouteYield{}.ResolveProperties(nullptr);
    check_row(query, &District_XP2::SetDistrictType);
    check_row(query, &DistrictReplace::SetCivUniqueDistrictType);
    check_row(query, &EmergencyAlliance::SetEmergencyType);
    check_row(query, &EmergencyAlliance_XP2::SetEmergencyType);
    EmergencyBuff{}.ResolveProperties(nullptr);
    check_row(query, &EmergencyGoalText::SetGoalType);
    EmergencyReward{}.ResolveProperties(nullptr);
    check_row(query, &EmergencyScoreSource::SetScoreSourceType);
    check_row(query, &EmergencyText::SetType);
    check_row(query, &Era::SetEraType);
    check_row(query, &Era_XP1::SetEraType);
    check_row(query, &Era_XP2::SetEraType);
    ExcludedAdjacency{}.ResolveProperties(nullptr);
    ExcludedDistrict{}.ResolveProperties(nullptr);
    ExcludedGreatPersonClass{}.ResolveProperties(nullptr);
    ExclusiveAgenda{}.ResolveProperties(nullptr);
    FavoredReligion{}.ResolveProperties(nullptr);
    check_plot_row(query, &Feature::SetFeatureType);
    Feature_AdjacentYield{}.ResolveProperties(nullptr);
    check_row(query, &Feature_Floodplain::SetFeatureType);
    Feature_Remove{}.ResolveProperties(nullptr);
    check_row(query, &Feature_UnitMovement::SetFeatureType);
    check_row(query, &Feature_XP2::SetFeatureType);
    Feature_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Flavor::SetFlavorType);
    {
        GameSpeed row{};
        row.SetGameSpeedType("ROW");
        check(row.hash == row_hash);
        check_catalog_row(row, query);
        row.SetGameSpeedType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    GameSpeed_Duration{}.ResolveProperties(nullptr);
    check_row(query, &GameSpeed_Scaling::SetGameSpeedScalingType);
    GameSpeed_Turn{}.ResolveProperties(nullptr);
    check_row(query, &GoodyHut::SetGoodyHutType);
    check_row(query, &GoodyHutSubType::SetSubTypeGoodyHut);
    check_row(query, &GoodyHutSubType_XP2::SetSubTypeGoodyHut);
    check_row(query, &Gossip::SetGossipType);
    {
        Government row{};
        row.type = "ROW";
        check_catalog_row(row, query);
    }
    Government_SlotCount{}.ResolveProperties(nullptr);
    check_row(query, &Government_XP2::SetGovernmentType);
    check_row(query, &GovernmentBonusName::SetGovernmentBonusType);
    check_row(query, &GovernmentSlot::SetGovernmentSlotType);
    check_row(query, &GovernmentTier::SetTierType);
    {
        Governor row{};
        row.governor_type = "ROW";
        check_catalog_row(row, query);
    }
    check_row(query, &Governor_XP2::SetGovernorType);
    {
        GovernorCannotAssign row{};
        row.SetGovernorType("ROW");
        check(row.hash == row_hash);
        check_owned(row, query, &GovernorCannotAssign::SetGovernorType);
        row.SetGovernorType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    GovernorModifiers{}.ResolveProperties(nullptr);
    check_row(query, &GovernorPromotion::SetGovernorPromotionType);
    check_row(query, &GovernorPromotionCondition::SetGovernorPromotionType);
    GovernorPromotionModifier{}.ResolveProperties(nullptr);
    GovernorPromotionPrereq{}.ResolveProperties(nullptr);
    GovernorPromotionSet{}.ResolveProperties(nullptr);
    GovernorReplace{}.ResolveProperties(nullptr);
    check_row(query, &GreatPersonClass::SetGreatPersonClassType);
    check_row(query, &GreatPersonIndividual::SetGreatPersonIndividualType);
    check_row(query, &GreatWork::SetGreatWorkType);
    check_row(query, &GreatWork_ImprovementType::SetGreatWorkType);
    check_row(query, &GreatWork_MODE::SetGreatWorkType);
    GreatWork_ValidSubType{}.ResolveProperties(nullptr);
    GreatWork_YieldChange{}.ResolveProperties(nullptr);
    GreatWorkModifier{}.ResolveProperties(nullptr);
    check_row(query, &GreatWorkObjectType::SetGreatWorkObjectType);
    check_row(query, &GreatWorkSlotType::SetGreatWorkSlotType);
    check_row(query, &Happiness::SetHappinessType);
    check_row(query, &Happiness_XP1::SetHappinessType);
    check_row(query, &HeroClass::SetHeroClassType);
    HeroClassProgression{}.ResolveProperties(nullptr);
    HeroClassUnitCommand{}.ResolveProperties(nullptr);
    check_row(query, &Improvement::SetImprovementType);
    Improvement_Adjacency{}.ResolveProperties(nullptr);
    Improvement_BonusYieldChange{}.ResolveProperties(nullptr);
    Improvement_InvalidAdjacentFeature{}.ResolveProperties(nullptr);
    check_row(query, &Improvement_MODE::SetImprovementType);
    check_row(query, &Improvement_Tourism::SetImprovementType);
    Improvement_ValidAdjacentResource{}.ResolveProperties(nullptr);
    Improvement_ValidAdjacentTerrain{}.ResolveProperties(nullptr);
    Improvement_ValidBuildUnit{}.ResolveProperties(nullptr);
    Improvement_ValidFeature{}.ResolveProperties(nullptr);
    Improvement_ValidResource{}.ResolveProperties(nullptr);
    Improvement_ValidTerrain{}.ResolveProperties(nullptr);
    {
        Improvement_XP2 row{};
        row.SetImprovementType("ROW");
        check(row.improvement_type_hash == row_hash);
        check_catalog_row(row, query);
        row.SetImprovementType(nullptr);
        check(!*row.GetTypeName() && row.improvement_type_hash == 0);
    }
    Improvement_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Improvement_YieldsOutsideTerritory::SetImprovementType);
    Kind{}.ResolveProperties(nullptr);
    check_row(query, &Leader::SetLeaderType);
    check_row(query, &Leader_XP2::SetLeaderType);
    LeaderTrait{}.ResolveProperties(nullptr);
    check_row(query, &LoyaltyLevel::SetLoyaltyLevelType);
    MajorStartingUnit{}.ResolveProperties(nullptr);
    check_row(query, &Map::SetMapSizeType);
    Map_GreatPersonClass{}.ResolveProperties(nullptr);
    check_row(query, &Map_XP2::SetMapSizeType);
    check_row(query, &MapTemperature::SetMapTemperatureType);
    check_row(query, &MinorCivBonus::SetMinorCivBonusType);
    check_row(query, &Moment::SetMomentType);
    check_row(query, &MomentDataType::SetMomentDataType);
    MomentIllustration{}.ResolveProperties(nullptr);
    check_row(query, &MomentIllustrationType::SetMomentIllustrationType);
    check_row(query, &Month::SetMonthType);
    MutuallyExclusiveBuilding{}.ResolveProperties(nullptr);
    MutuallyExclusiveDistrict{}.ResolveProperties(nullptr);
    check_row(query, &NamedDesert::SetNamedDesertType);
    NamedDesertCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedLake::SetNamedLakeType);
    NamedLakeCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedMountain::SetNamedMountainType);
    NamedMountainCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedOcean::SetNamedOceanType);
    NamedOceanCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedRiver::SetNamedRiverType);
    NamedRiverCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedSea::SetNamedSeaType);
    NamedSeaCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedVolcano::SetNamedVolcanoType);
    NamedVolcanoCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NodeDefinition::SetNodeType);
    check_row(query, &Notification::SetNotificationType);
    ObsoletePolicy{}.ResolveProperties(nullptr);
    check_row(query, &PlotEvalCondition::SetConditionType);
    check_row(query, &Policy::SetPolicyType);
    Policy_GovernmentExclusive_XP2{}.ResolveProperties(nullptr);
    check_row(query, &Policy_XP1::SetPolicyType);
    PolicyModifier{}.ResolveProperties(nullptr);
    PrevailingWind{}.ResolveProperties(nullptr);
    {
        Project row{};
        row.type = "ROW";
        check_catalog_row(row, query);
    }
    Project_BuildingCost{}.ResolveProperties(nullptr);
    Project_GreatPersonPoint{}.ResolveProperties(nullptr);
    check_row(query, &Project_MODE::SetProjectType);
    Project_ResourceCost{}.ResolveProperties(nullptr);
    check_row(query, &Project_XP1::SetProjectType);
    check_row(query, &Project_XP2::SetProjectType);
    Project_YieldConversion{}.ResolveProperties(nullptr);
    ProjectPrereq{}.ResolveProperties(nullptr);
    check_row(query, &ProposalBlocker::SetProposalBlockerType);
    check_row(query, &ProposalType::SetProposalType);
    check_row(query, &PseudoYield::SetPseudoYieldType);
    check_row(query, &Quest::SetQuestType);
    check_row(query, &RandomAgenda::SetAgendaType);
    check_row(query, &RandomAgenda_XP2::SetAgendaType);
    RandomAgendaCivicTag{}.ResolveProperties(nullptr);
    RandomAgendaEraTag{}.ResolveProperties(nullptr);
    check_row(query, &RandomAgendaForCivic::SetCivicType);
    check_row(query, &RandomAgendaInEra::SetEraType);
    check_row(query, &RandomEvent::SetRandomEventType);
    RandomEvent_Damage{}.ResolveProperties(nullptr);
    RandomEvent_DamagedUnit{}.ResolveProperties(nullptr);
    RandomEvent_Feature{}.ResolveProperties(nullptr);
    RandomEvent_Frequency{}.ResolveProperties(nullptr);
    RandomEvent_ImprovementPlacement{}.ResolveProperties(nullptr);
    RandomEvent_Notification{}.ResolveProperties(nullptr);
    RandomEvent_PillagedBuilding{}.ResolveProperties(nullptr);
    RandomEvent_PillagedDistrict{}.ResolveProperties(nullptr);
    RandomEvent_PillagedImprovement{}.ResolveProperties(nullptr);
    RandomEvent_Terrain{}.ResolveProperties(nullptr);
    RandomEvent_Yield{}.ResolveProperties(nullptr);
    check_row(query, &RealismSetting::SetRealismSettingType);
    check_row(query, &Religion::SetReligionType);
    {
        Resolution row{};
        row.type = "ROW";
        check_view(row, query);
    }
    ResolutionEffect{}.ResolveProperties(nullptr);
    check_plot_row(query, &Resource::SetResourceType);
    check_row(query, &Resource_Condition::SetResourceType);
    {
        Resource_Consumption row{};
        row.type_name = "ROW";
        check_catalog_row(row, query);
    }
    Resource_Distribution{}.ResolveProperties(nullptr);
    Resource_Harvest{}.ResolveProperties(nullptr);
    Resource_SeaLuxury{}.ResolveProperties(nullptr);
    Resource_SeaStrategic{}.ResolveProperties(nullptr);
    Resource_TradeRouteYield{}.ResolveProperties(nullptr);
    Resource_ValidFeature{}.ResolveProperties(nullptr);
    Resource_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &ResourceCorporation::SetResourceType);
    check_row(query, &ResourceIndustry::SetResourceType);
    {
        Route row{};
        row.SetRouteType("ROW");
        check_owned(row, query, &Route::SetRouteType);
    }
    Route_ResourceCost{}.ResolveProperties(nullptr);
    Route_ValidBuildUnit{}.ResolveProperties(nullptr);
    {
        Route_XP2 row{};
        row.SetRouteType("ROW");
        check(row.hash == row_hash);
        check_owned(row, query, &Route_XP2::SetRouteType);
        row.SetRouteType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    check_row(query, &SavingType::SetSavingType);
    ScenarioSpecificCommand{}.ResolveProperties(nullptr);
    check_row(query, &ScoringCategory::SetCategoryType);
    {
        ScoringLineItem row{};
        row.SetLineItemType("ROW");
        check(row.line_item_type_hash == row_hash);
        check_owned(row, query, &ScoringLineItem::SetLineItemType);
        row.SetLineItemType(nullptr);
        check(!*row.GetTypeName() && row.line_item_type_hash == 0);
    }
    check_row(query, &Season::SetSeasonType);
    check_row(query, &SecretSociety::SetSecretSocietyType);
    check_row(query, &SettlementPreference::SetPreferenceType);
    StartBiasFeature{}.ResolveProperties(nullptr);
    StartBiasResource{}.ResolveProperties(nullptr);
    check_row(query, &StartBiasRiver::SetCivilizationType);
    StartBiasTerrain{}.ResolveProperties(nullptr);
    {
        StartEra row{};
        row.SetEraType("ROW");
        check(row.type == row_hash);
        check_catalog_row(row, query);
        row.SetEraType(nullptr);
        check(!*row.GetTypeName() && row.type == 0);
    }
    check_row(query, &StartEra_XP2::SetEraType);
    StartingBoostedCivic{}.ResolveProperties(nullptr);
    StartingBoostedTechnology{}.ResolveProperties(nullptr);
    StartingBuilding{}.ResolveProperties(nullptr);
    StartingCivic{}.ResolveProperties(nullptr);
    StartingGovernment{}.ResolveProperties(nullptr);
    check_row(query, &Strategy::SetStrategyType);
    Strategy_Priority{}.ResolveProperties(nullptr);
    Strategy_YieldPriority{}.ResolveProperties(nullptr);
    StrategyCondition{}.ResolveProperties(nullptr);
    check_row(query, &TargetType::SetTargetType);
    {
        Technology row{};
        row.type_name = "ROW";
        check_catalog_row(row, query);
    }
    check_row(query, &Technology_XP2::SetTechnologyType);
    TechnologyPrereq{}.ResolveProperties(nullptr);
    TechnologyRandomCost{}.ResolveProperties(nullptr);
    check_plot_row(query, &Terrain::SetTerrainType);
    Terrain_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &TerrainClass::SetTerrainClassType);
    check_row(query, &Trait::SetTraitType);
    TraitModifier{}.ResolveProperties(nullptr);
    check_row(query, &TriggeredBehaviorTree::SetTriggerType);
    TurnPhase{}.ResolveProperties(nullptr);
    {
        TurnSegment row{};
        row.SetTurnSegmentType("ROW");
        check(row.hash == row_hash);
        check_view(row, query);
        row.SetTurnSegmentType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    check_row(query, &TurnTimer::SetTurnTimerType);
    check_row(query, &Type::SetType);
    check_row(query, &Unit::SetUnitType);
    Unit_BuildingPrereq{}.ResolveProperties(nullptr);
    check_row(query, &Unit_MODE::SetUnitType);
    Unit_RebellionTag{}.ResolveProperties(nullptr);
    check_row(query, &Unit_RockbandResult_XP2::SetResultType);
    check_row(query, &Unit_XP2::SetUnitType);
    check_row(query, &UnitAbility::SetUnitAbilityType);
    UnitAbilityModifier{}.ResolveProperties(nullptr);
    UnitAiInfo{}.ResolveProperties(nullptr);
    check_row(query, &UnitAiType::SetAiType);
    UnitCapture{}.ResolveProperties(nullptr);
    check_row(query, &UnitCommand::SetCommandType);
    {
        UnitOperation row{};
        row.operation_type = "ROW";
        check_catalog_row(row, query);
    }
    check_row(query, &UnitOperation_XP2::SetOperationType);
    check_row(query, &UnitPromotion::SetUnitPromotionType);
    check_row(query, &UnitPromotionClass::SetPromotionClassType);
    UnitPromotionPrereq{}.ResolveProperties(nullptr);
    check_row(query, &UnitReplace::SetCivUniqueUnitType);
    UnitRetreat_XP1{}.ResolveProperties(nullptr);
    UnitUpgrade{}.ResolveProperties(nullptr);
    check_row(query, &Victory::SetVictoryType);
    check_row(query, &Visibility::SetVisibilityType);
    check_row(query, &Visibility_XP2::SetVisibilityType);
    check_row(query, &VotingBlocker::SetVotingBlockerType);
    check_row(query, &War::SetWarType);
    check_row(query, &WMD::SetWeaponType);
    check_row(query, &Yield::SetYieldType);
}

void check_numbers() {
    bool point = true;
    for (auto* s : {"", "+", "-", "-12", "+0005"}) check(IsNumber(s, &point) && !point);
    for (auto* s : {".", "+.", "-.5", "10.", "1.33"}) check(IsNumber(s, &point) && point);
    for (auto* s : {"1..0", "0-1", ".+", " 4", "0x30", "1e4", "5 "})
        check(!IsNumber(s, &point) && point);
}

void check_database(Database::SQLiteConnection& connection) {
    check(!connection.Query("SELECT missing", -1));
    std::unique_ptr<Query> query(connection.Query(
        "SELECT Flag, ?, ?, 'true', 'T', '1x', 'F', 'yes', 1.5, NULL FROM Flags", -1));
    char text[] = "old";
    check(query && query->Bind(1, text, true) && query->Bind(2, -8));
    text[0] = 'x';
    check(query->Step() && query->ColumnType(0) == 6 && query->GetBool(0));
    check(std::string_view(query->GetText(1)) == "old" && query->GetInt(2) == -8);
    check(query->GetBool(2) && query->GetBool(3) && query->GetBool(4) && query->GetBool(5));
    check(!query->GetBool(6) && !query->GetBool(7) && !query->GetBool(8) && !query->GetBool(9));
    check(query->GetFloat(8) == 1.5f && query->Reset());
    check(query->Step() && !query->GetText(1) && query->ColumnType(2) == Database::Null);
}

void check_properties(sqlite3* db) {
    Database::SQLiteConnection connection(db);
    check(sqlite3_exec(db, R"(
        CREATE TABLE Flags(Flag BOOLEAN);
        INSERT INTO Flags VALUES(1);
        CREATE TABLE Agendas(AgendaType, Description, Name, OperationList);
        INSERT INTO Agendas VALUES('ROW','x','y',NULL),('B','other','b',NULL),('C','','',NULL);
        CREATE TABLE TypeProperties(Type, Name, Value);
        INSERT INTO TypeProperties VALUES
            ('ROW','test','42'),('B','test','-7'),('B','String','old'),
            ('ROW','True','true'),('ROW','False','false'),('ROW','Int','-12'),
            ('ROW','String','1e5'),('ROW','Upper','TRUE'),('ROW','Empty',''),
            ('ROW','Float','+.125'),('ROW','Huge','4294967298'),('ROW','','-1'),
            ('C',NULL,'14'),('C','NoValue',NULL);
    )", nullptr, nullptr, nullptr) == 0);
    check_database(connection);
    PropertyManagerAccessor accessor;
    check(accessor.Get() == accessor.Get());
    check(accessor.Get()->RegisterKey("test") == test_key && accessor.Get()->names.at(test_key) == "test");
    std::unique_ptr<Query> query(connection.Query(
        "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name", -1));
    check_rows(query.get());
    Row row;
    row._ResolveProperties(nullptr, nullptr);
    row._ResolveProperties(nullptr, "");
    row._ResolveProperties(query.get(), "C");
    check(!row.m_pkProperties);
    row._ResolveProperties(query.get(), "ROW");
    check(row.m_pkProperties && row.m_pkProperties->GetSize() == 10);
    check(row.m_pkProperties->begin()->m_key == UINT32_MAX);
    check(row.GetProperty(0xa2311c4c).GetType() == Value::dvt_Bool && bool(row.GetProperty(0xa2311c4c)));
    check(row.GetProperty(0x15f3b8cb).GetType() == Value::dvt_Bool && !bool(row.GetProperty(0x15f3b8cb)));
    check(row.GetProperty(0xd3e363ae).AsInt() == -12 && row.GetProperty(0xc545923d).AsInt() == 2);
    check(row.GetProperty(0x56f9ed3f).GetType() == Value::dvt_Int32 && !row.GetProperty(0x56f9ed3f).AsInt());
    check(row.GetProperty(0xf79b8e6e).GetType() == Value::dvt_Float && float(row.GetProperty(0xf79b8e6e)) == .125f);
    check(row.GetProperty(0x66ed4860).bytes == std::string("1e5", 4));
    check(row.GetProperty(0x50610f67).bytes == std::string("TRUE", 5));
    row._ResolveProperties(query.get(), "B");
    check(row.m_pkProperties->GetSize() == 10 && row.GetProperty(test_key).AsInt() == -7);
    check(row.GetProperty(0x66ed4860).bytes == std::string("old", 4));
    check(!row.FindProperty(0x95911307));
    DefinitionCollectionBuilder builder(&connection);
    DefinitionCollectionWithTypeIndex<Agenda> agendas;
    builder.BuildCollection<AgendaCollectionBuilder>(agendas);
    builder.ResolveProperties<AgendaCollectionBuilder>(agendas);
    check(agendas.size() == 3 && agendas.At(0)->GetProperty(test_key).AsInt() == 42);
    check(agendas.At(1)->GetProperty(test_key).AsInt() == -7 && !agendas.At(2)->FindProperty(test_key));
}
}

int main() {
    check_numbers();
    sqlite3* db{};
    check(sqlite3_open(":memory:", &db) == 0);
    check_properties(db);
    check(sqlite3_close(db) == 0);
    int released = 0;
    {
        Row row;
        if (row.FindProperty(42) || row.GetProperty(42).type ||
            &row.GetProperty(42) != &Row{}.GetProperty(0)) throw std::runtime_error("unbound properties");
        row.m_pkProperties = std::make_unique<TestPropertyMap>(released);
        auto& map = static_cast<TestPropertyMap&>(*row.m_pkProperties);
        if (row.FindProperty(42) != &map.value || row.FindProperty(0) ||
            &row.GetProperty(42) != &map.value || &row.GetProperty(0) != &map.fallback)
            throw std::runtime_error("bound property dispatch");
    }
    if (released != 1) throw std::runtime_error("stack property disposal");
    auto row = std::make_unique<Row>();
    row->m_pkProperties = std::make_unique<TestPropertyMap>(released);
    std::unique_ptr<IProperties> base = std::move(row);
    base.reset();
    if (released != 2) throw std::runtime_error("heap property disposal");

    {
        using GameCore::Definition::TurnPhase;
        using GameCore::Definition::TurnSegment;
        static_assert(std::is_aggregate_v<TurnSegment> && std::is_aggregate_v<TurnPhase>);
        TurnSegment seg{};
        check(seg.hash == TurnSegment::single_player && seg.m_TurnSegmentType.empty()
              && !seg.name.has_value() && !seg.sound.has_value());
        seg.SetTurnSegmentType("TURNSEG_TEST");
        seg.SetName("Segment");
        seg.SetSound("Sound");
        TurnSegment seg_copy(seg);
        TurnSegment seg_moved(std::move(seg_copy));
        TurnSegment seg_assigned{};
        seg_assigned = seg_moved;
        check(seg_assigned == seg);

        TurnPhase phase{};
        phase.SetTurnPhaseType("PHASE_TEST");
        phase.SetActiveSegment(&seg);
        TurnPhase phase_copy(phase);
        TurnPhase phase_moved(std::move(phase_copy));
        TurnPhase phase_assigned{};
        phase_assigned = phase_moved;
        check(phase_assigned == phase);
        auto heap_phase = std::make_unique<TurnPhase>(phase);
        auto heap_seg = std::make_unique<TurnSegment>(seg);
        check(*heap_phase == phase && *heap_seg == seg);
    }
}
