#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionBuilder
namespace GameCore::Definition {
class DefinitionCollectionBuilder {
public:
    // XP2 declaration 0x224a090
    DefinitionCollectionBuilder(Database::IDatabaseConnection1 * pConnection);
    // XP2 declaration 0x224a0a0
    void BuildCollection<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & collection);
    // XP2 declaration 0x224a1c0
    void BuildCollection<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> & collection);
    // XP2 declaration 0x224a2e0
    void BuildCollection<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & collection);
    // XP2 declaration 0x224a400
    void BuildCollection<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> & collection);
    // XP2 declaration 0x224a520
    void BuildCollection<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & collection);
    // XP2 declaration 0x224a640
    void BuildCollection<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> & collection);
    // XP2 declaration 0x224a760
    void BuildCollection<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & collection);
    // XP2 declaration 0x224a880
    void BuildCollection<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> & collection);
    // XP2 declaration 0x224a9a0
    void BuildCollection<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> & collection);
    // XP2 declaration 0x224aac0
    void BuildCollection<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & collection);
    // XP2 declaration 0x224abe0
    void BuildCollection<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & collection);
    // XP2 declaration 0x224ad00
    void BuildCollection<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & collection);
    // XP2 declaration 0x224ae20
    void BuildCollection<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> & collection);
    // XP2 declaration 0x224af40
    void BuildCollection<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> & collection);
    // XP2 declaration 0x224b060
    void BuildCollection<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> & collection);
    // XP2 declaration 0x224b180
    void BuildCollection<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & collection);
    // XP2 declaration 0x224b2a0
    void BuildCollection<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & collection);
    // XP2 declaration 0x224b3c0
    void BuildCollection<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> & collection);
    // XP2 declaration 0x224b4e0
    void BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> & collection);
    // XP2 declaration 0x224b600
    void BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & collection);
    // XP2 declaration 0x224b720
    void BuildCollection<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> & collection);
    // XP2 declaration 0x224b840
    void BuildCollection<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> & collection);
    // XP2 declaration 0x224b960
    void BuildCollection<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & collection);
    // XP2 declaration 0x224ba80
    void BuildCollection<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & collection);
    // XP2 declaration 0x224bba0
    void BuildCollection<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & collection);
    // XP2 declaration 0x224bcc0
    void BuildCollection<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> & collection);
    // XP2 declaration 0x224bde0
    void BuildCollection<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & collection);
    // XP2 declaration 0x224bf00
    void BuildCollection<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & collection);
    // XP2 declaration 0x224c020
    void BuildCollection<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> & collection);
    // XP2 declaration 0x224c140
    void BuildCollection<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & collection);
    // XP2 declaration 0x224c260
    void BuildCollection<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & collection);
    // XP2 declaration 0x224c380
    void BuildCollection<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> & collection);
    // XP2 declaration 0x224c4a0
    void BuildCollection<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> & collection);
    // XP2 declaration 0x224c5c0
    void BuildCollection<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> & collection);
    // XP2 declaration 0x224c6e0
    void BuildCollection<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> & collection);
    // XP2 declaration 0x224c800
    void BuildCollection<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> & collection);
    // XP2 declaration 0x224c920
    void BuildCollection<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> & collection);
    // XP2 declaration 0x224ca40
    void BuildCollection<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & collection);
    // XP2 declaration 0x224cb60
    void BuildCollection<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> & collection);
    // XP2 declaration 0x224cc80
    void BuildCollection<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> & collection);
    // XP2 declaration 0x224cda0
    void BuildCollection<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & collection);
    // XP2 declaration 0x224cec0
    void BuildCollection<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> & collection);
    // XP2 declaration 0x224cfe0
    void BuildCollection<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> & collection);
    // XP2 declaration 0x224d100
    void BuildCollection<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> & collection);
    // XP2 declaration 0x224d220
    void BuildCollection<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & collection);
    // XP2 declaration 0x224d340
    void BuildCollection<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> & collection);
    // XP2 declaration 0x224d460
    void BuildCollection<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & collection);
    // XP2 declaration 0x224d580
    void BuildCollection<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> & collection);
    // XP2 declaration 0x224d6a0
    void BuildCollection<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & collection);
    // XP2 declaration 0x224d7c0
    void BuildCollection<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> & collection);
    // XP2 declaration 0x224d8e0
    void BuildCollection<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> & collection);
    // XP2 declaration 0x224da00
    void BuildCollection<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> & collection);
    // XP2 declaration 0x224db20
    void BuildCollection<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & collection);
    // XP2 declaration 0x224dc40
    void BuildCollection<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> & collection);
    // XP2 declaration 0x224dd60
    void BuildCollection<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> & collection);
    // XP2 declaration 0x224de80
    void BuildCollection<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & collection);
    // XP2 declaration 0x224dfa0
    void BuildCollection<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> & collection);
    // XP2 declaration 0x224e0c0
    void BuildCollection<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> & collection);
    // XP2 declaration 0x224e1e0
    void BuildCollection<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> & collection);
    // XP2 declaration 0x224e300
    void BuildCollection<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & collection);
    // XP2 declaration 0x224e420
    void BuildCollection<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> & collection);
    // XP2 declaration 0x224e540
    void BuildCollection<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & collection);
    // XP2 declaration 0x224e660
    void BuildCollection<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> & collection);
    // XP2 declaration 0x224e780
    void BuildCollection<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> & collection);
    // XP2 declaration 0x224e8a0
    void BuildCollection<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> & collection);
    // XP2 declaration 0x224e9c0
    void BuildCollection<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> & collection);
    // XP2 declaration 0x224eae0
    void BuildCollection<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> & collection);
    // XP2 declaration 0x224ec00
    void BuildCollection<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> & collection);
    // XP2 declaration 0x224ed20
    void BuildCollection<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & collection);
    // XP2 declaration 0x224ee40
    void BuildCollection<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & collection);
    // XP2 declaration 0x224ef60
    void BuildCollection<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & collection);
    // XP2 declaration 0x224f080
    void BuildCollection<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> & collection);
    // XP2 declaration 0x224f1a0
    void BuildCollection<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & collection);
    // XP2 declaration 0x224f2c0
    void BuildCollection<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & collection);
    // XP2 declaration 0x224f3e0
    void BuildCollection<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & collection);
    // XP2 declaration 0x224f500
    void BuildCollection<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> & collection);
    // XP2 declaration 0x224f620
    void BuildCollection<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & collection);
    // XP2 declaration 0x224f740
    void BuildCollection<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & collection);
    // XP2 declaration 0x224f860
    void BuildCollection<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> & collection);
    // XP2 declaration 0x224f980
    void BuildCollection<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & collection);
    // XP2 declaration 0x224faa0
    void BuildCollection<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> & collection);
    // XP2 declaration 0x224fbc0
    void BuildCollection<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & collection);
    // XP2 declaration 0x224fce0
    void BuildCollection<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & collection);
    // XP2 declaration 0x224fe00
    void BuildCollection<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> & collection);
    // XP2 declaration 0x224ff20
    void BuildCollection<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> & collection);
    // XP2 declaration 0x2250040
    void BuildCollection<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> & collection);
    // XP2 declaration 0x2250160
    void BuildCollection<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> & collection);
    // XP2 declaration 0x2250280
    void BuildCollection<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> & collection);
    // XP2 declaration 0x22503a0
    void BuildCollection<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> & collection);
    // XP2 declaration 0x22504c0
    void BuildCollection<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> & collection);
    // XP2 declaration 0x22505e0
    void BuildCollection<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & collection);
    // XP2 declaration 0x2250700
    void BuildCollection<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & collection);
    // XP2 declaration 0x2250820
    void BuildCollection<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & collection);
    // XP2 declaration 0x2250940
    void BuildCollection<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> & collection);
    // XP2 declaration 0x2250a60
    void BuildCollection<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> & collection);
    // XP2 declaration 0x2250b80
    void BuildCollection<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> & collection);
    // XP2 declaration 0x2250ca0
    void BuildCollection<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & collection);
    // XP2 declaration 0x2250dc0
    void BuildCollection<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> & collection);
    // XP2 declaration 0x2250ee0
    void BuildCollection<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & collection);
    // XP2 declaration 0x2251000
    void BuildCollection<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> & collection);
    // XP2 declaration 0x2251120
    void BuildCollection<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> & collection);
    // XP2 declaration 0x2251240
    void BuildCollection<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> & collection);
    // XP2 declaration 0x2251360
    void BuildCollection<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> & collection);
    // XP2 declaration 0x2251480
    void BuildCollection<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> & collection);
    // XP2 declaration 0x22515a0
    void BuildCollection<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> & collection);
    // XP2 declaration 0x22516c0
    void BuildCollection<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> & collection);
    // XP2 declaration 0x22517e0
    void BuildCollection<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & collection);
    // XP2 declaration 0x2251900
    void BuildCollection<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> & collection);
    // XP2 declaration 0x2251a20
    void BuildCollection<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> & collection);
    // XP2 declaration 0x2251b40
    void BuildCollection<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> & collection);
    // XP2 declaration 0x2251c60
    void BuildCollection<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> & collection);
    // XP2 declaration 0x2251d80
    void BuildCollection<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> & collection);
    // XP2 declaration 0x2251ea0
    void BuildCollection<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & collection);
    // XP2 declaration 0x2251fc0
    void BuildCollection<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> & collection);
    // XP2 declaration 0x22520e0
    void BuildCollection<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & collection);
    // XP2 declaration 0x2252200
    void BuildCollection<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> & collection);
    // XP2 declaration 0x2252320
    void BuildCollection<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & collection);
    // XP2 declaration 0x2252440
    void BuildCollection<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> & collection);
    // XP2 declaration 0x2252560
    void BuildCollection<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & collection);
    // XP2 declaration 0x2252680
    void BuildCollection<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> & collection);
    // XP2 declaration 0x22527a0
    void BuildCollection<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> & collection);
    // XP2 declaration 0x22528c0
    void BuildCollection<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> & collection);
    // XP2 declaration 0x22529e0
    void BuildCollection<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & collection);
    // XP2 declaration 0x2252b00
    void BuildCollection<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> & collection);
    // XP2 declaration 0x2252c20
    void BuildCollection<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> & collection);
    // XP2 declaration 0x2252d40
    void BuildCollection<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> & collection);
    // XP2 declaration 0x2252e60
    void BuildCollection<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & collection);
    // XP2 declaration 0x2252f80
    void BuildCollection<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & collection);
    // XP2 declaration 0x22530a0
    void BuildCollection<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & collection);
    // XP2 declaration 0x22531c0
    void BuildCollection<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> & collection);
    // XP2 declaration 0x22532e0
    void BuildCollection<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> & collection);
    // XP2 declaration 0x2253400
    void BuildCollection<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> & collection);
    // XP2 declaration 0x2253520
    void BuildCollection<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & collection);
    // XP2 declaration 0x2253640
    void BuildCollection<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> & collection);
    // XP2 declaration 0x2253760
    void BuildCollection<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> & collection);
    // XP2 declaration 0x2253880
    void BuildCollection<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> & collection);
    // XP2 declaration 0x22539a0
    void BuildCollection<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> & collection);
    // XP2 declaration 0x2253ac0
    void BuildCollection<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & collection);
    // XP2 declaration 0x2253be0
    void BuildCollection<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & collection);
    // XP2 declaration 0x2253d00
    void BuildCollection<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & collection);
    // XP2 declaration 0x2253e20
    void BuildCollection<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & collection);
    // XP2 declaration 0x2253f40
    void BuildCollection<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> & collection);
    // XP2 declaration 0x2254060
    void BuildCollection<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> & collection);
    // XP2 declaration 0x2254180
    void BuildCollection<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> & collection);
    // XP2 declaration 0x22542a0
    void BuildCollection<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> & collection);
    // XP2 declaration 0x22543c0
    void BuildCollection<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> & collection);
    // XP2 declaration 0x22544e0
    void BuildCollection<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & collection);
    // XP2 declaration 0x2254600
    void BuildCollection<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> & collection);
    // XP2 declaration 0x2254720
    void BuildCollection<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & collection);
    // XP2 declaration 0x2254840
    void BuildCollection<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> & collection);
    // XP2 declaration 0x2254960
    void BuildCollection<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & collection);
    // XP2 declaration 0x2254a80
    void BuildCollection<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> & collection);
    // XP2 declaration 0x2254ba0
    void BuildCollection<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> & collection);
    // XP2 declaration 0x2254cc0
    void BuildCollection<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & collection);
    // XP2 declaration 0x2254de0
    void BuildCollection<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> & collection);
    // XP2 declaration 0x2254f00
    void BuildCollection<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & collection);
    // XP2 declaration 0x2255020
    void BuildCollection<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & collection);
    // XP2 declaration 0x2255140
    void BuildCollection<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> & collection);
    // XP2 declaration 0x2255260
    void BuildCollection<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & collection);
    // XP2 declaration 0x2255380
    void BuildCollection<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & collection);
    // XP2 declaration 0x22554a0
    void BuildCollection<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & collection);
    // XP2 declaration 0x22555c0
    void BuildCollection<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> & collection);
    // XP2 declaration 0x22556e0
    void BuildCollection<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> & collection);
    // XP2 declaration 0x2255800
    void BuildCollection<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & collection);
    // XP2 declaration 0x2255920
    void BuildCollection<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & collection);
    // XP2 declaration 0x2255a40
    void BuildCollection<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> & collection);
    // XP2 declaration 0x2255b60
    void BuildCollection<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & collection);
    // XP2 declaration 0x2255c80
    void BuildCollection<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> & collection);
    // XP2 declaration 0x2255da0
    void BuildCollection<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> & collection);
    // XP2 declaration 0x2255ec0
    void BuildCollection<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & collection);
    // XP2 declaration 0x2255fe0
    void BuildCollection<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> & collection);
    // XP2 declaration 0x2256100
    void BuildCollection<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> & collection);
    // XP2 declaration 0x2256220
    void BuildCollection<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> & collection);
    // XP2 declaration 0x2256340
    void BuildCollection<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & collection);
    // XP2 declaration 0x2256460
    void BuildCollection<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & collection);
    // XP2 declaration 0x2256580
    void BuildCollection<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & collection);
    // XP2 declaration 0x22566a0
    void BuildCollection<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> & collection);
    // XP2 declaration 0x22567c0
    void BuildCollection<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> & collection);
    // XP2 declaration 0x22568e0
    void BuildCollection<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & collection);
    // XP2 declaration 0x2256a00
    void BuildCollection<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & collection);
    // XP2 declaration 0x2256b20
    void BuildCollection<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> & collection);
    // XP2 declaration 0x2256c40
    void BuildCollection<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> & collection);
    // XP2 declaration 0x2256d60
    void BuildCollection<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> & collection);
    // XP2 declaration 0x2256e80
    void BuildCollection<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> & collection);
    // XP2 declaration 0x2256fa0
    void BuildCollection<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & collection);
    // XP2 declaration 0x22570c0
    void BuildCollection<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & collection);
    // XP2 declaration 0x22571e0
    void BuildCollection<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & collection);
    // XP2 declaration 0x2257300
    void BuildCollection<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> & collection);
    // XP2 declaration 0x2257420
    void BuildCollection<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & collection);
    // XP2 declaration 0x2257540
    void BuildCollection<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> & collection);
    // XP2 declaration 0x2257660
    void BuildCollection<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & collection);
    // XP2 declaration 0x2257780
    void BuildCollection<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> & collection);
    // XP2 declaration 0x22578a0
    void BuildCollection<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & collection);
    // XP2 declaration 0x22579c0
    void BuildCollection<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> & collection);
    // XP2 declaration 0x2257ae0
    void BuildCollection<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & collection);
    // XP2 declaration 0x2257c00
    void BuildCollection<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> & collection);
    // XP2 declaration 0x2257d20
    void BuildCollection<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & collection);
    // XP2 declaration 0x2257e40
    void BuildCollection<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> & collection);
    // XP2 declaration 0x2257f60
    void BuildCollection<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & collection);
    // XP2 declaration 0x2258080
    void BuildCollection<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> & collection);
    // XP2 declaration 0x22581a0
    void BuildCollection<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & collection);
    // XP2 declaration 0x22582c0
    void BuildCollection<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> & collection);
    // XP2 declaration 0x22583e0
    void BuildCollection<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> & collection);
    // XP2 declaration 0x2258500
    void BuildCollection<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> & collection);
    // XP2 declaration 0x2258620
    void BuildCollection<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & collection);
    // XP2 declaration 0x2258740
    void BuildCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> & collection);
    // XP2 declaration 0x2258860
    void BuildCollection<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & collection);
    // XP2 declaration 0x2258980
    void BuildCollection<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> & collection);
    // XP2 declaration 0x2258aa0
    void BuildCollection<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> & collection);
    // XP2 declaration 0x2258bc0
    void BuildCollection<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & collection);
    // XP2 declaration 0x2258ce0
    void BuildCollection<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & collection);
    // XP2 declaration 0x2258e00
    void BuildCollection<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & collection);
    // XP2 declaration 0x2258f20
    void BuildCollection<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> & collection);
    // XP2 declaration 0x2259040
    void BuildCollection<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> & collection);
    // XP2 declaration 0x2259160
    void BuildCollection<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> & collection);
    // XP2 declaration 0x2259280
    void BuildCollection<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & collection);
    // XP2 declaration 0x22593a0
    void BuildCollection<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & collection);
    // XP2 declaration 0x22594c0
    void BuildCollection<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & collection);
    // XP2 declaration 0x22595e0
    void BuildCollection<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> & collection);
    // XP2 declaration 0x2259700
    void BuildCollection<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> & collection);
    // XP2 declaration 0x2259820
    void BuildCollection<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & collection);
    // XP2 declaration 0x2259940
    void BuildCollection<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> & collection);
    // XP2 declaration 0x2259a60
    void BuildCollection<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & collection);
    // XP2 declaration 0x2259b80
    void BuildCollection<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & collection);
    // XP2 declaration 0x2259ca0
    void BuildCollection<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> & collection);
    // XP2 declaration 0x2259dc0
    void BuildCollection<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> & collection);
    // XP2 declaration 0x2259ee0
    void BuildCollection<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & collection);
    // XP2 declaration 0x225a000
    void BuildCollection<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & collection);
    // XP2 declaration 0x225a120
    void BuildCollection<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & collection);
    // XP2 declaration 0x225a240
    void BuildCollection<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> & collection);
    // XP2 declaration 0x225a360
    void BuildCollection<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> & collection);
    // XP2 declaration 0x225a480
    void BuildCollection<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> & collection);
    // XP2 declaration 0x225a5a0
    void BuildCollection<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> & collection);
    // XP2 declaration 0x225a6c0
    void BuildCollection<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> & collection);
    // XP2 declaration 0x225a7e0
    void BuildCollection<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> & collection);
    // XP2 declaration 0x225a900
    void BuildCollection<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> & collection);
    // XP2 declaration 0x225aa20
    void BuildCollection<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> & collection);
    // XP2 declaration 0x225ab40
    void BuildCollection<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> & collection);
    // XP2 declaration 0x225ac60
    void BuildCollection<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> & collection);
    // XP2 declaration 0x225ad80
    void BuildCollection<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> & collection);
    // XP2 declaration 0x225aea0
    void BuildCollection<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & collection);
    // XP2 declaration 0x225afc0
    void BuildCollection<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & collection);
    // XP2 declaration 0x225b0e0
    void BuildCollection<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & collection);
    // XP2 declaration 0x225b200
    void BuildCollection<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> & collection);
    // XP2 declaration 0x225b320
    void BuildCollection<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & collection);
    // XP2 declaration 0x225b440
    void BuildCollection<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> & collection);
    // XP2 declaration 0x225b560
    void BuildCollection<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & collection);
    // XP2 declaration 0x225b680
    void BuildCollection<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> & collection);
    // XP2 declaration 0x225b7a0
    void BuildCollection<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & collection);
    // XP2 declaration 0x225b8c0
    void BuildCollection<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> & collection);
    // XP2 declaration 0x225b9e0
    void BuildCollection<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> & collection);
    // XP2 declaration 0x225bb00
    void BuildCollection<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> & collection);
    // XP2 declaration 0x225bc20
    void BuildCollection<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> & collection);
    // XP2 declaration 0x225bd40
    void BuildCollection<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & collection);
    // XP2 declaration 0x225be60
    void BuildCollection<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> & collection);
    // XP2 declaration 0x225bf80
    void BuildCollection<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> & collection);
    // XP2 declaration 0x225c0a0
    void BuildCollection<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & collection);
    // XP2 declaration 0x225c1c0
    void BuildCollection<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> & collection);
    // XP2 declaration 0x225c2e0
    void BuildCollection<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & collection);
    // XP2 declaration 0x225c400
    void BuildCollection<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & collection);
    // XP2 declaration 0x225c520
    void BuildCollection<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & collection);
    // XP2 declaration 0x225c640
    void BuildCollection<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> & collection);
    // XP2 declaration 0x225c760
    void BuildCollection<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & collection);
    // XP2 declaration 0x225c880
    void BuildCollection<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & collection);
    // XP2 declaration 0x225c9a0
    void BuildCollection<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> & collection);
    // XP2 declaration 0x225cac0
    void BuildCollection<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & collection);
    // XP2 declaration 0x225cbe0
    void BuildCollection<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & collection);
    // XP2 declaration 0x225cd00
    void BuildCollection<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & collection);
    // XP2 declaration 0x225ce20
    void BuildCollection<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & collection);
    // XP2 declaration 0x225cf40
    void BuildCollection<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & collection);
    // XP2 declaration 0x225d060
    void BuildCollection<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & collection);
    // XP2 declaration 0x225d180
    void BuildCollection<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & collection);
    // XP2 declaration 0x225d2a0
    void BuildCollection<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> & collection);
    // XP2 declaration 0x225d3c0
    void BuildCollection<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & collection);
    // XP2 declaration 0x225d4e0
    void BuildCollection<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & collection);
    // XP2 declaration 0x225d600
    void BuildCollection<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & collection);
    // XP2 declaration 0x225d720
    void BuildCollection<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & collection);
    // XP2 declaration 0x225d840
    void BuildCollection<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & collection);
    // XP2 declaration 0x225d960
    void BuildCollection<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & collection);
    // XP2 declaration 0x225da80
    void BuildCollection<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> & collection);
    // XP2 declaration 0x225dba0
    void BuildCollection<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & collection);
    // XP2 declaration 0x225dcc0
    void BuildCollection<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> & collection);
    // XP2 declaration 0x225dde0
    void BuildCollection<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> & collection);
    // XP2 declaration 0x225df00
    void BuildCollection<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & collection);
    // XP2 declaration 0x225e020
    void BuildCollection<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> & collection);
    // XP2 declaration 0x225e140
    void BuildCollection<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & collection);
    // XP2 declaration 0x225e260
    void BuildCollection<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> & collection);
    // XP2 declaration 0x225e380
    void BuildCollection<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & collection);
    // XP2 declaration 0x225e4a0
    void BuildCollection<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & collection);
    // XP2 declaration 0x225e5c0
    void BuildCollection<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & collection);
    // XP2 declaration 0x225e6e0
    void BuildCollection<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & collection);
    // XP2 declaration 0x225e800
    void BuildCollection<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> & collection);
    // XP2 declaration 0x225e920
    void BuildCollection<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & collection);
    // XP2 declaration 0x225ea40
    void BuildCollection<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> & collection);
    // XP2 declaration 0x225eb60
    void BuildCollection<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & collection);
    // XP2 declaration 0x225ec80
    void BuildCollection<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> & collection);
    // XP2 declaration 0x225eda0
    void BuildCollection<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> & collection);
    // XP2 declaration 0x225eec0
    void BuildCollection<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & collection);
    // XP2 declaration 0x225efe0
    void BuildCollection<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> & collection);
    // XP2 declaration 0x225f100
    void BuildCollection<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> & collection);
    // XP2 declaration 0x225f220
    void BuildCollection<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> & collection);
    // XP2 declaration 0x225f340
    void BuildCollection<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> & collection);
    // XP2 declaration 0x225f460
    void BuildCollection<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> & collection);
    // XP2 declaration 0x225f580
    void BuildCollection<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & collection);
    // XP2 declaration 0x225f6a0
    void BuildCollection<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> & collection);
    // XP2 declaration 0x225f7c0
    void BuildCollection<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> & collection);
    // XP2 declaration 0x225f8e0
    void BuildCollection<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> & collection);
    // XP2 declaration 0x225fa00
    void BuildCollection<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> & collection);
    // XP2 declaration 0x225fb20
    void BuildCollection<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & collection);
    // XP2 declaration 0x225fc40
    void BuildCollection<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & collection);
    // XP2 declaration 0x225fd60
    void BuildCollection<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> & collection);
    // XP2 declaration 0x225fe80
    void BuildCollection<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & collection);
    // XP2 declaration 0x225ffa0
    void BuildCollection<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & collection);
    // XP2 declaration 0x22600c0
    void BuildCollection<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & collection);
    // XP2 declaration 0x22601e0
    void BuildCollection<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & collection);
    // XP2 declaration 0x2260300
    void BuildCollection<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> & collection);
    // XP2 declaration 0x2260420
    void BuildCollection<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & collection);
    // XP2 declaration 0x2260540
    void BuildCollection<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & collection);
    // XP2 declaration 0x2260660
    void BuildCollection<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & collection);
    // XP2 declaration 0x2260780
    void BuildCollection<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> & collection);
    // XP2 declaration 0x22608a0
    void BuildCollection<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> & collection);
    // XP2 declaration 0x22609c0
    void BuildCollection<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> & collection);
    // XP2 declaration 0x2260ae0
    void BuildCollection<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & collection);
    // XP2 declaration 0x2260c00
    void BuildCollection<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & collection);
    // XP2 declaration 0x2260d20
    void ResolveProperties<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & collection);
    // XP2 declaration 0x2260d90
    void ResolveProperties<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> & collection);
    // XP2 declaration 0x2260e00
    void ResolveProperties<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & collection);
    // XP2 declaration 0x2260e90
    void ResolveProperties<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> & collection);
    // XP2 declaration 0x2260f00
    void ResolveProperties<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & collection);
    // XP2 declaration 0x2260f90
    void ResolveProperties<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> & collection);
    // XP2 declaration 0x2261000
    void ResolveProperties<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & collection);
    // XP2 declaration 0x2261070
    void ResolveProperties<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> & collection);
    // XP2 declaration 0x2261100
    void ResolveProperties<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> & collection);
    // XP2 declaration 0x2261170
    void ResolveProperties<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & collection);
    // XP2 declaration 0x2261200
    void ResolveProperties<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & collection);
    // XP2 declaration 0x2261290
    void ResolveProperties<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & collection);
    // XP2 declaration 0x2261320
    void ResolveProperties<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> & collection);
    // XP2 declaration 0x2261390
    void ResolveProperties<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> & collection);
    // XP2 declaration 0x2261420
    void ResolveProperties<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> & collection);
    // XP2 declaration 0x2261490
    void ResolveProperties<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & collection);
    // XP2 declaration 0x2261520
    void ResolveProperties<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & collection);
    // XP2 declaration 0x22615b0
    void ResolveProperties<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> & collection);
    // XP2 declaration 0x2261620
    void ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> & collection);
    // XP2 declaration 0x2261690
    void ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & collection);
    // XP2 declaration 0x2261720
    void ResolveProperties<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> & collection);
    // XP2 declaration 0x2261790
    void ResolveProperties<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> & collection);
    // XP2 declaration 0x2261800
    void ResolveProperties<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & collection);
    // XP2 declaration 0x2261890
    void ResolveProperties<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & collection);
    // XP2 declaration 0x2261900
    void ResolveProperties<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & collection);
    // XP2 declaration 0x2261990
    void ResolveProperties<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> & collection);
    // XP2 declaration 0x2261a20
    void ResolveProperties<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & collection);
    // XP2 declaration 0x2261a90
    void ResolveProperties<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & collection);
    // XP2 declaration 0x2261b00
    void ResolveProperties<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> & collection);
    // XP2 declaration 0x2261b70
    void ResolveProperties<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & collection);
    // XP2 declaration 0x2261c00
    void ResolveProperties<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & collection);
    // XP2 declaration 0x2261c90
    void ResolveProperties<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> & collection);
    // XP2 declaration 0x2261d00
    void ResolveProperties<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> & collection);
    // XP2 declaration 0x2261d70
    void ResolveProperties<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> & collection);
    // XP2 declaration 0x2261de0
    void ResolveProperties<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> & collection);
    // XP2 declaration 0x2261e50
    void ResolveProperties<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> & collection);
    // XP2 declaration 0x2261ec0
    void ResolveProperties<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> & collection);
    // XP2 declaration 0x2261f50
    void ResolveProperties<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & collection);
    // XP2 declaration 0x2261fe0
    void ResolveProperties<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> & collection);
    // XP2 declaration 0x2262050
    void ResolveProperties<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> & collection);
    // XP2 declaration 0x22620c0
    void ResolveProperties<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & collection);
    // XP2 declaration 0x2262130
    void ResolveProperties<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> & collection);
    // XP2 declaration 0x22621a0
    void ResolveProperties<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> & collection);
    // XP2 declaration 0x2262230
    void ResolveProperties<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> & collection);
    // XP2 declaration 0x22622a0
    void ResolveProperties<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & collection);
    // XP2 declaration 0x2262310
    void ResolveProperties<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> & collection);
    // XP2 declaration 0x22623a0
    void ResolveProperties<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & collection);
    // XP2 declaration 0x2262430
    void ResolveProperties<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> & collection);
    // XP2 declaration 0x22624a0
    void ResolveProperties<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & collection);
    // XP2 declaration 0x2262530
    void ResolveProperties<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> & collection);
    // XP2 declaration 0x22625c0
    void ResolveProperties<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> & collection);
    // XP2 declaration 0x2262630
    void ResolveProperties<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> & collection);
    // XP2 declaration 0x22626a0
    void ResolveProperties<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & collection);
    // XP2 declaration 0x2262730
    void ResolveProperties<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> & collection);
    // XP2 declaration 0x22627a0
    void ResolveProperties<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> & collection);
    // XP2 declaration 0x2262810
    void ResolveProperties<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & collection);
    // XP2 declaration 0x22628a0
    void ResolveProperties<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> & collection);
    // XP2 declaration 0x2262910
    void ResolveProperties<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> & collection);
    // XP2 declaration 0x22629a0
    void ResolveProperties<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> & collection);
    // XP2 declaration 0x2262a10
    void ResolveProperties<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & collection);
    // XP2 declaration 0x2262aa0
    void ResolveProperties<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> & collection);
    // XP2 declaration 0x2262b10
    void ResolveProperties<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & collection);
    // XP2 declaration 0x2262b80
    void ResolveProperties<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> & collection);
    // XP2 declaration 0x2262c10
    void ResolveProperties<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> & collection);
    // XP2 declaration 0x2262c80
    void ResolveProperties<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> & collection);
    // XP2 declaration 0x2262d10
    void ResolveProperties<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> & collection);
    // XP2 declaration 0x2262da0
    void ResolveProperties<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> & collection);
    // XP2 declaration 0x2262e30
    void ResolveProperties<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> & collection);
    // XP2 declaration 0x2262ec0
    void ResolveProperties<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & collection);
    // XP2 declaration 0x2262f50
    void ResolveProperties<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & collection);
    // XP2 declaration 0x2262fe0
    void ResolveProperties<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & collection);
    // XP2 declaration 0x2263070
    void ResolveProperties<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> & collection);
    // XP2 declaration 0x2263100
    void ResolveProperties<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & collection);
    // XP2 declaration 0x2263170
    void ResolveProperties<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & collection);
    // XP2 declaration 0x2263200
    void ResolveProperties<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & collection);
    // XP2 declaration 0x2263270
    void ResolveProperties<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> & collection);
    // XP2 declaration 0x22632e0
    void ResolveProperties<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & collection);
    // XP2 declaration 0x2263370
    void ResolveProperties<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & collection);
    // XP2 declaration 0x22633e0
    void ResolveProperties<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> & collection);
    // XP2 declaration 0x2263450
    void ResolveProperties<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & collection);
    // XP2 declaration 0x22634e0
    void ResolveProperties<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> & collection);
    // XP2 declaration 0x2263570
    void ResolveProperties<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & collection);
    // XP2 declaration 0x2263600
    void ResolveProperties<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & collection);
    // XP2 declaration 0x2263690
    void ResolveProperties<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> & collection);
    // XP2 declaration 0x2263700
    void ResolveProperties<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> & collection);
    // XP2 declaration 0x2263770
    void ResolveProperties<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> & collection);
    // XP2 declaration 0x22637e0
    void ResolveProperties<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> & collection);
    // XP2 declaration 0x2263850
    void ResolveProperties<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> & collection);
    // XP2 declaration 0x22638c0
    void ResolveProperties<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> & collection);
    // XP2 declaration 0x2263930
    void ResolveProperties<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> & collection);
    // XP2 declaration 0x22639c0
    void ResolveProperties<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & collection);
    // XP2 declaration 0x2263a50
    void ResolveProperties<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & collection);
    // XP2 declaration 0x2263ae0
    void ResolveProperties<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & collection);
    // XP2 declaration 0x2263b70
    void ResolveProperties<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> & collection);
    // XP2 declaration 0x2263be0
    void ResolveProperties<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> & collection);
    // XP2 declaration 0x2263c70
    void ResolveProperties<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> & collection);
    // XP2 declaration 0x2263ce0
    void ResolveProperties<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & collection);
    // XP2 declaration 0x2263d70
    void ResolveProperties<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> & collection);
    // XP2 declaration 0x2263e00
    void ResolveProperties<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & collection);
    // XP2 declaration 0x2263e90
    void ResolveProperties<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> & collection);
    // XP2 declaration 0x2263f20
    void ResolveProperties<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> & collection);
    // XP2 declaration 0x2263fb0
    void ResolveProperties<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> & collection);
    // XP2 declaration 0x2264020
    void ResolveProperties<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> & collection);
    // XP2 declaration 0x2264090
    void ResolveProperties<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> & collection);
    // XP2 declaration 0x2264100
    void ResolveProperties<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> & collection);
    // XP2 declaration 0x2264170
    void ResolveProperties<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> & collection);
    // XP2 declaration 0x22641e0
    void ResolveProperties<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & collection);
    // XP2 declaration 0x2264270
    void ResolveProperties<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> & collection);
    // XP2 declaration 0x22642e0
    void ResolveProperties<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> & collection);
    // XP2 declaration 0x2264370
    void ResolveProperties<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> & collection);
    // XP2 declaration 0x22643e0
    void ResolveProperties<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> & collection);
    // XP2 declaration 0x2264470
    void ResolveProperties<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> & collection);
    // XP2 declaration 0x2264500
    void ResolveProperties<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & collection);
    // XP2 declaration 0x2264570
    void ResolveProperties<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> & collection);
    // XP2 declaration 0x2264600
    void ResolveProperties<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & collection);
    // XP2 declaration 0x2264690
    void ResolveProperties<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> & collection);
    // XP2 declaration 0x2264700
    void ResolveProperties<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & collection);
    // XP2 declaration 0x2264790
    void ResolveProperties<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> & collection);
    // XP2 declaration 0x2264800
    void ResolveProperties<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & collection);
    // XP2 declaration 0x2264890
    void ResolveProperties<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> & collection);
    // XP2 declaration 0x2264920
    void ResolveProperties<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> & collection);
    // XP2 declaration 0x22649b0
    void ResolveProperties<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> & collection);
    // XP2 declaration 0x2264a40
    void ResolveProperties<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & collection);
    // XP2 declaration 0x2264ad0
    void ResolveProperties<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> & collection);
    // XP2 declaration 0x2264b40
    void ResolveProperties<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> & collection);
    // XP2 declaration 0x2264bd0
    void ResolveProperties<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> & collection);
    // XP2 declaration 0x2264c60
    void ResolveProperties<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & collection);
    // XP2 declaration 0x2264cf0
    void ResolveProperties<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & collection);
    // XP2 declaration 0x2264d80
    void ResolveProperties<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & collection);
    // XP2 declaration 0x2264e10
    void ResolveProperties<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> & collection);
    // XP2 declaration 0x2264ea0
    void ResolveProperties<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> & collection);
    // XP2 declaration 0x2264f30
    void ResolveProperties<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> & collection);
    // XP2 declaration 0x2264fa0
    void ResolveProperties<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & collection);
    // XP2 declaration 0x2265030
    void ResolveProperties<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> & collection);
    // XP2 declaration 0x22650c0
    void ResolveProperties<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> & collection);
    // XP2 declaration 0x2265130
    void ResolveProperties<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> & collection);
    // XP2 declaration 0x22651a0
    void ResolveProperties<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> & collection);
    // XP2 declaration 0x2265210
    void ResolveProperties<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & collection);
    // XP2 declaration 0x2265280
    void ResolveProperties<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & collection);
    // XP2 declaration 0x2265310
    void ResolveProperties<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & collection);
    // XP2 declaration 0x22653a0
    void ResolveProperties<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & collection);
    // XP2 declaration 0x2265430
    void ResolveProperties<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> & collection);
    // XP2 declaration 0x22654c0
    void ResolveProperties<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> & collection);
    // XP2 declaration 0x2265550
    void ResolveProperties<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> & collection);
    // XP2 declaration 0x22655c0
    void ResolveProperties<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> & collection);
    // XP2 declaration 0x2265630
    void ResolveProperties<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> & collection);
    // XP2 declaration 0x22656a0
    void ResolveProperties<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & collection);
    // XP2 declaration 0x2265730
    void ResolveProperties<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> & collection);
    // XP2 declaration 0x22657c0
    void ResolveProperties<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & collection);
    // XP2 declaration 0x2265850
    void ResolveProperties<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> & collection);
    // XP2 declaration 0x22658e0
    void ResolveProperties<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & collection);
    // XP2 declaration 0x2265970
    void ResolveProperties<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> & collection);
    // XP2 declaration 0x22659e0
    void ResolveProperties<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> & collection);
    // XP2 declaration 0x2265a50
    void ResolveProperties<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & collection);
    // XP2 declaration 0x2265ae0
    void ResolveProperties<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> & collection);
    // XP2 declaration 0x2265b50
    void ResolveProperties<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & collection);
    // XP2 declaration 0x2265bc0
    void ResolveProperties<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & collection);
    // XP2 declaration 0x2265c30
    void ResolveProperties<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> & collection);
    // XP2 declaration 0x2265cc0
    void ResolveProperties<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & collection);
    // XP2 declaration 0x2265d50
    void ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & collection);
    // XP2 declaration 0x2265dc0
    void ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & collection);
    // XP2 declaration 0x2265e30
    void ResolveProperties<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> & collection);
    // XP2 declaration 0x2265ea0
    void ResolveProperties<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> & collection);
    // XP2 declaration 0x2265f10
    void ResolveProperties<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & collection);
    // XP2 declaration 0x2265f80
    void ResolveProperties<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & collection);
    // XP2 declaration 0x2265ff0
    void ResolveProperties<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> & collection);
    // XP2 declaration 0x2266080
    void ResolveProperties<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & collection);
    // XP2 declaration 0x22660f0
    void ResolveProperties<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> & collection);
    // XP2 declaration 0x2266180
    void ResolveProperties<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> & collection);
    // XP2 declaration 0x22661f0
    void ResolveProperties<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & collection);
    // XP2 declaration 0x2266280
    void ResolveProperties<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> & collection);
    // XP2 declaration 0x2266310
    void ResolveProperties<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> & collection);
    // XP2 declaration 0x2266380
    void ResolveProperties<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> & collection);
    // XP2 declaration 0x2266410
    void ResolveProperties<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & collection);
    // XP2 declaration 0x2266480
    void ResolveProperties<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & collection);
    // XP2 declaration 0x2266510
    void ResolveProperties<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & collection);
    // XP2 declaration 0x2266580
    void ResolveProperties<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> & collection);
    // XP2 declaration 0x2266610
    void ResolveProperties<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> & collection);
    // XP2 declaration 0x22666a0
    void ResolveProperties<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & collection);
    // XP2 declaration 0x2266730
    void ResolveProperties<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & collection);
    // XP2 declaration 0x22667c0
    void ResolveProperties<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> & collection);
    // XP2 declaration 0x2266850
    void ResolveProperties<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> & collection);
    // XP2 declaration 0x22668c0
    void ResolveProperties<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> & collection);
    // XP2 declaration 0x2266950
    void ResolveProperties<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> & collection);
    // XP2 declaration 0x22669e0
    void ResolveProperties<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & collection);
    // XP2 declaration 0x2266a50
    void ResolveProperties<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & collection);
    // XP2 declaration 0x2266ac0
    void ResolveProperties<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & collection);
    // XP2 declaration 0x2266b50
    void ResolveProperties<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> & collection);
    // XP2 declaration 0x2266bc0
    void ResolveProperties<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & collection);
    // XP2 declaration 0x2266c50
    void ResolveProperties<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> & collection);
    // XP2 declaration 0x2266cc0
    void ResolveProperties<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & collection);
    // XP2 declaration 0x2266d50
    void ResolveProperties<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> & collection);
    // XP2 declaration 0x2266dc0
    void ResolveProperties<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & collection);
    // XP2 declaration 0x2266e50
    void ResolveProperties<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> & collection);
    // XP2 declaration 0x2266ec0
    void ResolveProperties<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & collection);
    // XP2 declaration 0x2266f50
    void ResolveProperties<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> & collection);
    // XP2 declaration 0x2266fc0
    void ResolveProperties<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & collection);
    // XP2 declaration 0x2267050
    void ResolveProperties<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> & collection);
    // XP2 declaration 0x22670c0
    void ResolveProperties<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & collection);
    // XP2 declaration 0x2267150
    void ResolveProperties<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> & collection);
    // XP2 declaration 0x22671c0
    void ResolveProperties<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & collection);
    // XP2 declaration 0x2267250
    void ResolveProperties<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> & collection);
    // XP2 declaration 0x22672e0
    void ResolveProperties<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> & collection);
    // XP2 declaration 0x2267350
    void ResolveProperties<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> & collection);
    // XP2 declaration 0x22673e0
    void ResolveProperties<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & collection);
    // XP2 declaration 0x2267470
    void ResolveProperties<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> & collection);
    // XP2 declaration 0x22674e0
    void ResolveProperties<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & collection);
    // XP2 declaration 0x2267570
    void ResolveProperties<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> & collection);
    // XP2 declaration 0x22675e0
    void ResolveProperties<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> & collection);
    // XP2 declaration 0x2267650
    void ResolveProperties<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & collection);
    // XP2 declaration 0x22676e0
    void ResolveProperties<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & collection);
    // XP2 declaration 0x2267750
    void ResolveProperties<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & collection);
    // XP2 declaration 0x22677c0
    void ResolveProperties<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> & collection);
    // XP2 declaration 0x2267850
    void ResolveProperties<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> & collection);
    // XP2 declaration 0x22678c0
    void ResolveProperties<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> & collection);
    // XP2 declaration 0x2267950
    void ResolveProperties<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & collection);
    // XP2 declaration 0x22679e0
    void ResolveProperties<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & collection);
    // XP2 declaration 0x2267a50
    void ResolveProperties<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & collection);
    // XP2 declaration 0x2267ac0
    void ResolveProperties<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> & collection);
    // XP2 declaration 0x2267b50
    void ResolveProperties<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> & collection);
    // XP2 declaration 0x2267be0
    void ResolveProperties<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & collection);
    // XP2 declaration 0x2267c70
    void ResolveProperties<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> & collection);
    // XP2 declaration 0x2267d00
    void ResolveProperties<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & collection);
    // XP2 declaration 0x2267d90
    void ResolveProperties<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & collection);
    // XP2 declaration 0x2267e20
    void ResolveProperties<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> & collection);
    // XP2 declaration 0x2267e90
    void ResolveProperties<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> & collection);
    // XP2 declaration 0x2267f00
    void ResolveProperties<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & collection);
    // XP2 declaration 0x2267f90
    void ResolveProperties<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & collection);
    // XP2 declaration 0x2268020
    void ResolveProperties<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & collection);
    // XP2 declaration 0x22680b0
    void ResolveProperties<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> & collection);
    // XP2 declaration 0x2268120
    void ResolveProperties<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> & collection);
    // XP2 declaration 0x2268190
    void ResolveProperties<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> & collection);
    // XP2 declaration 0x2268200
    void ResolveProperties<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> & collection);
    // XP2 declaration 0x2268270
    void ResolveProperties<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> & collection);
    // XP2 declaration 0x22682e0
    void ResolveProperties<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> & collection);
    // XP2 declaration 0x2268350
    void ResolveProperties<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> & collection);
    // XP2 declaration 0x22683c0
    void ResolveProperties<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> & collection);
    // XP2 declaration 0x2268430
    void ResolveProperties<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> & collection);
    // XP2 declaration 0x22684a0
    void ResolveProperties<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> & collection);
    // XP2 declaration 0x2268510
    void ResolveProperties<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> & collection);
    // XP2 declaration 0x2268580
    void ResolveProperties<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & collection);
    // XP2 declaration 0x2268610
    void ResolveProperties<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & collection);
    // XP2 declaration 0x22686a0
    void ResolveProperties<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & collection);
    // XP2 declaration 0x2268730
    void ResolveProperties<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> & collection);
    // XP2 declaration 0x22687a0
    void ResolveProperties<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & collection);
    // XP2 declaration 0x2268830
    void ResolveProperties<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> & collection);
    // XP2 declaration 0x22688c0
    void ResolveProperties<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & collection);
    // XP2 declaration 0x2268950
    void ResolveProperties<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> & collection);
    // XP2 declaration 0x22689c0
    void ResolveProperties<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & collection);
    // XP2 declaration 0x2268a30
    void ResolveProperties<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> & collection);
    // XP2 declaration 0x2268aa0
    void ResolveProperties<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> & collection);
    // XP2 declaration 0x2268b10
    void ResolveProperties<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> & collection);
    // XP2 declaration 0x2268b80
    void ResolveProperties<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> & collection);
    // XP2 declaration 0x2268bf0
    void ResolveProperties<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & collection);
    // XP2 declaration 0x2268c60
    void ResolveProperties<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> & collection);
    // XP2 declaration 0x2268cf0
    void ResolveProperties<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> & collection);
    // XP2 declaration 0x2268d80
    void ResolveProperties<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & collection);
    // XP2 declaration 0x2268e10
    void ResolveProperties<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> & collection);
    // XP2 declaration 0x2268e80
    void ResolveProperties<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & collection);
    // XP2 declaration 0x2268ef0
    void ResolveProperties<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & collection);
    // XP2 declaration 0x2268f80
    void ResolveProperties<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & collection);
    // XP2 declaration 0x2269010
    void ResolveProperties<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> & collection);
    // XP2 declaration 0x2269080
    void ResolveProperties<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & collection);
    // XP2 declaration 0x2269110
    void ResolveProperties<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & collection);
    // XP2 declaration 0x22691a0
    void ResolveProperties<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> & collection);
    // XP2 declaration 0x2269230
    void ResolveProperties<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & collection);
    // XP2 declaration 0x22692c0
    void ResolveProperties<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & collection);
    // XP2 declaration 0x2269350
    void ResolveProperties<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & collection);
    // XP2 declaration 0x22693c0
    void ResolveProperties<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & collection);
    // XP2 declaration 0x2269430
    void ResolveProperties<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & collection);
    // XP2 declaration 0x22694c0
    void ResolveProperties<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & collection);
    // XP2 declaration 0x2269530
    void ResolveProperties<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & collection);
    // XP2 declaration 0x22695c0
    void ResolveProperties<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> & collection);
    // XP2 declaration 0x2269650
    void ResolveProperties<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & collection);
    // XP2 declaration 0x22696c0
    void ResolveProperties<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & collection);
    // XP2 declaration 0x2269730
    void ResolveProperties<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & collection);
    // XP2 declaration 0x22697a0
    void ResolveProperties<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & collection);
    // XP2 declaration 0x2269810
    void ResolveProperties<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & collection);
    // XP2 declaration 0x2269880
    void ResolveProperties<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & collection);
    // XP2 declaration 0x2269910
    void ResolveProperties<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> & collection);
    // XP2 declaration 0x2269980
    void ResolveProperties<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & collection);
    // XP2 declaration 0x22699f0
    void ResolveProperties<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> & collection);
    // XP2 declaration 0x2269a60
    void ResolveProperties<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> & collection);
    // XP2 declaration 0x2269af0
    void ResolveProperties<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & collection);
    // XP2 declaration 0x2269b80
    void ResolveProperties<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> & collection);
    // XP2 declaration 0x2269c10
    void ResolveProperties<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & collection);
    // XP2 declaration 0x2269c80
    void ResolveProperties<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> & collection);
    // XP2 declaration 0x2269cf0
    void ResolveProperties<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & collection);
    // XP2 declaration 0x2269d80
    void ResolveProperties<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & collection);
    // XP2 declaration 0x2269df0
    void ResolveProperties<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & collection);
    // XP2 declaration 0x2269e80
    void ResolveProperties<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & collection);
    // XP2 declaration 0x2269f10
    void ResolveProperties<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> & collection);
    // XP2 declaration 0x2269f80
    void ResolveProperties<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & collection);
    // XP2 declaration 0x226a010
    void ResolveProperties<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> & collection);
    // XP2 declaration 0x226a080
    void ResolveProperties<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & collection);
    // XP2 declaration 0x226a110
    void ResolveProperties<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> & collection);
    // XP2 declaration 0x226a1a0
    void ResolveProperties<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> & collection);
    // XP2 declaration 0x226a230
    void ResolveProperties<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & collection);
    // XP2 declaration 0x226a2c0
    void ResolveProperties<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> & collection);
    // XP2 declaration 0x226a330
    void ResolveProperties<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> & collection);
    // XP2 declaration 0x226a3c0
    void ResolveProperties<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> & collection);
    // XP2 declaration 0x226a430
    void ResolveProperties<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> & collection);
    // XP2 declaration 0x226a4c0
    void ResolveProperties<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> & collection);
    // XP2 declaration 0x226a550
    void ResolveProperties<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & collection);
    // XP2 declaration 0x226a5e0
    void ResolveProperties<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> & collection);
    // XP2 declaration 0x226a650
    void ResolveProperties<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> & collection);
    // XP2 declaration 0x226a6c0
    void ResolveProperties<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> & collection);
    // XP2 declaration 0x226a750
    void ResolveProperties<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> & collection);
    // XP2 declaration 0x226a7c0
    void ResolveProperties<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & collection);
    // XP2 declaration 0x226a850
    void ResolveProperties<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & collection);
    // XP2 declaration 0x226a8e0
    void ResolveProperties<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> & collection);
    // XP2 declaration 0x226a970
    void ResolveProperties<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & collection);
    // XP2 declaration 0x226aa00
    void ResolveProperties<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & collection);
    // XP2 declaration 0x226aa90
    void ResolveProperties<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & collection);
    // XP2 declaration 0x226ab00
    void ResolveProperties<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & collection);
    // XP2 declaration 0x226ab90
    void ResolveProperties<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> & collection);
    // XP2 declaration 0x226ac00
    void ResolveProperties<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & collection);
    // XP2 declaration 0x226ac70
    void ResolveProperties<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & collection);
    // XP2 declaration 0x226ad00
    void ResolveProperties<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & collection);
    // XP2 declaration 0x226ad90
    void ResolveProperties<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> & collection);
    // XP2 declaration 0x226ae20
    void ResolveProperties<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> & collection);
    // XP2 declaration 0x226aeb0
    void ResolveProperties<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> & collection);
    // XP2 declaration 0x226af40
    void ResolveProperties<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & collection);
    // XP2 declaration 0x226afd0
    void ResolveProperties<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & collection);
private:
    Database::IDatabaseConnection1 * m_Connection;  // offset 0x0
};
}
#endif // XP2 scaffold
