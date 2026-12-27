#include "Serialization/Functions.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/ExplorationInfo.hpp"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/SiteEvaluationJob.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/Trade/Player.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/AI/TriggeredTransition.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/Barbarian/CampLocation.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingName.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/GreatWorkYieldModifier.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/HappinessModifiers.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "GameCore/City/TerrainModifiers.hpp"
#include "GameCore/City/TourismModifier.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "GameCore/City/YieldPerTerrainType.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Fallout/NuclearReactors.hpp"
#include "GameCore/Game/Gossip/AgendaData.hpp"
#include "GameCore/Game/Gossip/AnarchyData.hpp"
#include "GameCore/Game/Gossip/ArtifactData.hpp"
#include "GameCore/Game/Gossip/CityBuildingData.hpp"
#include "GameCore/Game/Gossip/CityData.hpp"
#include "GameCore/Game/Gossip/CityDistrictData.hpp"
#include "GameCore/Game/Gossip/CityStateData.hpp"
#include "GameCore/Game/Gossip/ConquerCityData.hpp"
#include "GameCore/Game/Gossip/GovernmentData.hpp"
#include "GameCore/Game/Gossip/GreatPersonData.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OtherPlayerData.hpp"
#include "GameCore/Game/Gossip/PlayerBeliefData.hpp"
#include "GameCore/Game/Gossip/PlayerCivicData.hpp"
#include "GameCore/Game/Gossip/PlayerEraData.hpp"
#include "GameCore/Game/Gossip/PlayerFeatureData.hpp"
#include "GameCore/Game/Gossip/PlayerReligionData.hpp"
#include "GameCore/Game/Gossip/PlayerTechData.hpp"
#include "GameCore/Game/Gossip/PlotData.hpp"
#include "GameCore/Game/Gossip/PolicyData.hpp"
#include "GameCore/Game/Gossip/ProjectData.hpp"
#include "GameCore/Game/Gossip/RandomEventData.hpp"
#include "GameCore/Game/Gossip/RockConcertData.hpp"
#include "GameCore/Game/Gossip/SpyData.hpp"
#include "GameCore/Game/Gossip/StrategyData.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/UnitData.hpp"
#include "GameCore/Game/Gossip/UnitImprovementBuildingData.hpp"
#include "GameCore/Game/Gossip/UnitImprovementData.hpp"
#include "GameCore/Game/Gossip/UnitPromotionData.hpp"
#include "GameCore/Game/Gossip/WMDData.hpp"
#include "GameCore/Game/Gossip/WMDStrikeData.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/ParkData.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/SecretSociety.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/TechNode.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/GameSummary/Repository.hpp"
#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/Feature/ExtraYield.hpp"
#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/StartRegion/Instance.hpp"
#include "GameCore/Map/Team/Attributes.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/BuildingFavor.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/CityWithSources.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/CultureBombTrigger.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "GameCore/Player/DistrictCreateYield.hpp"
#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "GameCore/Player/DistrictUnlockTech.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/FeatureUnlock.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "GameCore/Player/HeroClaimData.hpp"
#include "GameCore/Player/HeroDiscoveryWeightData.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PolicyFavor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/TourismIntoFavor.hpp"
#include "GameCore/Player/TourismLocation.hpp"
#include "GameCore/Player/TouristCount.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Trade/Vertex.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/AttackRangeModifiers.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Belief.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/District.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameEffects/Objects/Player.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Team.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Unit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Serialization/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/Bitfield.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "au/Serialization/Functions.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1fcf510
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::CityManager & manager) {
    manager.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fcf580
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::CityManager & manager) {
    manager.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2083d80
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::AI::DiplomaticPreference & preference) {
    const int value = static_cast<int>(preference);
    out << value;
    return out;
}

// Linux XP2 RVA 0x23f8480
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameEffects::ModifierObjectReferenceList & objects) {
    unsigned count = 0;
    in >> count;
    objects.resize(count);
    for (unsigned i = 0; i < count; ++i) in >> objects[i];
    return in;
}

// Linux XP2 RVA 0x23f85e0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const ::Types::GUID & guid) {
    out << guid.data1;
    out << guid.data2;
    out << guid.data3;
    out << guid.data4[0];
    out << guid.data4[1];
    out << guid.data4[2];
    out << guid.data4[3];
    out << guid.data4[4];
    out << guid.data4[5];
    out << guid.data4[6];
    out << guid.data4[7];
    return out;
}

// Linux XP2 RVA 0x23f8680
::Serialization::IStream & operator>>(::Serialization::IStream & in, ::Types::GUID & guid) {
    in >> guid.data1;
    in >> guid.data2;
    in >> guid.data3;
    in >> guid.data4[0];
    in >> guid.data4[1];
    in >> guid.data4[2];
    in >> guid.data4[3];
    in >> guid.data4[4];
    in >> guid.data4[5];
    in >> guid.data4[6];
    in >> guid.data4[7];
    return in;
}

// Linux XP2 RVA 0x26c36e0
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3770
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2bf7ef0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Trade::Vertex & vertex) {
    vertex.Write(out);
    return out;
}

// Linux XP2 RVA 0x2bf7f70
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Trade::Vertex & vertex) {
    vertex.Read(in);
    return in;
}

// Linux XP2 RVA 0x2c9aba0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::PlayerTypes & player) {
    const int value = static_cast<int>(player);
    out << value;
    return out;
}

// Linux XP2 RVA 0x2c9abd0
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::PlayerTypes & player) {
    int word;
    in >> word;
    player = static_cast<GameCore::PlayerTypes>(word);
    return in;
}

// Linux XP2 RVA 0x2d03e70
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::Territory::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2d03fa0
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::Territory::Instance & row) {
    row.Read(in);
    return in;
}

// Linux XP2 RVA 0x2d51b90
::Serialization::OStream & operator<<(::Serialization::OStream & out, const std::string & text) {
    out << static_cast<unsigned int>(text.size());
    for (unsigned int i = 0; i < text.size(); ++i) out << text.at(i);
    return out;
}

// Linux XP2 RVA 0x2d51c40
::Serialization::IStream & operator>>(::Serialization::IStream & in, std::string & text) {
    unsigned int size = 0;
    in >> size;
    text.resize(size, 'z');
    for (unsigned int i = 0; i < size; ++i) in >> text.at(i);
    return in;
}

// Linux XP2 RVA 0x2de3ec0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::River::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2de3f80
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::River::Instance & row) {
    row.Read(in);
    return in;
}

} // namespace Serialization
