#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "Serialization/CityBuildStream.hpp"
#include "GameCore/AI/AdjustCityAmenetiesEffect.hpp"
#include "GameCore/AI/AdjustCityAmenetiesGovEffect.hpp"
#include "GameCore/AI/AdjustCityGreatPersonEffect.hpp"
#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"
#include "GameCore/AI/AdjustCityPropertyEffect.hpp"
#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"
#include "GameCore/AI/AdjustCityTourismImprovementsEffect.hpp"
#include "GameCore/AI/AdjustCityTourismInEraEffect.hpp"
#include "GameCore/AI/AdjustCityTourismPerFeatureEffect.hpp"
#include "GameCore/AI/AdjustCityAirDefenseEffect.hpp"
#include "GameCore/AI/AdjustCityAttacksEffect.hpp"
#include "GameCore/AI/AdjustCityCombatBonusEffect.hpp"
#include "GameCore/AI/AdjustCityBorderEffect.hpp"
#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"
#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"
#include "GameCore/AI/AdjustCitySpyYieldEffect.hpp"
#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "GameCore/AI/Governors.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Serialization/StringStream.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include <sstream>
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"
#include "GameCore/AI/CityHasGovernorRequirement.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"
#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "Serialization/GlobalAiStream.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "CombatParticipants.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "BehaviorTreeGame.hpp"
#include "CampAttackRules.hpp"
#include "CityTreeRules.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "AssaultRules.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GameCollectionAnalysis.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/AI/PlotTerrainMatchRequirement.hpp"
#include "GameCore/AI/PlotFeatureRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToCoastRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToLakeRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"
#include "GameCore/AI/PlotIsCoastRequirement.hpp"
#include "GameCore/AI/PlotIsHillsRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"
#include "GameCore/AI/PlotHasDistrict.hpp"
#include "GameCore/AI/PlotHasImprovement.hpp"
#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "HealingFixture.hpp"
#include "GameCore/AI/PlotImprovementTypeRequirement.hpp"
#include "GameCore/AI/AlwaysMetRequirement.hpp"
#include "GameCore/AI/CityHasPantheonRequirement.hpp"
#include "GameCore/AI/CityHasReligionRequirement.hpp"
#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"
#include "GameCore/AI/DeclaredFriendRequirement.hpp"
#include "GameCore/AI/HadFriendlyMeetingRequirement.hpp"
#include "GameCore/AI/HasDelegationRequirement.hpp"
#include "GameCore/AI/HasDenouncedRequirement.hpp"
#include "GameCore/AI/NeverMetRequirement.hpp"
#include "GameCore/AI/OpponentIsBarbarianRequirement.hpp"
#include "GameCore/AI/PlayerHasPantheonRequirement.hpp"
#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"
#include "GameCore/AI/PlayerIsMinorCivRequirement.hpp"
#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"
#include "GameCore/AI/PlotDistrictTypeRequirement.hpp"
#include "GameCore/AI/NearCultureBorderRequirement.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"
#include "GameCore/AI/PlotAppealBetween.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"
#include "GameCore/AI/PlotResourceClassRequirement.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"
#include "GameCore/AI/PlotResourceTypeRequirement.hpp"
#include "GameCore/AI/OwnerAnalyzer.hpp"
#include "GameCore/AI/AdjustTradeRouteCapacityEffect.hpp"
#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"
#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "GameCore/AI/AdjustCityYieldEffect.hpp"
#include "GameCore/AI/CityHasBuildingRequirement.hpp"
#include "GameCore/AI/CityHasGarrisonRequirement.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"
#include "GameCore/AI/CityPlotYieldAnalyzer.hpp"
#include "GameCore/AI/CityHasDistrictRequirement.hpp"
#include "GameCore/AI/CityHasDistrictsRequirement.hpp"
#include "GameCore/AI/CityHasGoodDistrictRequirement.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/AI/AdjustImprovementAmenityEffect.hpp"
#include "GameCore/AI/CityHasPopulationRequirement.hpp"
#include "GameCore/Utilities/Estimates.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/City/Training.hpp"

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"
#include "GameCore/AI/AddReligiousBuildingEffect.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <unistd.h>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
}

namespace GameCore::AI {

struct MilitaryOffTurnTest {
    static void MinorPreferences(Military& military, GlobalAi& global, int difficulty) {
        global.GetUnitPreferenceHandler().ExecuteLeaderQuery(military.m_defaultUnitPreferences,
            "LEADER_MINOR_CIV_DEFAULT", CivilizationTypes{-1}, HandicapTypes{difficulty});
        military.m_modifiedUnitPreferences.assign(military.m_defaultUnitPreferences.size(), FixedPoint{});
    }
    static auto Run(Military& military, ShouldContinueFunction poll) {
        return military.UpdateOffTurn(std::move(poll));
    }
    static void Analyze(Military& military) { military.AnalyzeForces(); }
    static const auto& Defenses(Military& military) {
        military.AnalyzeDefenses();
        return military.m_civDefense;
    }
    static int Needed(const MilitaryDefense& row) { return row.m_desiredNumUnits; }
};

struct TargetsTest {
    static void SetAreaRevealed(Targets& targets, unsigned id, unsigned count, unsigned revealed) {
        ExplorationInfo info(count);
        info.CellsRevealed = revealed;
        targets.m_mapAreaVisibility.insert_or_assign(id, info);
    }

    static void SetOrigin(Targets& targets, PlotCoord location) {
        targets.editOperationStartPoints().assign(1, location);
    }
};

using BoostPredicate = std::function<bool(const Definition::Boost&, const Player::Instance&)>;
void checkBoostSupport(Player::Instance&, BoostPredicate (*lookup)(BoostSupportFunctions&, const char*));

struct ImprovementTimingTest {
    static void boostTurns(Player::Instance& player, BehaviorTree::Manager& trees, Random& gameplay,
                           unsigned syntheticLeader) {
        // Stock XP2 has only TRAIT_LEADER_MAJOR_CIV in the TechBoosts system.
        BoostManager stock;
        stock.Initialize(&player, 3);
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> goals;
        goals.push_back(TechTypes{1});
        goals.push_back(TechTypes{2});
        stock.ManageBoosts(goals, "Seek Tech Boost");
        check(stock.m_supportFunctions.size() == 13 && stock.m_managedBoosts.empty() &&
              !trees.FindById(0x10000) && !gameplay.calls, "stock minor has no eligible boost handler");
        stock.AddPlayerAgenda(AgendaTypes{-1});
        check(stock.m_supportFunctions[12].BehaviorTreeName.empty(), "invalid agenda leaves support empty");
        stock.AddPlayerAgenda(AgendaTypes{0});
        const auto& support = stock.m_supportFunctions[12];
        check(support.BehaviorTreeName == "seek" && support.UniquenessHash ==
              Definitions::GetBoostHandlerDefinitions().At(0)->GetUniquenessTagHash() &&
              stock.m_managedBoosts.empty() && !gameplay.calls,
              "boost agenda uses the referenced boost slot without requesting a tree");
        stock.Uninitialize();

        // Only this synthetic leader grants the test minor support functions.
        player.game->config.slots[player.GetID()].leader = syntheticLeader;
        Research science;
        player.research_ai = &science;
        science.Initialize(&player);
        BoostManager boosts;
        boosts.Initialize(&player, 3);
        check(boosts.m_player == &player && boosts.m_allowedActiveBoosts == 3 &&
              boosts.m_supportFunctions.size() == 13 && boosts.GetBoostPtr(TechTypes{1}) ==
              Definitions::GetBoostDefinitions().At(1) && !boosts.GetBoostPtr(TechTypes{4}),
              "research initializes the leader boost list and selects just the first reference");
        Targets targets;
        player.external_targets = &targets;
        checkBoostSupport(player, [](BoostSupportFunctions& functions, const char* name) {
            ::Types::Vector<BoostSupport, ::Types::LinearAlloc::Default<1, 0>> list;
            list.push_back(BoostSupport{});
            list[0].TestFunctionHash = Utilities::MakeHash(name);
            functions.SetUpFunctions(list);
            return list[0].BoostTestFunction;
        });
        science.m_treeAnalyzer.Execute(0);
        auto& signals = player.GetSignals();
        signals.turn_activate.Emit(2, true);
        signals.turn_activate.Emit(3, false);
        check(!trees.FindById(0x10000), "wrong priority and reactivation skip boost selection");
        signals.turn_activate.Emit(3, true);
        auto* tree = trees.FindById(0x10000);
        check(tree && tree->temporary() && tree->ownerName() == "Seek Tech Boost TECH_FAST" &&
              tree->GetRequestPriority() == Control::ControlPriority{2} &&
              player.GetAiControlManager().Find(tree->GetControlId()),
              "ranked unboosted tech creates one controller for the shared uniqueness tag");
        const auto& trigger = tree->GetTrigger();
        check(trigger.TimeHorizon == 50 && trigger.BestImprovement && trigger.Improvement == ImprovementTypes{7} &&
              trigger.Technology == TechTypes{0} && trigger.Unit1 == UnitTypes{1} && trigger.Unit2 == UnitTypes{-1} &&
              trigger.ExpectedBonusValue == 20 && science.TechValue(TechTypes{0}) == FixedPoint{160} &&
              science.TechValue(TechTypes{1}) == FixedPoint{200} && !gameplay.calls,
              "quarter of temporarily ranked slot one is halved before goal order is restored");
        signals.turn_activate.Emit(3, true);
        check(!trees.FindById(0x20001),
              "live controller retains uniqueness across turns");
        trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> camps;
        camps.push_back(TechTypes{3});
        boosts.ManageBoosts(camps, "Seek Tech Boost");
        check(boosts.m_managedBoosts.empty(), "no known camps rejects a boost before valuation");
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> techs;
        techs.push_back(TechTypes{0});
        techs.push_back(TechTypes{1});
        boosts.ManageBoosts(techs, "Seek Tech Boost");
        tree = trees.FindById(0x20000);
        check(tree && boosts.m_managedBoosts.size() == 1 &&
              boosts.m_managedBoosts[0].BehaviorTreeControlId == tree->GetControlId() &&
              tree->GetTrigger().ExpectedBonusValue == 20, "direct request respects input order and uniqueness");
        trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
        auto& slot = player.game->config.slots[player.GetID()];
        const auto status = slot.status;
        slot.status = 3;
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> none;
        boosts.ManageBoosts(none, "Seek Tech Boost");
        check(boosts.m_managedBoosts.size() == 1, "human handoff skips even stale controller cleanup");
        slot.status = status;
        boosts.ManageBoosts(none, "Seek Tech Boost");
        check(boosts.m_managedBoosts.empty(), "empty request retires a destroyed controller");
        boosts.Uninitialize();
        player.external_targets = nullptr;
        science.Uninitialize();
        player.research_ai = nullptr;

        CultureAi culture;
        player.culture_ai = &culture;
        culture.Initialize(&player);
        (*culture.m_threadedCivicAnalyzer.m_analyzers)[0].Increase(79);
        BoostManager civic;
        civic.Initialize(&player, 1);
        check(civic.GetBoostPtr(CivicTypes{0}) == Definitions::GetBoostDefinitions().At(4) &&
              !civic.GetBoostPtr(CivicTypes{1}), "civic reference order and empty collection");
        ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>> desired;
        desired.push_back(CivicTypes{0});
        civic.ManageBoosts(desired, "Civic");
        tree = trees.FindById(0x30000);
        check(tree && tree->ownerName() == "Civic CIVIC_TEST" && tree->GetTrigger().ExpectedBonusValue == 9 &&
              civic.m_managedBoosts.size() == 1 && !gameplay.calls,
              "civic score truncates before the final shift and consumes no random draw");
        trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
        civic.Uninitialize();
        culture.Uninitialize();
        player.culture_ai = nullptr;
    }

    static void treeJobs(Player::Instance& player, Game::Techs& techRules, Game::Culture& civicRules,
                         GlobalAi& global, Simulation::PlayerUpkeep& upkeep) {
        Research science;
        CultureAi culture;
        player.research_ai = &science;
        player.culture_ai = &culture;
        check(science.Initialize(&player) && science.IsInitialized() && science.Initialize(&player),
              "research initialization is idempotent");
        culture.Initialize(&player);
        auto& techs = *science.m_treeAnalyzer.m_analyzers;
        auto& civics = *culture.m_threadedCivicAnalyzer.m_analyzers;
        check(science.m_syncArchive.GetID() == UINT32_MAX && culture.m_syncArchive.GetID() == UINT32_MAX,
              "nonparticipant tree archive IDs");
        check(techs.size() == 6 && civics.size() == 6 &&
              science.GetTechModifierAnalyzers().size() == 6 && culture.GetCivicAnalyzers().size() == 6 &&
              culture.GetPolicyAnalyzers().size() == 1 && culture.GetGovernmentAnalyzers().size() == 1 &&
              !science.IsFavoredTech(TechTypes{5}) && culture.GetValueOfGovt(GovernmentTypes{0}).raw == 0,
              "research and culture initialize aligned catalog and modifier rows");
        check(techs[0].IsLeaf() && !techs[4].IsLeaf() && techs[1].GetNumUnits() == 1 &&
              techs[1].GetUnit(0) == UnitTypes{0} && techs[1].m_buildings.size() == 1 &&
              techs[1].m_buildings[0] == BuildingTypes{1} && civics[0].m_unlockedGovts.size() == 1 &&
              civics[0].m_unlockedGovts[0] == GovernmentTypes{0} && civics[3].m_unlockedPolicies.size() == 1 &&
              civics[3].m_unlockedPolicies[0] == PolicyTypes{0}, "definition unlock order and building prerequisite index");

        CivicAnalysis guard;
        guard.m_player = &player;
        guard.Increase(8);
        guard.Execute(3);
        check(guard.Value() == FixedPoint{8}, "no civic leaves score unchanged");
        guard.Initialize(CivicTypes{3}, nullptr);
        guard.Execute(4);
        check(guard.Value() == FixedPoint{8} && guard.m_unlockedPolicies.size() == 1, "null owner leaves score unchanged");
        guard.Initialize(CivicTypes{0}, &player);
        check(guard.m_unlockedPolicies.empty() && guard.Value() == FixedPoint{8}, "civic rebind only replaces unlocks");

        auto& techJob = science.m_treeAnalyzer;
        auto& civicJob = culture.m_threadedCivicAnalyzer;
        auto run = [&] {
            techJob.ResetTurn();
            civicJob.ResetTurn();
            techJob.Execute(5);
            civicJob.Execute(6);
            check(techJob.IsUpdated() && civicJob.IsUpdated(), "both populated jobs finish");
        };
        run();
        check(techs[3].HasTech() && techs[3].HasBoost() && civics[3].IsOwned() && !civics[3].HasBoost() &&
              techs[3].GetNumTurns() == -1 && civics[3].TurnsNeeded() == -1 &&
              techs[3].Value().raw == 0 && civics[3].Value().raw == 0,
              "owned tech reads boost first, owned civic skips boost");
        check(!techs[5].HasTech() && !civics[5].IsOwned() && techs[5].GetNumTurns() == 2 &&
              civics[5].TurnsNeeded() == 4 && techs[5].HasBoost() && civics[5].HasBoost(),
              "owned repeatable goals still score");
        // Four distinct nodes at two science turns each. Zero culture uses whole costs.
        check(techs[0].GetNumTurns() == 8 && civics[0].TurnsNeeded() == 16 &&
              techs[0].NextTech() == TechTypes{2} && civics[0].NextCivicNeeded() == CivicTypes{2},
              "per-level deduplication, owned pruning and queued prerequisite excluded only from next choice");
        check(science.TechValue(TechTypes{0}) == FixedPoint{52} && culture.CivicValue(CivicTypes{0}) == FixedPoint{35} &&
              techs[0].SoloValue() == techs[0].Value() && civics[0].SoloValue() == civics[0].Value(),
              "old era tech doubles two for thirteen turns, civic earns three for five turns plus twenty");
        check(techs[1].Value() == FixedPoint{576.5f} && civics[1].Value() == FixedPoint{119},
              "tech caps a sixty point unit at fifty then multiplies by ten, civic takes the unscaled bid");
        check(techs[5].Value() == FixedPoint{190} && civics[5].Value() == FixedPoint{77},
              "current tech adds embark and era points before discount, civic adds era points after discount");

        science.EditFavoredTechs().assign(6, false);
        science.EditFavoredTechs()[5] = true;
        global.m_valueHorizons[1] = 8;
        upkeep.culture_turn.yield.beliefs_q8 = 2 * 256;
        upkeep.techs.boost_triggered[5] = upkeep.culture.boost_triggered[5] = false;
        run();
        check(techs[0].Value() == FixedPoint{4} && civics[0].Value() == FixedPoint{-9999} &&
              civics[0].TurnsNeeded() == 8 && techs[5].HasBoost() && civics[5].HasBoost(),
              "equal horizon gives tech one payment and civic invalid, triggered boosts stay cached");
        check(science.IsFavoredTech(TechTypes{5}) && techs[5].Value() == FixedPoint{90},
              "favored embark-all tech earns five extra per turn");
        techRules.nodes[4].m_vPrereqs = {TechTypes{5}};
        civicRules.nodes[4].m_vPrereqs = {CivicTypes{5}};
        upkeep.techs.acquired[5] = upkeep.culture.acquired[5] = false;
        techs[0].Increase(7);
        civics[0].Increase(7);
        run();
        check(techs[0].GetNumTurns() == -1 && civics[0].TurnsNeeded() == -1 &&
              techs[0].NextTech() == TechTypes{5} && civics[0].NextCivicNeeded() == CivicTypes{5} &&
              techs[0].Value() == FixedPoint{4} && !civics[0].Value().raw,
              "fourth level keeps tech solo value and clears civic score");
        player.research_ai = nullptr;
        player.culture_ai = nullptr;
    }

    static void treeValues(Player::Treasury& treasury, Player::Influence& influence, Player::Resources& resources) {
        Game::Techs techRules;
        Game::Culture civicRules;
        techRules.definitions.resize(7);
        civicRules.definitions.resize(7);
        // 4 is shared within a level, 1 reappears on a different level.
        // 5 is beyond the depth limit. Only the tech walk prunes the owned branch through 3.
        Simulation::Test::SetResearchNodes(techRules, {{0, true, -256, {1, 2, 3}}, {1, true, -256, {4}}, {2, true, -256, {4, 1}},
                           {3, true, -256, {6}}, {4, true, -256, {5}}, {5}, {6}});
        Simulation::Test::SetResearchNodes(civicRules, {{0, true, -256, {1, 2, 3, -1, 7}}, {1, true, -256, {4}}, {2, true, -256, {4, 1}},
                            {3, true, -256, {6}}, {4, true, -256, {5}}, {5}, {6}});
        Player::Techs known{techRules};
        Player::Culture acquired{civicRules};
        known.acquired[3] = acquired.acquired[3] = true;
        Simulation::PlayerUpkeep upkeep{techRules, known, treasury, civicRules, acquired, influence, resources};
        Player::Instance player;
        player.upkeep = &upkeep;

        auto value = FixedPoint::FromRaw(INT32_MAX);
        check(&(value += FixedPoint::FromRaw(1)) == &value && value.raw == INT32_MIN && value < FixedPoint{0},
              "Q8 wrap and signed comparison");
        check(&(value *= FixedPoint{1.5f}) == &value && value.raw == 1073741824, "Q8 wide product and low word");
        value = FixedPoint::FromRaw(-3);
        value *= FixedPoint{1.5f};
        check(value.raw == -5, "Q8 negative fractional product");

        TechTreeAnalysis::Rows techs;
        CivicAnalysis::Rows civics;
        TechAnalyzer researchJob;
        CivicAnalyzer civicJob;
        researchJob.Execute(1);
        civicJob.Execute(1);
        check(researchJob.IsUpdated() && civicJob.IsUpdated(), "unbound tree jobs finish");
        researchJob.ResetTurn();
        civicJob.ResetTurn();
        researchJob.Initialize(techs);
        civicJob.Initialize(civics);
        check(!researchJob.IsUpdated() && !civicJob.IsUpdated(), "binding keeps the reset state");
        researchJob.Execute(2);
        civicJob.Execute(2);
        check(researchJob.IsUpdated() && civicJob.IsUpdated(), "empty tree jobs finish");
        researchJob.ResetTurn();
        researchJob.SetUpdated();
        check(researchJob.IsUpdated(), "research job restored after load");

        constexpr int scores[] = {4, 7, -20, 11, 13, 100, 17};
        for (int i = 0; i < 7; ++i) {
            auto& tech = techs.emplace_back();
            auto& civic = civics.emplace_back();
            tech.m_player = civic.m_player = &player;
            tech.m_tech = TechTypes{i};
            civic.m_civic = CivicTypes{i};
            tech.m_value = civic.m_soloValue = FixedPoint::FromRaw(scores[i]);
            tech.m_hasTech = civic.m_isOwned = i == 3;
        }
        auto& tech = techs[0];
        auto& civic = civics[0];
        tech.Increase(FixedPoint::FromRaw(6));
        civic.Increase(FixedPoint::FromRaw(6));
        tech.CalculateFullValue(techs, true);
        civic.CalculateFullValue(civics, true);
        check(tech.Value().raw == 6 && civic.Value().raw == 6, "negative durations preserve scores");
        tech.m_turnsToResearch = civic.m_turnsToUnlock = 0;
        tech.CalculateFullValue(techs, true);
        civic.CalculateFullValue(civics, true);
        // Tech (6 + 7 + 13 + 7) * 1.5, civic (4 + 7 + 11 + 13 + 7 + 17) * 1.5.
        check(tech.Value().raw == 49 && civic.Value().raw == 88 &&
              tech.SoloValue().raw == 4 && civic.SoloValue().raw == 4,
              "three levels, per-level deduplication, negative scores and final favored scaling");
        known.acquired[3] = false;
        tech.CalculateFullValue(techs, false);
        civic.CalculateFullValue(civics, false);
        check(tech.Value().raw == 104 && civic.Value().raw == 59,
              "tech reuses full value and reads live ownership, civic starts over");
        techs[3].Increase(8);
        civics[3].Increase(-2);
        check(techs[3].Value() == FixedPoint{0} && civics[3].Value() == FixedPoint{-2},
              "only the tech increment checks cached ownership");

        tech.m_units.push_back(UnitTypes{9});
        tech.m_units.push_back(UnitTypes{2});
        tech.m_buildings.push_back(BuildingTypes{7});
        civic.m_unlockedGovts.push_back(GovernmentTypes{3});
        civic.m_unlockedPolicies.push_back(PolicyTypes{5});
        TechTreeAnalysis techCopy(tech);
        CivicAnalysis civicCopy(civic);
        TechTreeAnalysis assignedTech;
        CivicAnalysis assignedCivic;
        check(&(assignedTech = techCopy) == &assignedTech && &(assignedCivic = civicCopy) == &assignedCivic,
              "analysis assignment returns its destination");
        techCopy.Reset();
        civicCopy.m_unlockedGovts.clear();
        civicCopy.m_unlockedPolicies.clear();
        check(techCopy.GetNumTurns() == -1 && !techCopy.GetNumUnits() && techCopy.m_buildings.empty() &&
              techCopy.Value() == tech.Value() && techCopy.SoloValue() == tech.SoloValue() &&
              techCopy.GoalTech() == tech.GoalTech(), "reset only clears duration and unlock lists");
        check(tech.GetNumUnits() == 2 && assignedTech.GetUnit(0) == UnitTypes{9} &&
              assignedTech.GetUnit(1) == UnitTypes{2} && assignedTech.m_buildings[0] == BuildingTypes{7} &&
              assignedTech.m_player == &player && assignedTech.Value() == tech.Value() &&
              assignedCivic.m_player == &player && assignedCivic.Value() == civic.Value() &&
              assignedCivic.SoloValue() == civic.SoloValue() && civic.m_unlockedGovts.size() == 1 &&
              assignedCivic.m_unlockedGovts[0] == GovernmentTypes{3} && assignedCivic.m_unlockedPolicies[0] == PolicyTypes{5},
              "copies retain values, player and independent ordered unlock lists");

        Research research;
        CultureAi culture;
        research.BindAnalysis(player, std::move(techs), 0);
        culture.BindAnalysis(player, std::move(civics));
        check(research.TechValue(TechTypes{0}).raw == 104 && culture.CivicValue(CivicTypes{0}).raw == 59 &&
              research.TechValue(TechTypes{-1}) == FixedPoint{-9999} &&
              culture.CivicValue(CivicTypes{-1}) == FixedPoint{-9999}, "bound tree values and absent goals");
    }

    static void Bind(Research& science, CultureAi& culture, Player::Instance& player) {
        TechTreeAnalysis::Rows techs;
        CivicAnalysis::Rows civics;
        for (int i = 0; i < 4; ++i) {
            techs.emplace_back().m_tech = TechTypes{i};
            civics.emplace_back().m_civic = CivicTypes{i};
        }
        techs[0].m_nextTech = TechTypes{1};
        techs[0].m_turnsToResearch = 3;
        civics[0].m_nextCivicNeeded = CivicTypes{1};
        civics[0].m_turnsToUnlock = 5;
        techs[2].m_hasTech = civics[2].m_isOwned = true;
        techs[3].m_turnsToResearch = 501;
        civics[3].m_turnsToUnlock = 21;
        science.BindAnalysis(player, std::move(techs), 6);
        culture.BindAnalysis(player, std::move(civics));
    }

    static void PurchasePolicies(CultureAi& culture, CivicTypes civic) {
        culture.PurchaseAndSlotPolicies(civic);
    }

    static bool MustChangePolicies(const CultureAi& culture) {
        return culture.mustChangePolicies();
    }

    static void SetMustChangePolicies(CultureAi& culture, bool value) {
        culture.setMustChangePolicies(value);
    }

    static bool ChangingGovernment(const CultureAi& culture) {
        return culture.m_changingGovernment;
    }

    static void ClearPolicyAnalyzers(CultureAi& culture) {
        culture.clearPolicyAnalyzers();
    }

    static void RunPolicyAnalyzers(CultureAi& culture) {
        culture.m_threadedPolicyAnalyzer.Execute(0);
    }
};

} // namespace GameCore::AI

namespace {
using namespace Simulation;
using namespace Simulation::AICities;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;
using Hash = init::Hash;
using Kind = ProductionKind;
constexpr PlotCoord center{12, 8};
constexpr Id first = 65536;
constexpr Int gold = 256;
constexpr ProductionItem unit{Kind::unit, 0}, building{Kind::building, 0}, project{Kind::project, 0};

void setCityEvent(GameCore::AI::CityBuild& build, unsigned index, const char* name) {
    auto& events = build.eventHandles();
    while (events.size() < 6) events.emplace_back();
    events[index] = name;
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    GameCore::Random gameplay, map_random;
    GameCore::Map::IInstance map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    CityTransfer::World world{cities};
    CityTransfer::Player player{world, 0};
    CityTransfer::Roster roster{player};
    GameCore::AI::Control::Manager control;
    GameCore::AI::CityManager manager{roster};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player plot_player{};
    WorkerYield focus[2]{{0}, {1}};
    WorkerPlot workers[3]{{center}, {{13, 8}}, {{11, 8}}};
    GameCore::City::Instance& record = add(first, center);
    GameCore::City::BuildQueue& queue = record.queue;
    py::CityState local{record.key, map.GetPlotIndex(center), &record.buildings};
    CityYields rates{record.city, record.citizens, queue, rules, local};
    TrainingDefinition unit_defs[5]{};
    PlayerUnitProduction costs{};
    UnitTraining training{unit_defs, costs, &record.city};
    BuildingWork work{};
    BuildingCompletion completion{record.buildings, 0};
    BuildingDefinition building_defs[3]{};
    BuildingProduction buildings{building_defs};
    ProjectDefinition project_defs[2]{};
    ProjectStats stats{};
    ProjectProduction projects{project_defs, stats};
    ZoningDefinition zones[2]{};
    GameCore::Player::Districts zone_player{zones, {30, 40}};
    GameCore::City::Districts zoning{zone_player, rules, {}};
    Simulation::Religion::FaithInputs faith_inputs{faith};
    CityPurchase purchase{queue, first, roster.grants.treasury, roster.grants.religion, faith_inputs, *this};
    GameCore::AI::CityEvaluationJob::Evaluators evaluations{};
    std::vector<Step> steps{};
    std::vector<Int> purchased{};

    GameCore::City::Instance& add(Id id, PlotCoord location) {
        game.players[0].city_order.push_back(id);
        auto& city = cities.players[0].cities.try_emplace(id, WorkerCityID{0, id}, roster.grants.religion).first->second;
        city.identity.location = location;
        city.city.population = 1;
        city.founded = 3;
        return city;
    }

    enum class Startup { cityOnly, withControl };
    explicit Fixture(Startup startup = Startup::cityOnly) {
        config.slots[0].level = init::major;
        turns.players[0].active = turns.players[0].major = true;
        cities.plots.resize(map.GetPlotCount());
        cities.workers = [&](GameCore::City::Instance& city) {
            WorkerInputs inputs{city.key, workers, focus};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.yield_rules = &rules;
            return inputs;
        };
        record.citizens.plots.resize(3);
        record.growth.food.other_base_q8 = 768;
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        rules.players.slots[0] = {0, &plot_player};
        defs.terrains = {{111}, {112}, {113}};
        defs.terrain_changes = {{111, {py::production, 2}}, {112, {py::food, 2}}, {113, {py::production, 4}}};
        for (auto& plot : rules.plots) plot.terrain = 0;
        rules.plots.at(map.GetPlotIndex(workers[1].location)).terrain = 1;
        rules.plots.at(map.GetPlotIndex(workers[2].location)).terrain = 2;
        rates.buildings.resize(3);
        rates.effects[0].change = 4;
        rates.effects[1].change = 4;
        rates.effects[1].modifier_percent = 25;
        costs.entries.resize(5);
        for (auto& cost : costs.entries) cost.cost = 30;
        for (auto& row : unit_defs) {
            row.domain = 1;
            row.combat = 2;
            row.stackable = true;
        }
        training.create_unit = [&](Int index, Int) { purchased.push_back(index); return 7u; };
        queue.effects.units = &training;
        queue.unit_modifiers.resize(5);
        queue.units_q8.resize(5);
        purchase.center = local.center;
        purchase.treasury.SetGoldBalance(600 * gold);
        record.buildings.entries.resize(3);
        work.center = local.center;
        completion.work = &work;
        for (auto& row : building_defs) row.completion = &completion;
        queue.buildings_q8.resize(3);
        queue.construction_plots.assign(3, -1);
        queue.effects.buildings = &buildings;
        queue.projects_q8.resize(2);
        stats.counts.resize(2);
        queue.effects.projects = &projects;
        zone_player.owner = &game.players[0];
        queue.effects.districts = &zoning;
        manager.buildings.resize(3);
        manager.units.resize(5);
        for (auto& row : manager.units) row.promotion_class = true;
        manager.configure = [&](GameCore::AI::CityBuild& build) {
            build.focus = focus;
            build.yields = &rates;
            build.purchase = &purchase;
            if (!build.evaluation.plots) build.evaluation.Initialize(evaluations);
        };
        manager.run = [&](Step step, GameCore::AI::CityBuild&) { steps.push_back(step); };
        if (startup == Startup::withControl) {
            auto& actor = game.players[0];
            actor.id = 0;
            actor.game = &game;
            actor.ai_control = &control;
            actor.player_signals = std::make_unique<GameCore::Player::Signals>();
            // Control initialization clears turn listeners. Subscribe the city manager afterward.
            control.Initialize(&actor);
        }
        manager.Initialize(control);
    }

    GameCore::AI::CityBuild& ai() { return manager.state(first); }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, Simulation::Religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, Simulation::Religion::FaithItem, Int) override {}
    void Notify(Int, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(GameCore::City::Religion&, Int, Int) override {}
    void ReportReligion(const GameCore::City::Religion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Int, bool) const override {
        return 0;
    }
};

void scores(GameCore::AI::CityBuild::Values& values, std::initializer_list<int> raw) {
    values.clear();
    values.reserve(raw.size());
    for (int value : raw) values.emplace_back(FixedPointT<8>::FromRaw(value));
}

void cityBuildArchive() {
    using GameCore::AI::CityBuild;
    static_assert(!std::is_copy_constructible_v<CityBuild> && !std::is_move_constructible_v<CityBuild>);
    CityBuild fresh;
    auto& archive = fresh.GetAutoArchive();
    constexpr std::string_view names[]{
        "m_cityId", "m_playerOwner", "m_cityThreat", "m_underAttack", "m_desiredDefenders", "m_defendersNeeded",
        "m_cityAiID", "m_managedWorkingContract", "m_managedContracts", "m_priority", "m_doneOffTurn",
        "m_bestPlotToClear", "m_bestPlotToBuy", "m_bestImprovementToMake", "m_foodProjectionHorizon",
        "m_foodLossTurns", "m_foodLossAmounts", "m_foodLossPopulations", "m_cityTrade", "m_yieldPreferences",
        "m_unimprovedResources", "m_powerSurplus", "m_defaultBuildPresentValue", "m_reservations",
        "m_eventHandles", "m_eventTrees", "m_numBuildings", "m_numDistricts", "m_numImprovements",
        "m_buildingEvaluations", "m_districtEvaluations", "m_improvementEvaluations", "m_unitEvaluations",
        "m_projectEvaluations", "m_cachedUnitEvaluations", "m_currentYields", "m_currentBaseYields", "m_currentGpps"
    };
    const auto& fields = archive.variables;
    check(archive.owner == &fresh && archive.header.m_typeName == "AI::CityBuild" &&
          !archive.GetID() && !archive.header.m_priority && !archive.debug_full_payload_delta_union &&
          fields.size() == std::size(names), "city build owns its initially inactive archive");
    for (unsigned i = 0; i < fields.size(); ++i)
        check(fields[i].name == names[i] && fields[i].value && !fields[i].dirty, "city variable declaration order");
    check(!fresh.GetCity() && !fresh.GetCityPlanner() && fresh.GetComponentID() == ComponentID{PlayerTypes(-1), none, ComponentID::AI_CITYBUILD} &&
          *static_cast<const unsigned*>(fields[0].value) == none && !fresh.IsUnderThreat() && !fresh.underAttack() &&
          !fresh.DefendersNeeded() && fresh.priority() == 2 && !fresh.doneOffTurn() &&
          !fresh.bestPlotToClear().IsValid() && !fresh.GetBestPlotToBuy().IsValid() &&
          fresh.GetBestImprovementToMake() == -1 && *static_cast<const int*>(fields[14].value) == 100 &&
          !fresh.powerSurplus().raw && !fresh.defaultBuildValue().raw &&
          !fresh.workingContract() && fresh.contracts().empty() && fresh.eventTrees().empty() &&
          fresh.evaluators.empty() && !fresh.evaluation.plots && !fresh.evaluation.IsUpdated(),
          "fresh city defaults precede pool allocation and tree setup");
    check(fields[18].value == &fresh.GetTrade() && fields[22].value == &fresh.defaultBuildValue() &&
          fields[23].value == &fresh.reservations() && fields[25].value == &fresh.eventTrees() &&
          fields[32].value == &fresh.unitValues(), "registrations borrow the owned values");
    fresh.InitializeArchive();
    check(archive.GetID() == fresh.GetComponentID().GetBits() && archive.header.m_priority == 6 &&
          archive.debug_full_payload_delta_union, "archive activates with the full component key");

    Fixture f;
    const auto configure = f.manager.configure;
    f.manager.configure = [](CityBuild& build) {
        build.defaultBuildValue().SetRaw(789);
        throw std::runtime_error("binding failed");
    };
    bool rejected = false;
    try { (void)f.ai(); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected && f.manager.m_cityAis.empty() && !f.record.HasCityBuildAI(), "failed binding releases the city slot");
    f.manager.configure = configure;
    auto& live = f.ai();
    auto& active = live.GetAutoArchive();
    check(live.GetComponentID().GetID() == 0x20000 && live.GetCity() == &f.record && &live.manager() == &f.manager &&
          active.GetID() == live.GetComponentID().GetBits() && active.header.m_priority == 6 &&
          active.debug_full_payload_delta_union && active.variables.size() == std::size(names) &&
          active.variables[18].value == &live.GetTrade() && !live.defaultBuildValue().raw &&
          live.eventTrees().size() == 6 && std::ranges::all_of(live.eventTrees(), [](auto id) { return id == none; }),
          "reused slot receives a fresh archive and six invalid event IDs");
    live.setThreatState(GameCore::AI::Control::ControlPriority{3}, true);
    f.game.players[0].id = 0;
    f.record.SetCityBuildAI(nullptr);
    live.m_pCity = nullptr;
    active.SetID(0);
    active.getHeader().SetPriority(0);
    live.PostAutoArchiveCreate();
    live.PostAutoArchiveCreate();
    check(live.GetCity() == &f.record && f.record.m_pCityBuildAI == &live && f.record.HasCityBuildAI() &&
          active.GetID() == live.GetComponentID().GetBits() && active.header.m_priority == 6 &&
          live.yields == &f.rates && f.manager.m_cityAis.size() == 1,
          "AI post-create restores both pointers and the archive without reallocating");
    check(active.variables[2].dirty && active.variables[3].dirty &&
          *static_cast<const bool*>(active.variables[3].value) && live.GetCityThreat() == 3,
          "threat mutation reaches the live archive");
}

void jobs() {
    Fixture f;
    auto& m = f.manager;
    auto& a = f.ai();
    auto child = std::make_unique<GameCore::AI::CityEvaluationJob>();
    check(!child->plots && !child->IsUpdated(), "fresh evaluation job has no borrowed vector");
    child->Initialize(f.evaluations);
    auto* borrowed = child.get();
    std::unique_ptr<Platform::Job> base = std::move(child);
    base->Execute(1);
    check(borrowed->IsUpdated(), "platform dispatch completes the bound empty job");
    base.reset();
    auto& job = a.evaluation;
    job.MarkUpdated();
    check(job.IsUpdated() && !a.HasAnalyzedSurroundings(), "a finished job alone is insufficient");
    job.ResetTurn();
    job.plots = nullptr;
    job.Execute(1);
    check(!job.IsUpdated(), "unbound evaluation");
    job.Initialize(f.evaluations);
    job.Execute(0);
    check(job.IsUpdated(), "bound empty vector completes");
    f.evaluations.emplace_back();
    f.evaluations.emplace_back();
    job.ResetTurn();
    job.Execute(0);
    check(job.IsUpdated() && !f.evaluations[0].GetEvaluation().Location.IsValid(),
          "uninitialized plot evaluators return before accessing map services");
    a.setDoneOffTurn(true);
    m.m_cityYieldsCalculated = true;
    check(a.HasAnalyzedSurroundings() && m.IsDoneOffTurn(), "submitted and updated");
    check(m.StartTurn(-1) && !m.IsDoneOffTurn() && !job.IsUpdated() && !a.doneOffTurn() &&
          !m.m_cityYieldsCalculated, "start resets every preparation flag");
    for (auto* flag : {&m.tech_ready, &m.policy_ready, &m.diplomacy_ready}) {
        check(a.DoOffTurn({}) == Status::more && !a.doneOffTurn() && f.steps.empty(), "readiness gate");
        *flag = true;
    }
    f.cities.plots[f.local.center].working = f.record.key;
    f.cities.plots[f.local.center + 1].working = WorkerCityID{1, first};
    scores(a.unitValues(), {777});
    a.CalculateYields();
    const auto& readOnly = a;
    check(a.GetCity() == &f.record && readOnly.GetCity() == &f.record &&
          a.GetCityYield(GameCore::YieldTypes{1}).raw == 1280 && a.GetCityBaseYield(GameCore::YieldTypes{1}).raw == 1024 &&
          !a.GetCityBaseYield(GameCore::YieldTypes{-1}).raw && !a.GetCityYield(GameCore::YieldTypes{6}).raw &&
          a.m_yields[0][1] == 2 && a.m_yields[1][1] == 74 && a.cachedUnits()[0].raw == 777,
          "live city rate, zero modifier, radius three, owner plus ID and unit snapshot");
    f.rates.effects[1].extra_per_population_q8 = 1;
    a.CalculateYields();
    check(a.GetCityBaseYield(GameCore::YieldTypes{1}).raw == 1025, "base rate preserves fractional bits");
    f.rates.effects[1].extra_per_population_q8 = 0;
    auto& other = f.add(131073, {22, 6});
    auto& b = m.state(other.key.id);
    std::vector<GameCore::AI::CityEvaluationJob*> submitted;
    m.submit = [&](GameCore::AI::CityEvaluationJob& pending) {
        check(m.m_cityYieldsCalculated && b.GetCityYield(GameCore::YieldTypes{1}).raw != 0, "all city yields precede job submission");
        submitted.push_back(&pending);
    };
    Int polls = 0;
    auto check_time = [&] { return ++polls == 1 ? Status::stop : Status::more; };
    check(m.DoOffTurn(check_time) == Status::stop && polls == 2 && submitted.size() == 2 &&
          submitted[0] == &job && submitted[1] == &b.evaluation && a.doneOffTurn() && b.doneOffTurn() && f.steps.empty(),
          "strongest status wins without short circuit");
    a.unitValues()[0].raw = 888;
    check(!m.IsDoneOffTurn() && a.DoOffTurn({}) == Status::idle && m.DoOffTurn({}) == Status::idle &&
          a.cachedUnits()[0].raw == 777, "pending jobs are not resubmitted or recalculated");
    for (auto* pending : submitted) pending->Execute(0);
    check(m.IsDoneOffTurn() && m.DoOffTurn({}) == Status::idle, "all jobs finished");
}

struct RepairEffects final : CityEndEffects {
    void StartDestroy(Id, int) override { throw 1; }
    std::span<const Id> DistrictOrder(Id) const override { throw 1; }
    TurnDistrict* FindDistrict(int, Id) override { throw 1; }
    void SignalBesieged(Id) override { throw 1; }
    void NotifyBesieged(int, Id, Id) override { throw 1; }
    int GarrisonHeal() const override { throw 1; }
    bool IsMajor(int) const override { return false; }
    bool CanRaze(Id, int) const override { throw 1; }
    void ReportDamage(Id, Id, int, int) override { throw 1; }
};

void repairProjectValues(Fixture& f, DistrictWork& centerDistrict, GameCore::AI::GlobalAi& global) {
    using namespace GameCore::AI;
    RepairEffects effects;
    GameCore::Game::Instance active;
    struct RestoreGame {
        GameCore::Game::Instance* saved = GameCore::Context::Globals::GetGame();
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = saved; }
    } restore;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    active.global_ai = &global;
    global.m_defaultAiDiscount = 2;
    global.m_valueHorizons = {50, 100, 200, 50};
    auto& modifiers = global.m_projectModifiers;
    modifiers.emplace_back();
    GrandStrategic strategy;
    auto& owner = f.game.players[0];
    owner.grand_strategic_ai = &strategy;
    strategy.EditFavoredProjects().assign(1, -1);
    const auto type = GameCore::ProjectTypes{0};
    check(strategy.GetPlayerDiscount().raw == 512 && global.GetHorizon(ValueHorizon::LONG) == 200 &&
          &global.GetProjectModifierAnalyzers() == &modifiers && !strategy.IsProjectFavored(type),
          "global timing, project analyzer list and negative preference");
    auto& city = f.ai();
    auto& evaluator = city.evaluators.front();
    const auto& info = evaluator.GetEvaluation();
    int garrison = 0, damage = 20;
    TurnDistrict combat{1, garrison, damage};
    centerDistrict.combat = &combat;
    OuterDefenseRepair repair{f.zoning.districts, effects, 2, 100, 10, 3};
    f.projects.repair = &repair;
    f.project_defs[0].hash = GameCore::Definitions::GetProjectDefinitions().At(0)->GetTypeHash();
    f.project_defs[0].outer_repair = true;
    f.queue.project_multipliers_q8 = {256, 256};
    f.rates.locked = true;
    f.rates.cache.at(1) = 5 * 256;
    f.record.city.population = 3;
    const auto& row = *GameCore::Definitions::GetProjectDefinitions().At(0);
    check(&row.GetAntecedantProjectCollectionReference() == &row.antecedant_project_collection_reference &&
          ValueManager::Value(type, FixedPointT<8>{2}, 2, 100, owner, f.record, nullptr).raw == 600 * 248 &&
          ValueManager::Value(type, FixedPointT<8>{2}, 2, 2, owner, f.record, &modifiers[0]).raw == invalid_value,
          "two-turn Q8 discount and exclusive horizon");
    evaluator.Execute(0);
    int score = 0;
    check(info.ProjectPresentValue[0].raw == 600 * 248 && city.ProjectValue(0) == 600 * 248 &&
          city.GetBestProject(score) == 0 && score == 600 * 248, "repair value reaches city decisions");

    GameCore::Cache::AI::CityBuild cache(nullptr);
    cache.Initialize(&city, false);
    check(cache.GetBuildRecommendations().size() == 1 && cache.GetBuildRecommendations()[0] == row.GetTypeHash() &&
          cache.GetBuildRecommendationScores()[0] == (600 * 248 >> 8),
          "computed repair bid reaches queue publication with fractional bits discarded");
    f.queue.entries.push_back({project});
    f.queue.projects_q8[0] = 4 * 256;
    f.queue.overflow_q8 = 256;
    strategy.EditFavoredProjects()[0] = 1;
    evaluator.Execute(3);
    check(city.ProjectValue(0) == 900 * 252 && city.GetBestProject(score) == -1 &&
          f.queue.projects_q8[0] == 4 * 256 && f.queue.overflow_q8 == 256 && damage == 20,
          "front progress and overflow reduce repair to one turn before favored multiplier");
    f.queue.entries.clear();
    global.m_valueHorizons[1] = 1;
    evaluator.Execute(3);
    check(city.ProjectValue(0) == invalid_value, "shortened horizon replaces previous repair bid");
    cache.Update(&city, true);
    check(!cache.GetBuildRecommendations().size() && !cache.GetBuildRecommendationScores().size(),
          "expired repair bid disappears from both cache vectors");
    global.m_valueHorizons[1] = 100;
    f.stats.counts[0] = 1;
    evaluator.Execute(3);
    check(city.ProjectValue(0) == invalid_value, "completed project cap");
    f.stats.counts[0] = 0;
    auto& other = f.add(first + 2, {15, 8});
    other.queue.entries.push_back({project});
    evaluator.Execute(3);
    check(city.ProjectValue(0) == invalid_value, "other city front consumes the project cap");
    other.queue.entries.clear();
    damage = 0;
    evaluator.Execute(3);
    check(city.ProjectValue(0) == 0 && !f.gameplay.calls, "intact defenses produce a real zero without RNG");
    global.m_projectModifiers.clear();
    owner.grand_strategic_ai = nullptr;
    centerDistrict.combat = nullptr;
    f.projects.repair = nullptr;
    f.rates.locked = false;
}

void populationRequirements(GameEffects::RequirementSystem& system, GameCore::AI::GameModifierAnalysis& analysis,
                            GameCore::AI::AiMapChanges& changes) {
    using namespace GameCore::AI;
    using GameCore::Utilities::MakeHash;
    const unsigned type = MakeHash("REQUIREMENT_CITY_HAS_X_POPULATION");
    CityHasPopulationRequirement population;
    std::unordered_map<unsigned, GameRequirementAnalysis*> analyzers{{type, &population}};
    const int count = analysis.City->city.GetPopulation();
    check(count > 0, "positive population for city requirement boundary");
    auto add = [&](const char* id, int amount, bool inverse) {
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, type);
        leaf->arguments.emplace_back("Amount", std::to_string(amount));
        leaf->inverse = inverse;
        system.AddRequirementDefinition(leaf);
    };
    add("AT", count, false);
    add("ABOVE", count + 1, false);
    add("INVERT", count, true);
    add("ZERO", 0, false);
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>("UNKNOWN", 17));
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "MET", MakeHash("REQUIREMENT_MET")));
    auto make = [&](const char* mode, std::vector<std::string> ids) {
        GameEffects::RequirementSetDefinitionReference definition =
            std::make_shared<GameEffects::SimpleRequirementSetDefinition>(std::move(ids), "SET", MakeHash(mode));
        return GameRequirementSetAnalyzer(definition, analyzers);
    };
    constexpr auto all = "REQUIREMENTSET_TEST_ALL";
    constexpr auto any = "REQUIREMENTSET_TEST_ANY";
    constexpr auto none = "REQUIREMENTSET_TEST_NONE";
    check(make(all, {}).MeetsRequirements(analysis, changes) &&
          !make(any, {"MISSING", "UNKNOWN"}).MeetsRequirements(analysis, changes) &&
          make(none, {}).MeetsRequirements(analysis, changes), "empty sets after missing definitions and analyzer lookup");
    check(!make(all, {"AT", "ABOVE"}).MeetsRequirements(analysis, changes) &&
          make(any, {"ABOVE", "AT"}).MeetsRequirements(analysis, changes) &&
          !make(none, {"AT", "ABOVE"}).MeetsRequirements(analysis, changes) &&
          make(none, {"INVERT", "ZERO"}).MeetsRequirements(analysis, changes) &&
          !make("OTHER", {"AT", "ZERO"}).MeetsRequirements(analysis, changes),
          "inclusive population, null data, inversion and unknown mode defaults to all");
    auto source = make(any, {"INVERT"});
    GameRequirementSetAnalyzer moved(std::move(source));
    GameRequirementSetAnalyzer copied(moved);
    check(!moved.MeetsRequirements(analysis, changes) && copied.MeetsRequirements(analysis, changes),
          "move retains inversion while clone leaves it clear");
    auto assigned = make(all, {"AT"});
    assigned = make(all, {"ABOVE"});
    check(!assigned.MeetsRequirements(analysis, changes), "move assignment replaces owned data");
    assigned = copied;
    check(assigned.MeetsRequirements(analysis, changes), "copy assignment appends and adopts any mode");
    const auto* city = std::exchange(analysis.City, nullptr);
    check(!copied.MeetsRequirements(analysis, changes) && moved.MeetsRequirements(analysis, changes),
          "absent city fails before inversion");
    analysis.City = city;
    auto zero = make(all, {"ZERO"});
    check(!GameRequirementSetAnalyzer(zero).MeetsRequirements(analysis, changes) &&
          !population.GameRequirementAnalysis::clone(nullptr), "missing analysis data stays null when cloned");
}

void improvementValues(Fixture& f, GameCore::AI::GlobalAi& global, GameCore::Map::Improvement::Builder& builder,
                       GameCore::Map::Player::Visibility::Manager& visibility, const GameCore::Map::IInstance::Plot& site) {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    GameCore::Game::Instance active;
    struct RestoreGame {
        GameCore::Game::Instance* saved = GameCore::Context::Globals::GetGame();
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = saved; }
    } restore;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    active.global_ai = &global;
    global.m_defaultAiDiscount = 0;
    global.m_valueHorizons = {5, 21, 50};
    auto& modifiers = global.m_improvementModifiers;
    modifiers.emplace_back();
    modifiers.emplace_back();
    GrandStrategic strategy;
    auto& owner = f.game.players[0];
    owner.grand_strategic_ai = &strategy;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{f.roster.grants, f.training, promotions};
    f.roster.grants.unit_manager = &manager;
    Wonders::World land{builder};
    Harvest::World harvest{builder, visibility};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    f.cities.terrain_builder = &terrain;
    const GameCore::Map::Plot::Instance plot{terrain, site};
    auto& tile = f.rules.plots.at(site.index);
    auto& ai = f.ai();
    auto& evaluator = ai.evaluators.at(1);
    const auto type = GameCore::ImprovementTypes{0};
    auto best = GameCore::ImprovementTypes{-1};
    bool clear = true;
    f.techs.improvement_techs.resize(2);
    f.culture.improvement_civics.resize(2);
    f.costs.entries[0].cost = 31;
    f.costs.entries[1].cost = 32;
    f.roster.grants.extra_build_by_type = {1};
    check(&global.GetImprovementModifierAnalyzers() == &modifiers &&
          ValueManager::GetCheapestBuilderForImprovement(type, owner) == GameCore::UnitTypes{0} &&
          f.roster.grants.GetExtraBuildCharges(GameCore::UnitTypes{0}) == 1 &&
          !f.roster.grants.GetExtraBuildCharges(GameCore::UnitTypes{1}) &&
          !f.roster.grants.GetExtraBuildCharges(GameCore::UnitTypes{-1}), "cheapest builder and type-specific charges");
    AiMapChanges changes;
    check(ValueManager::Value(type, {}, 21, 21, &plot, f.record, changes).raw == invalid_value &&
          !changes.size(), "exclusive improvement horizon does not append a simulated change");
    // One production plus half a pseudo-yield per turn. At time zero the
    // income-stream function returns one period, so only twenty remain.
    check(ValueManager::Value(type, {}, 0, 21, &plot, f.record, changes).raw == 30 * 256 &&
          changes.size() == 1 && changes[0].Location == site.location && changes[0].PlotIndex == site.index &&
          changes[0].AddedImprovement == type && changes[0].AddedDistrict == GameCore::DistrictTypes{-1} &&
          changes[0].AddedWonder == GameCore::BuildingTypes{-1}, "gross yield and hypothetical map change");
    {
        OwnerAnalyzer collection;
        AdjustImprovementAmenityEffect effect;
        GameModifierAnalysis analysis;
        const GameEffects::ArgumentList args;
        analysis.StartTurn = 1;
        analysis.TimeHorizon = 6;
        analysis.ExpectedBonusValue = 9;
        check(!effect.InitializeData(args) && !effect.Analyze(analysis, nullptr, changes),
              "stateless amenity effect rejects an unbound player");
        analysis.Player = &owner;
        check(!effect.Analyze(analysis, nullptr, changes) && analysis.ExpectedBonusValue == 9,
              "absent city preserves accumulated bonus");
        analysis.City = &f.record;
        const auto saved = f.record.growth.amenities.civics;
        f.record.growth.amenities.civics = 1;
        check(effect.Analyze(analysis, nullptr, changes) && analysis.ExpectedBonusValue == 11,
              "2.5 discounted amenities truncate before addition");
        collection.Reset(analysis);
        check(collection.GetNext(analysis) && !collection.GetNext(analysis), "owner is visited once");
        collection.ClearCollection(analysis);
        check(!collection.GetNext(analysis), "owner cleanup leaves the exhausted cursor");
        auto& mod = modifiers[0].emplace_back();
        check(!mod.EffectAnalyzer && !mod.CollectionAnalyzer && !mod.SubjectRequirementHash &&
              !mod.EffectAnalyzerData && mod.ModifierId.empty() &&
              !GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes) && !analysis.AnalysisDepth,
              "empty analyzer rejects without leaking recursion depth");
        mod.EffectAnalyzer = &effect;
        mod.CollectionAnalyzer = &collection;
        mod.ModifierId = "AMENITY";
        analysis.AnalysisDepth = 3;
        check(!GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes) && analysis.AnalysisDepth == 4,
              "depth rejection retains XP2 pre-increment");
        analysis.AnalysisDepth = 2;
        analysis.ExpectedTurnsToMeet = 7;
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes) && analysis.AnalysisDepth == 2 &&
              analysis.ExpectedBonusValue == 2 && !analysis.ExpectedTurnsToMeet, "bound owner resets estimates");
        analysis.ExpectedBonusValue = 17;
        const ModifierAnalyzer copy(mod);
        modifiers[0].push_back(copy);
        check(copy.ModifierId == "AMENITY" && copy.CollectionAnalyzer == &collection &&
              ValueManager::ModifierValue(analysis, modifiers[0], changes).raw == 4 * 256 &&
              analysis.ExpectedBonusValue == 17 && analysis.AnalysisDepth == 2 && changes.size() == 1,
              "independent analyses truncate each contribution and preserve the input");
        AiMapChanges planned;
        check(ValueManager::Value(type, {}, 0, 21, &plot, f.record, planned).raw == 50 * 256 &&
              planned.size() == 1 && ValueManager::NetValue(type, {}, 0, 21, &plot, f.record).raw == 43 * 256,
              "owner amenities add after the stream and before builder charge costs");
        modifiers[0][1].SubjectRequirementHash = 1;
        AiMapChanges rejected;
        check(ValueManager::Value(type, {}, 0, 21, &plot, f.record, rejected).raw == invalid_value &&
              !rejected.size(), "unresolved requirements block the entire bid before plot changes");
        modifiers[0].clear();

        using GameCore::Utilities::MakeHash;
        GameEffects::ObjectPool objects;
        Modifiers::EffectBindings bindings;
        auto factory = std::make_shared<Modifiers::EffectFactory>();
        factory->type = MakeHash("EFFECT_ADJUST_IMPROVEMENT_AMENITY");
        bindings.modifiers.effects.push_back(factory);
        const auto modifierType = MakeHash("MODIFIER_TEST_AMENITY");
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), factory->type, modifierType});
        GameEffects::Instance effects(objects, std::move(bindings));
        active.effects = &effects;
        auto& system = effects.GetRequirementSystem();
        populationRequirements(system, analysis, changes);
        auto initialize = [&](const char* id, const char* member, ModifierAnalyzer& analyzer) {
            system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
                std::vector<std::string>{member}, id, MakeHash("REQUIREMENTSET_TEST_ALL")));
            auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
            definition->type = modifierType;
            definition->id = "AMENITY";
            definition->subject_set = id;
            check(!global.GetEffectAnalyzer().InitializeModifierAnalysis(
                      std::make_shared<Modifiers::DefinitionRef>(definition), analyzer) &&
                  analyzer.SubjectRequirementHash == MakeHash(id) && GameEffectAnalyzer::SupportsImprovementModifier(analyzer),
                  "stateless amenity initializes the global subject cache despite returning no data");
        };
        initialize("AT_SET", "AT", modifiers[0].emplace_back());
        initialize("ABOVE_SET", "ABOVE", modifiers[0].emplace_back());
        ModifierAnalyzer unsupported;
        bool guarded = false;
        try { initialize("UNSUPPORTED_SET", "MET", unsupported); }
        catch (const std::logic_error&) { guarded = true; }
        check(guarded && !GameEffectAnalyzer::SupportsImprovementModifier(unsupported),
              "unrecovered analyzers cannot silently pass subject preflight");
        system.ClearAllRequirementDefinitions();
        ModifierAnalyzer cached;
        initialize("ABOVE_SET", "ABOVE", cached);
        analysis.ExpectedBonusValue = 17;
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, cached, changes) &&
              !analysis.ExpectedBonusValue && analysis.AnalysisDepth == 2 &&
              effect.AnalyzeDefault(analysis, nullptr), "failed subject takes default without awarding amenities");
        AiMapChanges filtered;
        check(ValueManager::Value(type, {}, 0, 21, &plot, f.record, filtered).raw == 40 * 256 &&
              filtered.size() == 1, "only the matching cached population adds to the improvement bid");
        modifiers[0].clear();
        active.effects = nullptr;
        f.record.growth.amenities.civics = saved;
        ModifierAnalyzer owned;
        owned.EffectAnalyzerData = new GameEffectAnalysis::AnalysisData;
        bool refused = false;
        try { const ModifierAnalyzer duplicate(owned); } catch (const std::logic_error&) { refused = true; }
        check(refused, "a second owner cannot alias analysis data");
    }
    auto& blank = changes.emplace_back();
    check(!blank.Location.IsValid() && blank.PlotIndex == -1 && blank.AddedImprovement == GameCore::ImprovementTypes{-1} &&
          changes[0].AddedImprovement == type &&
          !ValueManager::AdjacenciesWithChanges(site.location, changes, {}, 0, 21, owner, f.record).raw,
          "map change defaults, move on growth and empty ring");
    check(ValueManager::NetValue(type, {}, 0, 21, &plot, f.record).raw == 23 * 256,
          "integer builder charge cost deducted from income");
    evaluator.Execute(0);
    check(ai.GetBestImprovementFor(site.location, nullptr, true) == type &&
          ai.ImprovementValue(0, &site) == 23 * 256 && ai.ImprovementValue(0, nullptr) == 23 * 256 &&
          evaluator.BestNetPresentValue(0, best, clear).raw == 23 * 256 && best == type && !clear &&
          tile.improvement == -1, "clear owned tile publishes a positive bid without installing the improvement");
    {
        f.rules.climate.droughts.push_back(py::Drought{3, true, {site.index}});
        builder.drought_improvements[3] = {1};
        AiMapChanges blocked;
        check(ValueManager::Value(GameCore::ImprovementTypes{1}, {}, 0, 21, &plot, f.record, blocked).raw == 0 &&
              ValueManager::NetValue(GameCore::ImprovementTypes{1}, {}, 0, 21, &plot, f.record).raw == 0 &&
              blocked.empty(), "related drought returns zero before the builder lookup or a plot change");
        tile.improvement = 1;
        tile.pillaged = false;
        check(ValueManager::NetValue(type, {}, 0, 21, &plot, f.record).raw == 23 * 256 &&
              tile.improvement == 1, "a blocked incumbent costs nothing to replace with an unaffected improvement");
        tile.improvement = -1;
        builder.drought_improvements[3] = {0};
        evaluator.Execute(0);
        check(ai.ImprovementValue(0, &site) == 0 && ai.GetBestImprovementFor(site.location, nullptr, true) ==
              GameCore::ImprovementTypes{-1}, "drought publishes a computed zero and removes the recommendation");
        f.rules.climate.droughts.front()->active = false;

        World::Volcanoes volcanoes;
        auto& volcano = volcanoes.normal.emplace_back();
        volcano.type = GameCore::NamedVolcanoTypes{2};
        volcano.affected_plots = {site.index};
        volcano.periods_q8 = {9.5f};
        terrain.volcanoes = &volcanoes;
        evaluator.Execute(0);
        check(ai.ImprovementValue(0, &site) == 5 * 256 &&
              ai.GetBestImprovementFor(site.location, nullptr, true) == type,
              "inactive drought restores the bid with eight turns of income and full builder cost");
        DistrictConstruction::World placement{land, f.zones};
        DistrictConstruction::Construction sites{placement, f.record};
        f.zoning.sites = &sites;
        GameCore::Map::River::Instance river{7, {site.index}};
        river.id = 3;
        river.periods_q8 = {1, 8};
        GameCore::Map::River::Manager rivers{f.rules, {&river}};
        rivers.plot_river_ids.resize(f.map.GetPlotCount());
        rivers.floodplain_river_ids.resize(f.map.GetPlotCount());
        rivers.plot_river_ids[site.index] = rivers.floodplain_river_ids[site.index] = {3};
        placement.rivers = &rivers;
        check(ValueManager::Value(type, {}, 2, 21, &plot, f.record, blocked).raw == 9 * 256 &&
              blocked.size() == 1, "severity one flood precedes and caps a later eruption");
        blocked.clear();
        volcano.periods_q8 = {2.5f};
        check(!ValueManager::Value(type, {}, 2, 21, &plot, f.record, blocked).raw && blocked.empty() &&
              ValueManager::NetValue(type, {}, 2, 21, &plot, f.record) ==
                  -ValueManager::DiscountFixedAmount(GameCore::FixedPoint{7}, {}, 2),
              "eruption in the starting turn suppresses only gross income and the map change");
        terrain.volcanoes = nullptr;
        check(!ValueManager::Value(type, {}, 8, 21, &plot, f.record, blocked).raw && blocked.empty() &&
              !f.gameplay.calls, "flood at completion bypasses the bid without RNG");
        f.zoning.sites = nullptr;
        f.rules.climate.droughts.clear();
        builder.drought_improvements.clear();
        evaluator.Execute(0);
    }
    GameCore::Cache::AI::CityBuild cache(nullptr);
    cache.Initialize(&ai, true);
    check(cache.GetBuildUnits().size() == 2 && cache.GetBuilderIndices()[1] == 1 &&
          cache.GetRecommendedImprovementSpots().size() == 1 && cache.GetRecommendedImprovementSpots()[0] == site.index &&
          cache.GetRecommendedImprovements()[0] == 0x81234567u && cache.GetRecommendedImprovementScores()[0] == 23,
          "cache publishes computed improvement only for the matching builder");
    CityBuild::HashList aiHashes, aiImprovements;
    CityBuild::IntList aiIndices, aiPlots, aiScores;
    ai.GetBestImprovements(3, 23, aiHashes, aiIndices, aiPlots, aiImprovements, aiScores);
    check(aiHashes.size() == 2 && !aiScores.size() && aiIndices[1] == 0, "strict improvement minimum");
    {
        GameCore::AI::Research science;
        CultureAi culture;
        std::unique_ptr<Platform::Job> job = std::make_unique<TechAnalyzer>();
        check(!science.IsInitialized() && !science.EstimatedTurnsToResearch(GameCore::TechTypes{-1}) &&
              !culture.EstimatedTimeToResearch(GameCore::CivicTypes{-1}) &&
              !static_cast<TechAnalyzer&>(*job).IsUpdated(), "unbound research, job and absent prerequisites");
        auto& row = builder.definitions[0];
        row.tech = row.civic = 0;
        evaluator.Execute(0);
        check(ai.ImprovementValue(0, &site) == invalid_value, "unbound future estimates invalidate the bid");
        cache.Update(&ai, false);
        check(!cache.GetRecommendedImprovementSpots().size() && !cache.GetRecommendedImprovements().size() &&
              !cache.GetRecommendedImprovementScores().size() && cache.GetBuilderIndices()[1] == 0,
              "cache refresh removes the invalidated bid and recomputes offsets");

        auto& techs = f.roster.grants.techs;
        auto& civics = f.roster.grants.culture;
        techs.queue = {1};
        civics.queue = {1};
        ImprovementTimingTest::Bind(science, culture, owner);
        owner.research_ai = &science;
        owner.culture_ai = &culture;
        const auto& player = owner;
        check(&owner.GetResearchAI() == &science && &player.GetResearchAI() == &science &&
              science.GetCurrentResearch() == GameCore::TechTypes{1} &&
              science.EstimatedTurnsToResearch(GameCore::TechTypes{0}) == 3 &&
              culture.EstimatedTimeToResearch(GameCore::CivicTypes{0}) == 5 &&
              science.EstimatedTurnsToResearch(GameCore::TechTypes{1}) == 500 &&
              culture.EstimatedTimeToResearch(GameCore::CivicTypes{1}) == 500 &&
              science.EstimatedTurnsToResearch(GameCore::TechTypes{3}) == 501,
              "current path, nonpositive default and long research estimate");
        evaluator.Execute(0);
        const auto later = ValueManager::NetValue(type, {}, 5, 21, &plot, f.record);
        check(later.raw > 0 && later.raw < 23 * 256 && ai.ImprovementValue(0, &site) == later.raw,
              "later civic governs the start of the improvement income stream");
        techs.queue = {3};
        check(science.EstimatedTurnsToResearch(GameCore::TechTypes{0}) == 9, "unrelated research adds remaining turns");
        evaluator.Execute(0);
        check(ai.ImprovementValue(0, &site) == ValueManager::NetValue(type, {}, 9, 21, &plot, f.record).raw,
              "later research governs the start after changing the queue");
        techs.queue = {0};
        civics.queue = {0};
        check(science.EstimatedTurnsToResearch(GameCore::TechTypes{0}) == 3 &&
              culture.EstimatedTimeToResearch(GameCore::CivicTypes{0}) == 5,
              "queue already targets the goal");
        row.civic = 3;
        civics.queue = {3};
        evaluator.Execute(0);
        check(ai.ImprovementValue(0, &site) == invalid_value, "unlock on the exclusive horizon invalidates a previous bid");
        row.tech = row.civic = 2;
        evaluator.Execute(0);
        check(!science.EstimatedTurnsToResearch(GameCore::TechTypes{2}) &&
              !culture.EstimatedTimeToResearch(GameCore::CivicTypes{2}) &&
              ai.ImprovementValue(0, &site) == 23 * 256, "owned prerequisites incur no delay");
        techs.queue.clear();
        civics.queue.clear();
        check(culture.EstimatedTimeToResearch(GameCore::CivicTypes{0}) == 4,
              "unrelated empty civic queue contributes the native minus-one delay");
        GameCore::Game::Culture rules;
        rules.definitions = {{8}};
        Simulation::Test::SetResearchNodes(rules, {{0}});
        GameCore::Player::Culture activeCulture{rules};
        activeCulture.queue = {0};
        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
        ImprovementTimingTest::treeValues(f.roster.grants.treasury, influence, resources);
        PlayerUpkeep upkeep{f.techs, techs, f.roster.grants.treasury, rules, activeCulture, influence, resources};
        upkeep.culture_turn.yield.beliefs_q8 = 2 * 256;
        GameCore::Player::Instance participant;
        participant.upkeep = &upkeep;
        CultureAi activeCultureAi;
        GameCore::AI::Research activeResearch;
        ImprovementTimingTest::Bind(activeResearch, activeCultureAi, participant);
        check(activeCultureAi.EstimatedTimeToResearch(GameCore::CivicTypes{3}) == 25,
              "unrelated active civic adds four turns from live culture and cost");
        row.tech = row.civic = -1;
        owner.research_ai = nullptr;
        owner.culture_ai = nullptr;
    }
    f.turns.players[0].human = true;
    ai.DoTurnActivate(ai.priority(), true, f.gameplay);
    f.turns.players[0].human = false;
    check(ai.GetBestImprovementToMake() == 0 && ai.bestPlotToClear() == site.location &&
          ai.GetBestLocationFor(0, -1, false) == &site, "terrain analysis selects the computed bid and plot");
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(5)->Initialize(5, &callbacks);
    evaluator.GetReservation().Controller = 5;
    ai.AnalyzeTerrain();
    check(ai.GetBestImprovementToMake() == -1 && !ai.bestPlotToClear().IsValid() &&
          !ai.GetBestLocationFor(0, -1, false) && ai.ImprovementValue(0, nullptr) == invalid_value &&
          ai.ImprovementValue(0, &site) == 23 * 256 && ai.GetBestImprovementFor(site.location, nullptr, true) == type,
          "active reservation excludes the evaluated bid and resets both outputs");
    evaluator.GetReservation().Controller = none;
    tile.improvement = 0;
    tile.pillaged = false;
    evaluator.Execute(0);
    check(evaluator.BestNetPresentValue(0, best, clear).raw == 0 && best == type,
          "intact matching improvement is a computed zero");
    tile.pillaged = true;
    evaluator.Execute(0);
    check(evaluator.BestNetPresentValue(0, best, clear).raw == 30 * 256 && best == type && clear,
          "repair gets full income without charge cost and rechecks strict placement");
    tile.improvement = -1;
    f.costs.entries[1].cost = 18;
    check(ValueManager::GetCheapestBuilderForImprovement(type, owner) == GameCore::UnitTypes{1},
          "live unit production cost changes the selected builder");
    global.m_valueHorizons[1] = 3;
    evaluator.Execute(0);
    ai.AnalyzeTerrain();
    check(ai.GetBestImprovementToMake() == -1 && ai.ImprovementValue(0, &site) == -3 * 256 &&
          evaluator.BestNetPresentValue(0, best, clear).raw == invalid_value && !clear,
          "short STANDARD horizon retains a negative bid but excludes it from selection");
    global.m_improvementModifiers.clear();
    evaluator.Execute(0);
    check(ai.ImprovementValue(0, &site) == invalid_value && !f.gameplay.calls,
          "missing analyzers invalidate a formerly computed bid without RNG");
    f.roster.grants.unit_manager = nullptr;
    owner.grand_strategic_ai = nullptr;
    f.cities.terrain_builder = nullptr;
}

void amenityValues(Fixture& f, GameCore::Definition::PseudoYield& weight) {
    using namespace GameCore::AI;
    using Globals = GameCore::Context::Globals;
    auto& owner = f.game.players[0];
    auto& civics = f.record.growth.amenities.civics;
    const auto setRates = [&](int production, int gold) {
        f.rates.effects[1].change = production;
        f.rates.effects[2].change = gold;
        f.ai().CalculateYields();
        check(f.ai().GetCityBaseYield(GameCore::YieldTypes{1}).raw == production * 256 &&
              f.ai().GetCityBaseYield(GameCore::YieldTypes{2}).raw == gold * 256, "live amenity base yields");
    };
    const auto value = [&](int amount) {
        return ValueManager::AmenityValue(owner, f.record, amount, {}, 0, 0).raw;
    };
    weight.SetDefaultValue(0.5f);
    civics = 1;
    check(value(1) == 128 && value(2) == 256 && value(0) == 0,
          "same happiness band uses the signed count without a floor");
    civics = 3;
    setRates(4, 2);
    check(value(1) == 256, "a small happiness transition is floored at one amenity");
    setRates(4, 0);
    weight.SetDefaultValue(156.0f / 256);
    check(value(1) == 256, "exact Q8 floor tie excludes food and preserves the candidate");
    setRates(4, 2);
    check(value(1) == 281, "above the tie, gold uses its half weight after the Q8 ratio");
    f.rates.AddCityHappinessModifier(Happiness::Content, 1, -1, -100, 1);
    check(value(1) == 156 + 40 * 256 + 25, "minus 100 percent uses the new modifier without division");
    f.rates.happiness_modifiers.clear();
    weight.SetDefaultValue(0.5f);
    civics = 4;
    check(value(-1) == -248, "signed Q8 ratio truncates before subtracting one");
    setRates(6, 2);
    check(value(-1) == -256, "negative transition floors at the signed amenity change");
    setRates(0, 0);
    civics = 1;
    check(value(5) == 5 * 256, "multi-band transition floors against the original count");
    weight.SetDefaultValue(3);
    check(value(5) == 6 * 256 &&
          ValueManager::AmenityValue(owner, f.record, 1, 2, 1, 1).raw == 3 * 252,
          "happiness delta counts bands, equal turns use a fixed amount");

    struct Restore {
        const GameCore::Game::GlobalParameters* old = Globals::GetParameters();
        char path[32] = "/tmp/c6-amenities-XXXXXX";
        ~Restore() { Globals::ms_pkParameters = old; unlink(path); }
    } restore;
    const int fd = mkstemp(restore.path);
    check(fd >= 0, "temporary amenity parameters");
    close(fd);
    sqlite3* writer = nullptr;
    const int opened = sqlite3_open(restore.path, &writer);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(writer, sqlite3_close);
    check(!opened && !sqlite3_exec(writer, "CREATE TABLE GlobalParameters(Name,Value);"
          "INSERT INTO GlobalParameters VALUES('THRESHOLD_SHIFT_PER_MISSING_AMENITY','-2');",
          nullptr, nullptr, nullptr), "write threshold shift");
    database.reset();
    Rules::Catalog catalog(restore.path);
    GameCore::Game::GlobalParameters parameters(&catalog);
    Globals::ms_pkParameters = &parameters;
    civics = -1;
    check(value(1) == 5 * 256 && value(-1) == -3 * 256 && value(0) == 0,
          "two missing amenities add or subtract absolute golden age points after the signed floor");
    civics = 1;
    check(value(-1) == -256 && !f.gameplay.calls, "zero surplus has zero shift on loss");
    setRates(4, 0);
}

struct MinorCityCenter {
    GameCore::AI::GrandStrategic strategy;
    py::DistrictState state{0, true};
    DistrictWork cityCenter;
    GameCore::Map::Improvement::Builder builder;
    Wonders::World land{builder};
    GameCore::Map::Instance map;
    GameCore::Map::Player::Visibility::Manager& visibility = map.EditPlayerVisibility();

    explicit MinorCityCenter(Fixture& f)
        : cityCenter{state, f.local.center}, builder{f.cities, f.rules}, map{f.map, land} {
        f.config.slots[0].level = Religion::minor_level;
        f.turns.players[0].major = false;
        f.game.allocation = {0};
        f.game.grants = &f.grants;
        auto& owner = f.game.players[0];
        owner.id = 0;
        owner.era = 0;
        owner.grand_strategic_ai = &strategy;
        f.record.citizens.parent = &f.record;
        f.defs.districts = {{py::city_center}};
        f.zone_player.owner = &owner;
        f.zoning.center = f.local.center;
        f.zoning.districts.push_back(&cityCenter);
        auto& tile = f.rules.plots.at(f.local.center);
        tile.owner = 0;
        tile.city_id = first;
        tile.district = &state;
        visibility.Initialize(44, 26, true, false);
        visibility.InitializePlayer(0);
        f.game.visibility = &visibility;
        visibility.EditVisibility(0).SetGroupRevealed(Visibility::combined, f.local.center, true);
        f.game.GetSignals().build = &builder;
    }
};

struct UnitDefinitions {
    struct Restore {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) context = GameCore::Context::Globals::ms_pkCurrentContext;
        GameCore::Game::Instance* game = GameCore::Context::Globals::GetGame();
        const GameCore::Game::GlobalParameters* parameters = GameCore::Context::Globals::GetParameters();
        ~Restore() {
            GameCore::Context::Globals::ms_pkParameters = parameters;
            GameCore::Context::Globals::ms_pkCurrentContext = context;
            GameCore::Context::Globals::ms_pkCurrentGame = game;
        }
    } restore;
    Test::DefinitionContext catalog;
    GameCore::Game::Instance active;
    GameCore::AI::GlobalAi::UnitAbilityModifiers modifiers;
    UnitDefinitions() { initialize(); }
    explicit UnitDefinitions(init::Initializer& live) : catalog(live) { initialize(); }
    void initialize() {
        using namespace GameCore::Definitions;
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        GameCore::Context::Globals::ms_pkCurrentGame = &active;
        active.global_ai = &catalog.global_ai;
        catalog.global_ai.m_valueHorizons = {5, 21, 50, 100};
        modifiers.emplace_back();
        catalog.global_ai.m_unitAbilityModifiers = &modifiers;
        append(GetCivilizationLevelDefinitions()).m_CivilizationLevelTypeHash = Religion::minor_level;
        auto& district = append(GetDistrictDefinitions());
        district.SetIsInternalOnly(true);
        auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GetYieldDefinitions());
        for (const auto* name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"}) {
            auto row = std::make_unique<GameCore::Definition::Yield>();
            row->SetCollectionIndex(yields.GetCount());
            row->SetYieldType(name);
            row->SetDefaultValue(yields.GetCount() == 2 ? 0.5f : 1.0f);
            yields.push_back(std::move(row));
        }
    }

    static GameCore::Definition::PseudoYield& addWeight(const char* name, float value) {
        auto& rows = const_cast<GameCore::Definition::PseudoYieldCollection&>(
            GameCore::Definitions::GetPseudoYieldDefinitions());
        auto row = std::make_unique<GameCore::Definition::PseudoYield>();
        auto& ref = *row;
        row->SetCollectionIndex(rows.GetCount());
        row->SetPseudoYieldType(name);
        row->SetDefaultValue(value);
        rows.push_back(std::move(row));
        return ref;
    }

    template<class T, class Initialize>
    static T& append(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows, Initialize initialize) {
        auto row = std::make_unique<T>();
        auto& ref = *row;
        row->SetCollectionIndex(rows.GetCount());
        // push_back orders the secondary lookup by the row's current type hash.
        initialize(ref);
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
        return ref;
    }

    template<class T>
    static T& append(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows) {
        return append(rows, [](T&) {});
    }
};

void faithModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    MinorCityCenter center(f);
    UnitDefinitions defs(f.game);
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.roster = &f.roster;
    player.location = {12, 8};
    f.game.turn_state(0).valid = true;
    Targets targets;
    player.external_targets = &targets;
    defs.append(GetYieldDefinitions(), [](auto& row) {
        row.SetYieldType("YIELD_FAITH");
        row.SetDefaultValue(2);
    });
    defs.addWeight("PSEUDOYIELD_TOURISM", 2);
    defs.addWeight("PSEUDOYIELD_UNIT_RELIGIOUS", 4);
    auto& scientist = defs.addWeight("PSEUDOYIELD_GPP_SCIENTIST", 3);
    defs.append(GetGreatPersonClassDefinitions(), [&](auto& row) {
        row.SetGreatPersonClassType("GREAT_PERSON_CLASS_SCIENTIST");
        row.SetPseudoYieldReference(&scientist);
    });
    defs.append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_APOSTLE"); });
    defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_MOSQUE"); });

    struct Row { const char* effect; GameEffects::ArgumentList args; };
    const Row rows[]{
        {"EFFECT_ADD_RELIGIOUS_BUILDING", {{"BuildingType", "BUILDING_MOSQUE"}}},
        {"EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER", {{"YieldType", "YIELD_FAITH"}}},
        {"EFFECT_ADD_RELIGIOUS_UNIT", {{"UnitType", "UNIT_APOSTLE"}}},
        {"EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL", {{"Amount", "4"}}},
        {"EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT", {{"Amount", "20"}}},
        {"EFFECT_ADJUST_GREAT_PERSON_POINTS", {{"Amount", "2"}, {"GreatPersonClassType", "GREAT_PERSON_CLASS_SCIENTIST"}}},
        {"EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT", {{"Amount", "50"}}},
        {"EFFECT_ADJUST_NO_GREAT_PERSON_POINTS", {}},
        {"EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM", {{"Enable", "1"}}},
        {"EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD", {{"NoSpread", "1"}}},
        {"EFFECT_ENABLE_UNIT_FAITH_PURCHASE", {{"Tag", "CLASS_RELIGIOUS_LONG_TAG"}}},
        {"EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE", {{"Amount", "-3"}}},
        {"EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST", {{"Amount", "8.5"}}},
        {"EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY", {{"GreatPersonClassType", "GREAT_PERSON_CLASS_SCIENTIST"}}}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (const auto& row : rows) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), effect->type, effect->type});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& registry = defs.catalog.global_ai.GetEffectAnalyzer();
    ModifierAnalyzer mods[std::size(rows)];
    GameModifierAnalysis a;
    AiMapChanges changes;
    for (unsigned i = 0; i < std::size(rows); ++i) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = rows[i].effect;
        def->type = MakeHash(rows[i].effect);
        def->arguments = rows[i].args;
        auto& mod = mods[i];
        const bool hasData = i != 7; // No Great Person points is stateless.
        check(!registry.HasPendingRegistration(*def) &&
              registry.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(def), mod) == hasData &&
              mod.EffectAnalyzer && mod.CollectionAnalyzer && bool(mod.EffectAnalyzerData) == hasData, rows[i].effect);
        check(!mod.EffectAnalyzer->InitializeData({}) && !mod.EffectAnalyzer->Analyze(a, nullptr, changes),
              "empty faith and Great Person arguments with no player");
    }
    auto& [building, multiplier, unit, dispersal, patronage, flat, percent, blocked, tourism,
           spread, purchase, feature, harvest, grant] = mods;
    const auto* tag = dynamic_cast<const EnableUnitFaithPurchaseEffect::UnitTagData*>(purchase.EffectAnalyzerData);
    check(tag && std::string_view(tag->m_tag.c_str()) == "CLASS_RELIGIOUS_LONG_TAG" &&
          !purchase.EffectAnalyzer->InitializeData({{"Tag", ""}}) &&
          !flat.EffectAnalyzer->InitializeData({{"Amount", "2"}, {"GreatPersonClassType", "UNKNOWN"}}) &&
          !harvest.EffectAnalyzer->InitializeData({{"Amount", "0.5"}}), "owned tag, missing class and fractional amount");
    const auto direct = [&](const ModifierAnalyzer& mod) {
        return mod.EffectAnalyzer->Analyze(a, mod.EffectAnalyzerData, changes);
    };
    check(!direct(building) && !direct(multiplier) && !direct(unit) && !direct(purchase) &&
          direct(tourism) && direct(spread) && direct(dispersal), "player gates vary by effect");
    a.Player = &player;
    a.ExpectedBonusValue = 7;
    check(direct(purchase) && a.ExpectedBonusValue == 8 && !direct(patronage), "purchase accumulates, patronage needs a yield");
    const auto score = [&](const ModifierAnalyzer& mod) {
        check(GameEffectAnalyzer::AnalyzeModifier(a, mod, changes) && !a.AnalysisDepth, mod.ModifierId.c_str());
        return a.ExpectedBonusValue;
    };
    check(score(building) == 0 && score(unit) == 0 && score(multiplier) == 0 && score(purchase) == 1,
          "invalid city bids leave the zero floor, multiplier accepts data without scoring");
    check(score(feature) == -6 && score(harvest) == 16 && score(dispersal) == 0, "weighted one-time faith grants");
    auto& camps = targets.EditKnowledgeBase().m_barbarians;
    camps.emplace_back();
    check(score(dispersal) == 8, "one known camp");
    while (camps.size() < 6) camps.emplace_back();
    check(score(dispersal) == 40, "only five known camps count");
    a.StartTurn = 1;
    a.TimeHorizon = 3;
    a.DiscountRate = 10;
    check(score(harvest) == 14, "fixed amount discounted at start");
    a.DiscountRate = 0;
    auto& units = f.roster.grants;
    auto& apostle = units.units.try_emplace(1, 0, 0, 1u).first->second;
    check(score(spread) == 0, "unrestricted unit");
    apostle.EditReligion().SetNoForeignSpread(true);
    check(score(spread) == -24, "two turns of religious unit penalty per city");
    f.record.EditCulture().Initialize(f.record);
    Relics::Rules works;
    works.definitions = {{0}};
    Relics::Culture culture{f.gameplay, works};
    culture.works.emplace_back(0, 0, "", 1);
    Relics::Buildings slots{f.record.identity, f.record.buildings, {{0, {{0, 0}}}}};
    Tourism::Rules inputs{f.cities};
    inputs.works = {{7, true}};
    inputs.great_works = &culture;
    inputs.buildings.resize(1);
    Tourism::City source{f.record, inputs, &slots};
    f.record.yields.emplace(f.rates).great_work_source = &source;
    check(score(tourism) == 14, "half of odd religious tourism before normalization");

    Components::Context context;
    Components::Game components{context, {}};
    components.great_people_index = components.GetComponentCount();
    components.AddComponent(GameCore::Game::GreatPeople::CreateComponent(), "GreatPeople");
    f.game.components = &components;
    auto& people = *GameCore::Game::GreatPeople::Edit(components);
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    GreatPeople::GreatGrants grants{f.grants, eras, f.defs};
    f.grants.types.resize(1);
    f.grants.types[0].domain = 2;
    people.grants = &grants;
    people.classes = {{.unit = 0, .district = 0}};
    people.individuals.push_back({0, 0});
    GreatPeople::Player owner{0, true, true};
    GameCore::Player::GreatPeoplePoints points{people, &owner};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, resources};
    upkeep.great_people.emplace(points, f.defs.types);
    f.roster.manager.upkeep = &upkeep;
    points.SetBonusPointsPerTurn(0, 32 * 256);
    points.DoTurn();
    a.GreatPersonClass = GameCore::GreatPersonClassTypes{0};
    a.Yield = GameCore::YieldTypes{2};
    f.game.lists.majors = {0};
    check(score(flat) == 18 && score(percent) == 0 && score(blocked) == 0 && score(grant) == 0,
          "flat points ignore start, percent and denial need self opponent, empty timeline");
    a.Opponent = GameCore::PlayerTypes{0};
    check(score(percent) == 12 && score(blocked) == -64, "Q8 hundredth applied first and double own penalty");
    GreatPeople::Player rival{1, true, true};
    GameCore::Player::GreatPeoplePoints rivalPoints{people, &rival};
    rivalPoints.SetBonusPointsPerTurn(0, 11 * 256);
    rivalPoints.DoTurn();
    CityTransfer::Player opponent{f.world, 1};
    CityTransfer::Roster rivalRoster{opponent};
    auto& rivalUnits = rivalRoster.grants;
    PlayerUpkeep rivalUpkeep{f.techs, rivalUnits.techs, rivalUnits.treasury, f.culture, rivalUnits.culture, influence, resources};
    rivalUpkeep.great_people.emplace(rivalPoints, f.defs.types);
    rivalRoster.manager.upkeep = &rivalUpkeep;
    f.game.players[1].id = 1;
    f.game.players[1].roster = &rivalRoster;
    f.game.lists.majors = {1, 0};
    GameCore::Player::Diplomacy participants[2];
    components.relations_index = components.GetComponentCount();
    components.AddComponent(std::make_unique<GameCore::Game::DiplomaticRelations>(2), "DiplomaticRelations");
    auto& relations = *GameCore::Game::DiplomaticRelations::Edit(components);
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    upkeep.diplomacy = &participants[0];
    check(score(blocked) == -53, "rival points offset own penalty");
    relations.SetIsAllied(0, 1, 0, 1);
    check(score(blocked) == -64, "allied points excluded");
    people.present.push_back({0, -1, 0, 0, 52});
    check(score(grant) == 104 && score(patronage) == 50, "class index for recruit, fallback gold for patronage");
    people.present.front().player = 1;
    check(score(grant) == 0 && points.GetPointsTotal(0) == 32 * 256 && !f.gameplay.calls && !f.map_random.calls,
          "claimed candidate excluded, analysis leaves points and random streams untouched");
    rivalRoster.manager.upkeep = nullptr;
    f.roster.manager.upkeep = nullptr;
    f.game.components = nullptr;
    player.external_targets = nullptr;
    defs.active.effects = nullptr;
}

void researchModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    MinorCityCenter center(f);
    UnitDefinitions defs(f.game);
    f.game.map_instance = &center.map;
    auto& player = f.game.players[0];
    player.game = &f.game;
    f.game.turn_state(0).valid = true;
    auto& grants = f.roster.grants;
    for (const char* name : {"YIELD_SCIENCE", "YIELD_CULTURE"}) {
        defs.append(GetYieldDefinitions(), [&](auto& row) {
            row.SetYieldType(name);
            row.SetDefaultValue(1);
        });
    }
    defs.addWeight("PSEUDOYIELD_SPACE_RACE", 100);
    defs.addWeight("PSEUDOYIELD_UNIT_SPY", 3);
    // Collection order deliberately differs from chronology.
    for (const auto& [name, order] : {std::pair{"ERA_CLASSICAL", 1}, {"ERA_ANCIENT", 0},
                                      {"ERA_ATOMIC", 6}, {"ERA_INFORMATION", 7}}) {
        auto& era = defs.append(GetEraDefinitions(), [&](auto& row) { row.SetEraType(name); });
        era.SetChronologyIndex(order);
        const int i = era.GetCollectionIndex();
        auto& tech = defs.append(GetTechnologyDefinitions());
        auto& civic = defs.append(GetCivicDefinitions());
        tech.SetCost(100);
        civic.SetCost(80);
        tech.SetEraReference(i);
        civic.SetEraReference(i);
        tech.boost_refs = std::vector<int>{i};
        civic.boost_refs = std::vector<int>{i};
        if (i == 2) {
            civic.boost_refs->insert(civic.boost_refs->end(), {-1, 4});
            era.m_CivicCollectionReference.push_back(nullptr);
        }
        era.m_TechCollectionReference.push_back(&tech);
        era.m_CivicCollectionReference.push_back(&civic);
        f.techs.definitions.push_back(tech);
        f.culture.definitions.push_back(civic);
        f.techs.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        f.culture.nodes.emplace_back(GameCore::CivicTypes{i}, true, -1);
        f.techs.boosts.push_back({i, (i + 1) * 10});
        f.culture.boosts.push_back({i, 25});
    }
    f.culture.boosts.push_back({2, 50});
    f.techs.current_era = f.culture.current_era = 0;
    grants.techs.Reset(f.techs);
    grants.culture.acquired.resize(4);
    grants.culture.boost_triggered.resize(4);
    auto& operations = const_cast<GameCore::Definition::UnitOperationCollection&>(GetUnitOperationDefinitions());
    for (const char* name : {"UNITOPERATION_SPY_GAIN_SOURCES", "UNITOPERATION_SPY_STEAL_TECH_BOOST"}) {
        auto row = std::make_unique<GameCore::Definition::UnitOperation>();
        row->operation_type = name;
        row->hash = MakeHash(name);
        row->index = operations.size();
        operations.push_back(std::move(row));
    }
    f.project_defs[0] = defs.append(GetProjectDefinitions(), [](auto& row) {
        row.SetProjectType("PROJECT_MANHATTAN_PROJECT");
    });
    f.project_defs[1] = defs.append(GetProjectDefinitions(), [](auto& row) {
        row.SetProjectType("PROJECT_LAUNCH_EARTH_SATELLITE");
        row.SetIsSpaceRace(true);
        row.SetCost(100);
    });
    f.queue.project_multipliers_q8 = {256, 256};
    auto& rates = f.record.yields.emplace(f.rates);
    rates.locked = true;
    rates.cache.at(1) = 10 * 256;
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{grants.treasury, congress};
    grants.statistics = &stats;
    stats.projects.counts.resize(2);
    CityTransfer::Player opponent{f.world, 1};
    CityTransfer::Roster otherRoster{opponent};
    GameCore::Player::Stats otherStats{otherRoster.grants.treasury, congress};
    otherRoster.grants.statistics = &otherStats;
    f.game.players[1].id = 1;
    f.game.players[1].game = &f.game;
    f.game.turn_state(1).valid = true;
    f.game.lists.majors = {0, 1};

    // XML rows from civilizations, expansion1_moments, buildings, great people, policies and projects.
    struct Row { const char *id, *type, *effect; GameEffects::ArgumentList args; };
    const Row rows[]{
        {"TRAIT_CIVIC_BOOST", "MODIFIER_PLAYER_ADJUST_CIVIC_BOOST", "EFFECT_ADJUST_CIVIC_BOOST", {{"Amount", "10"}}},
        {"TRAIT_TECHNOLOGY_BOOST", "MODIFIER_PLAYER_ADJUST_TECHNOLOGY_BOOST", "EFFECT_ADJUST_TECHNOLOGY_BOOST",
         {{"Amount", "10"}}},
        {"COMMEMORATION_CULTURAL_QUEST", "MODIFIER_PLAYER_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST",
         "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST", {{"Amount", "1"}}},
        {"COMMEMORATION_SCIENTIFIC_QUEST", "MODIFIER_PLAYER_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST",
         "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST", {{"Amount", "1"}}},
        {"GREAT_LIBRARY_ANCIENT_CLASSICAL_TECH_BOOSTS", "MODIFIER_PLAYER_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA",
         "EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA", {{"StartEraType", "ERA_ANCIENT"}, {"EndEraType", "ERA_CLASSICAL"}}},
        {"GREATPERSON_GRACE_HOPPER_ACTIVE", "MODIFIER_PLAYER_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA",
         "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA",
         {{"StartEraType", "ERA_ATOMIC"}, {"EndEraType", "ERA_INFORMATION"}, {"Amount", "1"}}},
        {"BUILDING_BROADWAY_RANDOMCIVICBOOST", "MODIFIER_PLAYER_GRANT_RANDOM_CIVIC_BOOST_BY_ERA",
         "EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA",
         {{"StartEraType", "ERA_ATOMIC"}, {"EndEraType", "ERA_ATOMIC"}, {"Amount", "1"}}},
        {"NUCLEARESPIONAGE_EXTRABOOSTS", "MODIFIER_PLAYER_ADJUST_STEAL_TECH_BOOSTS",
         "EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS", {{"Amount", "1"}}},
        {"PROJECT_COMPLETION_EXOPLANET_SCIENCE_VP", "MODIFIER_PLAYER_ADJUST_SCIENCE_VICTORY_POINTS_PER_TURN",
         "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN", {{"Amount", "1"}}},
        {"EDUCATOR_FASTER_SPACE_RACE_PRODUCTION", "MODIFIER_SINGLE_CITY_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION",
         "EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION", {{"Amount", "30"}}},
        {"EDUCATOR_FASTER_MANHATTAN_PROJECT_RESEARCH", "MODIFIER_SINGLE_CITY_ADJUST_PROJECT_PRODUCTION",
         "EFFECT_ADJUST_PROJECT_PRODUCTION", {{"ProjectType", "PROJECT_MANHATTAN_PROJECT"}, {"Amount", "30"}}}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (const auto& row : rows) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), effect->type, MakeHash(row.type)});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& registry = defs.catalog.global_ai.GetEffectAnalyzer();
    ModifierAnalyzer mods[std::size(rows)];
    GameModifierAnalysis a;
    AiMapChanges changes;
    for (unsigned i = 0; i < std::size(rows); ++i) {
        const auto& row = rows[i];
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = row.id;
        def->type = MakeHash(row.type);
        def->arguments = row.args;
        auto& mod = mods[i];
        check(!registry.HasPendingRegistration(*def) &&
              registry.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(def), mod) &&
              mod.EffectAnalyzer && mod.CollectionAnalyzer && mod.EffectAnalyzerData, row.id);
        const auto& effect = *mod.EffectAnalyzer;
        check(!effect.InitializeData({}) && !effect.Analyze(a, nullptr, changes), "empty research payload");
        a.ExpectedBonusValue = 7;
        check(effect.Analyze(a, mod.EffectAnalyzerData, changes) == (i != 10) && a.ExpectedBonusValue == 7,
              "unbound project rejects while other research effects skip");
    }
    auto& [civic, tech, civicScore, techScore, library, hopper, broadway, steal, victory, space, project] = mods;
    check(!hopper.EffectAnalyzer->InitializeData({{"StartEraType", "ERA_ATOMIC"}, {"EndEraType", "ERA_ATOMIC"},
                                                 {"Amount", "0.5"}}) &&
          !library.EffectAnalyzer->InitializeData({{"StartEraType", "ERA_ATOMIC"}, {"EndEraType", "UNKNOWN"}}),
          "random grant needs a whole amount and both bounds must resolve");
    a.Player = &player;
    const auto score = [&](const ModifierAnalyzer& mod) {
        a.ExpectedBonusValue = 7;
        a.ExpectedTurnsToMeet = 9;
        check(GameEffectAnalyzer::AnalyzeModifier(a, mod, changes) && !a.ExpectedTurnsToMeet && !a.AnalysisDepth,
              mod.ModifierId.c_str());
        return a.ExpectedBonusValue;
    };
    check(score(civic) == 2 && score(tech) == 2 && score(civicScore) == 2 && score(techScore) == 2,
          "current and earlier research each count once, ignoring Amount");
    check(score(library) == 30 && score(hopper) == 35 && score(broadway) == 30,
          "all sums and random averages each ordered boost, skipping null references");
    grants.techs.acquired[0] = grants.techs.boost_triggered[1] = grants.techs.boost_triggered[2] = true;
    grants.culture.acquired[1] = grants.culture.boost_triggered[2] = true;
    check(score(tech) == 0 && score(techScore) == 0 && score(civic) == 1 && score(civicScore) == 1 &&
          score(library) == 0 && score(hopper) == 40 && score(broadway) == 0,
          "acquired and previously boosted research are excluded");
    a.DiscountRate = 10;
    a.StartTurn = 1;
    check(score(civic) == 0 && score(civicScore) == 0 && score(hopper) == 36, "discount gating and start turn");
    a.StartTurn = 0;
    a.DiscountRate = 0;
    auto& unit = grants.units.try_emplace(65537, 0, 0, 65537u).first->second;
    unit.operations.queue.emplace_back().runtime_id = 0;
    check(score(steal) == 0, "unrelated spy mission");
    unit.operations.queue.emplace_back().runtime_id = 1;
    unit.operations.queue.emplace_back().runtime_id = 1;
    check(score(steal) == 6, "each queued steal scores independently");
    check(score(victory) == 0, "no science victory progress");
    stats.history.science_q8 = 1;
    otherStats.history.science_q8 = 2;
    check(score(victory) == 300, "fractional science points enter both counts");
    a.City = &f.record;
    a.TimeHorizon = 3;
    check(score(project) == 5, "production stream uses Q8 percentage and horizon");
    f.queue.effects.delayed_death = true;
    check(score(project) == 0, "unavailable project");
    f.queue.effects.delayed_death = false;
    std::unique_ptr<GameEffectAnalysis::AnalysisData> penalty(project.EffectAnalyzer->InitializeData({{"Amount", "-50"}}));
    a.ExpectedBonusValue = 7;
    check(penalty && project.EffectAnalyzer->Analyze(a, penalty.get(), changes) && a.ExpectedBonusValue == 7,
          "no project specified in data or analysis");
    a.Project = GameCore::ProjectTypes{0};
    auto& foreign = f.cities.players[1].cities.try_emplace(
        first, WorkerCityID{1, first}, otherRoster.grants.religion).first->second;
    foreign.queue.effects.projects = &f.projects;
    foreign.yields.emplace(f.rates).locked = true;
    foreign.yields->cache.at(1) = 8 * 256;
    check(project.EffectAnalyzer->Analyze(a, penalty.get(), changes) && a.ExpectedBonusValue == 15,
          "penalty uses rival production and adds to the previous score");
    a.DiscountRate = 10;
    check(score(space) == 0, "finish outside horizon");
    a.TimeHorizon = 20;
    check(score(space) > 0, "faster space project advances discounted completion");
    stats.projects.counts[1] = 1;
    check(score(space) == 100 && changes.empty() && !f.gameplay.calls, "already advanced project gives full value");
}

void collectionAnalyzers() {
    using namespace GameCore::AI;
    using GameCore::Utilities::MakeHash;
    using GameCore::PlayerTypes;
    Fixture f;
    MinorCityCenter city(f);
    UnitDefinitions defs(f.game);
    for (int i = 0; i < 3; ++i) defs.append(GameCore::Definitions::GetUnitDefinitions());
    f.game.map_instance = &city.map;
    auto& player = f.game.players[0];
    player.game = &f.game;
    Targets targets;
    player.external_targets = &targets;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.game = &f.game;
    f.game.turn_state(0).valid = true;
    f.game.lists.majors = {2, 3, 1};
    f.game.lists.minors = {0, 4};
    f.game.lists.alive = {0, 1, 2, 4};
    for (int id : {1, 2, 3, 4}) {
        f.game.players[id].id = id;
        auto& turn = f.game.turn_state(id);
        turn.valid = true;
        turn.alive = id != 3;
    }

    constexpr const char* names[]{"COLLECTION_ALL_CITIES", "COLLECTION_ALLIANCE_CITIES",
        "COLLECTION_ALLIANCE_COMBATS", "COLLECTION_ALLIANCE_PLAYERS", "COLLECTION_ALLIANCE_TRADEROUTES",
        "COLLECTION_ALLIANCE_TRAINED_UNITS", "COLLECTION_ALLIANCE_UNITS", "COLLECTION_MAJOR_PLAYERS"};
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    auto effect = std::make_shared<Modifiers::EffectFactory>();
    effect->type = MakeHash("EFFECT_ADJUST_CITY_OUTER_DEFENSE");
    bindings.modifiers.effects.push_back(effect);
    for (const auto* name : names) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(name);
        bindings.modifiers.collections.push_back(collection);
        bindings.modifiers.rows.push_back({collection->type, effect->type, MakeHash((std::string("TEST_") + name).c_str())});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& registry = defs.catalog.global_ai.GetEffectAnalyzer();
    ModifierAnalyzer mods[8];
    for (unsigned i = 0; i < std::size(names); ++i) {
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = std::string("TEST_") + names[i];
        row->type = MakeHash(row->id.c_str());
        row->arguments.emplace_back("Amount", "6");
        effects.GetModifierSystem().AddModifierDefinition(row);
        check(!registry.HasPendingRegistration(*row) &&
              registry.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(row), mods[i]) &&
              mods[i].CollectionAnalyzer, names[i]);
    }

    auto& second = f.add(196610, {14, 8});
    second.queue.effects.delayed_death = true;
    for (unsigned id : {second.GetID(), 131073u, unsigned(first)}) {
        CityKnowledge known;
        known.m_id = GameCore::Player::CityID(PlayerTypes{0}, id);
        knowledge.m_knownCities.push_back(known);
    }
    GameModifierAnalysis a;
    auto& cursor = a.CollectionIndex;
    const auto& all = *mods[0].CollectionAnalyzer;
    a.City = &f.record;
    cursor.IteratorIndex = 7;
    cursor.FoundItem = true;
    all.Reset(a);
    check(!a.City && !cursor.FoundItem && cursor.IteratorIndex == 7 && !all.GetNext(a), "unbound known cities");
    a.Player = &player;
    all.Reset(a);
    check(all.GetNext(a) && a.City == &second && all.GetNext(a) && a.City == &f.record &&
          cursor.IteratorIndex == 3 && !all.GetNext(a), "known order skips unresolved IDs");
    all.ClearCollection(a);
    check(!a.City && cursor.IteratorIndex == 3, "known cities release only the subject");

    const auto& cities = *mods[1].CollectionAnalyzer;
    a.City = &second;
    cities.Reset(a);
    check(a.City == &second && !cities.GetNext(a) && !cursor.IteratorIndex, "alliance city needs an opponent");
    a.Opponent = PlayerTypes{2};
    check(cities.GetNext(a) && a.City == &f.record && cities.GetNext(a) && a.City == &second &&
          cursor.IteratorIndex == 3 && !cities.GetNext(a), "own cities include delayed death and skip empty slots");
    cities.ClearCollection(a);
    check(!a.City && a.Opponent == PlayerTypes{2}, "alliance city clear");

    auto& roster = f.roster.grants.units;
    auto& unit = roster.try_emplace(65537, 0, 0, 65537u).first->second;
    auto& late = roster.try_emplace(3, 0, 0, 3u).first->second;
    late.operations.delayed_death = true;
    const auto& units = *mods[6].CollectionAnalyzer;
    a.Unit = &unit;
    cursor.IteratorIndex2 = cursor.IteratorIndex3 = 9;
    units.Reset(a);
    check(!a.Unit && !cursor.IteratorIndex && !cursor.IteratorIndex2 && !cursor.IteratorIndex3, "reset unit cursors");
    cursor.FoundItem = true;
    check(!units.GetNext(a), "unit found flag stops traversal");
    units.Reset(a);
    a.Opponent = PlayerTypes{-1};
    check(!units.GetNext(a), "alliance units require opponent");
    a.Opponent = PlayerTypes{1};
    check(units.GetNext(a) && a.Unit == &unit && units.GetNext(a) && a.Unit == &late &&
          cursor.IteratorIndex == 4 && !units.GetNext(a), "unit slot order includes delayed death");
    units.ClearCollection(a);
    check(!a.Unit, "alliance unit clear");

    for (int i : {3, 4, 5}) {
        const auto& single = *mods[i].CollectionAnalyzer;
        a.Player = nullptr;
        a.Unit = &unit;
        cursor.IteratorIndex = 8;
        single.Reset(a);
        check(!single.GetNext(a) && cursor.IteratorIndex == (i == 3 ? 0 : 8) &&
              a.Unit == (i == 5 ? nullptr : &unit), "single subject reset fields");
        a.Player = &player;
        a.Opponent = PlayerTypes{-1};
        check(!single.GetNext(a), "single subject requires opponent");
        a.Opponent = PlayerTypes{1};
        check(single.GetNext(a) && !single.GetNext(a), "one alliance subject");
        single.ClearCollection(a);
        check(cursor.FoundItem && a.Player == &player && a.Opponent == PlayerTypes{1}, "single clear preserves context");
        single.Reset(a);
        check(single.GetNext(a), "single reset reopens traversal");
    }

    const auto& majors = *mods[7].CollectionAnalyzer;
    majors.Reset(a);
    check(majors.GetNext(a) && a.Opponent == PlayerTypes{2} && majors.GetNext(a) && a.Opponent == PlayerTypes{1} &&
          !majors.GetNext(a) && cursor.IteratorIndex == 3, "live majors in list order skip a dead slot");
    majors.ClearCollection(a);
    check(a.Player == &player && a.Opponent == PlayerTypes{-1}, "major clear preserves city-state player");

    // Reverse triangular order. Player 0 is at war with 4 (minor), 3 (dead) and 1 (major).
    Movement::Relations relations{5, {0, -1, -1, -1, 0, -1, -1, -1, -1, 0}};
    knowledge.relations = &relations;
    for (int id = 0; id <= 4; ++id) {
        auto& army = knowledge.m_playerArmies[id];
        army.Initialize();
        army.m_armySize[0].push_back(UnitInfo{});
        if (id == 4) army.m_armySize[2].push_back(UnitInfo{});
    }
    const auto& combat = *mods[2].CollectionAnalyzer;
    a.Player = nullptr;
    combat.Reset(a);
    check(!combat.GetNext(a) && cursor.IteratorIndex == -1, "no combat subjects without player or unit");
    a.Unit = &unit;
    combat.Reset(a);
    check(a.Player == &player && combat.GetNext(a) && a.Unit1 == GameCore::UnitTypes{0} && a.Count == 2 &&
          combat.GetNext(a) && a.Unit1 == GameCore::UnitTypes{2} && a.Count == 1 &&
          !combat.GetNext(a) && cursor.IteratorIndex == 3, "combat resolves owner and sums living hostile armies by type");
    combat.ClearCollection(a);
    check(a.Unit1 == GameCore::UnitTypes{-1} && !a.Count && a.Unit == &unit, "combat clear retains source unit");
    AiMapChanges changes;
    check(GameEffectAnalyzer::AnalyzeModifier(a, mods[2], changes) && cursor.IteratorIndex == 3 &&
          !a.Count && !a.AnalysisDepth && !f.gameplay.calls, "registered traversal resets and clears without RNG");
}

void militaryPolicies() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    using GameCore::FixedPoint;
    UnitDefinitions defs;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 1);
    auto& soldier = defs.append(GetUnitDefinitions());
    soldier.SetMaintenance(3);
    soldier.SetCombat(20);
    defs.append(GetUnitDefinitions()).SetMaintenance(1);
    defs.append(GetDistrictDefinitions()).SetPlunderAmount(80);
    defs.append(GetImprovementDefinitions()).SetPlunderAmount(60);

    // XP2 gameplay.sqlite, PolicyModifiers joined to Modifiers and DynamicModifiers.
    struct Row { const char *id, *type, *collection, *effect, *amount; };
    constexpr Row rows[]{
        {"CONSCRIPTION_UNITMAINTENANCEDISCOUNT", "MODIFIER_PLAYER_ADJUST_UNIT_MAINTENANCE_DISCOUNT",
         "COLLECTION_OWNER", "EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT", "1"},
        {"DISCIPLINE_BARBARIANCOMBAT", "MODIFIER_PLAYER_UNITS_ADJUST_BARBARIAN_COMBAT",
         "COLLECTION_PLAYER_UNITS", "EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT", "5"},
        {"BASTIONS_OUTERDEFENSE", "MODIFIER_PLAYER_CITIES_ADJUST_OUTER_DEFENSE",
         "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_OUTER_DEFENSE", "6"},
        {"BASTIONS_RANGEDSTRIKE", "MODIFIER_PLAYER_CITIES_ADJUST_RANGED_STRIKE",
         "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_RANGED_STRIKE", "5"},
        {"MARTIALLAW_OVERALLWARWEARINESS", "MODIFIER_PLAYER_ADJUST_WAR_WEARINESS",
         "COLLECTION_OWNER", "EFFECT_ADJUST_WAR_WEARINESS", "-25"},
        {"SACK_DOUBLEPILLAGEDISTRICT", "MODIFIER_PLAYER_ADJUST_DISTRICT_PILLAGE",
         "COLLECTION_OWNER", "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER", "50"},
        {"RAID_DOUBLEPILLAGEIMPROVE", "MODIFIER_PLAYER_ADJUST_IMPROVEMENT_PILLAGE",
         "COLLECTION_OWNER", "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER", "50"}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (const auto* key : {"COLLECTION_PLAYER_CITIES", "COLLECTION_PLAYER_UNITS"}) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(key);
        bindings.modifiers.collections.push_back(collection);
    }
    for (const auto& row : rows) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({MakeHash(row.collection), effect->type, MakeHash(row.type)});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    Fixture f;
    MinorCityCenter city(f);
    auto& player = f.game.players[0];
    player.game = &f.game;
    f.game.turn_state(0).valid = true;
    f.cities.players[0].Reserve(1);
    Targets targets;
    player.external_targets = &targets;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.game = &f.game;
    auto& map = city.map;
    auto& land = city.land;
    f.game.map_instance = &map;
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    ValueManager::ModList mods;
    ValueManager::ModList raid;
    mods.reserve(5);
    raid.reserve(2);
    for (const auto& row : rows) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = row.id;
        definition->type = MakeHash(row.type);
        definition->arguments.emplace_back("Amount", row.amount);
        if (&row == &rows[4]) definition->arguments.emplace_back("Overall", "1");
        effects.GetModifierSystem().AddModifierDefinition(definition);
        auto& mod = (&row < &rows[5] ? mods : raid).emplace_back();
        check(defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), mod) && mod.EffectAnalyzer &&
              mod.EffectAnalyzerData && !mod.EffectAnalyzer->InitializeData({{"Amount", "0"}}) &&
              !mod.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              mod.EffectAnalyzer->Analyze(analysis, mod.EffectAnalyzerData, changes) && !analysis.ExpectedBonusValue,
              "military policy registration, null data and unbound subject");
    }
    analysis.Player = &player;
    auto score = [&](unsigned index) {
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, index < 5 ? mods[index] : raid[index - 5], changes), "military policy dispatch");
        return analysis.ExpectedBonusValue;
    };
    auto direct = [&](unsigned index, const GameEffects::ArgumentList& args) {
        auto* effect = mods[index].EffectAnalyzer;
        std::unique_ptr<GameEffectAnalysis::AnalysisData> data(effect->InitializeData(args));
        analysis.ExpectedBonusValue = 3;
        check(effect->Analyze(analysis, data.get(), changes), "direct policy analysis");
        return analysis.ExpectedBonusValue - 3;
    };
    auto& units = f.roster.grants;
    auto& unit = units.units.try_emplace(1, 0, 0, 1u).first->second;
    unit.operations.location = center;
    units.movement.units[1].combat = 20;
    auto& civilian = units.units.try_emplace(2, 0, 1, 2u).first->second;
    civilian.operations.location = center;
    units.movement.units[2].combat = 0;
    check(score(0) == 10 && direct(0, {{"Amount", "2"}}) == 15 && direct(0, {{"Amount", "-1"}}) == -10,
          "Conscription, Levee en Masse and a surcharge use capped signed upkeep per unit");
    soldier.SetMaintenance(0);
    check(score(0) == 5, "maintenance rereads the unit definition");

    const auto area = map.EditAreas().Add()->GetID();
    city.builder.tiles.at(f.local.center).area = area;
    f.game.lists.barbarians = {1, 2};
    UnitInfo seen;
    seen.UnitId = 1;
    seen.KnownDamage = 0;
    seen.RegionId = 0;
    seen.MilitaryFormation = GameCore::MilitaryFormationTypes{0};
    seen.TurnsSinceObservation = 10;
    seen.AreaId = area;
    for (int id : {0, 1, 2}) {
        auto& army = knowledge.m_playerArmies[id];
        army.Initialize();
        army.m_armySize[0].push_back(seen);
    }
    check(score(1) == 12 && !analysis.Unit, "only combat units receive Discipline against stronger barbarians");
    auto& scout = knowledge.m_playerArmies[2].m_armySize[0].front();
    scout.TurnsSinceObservation = 11;
    check(score(1) == 0, "stale observation leaves a strength tie");
    scout.TurnsSinceObservation = 0;
    scout.AreaId = area + 1;
    check(score(1) == 0, "a distant army does not contribute");

    DistrictConstruction::World sites{land, f.zones};
    f.zone_player.sites = &sites;
    sites.city_defenses = [](const GameCore::City::Instance&) { return CityDefenses{false, {}, 100, 59}; };
    GameCore::District::Combat combat{200};
    city.cityCenter.defenses = &combat;
    check(score(2) == 6 && score(3) == 2 && !analysis.City, "Bastions scores walls and truncates ranged strength");
    combat.outer_damage = 100;
    check(!score(2) && !score(3), "destroyed walls disable both Bastions bonuses");

    constexpr Id second = first + 1;
    CityWarWeariness weariness{{{first, 1}, {first, 3}, {second, 50}}};
    auto& amenities = f.record.growth.amenities;
    amenities.city_id = first;
    amenities.diplomacy = &weariness;
    amenities.civics = 12;
    f.ai().CalculateYields();
    check(!mods[4].EffectAnalyzer->InitializeData({{"Amount", "-25"}}) && score(4) == 50 &&
          direct(4, {{"Amount", "-25"}, {"Domestic", "1"}}) == 20 &&
          direct(4, {{"Amount", "-25"}, {"Domestic", "1"}, {"Enemy", "1"}}) == 50,
          "Martial Law sums only matching city rows and halves only a single local flag");
    weariness.entries.clear();
    check(!score(4), "current weariness replaces the previous turn's value");

    Movement::Relations wars{2, {-1}};
    knowledge.relations = &wars;
    f.game.turn_state(1).valid = true;
    f.game.players[1].id = 1;
    f.game.players[1].game = &f.game;
    CityTransfer::Player enemy{f.world, 1};
    CityTransfer::Roster enemyRoster{enemy};
    GameCore::ObjectPairing::Manager pairing;
    ImprovementCapture capture{1, true, f.map, pairing};
    enemyRoster.manager.improvements = &capture;
    py::Player enemyPlots;
    f.rules.players.slots[1] = {1, &enemyPlots};
    const auto index = f.map.GetPlotIndex(f.workers[1].location);
    f.rules.plots.at(index).improvement = 0;
    capture.improvement_plots = {index, -1};
    GameCore::Player::Districts districts{f.zones, {30, 40}};
    f.game.players[1].districts = &districts;
    py::DistrictState state{1, true};
    DistrictWork district{state, index};
    district.id = 0x10009;
    districts.districts.emplace(district.id, &district);
    for (auto id : {first, second}) {
        auto& known = knowledge.m_knownCities.emplace_back();
        known.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{1}, id);
    }
    auto addEnemy = [&](unsigned id) -> GameCore::City::Instance& {
        auto& town = f.cities.players[1].cities.try_emplace(id, WorkerCityID{1, id}, enemyRoster.grants.religion).first->second;
        town.districts.Initialize(town, f.cities);
        return town;
    };
    addEnemy(first).districts.ids.push_back(district.id);
    check(!score(5) && !score(6), "peace excludes known cities");
    wars.war_types[0] = 0;
    check(score(5) == 4 && score(6) == 3, "Raid skips stale cities and missing plots");
    addEnemy(second);
    check(score(5) == 4 && score(6) == 6, "each known enemy city repeats the owner's improvements");
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open military policy database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE PolicyModifiers(PolicyType, ModifierId);
        INSERT INTO PolicyModifiers VALUES ('POLICY_RAID','SACK_DOUBLEPILLAGEDISTRICT'),
                                           ('POLICY_RAID','RAID_DOUBLEPILLAGEIMPROVE');
    )", nullptr, nullptr, nullptr), "populate Raid links");
    defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    defs.catalog.global_ai.m_defaultAiDiscount = 0;
    defs.append(GetEraDefinitions()).SetChronologyIndex(0);
    player.game_era = 0;
    auto& civic = defs.append(GetCivicDefinitions());
    civic.SetCivicType("CIVIC_MILITARY_TRAINING");
    f.culture.definitions.push_back(civic);
    f.culture.nodes.emplace_back(GameCore::CivicTypes{0}, true, -1);
    auto& policy = defs.append(GetPolicyDefinitions());
    policy.SetPolicyType("POLICY_RAID");
    policy.SetSlotReference(&defs.append(GetGovernmentSlotDefinitions()));
    policy.SetPrereqCivicReference(&civic);
    f.policies.policies.push_back({0, 0});
    CultureAi culture;
    player.culture_ai = &culture;
    culture.Initialize(&player);
    PolicyAnalysis job;
    job.Initialize(GameCore::PolicyTypes{0}, &player);
    units.culture.acquired = {false};
    job.Execute(0);
    check(job.Value() == FixedPoint{-1}, "unowned and unscored Military Training excludes Raid");
    units.culture.acquired[0] = true;
    job.Execute(0);
    check(culture.GetPolicyAnalyzers()[0].size() == 2 && job.Value() == FixedPoint{10} &&
          !changes.size() && !f.gameplay.calls && f.queue.IsEmpty() && units.policies.slots.empty(),
          "a city-state with Military Training scores Raid without issuing orders or drawing RNG");
    culture.Uninitialize();
    player.culture_ai = nullptr;
    defs.catalog.context.m_pGameplayDatabase.reset();
    player.external_targets = nullptr;
    f.game.map_instance = nullptr;
    defs.active.effects = nullptr;
}

void cultureRecords() {
    using namespace GameCore::Definitions;
    using Simulation::MessageStream::Write;
    Fixture f;
    UnitDefinitions defs(f.game);
    f.config.slots[0].level = init::barbarian;
    f.config.slots[0].SetAsAI();
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.ever_alive = true;
    player.ai_control = &f.control;
    GameCore::AI::CultureAi culture;
    player.culture_ai = &culture;
    const auto resolution = defs.append(GetResolutionDefinitions(), [](auto& row) {
        row.SetResolutionType("RESOLUTION_TEST");
    }).GetTypeHash();
    GameCore::AI::ResolutionAnalysis initial;
    GameCore::AI::ResolutionAnalysis copy(initial), moved(std::move(copy));
    moved.Initialize(GameCore::ResolutionTypes{0}, &player);
    std::ostringstream record;
    auto emit = [&](auto... fields) { (Write(record, fields), ...); };
    emit(15u, 0, 0u, 1, 0, 3u, 1u, 0x10004u, -83, true);
    emit(0u, 0u, 0u, 0u, 0u);
    emit(1u, resolution, 2u, 0, resolution);
    const auto scores = std::size_t(record.tellp());
    emit(0, 0, 0, -1);
    emit(0u, 2u);
    const auto band = std::size_t(record.tellp());
    for (int i : {1, 2}) emit(1u, i, -765, PlotCoord{i, 4}, -1, -1, true);
    const auto works = std::size_t(record.tellp());
    emit(3, 0, 2u, -39, 567, 1u, 99);
    emit(2u, 14, 26, 1, true);
    const auto saved = record.str();
    auto decode = [&](const std::string& data) {
        std::istringstream bytes(data);
        Serialization::IStream in{bytes, f.defs, {}};
        in >> culture;
        check(bytes.peek() == EOF, "culture consumes exactly the nested records");
    };
    auto reject = [&](const std::string& data) {
        bool failed = false;
        try { decode(data); } catch (const std::runtime_error&) { failed = true; }
        check(failed && !culture.boundTo(player) && (!player.player_signals ||
              (player.GetSignals().turn_activate.Empty() && !player.GetSignals().off_turn_processing.count &&
               !player.GetSignals().received_new_contract.GetSubscriptionCount())),
              "malformed culture records leave no subscriptions");
    };
    for (std::size_t i = 0; i < saved.size(); ++i) reject(saved.substr(0, i));
    for (std::size_t offset : {std::size_t{0}, std::size_t{4}, scores - 12, band, works, works + 4}) {
        auto corrupt = saved;
        corrupt[offset] = 99;
        reject(corrupt);
    }
    for (int i = 0; i < 2; ++i) {
        auto input = saved;
        input[scores] = 21;
        input[scores + 4] = 22;
        decode(input);
        const auto& bands = culture.GetRockBandDestinations();
        check(bands.size() == 2, "both rock band rows restored");
        const auto firstBand = bands[0];
        check(firstBand.Location() == PlotCoord{1, 4} &&
              bands[1].Location() == PlotCoord{2, 4} && culture.GetBestParkSpot() == 14 && culture.HasNaturalist() &&
              culture.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}, true).raw == -39 &&
              culture.greatWorkManager().workingGreatWorkValues()[0].raw == 99 &&
              player.GetSignals().off_turn_processing.GetSubscriptionCount() == 1 &&
              !f.gameplay.calls && !f.map_random.calls, "restored culture binds one live barbarian receiver");
        std::ostringstream bytes;
        Serialization::OStream out{bytes, f.defs, {}};
        out << culture;
        check(bytes.str() == saved, "resolution initialization clears scores and preserves surrounding lists");
    }
    culture.Uninitialize();
    player.culture_ai = nullptr;
    player.ai_control = nullptr;
}

void capturedCulture(const char* path) {
    sqlite3* raw{};
    check(!sqlite3_open_v2(path, &raw, 1, nullptr), "open culture gameplay catalog read-only");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    UnitDefinitions::Restore restore;
    auto fixture = std::make_unique<Test::DefinitionContext>();
    fixture->context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    fixture->context.LoadCatalogs();
    GameCore::Game::Instance active;
    active.global_ai = &fixture->global_ai;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    fixture->global_ai.Initialize();
    auto& game = fixture->game;
    game.config.slots[63].civilization = GameCore::Utilities::MakeHash("CIVILIZATION_BARBARIAN");
    game.config.slots[63].level = init::barbarian;
    game.turn_state(63).valid = true;
    auto& player = game.players[63];
    player.game = &game;
    player.id = 63;
    player.ever_alive = true;
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    GameCore::AI::CultureAi ai;
    player.culture_ai = &ai;
    GameCore::AI::ValueManager values{};
    Serialization::IStream in{std::cin, values, {}};
    Serialization::OStream out{std::cout, values, {}};
    for (int i = 0; i < 4; ++i) {
        in >> ai;
        ai.InitializePostLoad();
        check(ai.boundTo(player) && !ai.HasAnalyzedCivicTree() && !ai.HasAnalyzedPolicyTree() &&
              ai.GetCivicAnalyzers().size() == 61 && ai.GetPolicyAnalyzers().size() == 140 &&
              ai.GetGovernmentAnalyzers().size() == 13 &&
              ai.BestPolicyValue(GameCore::GovernmentSlotTypes{0}).raw == (i % 2 ? -256 : 0) &&
              ai.GetValueOfGovt(GameCore::GovernmentTypes{0}).raw == (i % 2 ? -50 : 0) &&
              player.GetSignals().off_turn_processing.GetSubscriptionCount() == 1 &&
              player.GetSignals().received_new_contract.GetSubscriptionCount() == 1 &&
              !fixture->gameplay.calls && !fixture->map.calls, "barbarian culture caches and subscriptions");
        out << ai;
    }
    check(std::cin.peek() == EOF, "culture stops before Diplomatic");
    ai.Uninitialize();
    check(player.GetSignals().turn_activate.Empty() && !player.GetSignals().off_turn_processing.count,
          "loaded culture listeners disconnect");
}

void cultureTurns() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::CivicTypes;
    using GameCore::GovernmentSlotTypes;
    using GameCore::GovernmentTypes;
    using GameCore::PolicyTypes;
    using GameCore::FixedPoint;
    Fixture f;
    UnitDefinitions definitions(f.game);
    auto& global = definitions.catalog.global_ai;
    global.m_defaultAiDiscount = 0;
    global.m_eState = InitializationState::INITIALIZED;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    definitions.addWeight("PSEUDOYIELD_CIVIC", 3);
    definitions.addWeight("PSEUDOYIELD_TECHNOLOGY", 2);
    definitions.addWeight("PSEUDOYIELD_UNIT_COMBAT", 1);
    auto& warrior = definitions.append(GetUnitDefinitions());
    warrior.SetUnitType("UNIT_WARRIOR");
    warrior.SetIsCanTrain(true);
    warrior.SetCombat(20);
    MinorCityCenter city(f);
    for (int cost : {4, 2}) {
        auto& row = definitions.append(GetTechnologyDefinitions());
        row.SetCost(cost);
        row.SetEraReference(1);
        f.techs.definitions.push_back(row);
        f.techs.iteration.push_back(static_cast<GameCore::TechTypes>(row.GetCollectionIndex()));
        f.techs.nodes.emplace_back(GameCore::TechTypes{static_cast<int>(row.GetCollectionIndex())}, true, -1);
    }
    for (int cost : {4, 6, 2, 5}) {
        auto& row = definitions.append(GetCivicDefinitions(), [cost](auto& entry) {
            entry.SetCivicType(("CIVIC_TEST_" + std::to_string(cost)).c_str());
        });
        row.SetCost(cost);
        row.SetEraReference(1);
        f.culture.definitions.push_back(row);
        f.culture.nodes.emplace_back(GameCore::CivicTypes{static_cast<int>(row.GetCollectionIndex())}, true, -1);
    }
    f.culture.nodes[3].m_vPrereqs = {GameCore::CivicTypes{1}};
    auto addSlot = [&](const char* name) -> auto& {
        return definitions.append(GetGovernmentSlotDefinitions(), [name](auto& row) { row.SetGovernmentSlotType(name); });
    };
    addSlot("SLOT_TEST");
    auto& wildcard = addSlot("SLOT_WILDCARD");
    wildcard.SetIsAllowsAnyPolicy(true);
    addSlot("SLOT_UNUSED");
    GameCore::Definition::Government_SlotCount wildSlots;
    wildSlots.SetNumSlots(3);
    wildSlots.SetSlotReference(&wildcard);
    auto& government = definitions.append(GetGovernmentDefinitions(), [](auto& row) {
        row.SetGovernmentType("GOVERNMENT_TEST");
    });
    government.slots.push_back(&wildSlots);
    f.policies.governments.resize(1);
    f.policies.allows_any = {false, true, false};
    for (int chronology : {0, 3, 5, 7}) definitions.append(GetEraDefinitions()).SetChronologyIndex(chronology);
    auto addCard = [&](const char* name, int slot, int civic) {
        auto& card = definitions.append(GetPolicyDefinitions(), [name](auto& row) { row.SetPolicyType(name); });
        card.SetSlotReference(GetGovernmentSlotDefinitions().At(slot));
        if (civic >= 0) card.SetPrereqCivicReference(GetCivicDefinitions().At(civic));
        f.policies.policies.push_back({slot, civic});
    };
    addCard("POLICY_URBAN_PLANNING", 0, 2);
    addCard("POLICY_LEGACY", 1, -1);
    addCard("POLICY_MONASTICISM", 1, -1);
    addCard("POLICY_GOD_KING", 0, 1);
    f.policies.obsolete.push_back({3, 0});
    auto& dark = definitions.append(GetPolicy_XP1Definitions());
    dark.SetPolicyType("POLICY_MONASTICISM");
    dark.SetIsRequiresDarkAge(true);
    dark.SetMinimumGameEraReference(GetEraDefinitions().At(1));
    dark.SetMaximumGameEraReference(GetEraDefinitions().At(2));
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.game_era = 2;
    player.ever_alive = false;
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    auto& units = f.roster.grants;
    GameCore::Player::Techs techs{f.techs};
    GameCore::Player::Culture civics{f.culture};
    techs.Initialize(f.techs, player);
    civics.Initialize(player, f.culture, units.policies, f.policies);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, techs, units.treasury, f.culture, civics, influence, stock};
    Policies::Context context{f.policies, f.culture, civics, f.techs, techs};
    upkeep.culture_turn.context = &context;
    upkeep.culture_turn.policies = &units.policies;
    upkeep.gold.beliefs_q8 = 7 * 256;
    upkeep.science.beliefs_q8 = 256;
    f.roster.manager.upkeep = &upkeep;
    Control::Manager scheduler;
    scheduler.player = 0;
    scheduler.initialized = true;
    player.ai_control = &scheduler;
    f.roster.manager.ai_control = &scheduler;
    Targets targets;
    targets.EditKnowledgeBase().game = &f.game;
    player.external_targets = &targets;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    f.unit_defs[0].hash = warrior.GetUnitTypeHash();
    f.costs.build_units = {0};
    f.training.major = false;
    auto& production = city.strategy.GetUnitProduction();
    production.Initialize(&player);

    CultureAi culture;
    player.culture_ai = &culture;
    GameCore::AI::Research science;
    player.research_ai = &science;
    GameCore::Game::GreatPeople people;
    Score::Eras eraScores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, eraScores};
    GameCore::Player::Eras personal{eras, 0};
    f.roster.manager.player_eras = &personal;
    // Exercise the shared expansion branch with an age transition.
    eras.dark = {true};
    auto& budget = player.GetEconomicAI();
    budget.bindSavings({0, 1, 0, 0}, GameCore::YieldTypes{2}, people);
    player.InitializeAiSystems();
    player.InitializeAiSystems();
    auto& signals = player.GetSignals();
    scheduler.BeginTurn();
    scheduler.DoTurn(false, f.gameplay);
    check(signals.off_turn_processing.GetSubscriptionCount() == 4 && scheduler.HasOutOfTurnProcessing() &&
          !culture.HasAnalyzedCivicTree() && budget.incomeBreakdown()[1] == 7 && !science.HasAnalyzedTechTree(),
          "culture waits for production so the economic listener consumes the first inactive pass");
    production.CalculateBestUnits();
    check(production.IsReady(), "live unit production unlocks civic analysis");
    Simulation::Relics::Rules workRules;
    Simulation::Relics::Culture collection{f.gameplay, workRules};
    f.culture.works = &collection;
    culture.greatWorkManager().workingGreatWorkValues().push_back(FixedPoint{9});
    upkeep.gold.beliefs_q8 = 9 * 256;
    scheduler.BeginTurn();
    scheduler.DoTurn(false, f.gameplay);
    check(culture.greatWorkManager().workingGreatWorkValues().empty(), "city-state collection job clears stale values");
    f.culture.works = nullptr;
    check(scheduler.HasOutOfTurnProcessing() && culture.HasAnalyzedCivicTree() &&
          budget.incomeBreakdown()[1] == 7 && !science.HasAnalyzedTechTree() &&
          !culture.HasAnalyzedPolicyTree() && !global.AreJobsRunning(),
          "ready culture submits and joins before the economic and research listeners");
    check(culture.GetValueOfPolicy(PolicyTypes{0}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{-1}) == FixedPoint{}, "civics alone do not execute policy rows");
    scheduler.DoTurnActivate(false, f.gameplay);
    check(science.HasAnalyzedTechTree() && culture.HasAnalyzedPolicyTree() &&
          budget.incomeBreakdown()[1] == 9 && !global.AreJobsRunning() && !budget.balance().raw &&
          techs.queue.empty() && civics.queue.empty() && !f.gameplay.calls,
          "active retries join technology before the policy stage without issuing orders");
    check(culture.GetValueOfPolicy(PolicyTypes{0}) == FixedPoint{} &&
          culture.GetValueOfPolicy(PolicyTypes{1}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{250} &&
          culture.GetValueOfPolicy(PolicyTypes{3}) == FixedPoint{} &&
          culture.BestPolicyValue(GovernmentSlotTypes{1}) == FixedPoint{},
          "positive civic, missing prerequisite and dark age at inclusive upper bound precede slot scoring");
    {
        // The live policy cache above has one positive wildcard policy.
        GameEffects::ObjectPool objects;
        Modifiers::EffectBindings bindings;
        const char* types[]{"MODIFIER_PLAYER_CULTURE_ADJUST_GOVERNMENT_SLOTS_MODIFIER", "MODIFIER_GOVERNMENT_ADJUST_SLOTS"};
        const char* effects[]{"EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE", "EFFECT_ADJUST_GOVERNMENT_SLOTS"};
        auto majors = std::make_shared<Modifiers::CollectionFactory>();
        majors->type = GameCore::Utilities::MakeHash("COLLECTION_MAJOR_PLAYERS");
        bindings.modifiers.collections.push_back(majors);
        for (int i : {0, 1}) {
            auto factory = std::make_shared<Modifiers::EffectFactory>();
            factory->type = GameCore::Utilities::MakeHash(effects[i]);
            bindings.modifiers.effects.push_back(factory);
            bindings.modifiers.rows.push_back({i ? majors->type : GameCore::Utilities::MakeHash("COLLECTION_OWNER"),
                                               factory->type, GameCore::Utilities::MakeHash(types[i])});
        }
        GameEffects::Instance system(objects, std::move(bindings));
        definitions.active.effects = &system;
        auto& registry = global.GetEffectAnalyzer();
        ModifierAnalyzer slot, gain, loss;
        GameModifierAnalysis a;
        AiMapChanges changes;
        const auto bind = [&](ModifierAnalyzer& mod, const char* id, const char* amount) {
            auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
            def->id = id;
            def->type = GameCore::Utilities::MakeHash(types[amount != nullptr]);
            def->arguments.emplace_back("GovernmentSlotType", "SLOT_WILDCARD");
            if (amount) def->arguments.emplace_back("Amount", amount);
            check(registry.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(def), mod) &&
                  mod.EffectAnalyzerData && !mod.EffectAnalyzer->InitializeData({}) &&
                  !mod.EffectAnalyzer->Analyze(a, nullptr, changes), id);
        };
        bind(slot, "TRAIT_WILDCARD_GOVERNMENT_SLOT", nullptr);
        bind(gain, "GOVT_ADD_WILDCARD_SLOT", "1");
        bind(loss, "GOVT_LOSE_WILDCARD_SLOT", "-1");
        a.Player = &player;
        a.ExpectedBonusValue = 9;
        check(GameEffectAnalyzer::AnalyzeModifier(a, slot, changes) && a.ExpectedBonusValue == 250,
              "owner slot uses best inactive policy and resets prior score");
        const auto current = units.policies.current;
        units.policies.current = 0;
        a.Government = GovernmentTypes{0};
        a.Opponent = GameCore::PlayerTypes{0};
        const auto direct = [&](const ModifierAnalyzer& mod) {
            a.ExpectedBonusValue = 9;
            check(mod.EffectAnalyzer->Analyze(a, mod.EffectAnalyzerData, changes), mod.ModifierId.c_str());
            return a.ExpectedBonusValue;
        };
        check(direct(gain) == 259 && direct(loss) == 0, "self gain adds best policy and self loss clears score");
        a.Opponent = GameCore::PlayerTypes{1};
        check(direct(gain) == 9 && direct(loss) == 259, "opponent loss scores and gain skips");
        units.policies.SetPolicyBanned(2, true);
        check(direct(loss) == 9 && direct(slot) == 259, "only Congress checks policy bans");
        units.policies.SetPolicyBanned(2, false);
        units.policies.current = current;
        definitions.active.effects = nullptr;
    }
    {
        PolicyAnalysis card;
        card.Initialize(PolicyTypes{2}, &player);
        card.Execute(7);
        PolicyAnalysis copy(card), moved(std::move(copy)), assigned;
        assigned = moved;
        check(assigned.Policy() == PolicyTypes{2} && moved.SlotType() == GovernmentSlotTypes{1} &&
              assigned.Value() == FixedPoint{250} && copy.Value() == assigned.Value(), "job copies retain cached state");
        assigned.Initialize(PolicyTypes{-1}, &player);
        assigned.Execute(8);
        moved.Initialize(PolicyTypes{0}, nullptr);
        moved.Execute(9);
        check(assigned.SlotType() == GovernmentSlotTypes{-1} && assigned.Value() == FixedPoint{250} &&
              moved.Value() == FixedPoint{250}, "unbound execution leaves the prior value untouched");
        for (int id : {0, 3, 1}) {
            player.game_era = id;
            card.Execute(10);
            check(card.Value() == FixedPoint{id == 1 ? 250 : -1}, "era bounds compare chronology on every run");
        }
        player.game_era = 2;
        check(ValueManager::Value(PolicyTypes{2}, 0, 5, 5, player, nullptr) == FixedPoint{-9999},
              "empty policy horizon is invalid even with an age bonus");
    }
    culture.DoTurnActivate(Control::ControlPriority{3}, true);
    check(civics.queue.empty() && &culture.GetCulture() == &civics && !f.gameplay.calls,
          "priority three cannot issue a civic order");

    culture.IncreasePriority(CivicTypes{0}, FixedPointT<8>{-100});
    const auto negative = culture.CivicValue(CivicTypes{0});
    culture.IncreasePriority(CivicTypes{0}, FixedPointT<8>{200});
    check(negative.raw < 0 && culture.CivicValue(CivicTypes{0}) == negative, "negative scores reject increases");
    auto raw = global.GetControlFactory().CreateContract(Control::ContractType::ResearchCivic);
    auto* request = raw.As<Control::CivicResearchContract>();
    request->instance = &player;
    check(!request->Validate(culture) && !request->Update(culture), "invalid civic contract");
    auto handle = request->Initialize(CivicTypes{2}, 3, 2000, GameCore::PlayerTypes{0});
    scheduler.SubmitContract(handle);
    check(handle->GetProgress() == Progress::CP_ACCEPTED, "culture accepts an unowned goal");
    culture.greatWorkManager().workingGreatWorkValues().push_back(FixedPoint::FromRaw(-117));
    const auto saveCulture = [&] {
        std::ostringstream bytes;
        Serialization::OStream out{bytes, f.defs, {}};
        out << culture;
        return bytes.str();
    };
    const auto savedCulture = saveCulture();
    const int handles = request->m_numHandles;
    for (int pass = 0; pass < 2; ++pass) {
        std::istringstream bytes(savedCulture);
        Serialization::IStream in{bytes, f.defs, {}};
        in >> culture;
        check(bytes.peek() == EOF && saveCulture() == savedCulture && request->m_numHandles == handles - 1 &&
              !culture.HasAnalyzedCivicTree() && !culture.HasAnalyzedPolicyTree() &&
              culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{250} &&
              signals.off_turn_processing.GetSubscriptionCount() == 4 && !f.gameplay.calls,
              "culture reload restores scores and pending contracts, and resets both analysis jobs");
        culture.InitializePostLoad();
        culture.InitializePostLoad();
        check(request->m_numHandles == handles, "culture post-load subscribes exactly once to the live contract");
    }
    std::vector<int> order;
    auto observer = signals.turn_activate.SubscribeHandle([&](int priority, bool firstActivation) {
        if (firstActivation) order.push_back(civics.GetProgressingCivic());
        check(techs.GetResearchingTech() == (priority > 3 ? -1 : 1) &&
              budget.balance() == (priority > 3 ? 0 : 600) && !global.AreJobsRunning(),
              "priority three allocates savings and queues the faster technology before civic selection");
        if (priority == 2) check(culture.CivicValue(CivicTypes{2}) == FixedPointT<8>{2077},
                                 "full score precedes contract priority and boost sorting restores indices");
    });
    scheduler.DoTurnActivate(true, f.gameplay);
    observer.Unsubscribe();
    check(culture.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}, true).raw == -117,
          "first city-state activation publishes the restored working Great Work value");
    check(culture.GetValueOfGovt(GovernmentTypes{0}) == FixedPoint{} &&
          culture.BestPolicyValue(GovernmentSlotTypes{0}) == FixedPoint{} &&
          culture.BestPolicyValue(GovernmentSlotTypes{1}) == FixedPoint{250} &&
          culture.BestPolicyValue(GovernmentSlotTypes{2}) == FixedPoint{250} &&
          units.policies.current == -1 && units.policies.slots.empty(),
          "first government pass reads zero cache, typed slots prefer matching cards and unmatched slots compare all");
    check(order == std::vector<int>{-1, -1, 2, 2, 2} && civics.queue == std::vector<int>{2} &&
          request->Update(culture) && handle->GetProgress() == Progress::CP_IN_PROGRESS && !f.gameplay.calls,
          "priority two queues the accepted goal without a fallback draw");
    check(techs.queue == std::vector<int>{1} && science.TechValue(GameCore::TechTypes{0}) == FixedPointT<8>{68} &&
          science.TechValue(GameCore::TechTypes{1}) == FixedPointT<8>{76} && scheduler.controllers.empty() &&
          !f.map_random.calls, "both boost passes restore row order and leave the minor without boost controllers");
    units.unit_manager = nullptr;
    {
        ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>> unlocked;
        unlocked.push_back(PolicyTypes{0});
        unlocked.push_back(PolicyTypes{2});
        const auto civicBid = [&] {
            return ValueManager::Value(CivicTypes{2}, 0, 2, 21, player, unlocked, {},
                culture.GetPolicyAnalyzers(), culture.GetGovernmentAnalyzers(), nullptr);
        };
        check(civicBid() == FixedPoint{307}, "cached policy gain replaces the civic floor");
        units.policies.current = 0;
        units.policies.slots = {{1, -1}, {1, 2}};
        check(civicBid() == FixedPoint{77}, "empty slots are ignored when comparing occupied card values");
        units.policies.slots.push_back({0, 0});
        check(civicBid() == FixedPoint{307}, "the weakest occupied card determines the replacement gain");
        units.policies.slots.clear();
        units.policies.current = -1;
        units.policies.usage[0] = 1;
        check(ValueManager::Value(GovernmentTypes{0}, 0, 0, 21, player, nullptr) == FixedPoint{-9999},
              "a previously used inactive government is excluded");
        units.policies.usage[0] = 0;
    }
    std::vector<int> beforePop;
    auto completion = signals.civic_completed.SubscribeHandle([&](int id) {
        check(id == 2 && civics.HasCivic(f.culture, id), "acquisition visible before queue cleanup");
        beforePop = civics.queue;
    });
    check(civics.SetCulturalProgress(f.culture, 2, 2 * 256) && beforePop == std::vector<int>{2, 1} &&
          civics.queue == std::vector<int>{1} && !request->Validate(culture) && !f.gameplay.calls,
          "completed goal loses to the prerequisite of the best remaining civic");
    completion.Unsubscribe();
    scheduler.DoTurnActivate(true, f.gameplay);
    check(handle->GetProgress() == Progress::CP_COMPLETED && civics.queue == std::vector<int>{1} &&
          !f.gameplay.calls, "invalidated contract updates before release and the active civic stays queued");
    check(culture.GetValueOfGovt(GovernmentTypes{0}) == FixedPoint{62.5f},
          "three wildcard slots divide the prior best tenth by one, one and two");
    eras.dark[0] = false;
    scheduler.DoTurnDeactivate(true);
    scheduler.BeginTurn();
    check(!culture.HasAnalyzedCivicTree() && !culture.HasAnalyzedPolicyTree() && !science.HasAnalyzedTechTree(),
          "new turn resets all three joined analyses");
    scheduler.DoTurnActivate(true, f.gameplay);
    check(culture.HasAnalyzedCivicTree() && culture.HasAnalyzedPolicyTree() && science.HasAnalyzedTechTree() &&
          !global.AreJobsRunning() && techs.queue == std::vector<int>{1} && civics.queue == std::vector<int>{1} &&
          !f.gameplay.calls, "activation alone joins both trees and policy analysis before keeping both queues");
    check(culture.GetValueOfPolicy(PolicyTypes{0}) == FixedPoint{} &&
          culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{3}) == FixedPoint{-9999} &&
          culture.GetValueOfGovt(GovernmentTypes{0}) == FixedPoint{62.5f} &&
          culture.BestPolicyValue(GovernmentSlotTypes{1}) == FixedPoint{} &&
          units.policies.slots.empty() && f.gameplay.seed == 0 && !f.map_random.calls,
          "owned civic unlocks replacement, expired age resets score and government sees the old slot cache");
    scheduler.DoTurnDeactivate(true);
    culture.Uninitialize();
    science.Uninitialize();
    player.research_ai = nullptr;
    budget.Uninitialize();
    check(signals.off_turn_processing.GetSubscriptionCount() == 1, "only the player Governor listener remains");
    production.Reset();
    civics.queue.clear();
    auto& slot = f.config.slots[0];
    slot.level = init::barbarian;
    player.InitializeAiSystems();
    player.InitializeAiSystems();
    scheduler.BeginTurn();
    scheduler.DoTurn(false, f.gameplay);
    check(scheduler.HasOutOfTurnProcessing() && !culture.HasAnalyzedCivicTree() &&
          signals.off_turn_processing.GetSubscriptionCount() == 2, "barbarian culture acknowledges while Governors wait");
    scheduler.DoTurn(false, f.gameplay);
    check(!scheduler.HasOutOfTurnProcessing(), "barbarian second poll is idle");
    scheduler.DoTurnActivate(true, f.gameplay);
    civics.SetCivic(f.culture, 0, true);
    check(civics.queue.empty() && !f.gameplay.calls && !culture.HasAnalyzedPolicyTree() &&
          culture.BestPolicyValue(GovernmentSlotTypes{1}) == FixedPoint{-1},
          "barbarian activation compares fresh unexecuted rows and skips civic orders");
    culture.Uninitialize();

    slot.level = init::free_cities;
    player.InitializeAiSystems();
    std::istringstream freeCityBytes(saveCulture());
    Serialization::IStream freeCityInput{freeCityBytes, f.defs, {}};
    freeCityInput >> culture;
    scheduler.BeginTurn();
    scheduler.DoTurnActivate(true, f.gameplay);
    check(civics.queue == std::vector<int>{1} && f.gameplay.calls == 1 && f.gameplay.seed == 12345,
          "Free Cities draw even for one legal fallback");
    civics.queue.clear();
    civics.SetCivic(f.culture, 0, false);
    slot.status = 3;
    scheduler.DoTurnActivate(true, f.gameplay);
    check(civics.queue.empty() && f.gameplay.calls == 1, "human handoff suppresses selection");
    slot.status = 1;
    scheduler.DoTurnActivate(true, f.gameplay);
    check(civics.queue == std::vector<int>{1} && f.gameplay.calls == 2 &&
          f.gameplay.seed == 3554416254u && !f.map_random.calls, "second draw selects the later legal definition");
    civics.queue.clear();
    civics.acquired.assign(4, true);
    scheduler.DoTurnActivate(true, f.gameplay);
    check(civics.queue.empty() && f.gameplay.calls == 2, "no legal fallback consumes no draw");
    culture.Uninitialize();
    slot.level = init::major;
    player.InitializeAiSystems();
    check(!culture.boundTo(player) && signals.civic_completed.Empty() &&
          !signals.off_turn_processing.GetSubscriptionCount(), "major orders remain external after teardown");
    player.culture_ai = nullptr;
    player.ai_control = nullptr;
    player.external_targets = nullptr;
    f.roster.manager.ai_control = &f.control;
    f.roster.manager.upkeep = nullptr;
}

void greatWorkPlanning() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    namespace ops = Simulation::PlayerOperations;
    namespace relics = Simulation::Relics;
    Fixture f;
    UnitDefinitions defs(f.game);
    MinorCityCenter center(f);
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.roster = &f.roster;
    auto& global = defs.catalog.global_ai;
    global.m_defaultAiDiscount = 0;
    global.m_valueHorizons[1] = 3;
    defs.addWeight("PSEUDOYIELD_TOURISM", 1);
    defs.append(GetYieldDefinitions()).SetDefaultValue(1.0f);
    auto& yield = defs.append(GetYieldDefinitions());
    yield.SetDefaultValue(1.0f);
    GameCore::Definition::GreatWork_YieldChange change;
    change.SetYieldChange(2);
    change.SetYieldReference(&yield);
    auto& era = defs.append(GetEraDefinitions());
    auto& artifact = defs.append(GetGreatWorkObjectTypeDefinitions(), [](auto& row) {
        row.SetGreatWorkObjectType("GREATWORKOBJECT_ARTIFACT");
    });
    auto& work = defs.append(GetGreatWorkDefinitions());
    work.SetGreatWorkObjectReference(&artifact);
    work.SetEraReference(&era);
    work.SetTourism(3);
    work.m_YieldChanges.push_back(&change);
    auto& slot = defs.append(GetGreatWorkSlotTypeDefinitions(), [](auto& row) {
        row.SetGreatWorkSlotType("GREATWORKSLOT_ARTIFACT");
    });
    defs.append(GetGreatWorkSlotTypeDefinitions(), [](auto& row) {
        row.SetGreatWorkSlotType("GREATWORKSLOT_PALACE");
    });
    GameCore::Definition::Building_GreatWork source, museum;
    source.SetGreatWorkSlotType("GREATWORKSLOT_PALACE");
    source.SetNumSlots(3);
    museum.SetGreatWorkSlotType("GREATWORKSLOT_ARTIFACT");
    museum.SetNumSlots(3);
    museum.SetIsThemingSameEras(true);
    museum.SetThemingYieldMultiplier(100);
    museum.SetThemingTourismMultiplier(100);
    defs.append(GetBuildingDefinitions()).m_GreatWorkCollection.push_back(&source);
    defs.append(GetBuildingDefinitions()).m_GreatWorkCollection.push_back(&museum);

    relics::Rules rules;
    rules.definitions.push_back({0, -1, {}, {}, 0});
    rules.buildings.resize(2);
    rules.buildings[0].rows.push_back({1, 3});
    rules.buildings[1].rows.push_back({0, 3, 100, 100, false, true, false, true});
    relics::Culture collection{f.gameplay, rules};
    for (int creator : {1, 2, 3, 1}) collection.works.emplace_back(0, creator, "", 0);
    f.culture.works = &collection;
    relics::Buildings live{f.record.identity, f.record.buildings};
    f.buildings.great_works = &live;
    live.works = {{0, {{1, 0}, {1, 1}, {1, -1}}}, {1, {{0, -1}, {0, -1}, {0, -1}}}};

    struct Effects final : ops::Effects {
        void ReportOperation(int, Hash) override {}
        void UpdateEndTurnBlockingState(int) override {}
    } effects;
    GameCore::Player::Operations::Manager registry;
    ops::Manager operations{registry, effects, 0, true, true, false, false};
    Messages::Manager messages;
    messages.Initialize();
    messages.BindPlayerOperations([&](int owner) { return owner == 0 ? &operations : nullptr; });
    f.game.messages = &messages;
    ops::WorkCity city{
        [&](int building, int index) { return live.GetGreatWorkInSlot(building, index); },
        [&](int index) { return Simulation::SpyOperations::RemoveGreatWork(live, index, collection); },
        [&](int index, int building, int pos) { live.AddGreatWorkToSlot(index, building, pos, collection); }};
    std::vector<int> moves;
    ops::Works binding{
        [&](int owner, Hash id) { return owner == 0 && id == first ? &city : nullptr; },
        [&](int index) { return collection.works.at(index).type; },
        [](auto&, int) {}, [](auto&, int) {},
        [&](auto&, auto&, int index, int) { moves.push_back(index); }};
    operations.works = &binding;
    CultureAi_GreatWorks job;
    job.Initialize(&player);
    job.Execute(0);
    const auto& values = job.workingGreatWorkValues();
    check(job.requests().empty() && values.size() == 4 && values[0] == FixedPoint{10} &&
          values[1] == FixedPoint{10} && values[2] == FixedPoint{20} && values[3] == FixedPoint{5},
          "invalid slot pairs lose, two unthemed artifacts double a new origin and halve a repeat");
    auto valid = std::make_unique<GameCore::Definition::GreatWork_ValidSubType>();
    valid->SetObjectReference(&artifact);
    valid->SetSlotReference(&slot);
    const_cast<GameCore::Definition::GreatWork_ValidSubTypeCollection&>(
        GetGreatWork_ValidSubTypeDefinitions()).push_back(std::move(valid));
    live.works[0].slots[2].work = 2;
    job.ResetTurn();
    job.Execute(1);
    check(job.requests().size() == 3 && live.GetGreatWorkInSlot(0, 0) == 0 && values[2] == FixedPoint{10},
          "themed triple reserves three slots while live valuation still sees the palace");
    for (unsigned i = 0; i < 3; ++i) {
        const auto& request = job.requests()[i];
        const auto& args = request.GetParameters();
        check(request.type == ops::Operation::move_great_work && std::get<Hash>(args.at(ops::Key::slot)) == 2 - i &&
              std::get<Hash>(args.at(ops::Key::great_work)) == i, "plan consumes empty slots in reverse order");
    }
    operations.strategic_commands = false;
    job.ExecuteRequests();
    check(job.requests().empty() && moves.empty() && live.GetGreatWorkInSlot(0, 2) == 2,
          "strategic command rejection leaves the collection in place");
    operations.strategic_commands = true;
    job.ResetTurn();
    job.Execute(2);
    job.DoTurnActivate();
    job.ExecuteRequests();
    check(moves == std::vector<int>{0, 1, 2} && live.GetGreatWorkInSlot(1, 2) == 0 &&
          live.GetGreatWorkInSlot(1, 0) == 2 && live.IsBuildingThemedCorrectly(1, collection),
          "registered operations move the three artifacts into a themed museum in request order");
    job.ResetTurn();
    job.Execute(3);
    check(job.requests().empty() && job.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}) == FixedPoint{10} &&
          values[0] == FixedPoint{20} && values[3] == FixedPoint{5} && !f.gameplay.calls,
          "themed values wait for activation and themed works no longer contribute to unthemed counts");
    job.DoTurnActivate();
    check(job.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}) == FixedPoint{20}, "publish themed value");

    // Two triples tie. The earlier combination retains work 0 and displaces work 3.
    live.works = {{0, {{1, -1}, {1, 2}, {1, -1}}}, {1, {{0, 0}, {0, 1}, {0, 3}}}};
    moves.clear();
    job.ResetTurn();
    job.Execute(0);
    check(job.requests().size() == 1 && live.GetGreatWorkInSlot(1, 2) == 3 &&
          std::get<Hash>(job.requests()[0].GetParameters().at(ops::Key::slot)) == 2,
          "full museum reserves the first displaced work without mutating slots");
    job.ExecuteRequests();
    check(moves == std::vector<int>{3, 2} && live.GetGreatWorkInSlot(0, 1) == 3 &&
          live.GetGreatWorkInSlot(1, 2) == 2, "swap reports the displaced artifact first");

    auto& portrait = defs.append(GetGreatWorkObjectTypeDefinitions(), [](auto& row) {
        row.SetGreatWorkObjectType("GREATWORKOBJECT_PORTRAIT");
    });
    for (int i = 0; i < 3; ++i) {
        auto& painting = defs.append(GetGreatWorkDefinitions());
        painting.SetGreatWorkObjectReference(&portrait);
        painting.SetGreatPersonReference(&defs.append(GetGreatPersonIndividualDefinitions()));
        painting.SetTourism(4);
    }
    for (unsigned i = 0; i < collection.works.size(); ++i) collection.works[i].type = 1 + i % 3;
    live.works = {{0, {{1, 0}, {1, 1}, {1, -1}}}};
    job.ResetTurn();
    job.Execute(4);
    check(job.requests().empty() && values[0] == FixedPoint{8} && values[2] == FixedPoint{16} &&
          values[3] == FixedPoint{4} && !f.gameplay.calls, "foreign portraits compare creator counts within the object type");
}

void culturePoliciesAndGreatWorks() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::CivicTypes;
    using GameCore::FixedPoint;
    using GameCore::PolicyTypes;
    namespace ops = Simulation::PlayerOperations;

    Fixture f;
    UnitDefinitions definitions(f.game);
    MinorCityCenter city(f);
    auto& global = definitions.catalog.global_ai;
    global.m_defaultAiDiscount = 0;
    global.m_eState = InitializationState::INITIALIZED;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    definitions.addWeight("PSEUDOYIELD_CIVIC", 3);
    definitions.addWeight("PSEUDOYIELD_DIPLOMATIC_FAVOR", 1);
    definitions.addWeight("PSEUDOYIELD_GOLDENAGE_POINT", 1);

    for (int cost : {4, 6}) {
        auto& row = definitions.append(GetCivicDefinitions(), [cost](auto& entry) {
            entry.SetCivicType(("CIVIC_POL_" + std::to_string(cost)).c_str());
        });
        row.SetCost(cost);
        row.SetEraReference(1);
        f.culture.definitions.push_back(row);
        f.culture.nodes.emplace_back(CivicTypes{static_cast<int>(row.GetCollectionIndex())}, true, -1);
    }
    for (int chronology : {0, 3, 5}) definitions.append(GetEraDefinitions()).SetChronologyIndex(chronology);

    auto& milSlot = definitions.append(GetGovernmentSlotDefinitions(), [](auto& row) {
        row.SetGovernmentSlotType("SLOT_MILITARY");
    });
    auto& wildSlot = definitions.append(GetGovernmentSlotDefinitions(), [](auto& row) {
        row.SetGovernmentSlotType("SLOT_WILDCARD");
        row.SetIsAllowsAnyPolicy(true);
    });
    definitions.append(GetGovernmentSlotDefinitions(), [](auto& row) {
        row.SetGovernmentSlotType("SLOT_DIPLOMATIC");
    });
    f.policies.allows_any = {false, true, false};

    GameCore::Definition::Government_SlotCount oneMil;
    oneMil.SetNumSlots(1);
    oneMil.SetSlotReference(&milSlot);
    GameCore::Definition::Government_SlotCount twoMil;
    twoMil.SetNumSlots(2);
    twoMil.SetSlotReference(&milSlot);
    GameCore::Definition::Government_SlotCount oneWild;
    oneWild.SetNumSlots(1);
    oneWild.SetSlotReference(&wildSlot);

    auto addGov = [&](const char* name, std::initializer_list<GameCore::Definition::Government_SlotCount*> defSlots,
                      std::vector<Policies::SlotCount> ruleSlots, int civic) {
        auto& row = definitions.append(GetGovernmentDefinitions(), [name](auto& entry) {
            entry.SetGovernmentType(name);
        });
        for (auto* s : defSlots) row.slots.push_back(s);
        Policies::Government g;
        g.slots = std::move(ruleSlots);
        g.civic = civic;
        f.policies.governments.push_back(std::move(g));
    };
    // Gov 0: 1 military slot; Gov 1 & Gov 2: 2 military + 1 wildcard (tied); Gov 3: requires civic 1 (locked).
    addGov("GOV_ONE", {&oneMil}, {{0, 1}}, -1);
    addGov("GOV_TWO_A", {&twoMil, &oneWild}, {{0, 2}, {1, 1}}, -1);
    addGov("GOV_TWO_B", {&twoMil, &oneWild}, {{0, 2}, {1, 1}}, -1);
    addGov("GOV_LOCKED", {&twoMil, &oneWild}, {{0, 2}, {1, 1}}, 1);

    auto addPolicy = [&](const char* name, int slot, int civic, bool dark = false, bool golden = false) {
        auto& card = definitions.append(GetPolicyDefinitions(), [name](auto& row) {
            row.SetPolicyType(name);
        });
        card.SetSlotReference(GetGovernmentSlotDefinitions().At(slot));
        if (civic >= 0) card.SetPrereqCivicReference(GetCivicDefinitions().At(civic));
        Policies::Policy p;
        p.type = slot;
        p.civic = civic;
        p.dark = dark;
        p.golden = golden;
        f.policies.policies.push_back(std::move(p));
        if (dark || golden) {
            auto& xp1 = definitions.append(GetPolicy_XP1Definitions(), [name](auto& row) {
                row.SetPolicyType(name);
            });
            xp1.SetMinimumGameEraReference(GetEraDefinitions().At(0));
            xp1.SetMaximumGameEraReference(GetEraDefinitions().At(2));
            xp1.SetIsRequiresDarkAge(dark);
            xp1.SetIsRequiresGoldenAge(golden);
        }
    };
    // 0: mil, score 0 (unlocked)
    addPolicy("POL_MIL_ZERO", 0, 0);
    // 1: mil, dark (+250)
    addPolicy("POL_MIL_DARK_A", 0, -1, true, false);
    // 2: mil, dark (+250, tied with 1)
    addPolicy("POL_MIL_DARK_B", 0, -1, true, false);
    // 3: dip, golden (+250, only legal in wildcard or dip)
    addPolicy("POL_DIP_GOLD", 2, 0, false, true);
    // 4: mil, locked behind civic 1 (score -1)
    addPolicy("POL_MIL_LOCKED", 0, 1);
    // Policy 1 is obsoleted once Policy 4 is unlocked (civic 1 acquired).
    f.policies.obsolete.push_back({1, 4});

    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.game_era = 1;
    player.ever_alive = false;
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    f.game.SetCurrentGameTurn(5);

    auto& units = f.roster.grants;
    GameCore::Player::Techs techs{f.techs};
    GameCore::Player::Culture civics{f.culture};
    techs.Initialize(f.techs, player);
    civics.Initialize(player, f.culture, units.policies, f.policies);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, techs, units.treasury, f.culture, civics, influence, stock};
    Policies::Context policyContext{f.policies, f.culture, civics, f.techs, techs};
    policyContext.dark = true;
    policyContext.golden = true;
    upkeep.culture_turn.context = &policyContext;
    upkeep.culture_turn.policies = &units.policies;
    f.roster.manager.upkeep = &upkeep;

    GameCore::Game::GreatPeople people;
    Score::Eras eraScores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, eraScores};
    eras.dark = {true};
    eras.golden = {true};
    GameCore::Player::Eras personal{eras, 0};
    f.roster.manager.player_eras = &personal;

    player.ai_control = &f.control;
    f.control.timing = &definitions.catalog;
    f.culture.current_era = 1;
    policyContext.start_era = 0;
    // Synthetic combined age flags exercise both bonus paths in a single slot pass.
    civics.acquired[0] = true;
    // 1. CultureAi_GreatWorks special members (0x203de40, 0x2046d00, 0x2053f40) & ExecuteRequests (0x2054060).
    {
        CultureAi_GreatWorks gw;
        gw.Initialize(&player);
        const AutoVariableString text = gw.toString();
        check(text.empty() && text.capacity() >= 0x40, "CultureAi_GreatWorks::toString reserves 64 bytes");

        gw.workingGreatWorkValues().push_back(FixedPoint{7});
        gw.DoTurnActivate();
        GameCore::Player::Operations::Request req0, reqReject, req2;
        req0.type = ops::Operation::move_great_work;
        req0.EditParameters().set({ops::Key::great_work, Hash{10}});
        reqReject.type = ops::Operation::move_great_work;
        reqReject.EditParameters().set({ops::Key::great_work, Hash{99}});
        req2.type = ops::Operation::move_great_work;
        req2.EditParameters().set({ops::Key::great_work, Hash{20}});
        gw.requests().push_back(req0);
        gw.requests().push_back(reqReject);
        gw.requests().push_back(req2);

        CultureAi_GreatWorks copied;
        copied = gw;
        check(copied.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}) == FixedPoint{7} &&
              copied.requests().size() == 3 &&
              std::get<Hash>(copied.requests()[2].GetParameters().at(ops::Key::great_work)) == 20u,
              "CultureAi_GreatWorks copy assignment copies values and requests");
        gw.workingGreatWorkValues()[0] = FixedPoint{42};
        check(copied.workingGreatWorkValues()[0] == FixedPoint{7},
              "CultureAi_GreatWorks copy assignment keeps independent storage");

        CultureAi_GreatWorks moved;
        moved = std::move(copied);
        check(moved.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}) == FixedPoint{7} &&
              moved.requests().size() == 3,
              "CultureAi_GreatWorks move assignment transfers values and requests");

        // Missing messages manager still clears requests safely.
        f.game.messages = nullptr;
        gw.ExecuteRequests();
        check(gw.requests().empty(), "ExecuteRequests clears requests even without bound operations");

        struct MoveHandler final : GameCore::Player::Operations::BaseHandler {
            std::vector<Hash>& log;
            explicit MoveHandler(std::vector<Hash>& out)
                : BaseHandler(ops::Operation::move_great_work), log(out) {}
            bool CanStart(bool, ops::Parameters*) const override {
                return parameters.contains(ops::Key::great_work) &&
                       std::get<Hash>(parameters.at(ops::Key::great_work)) != 99u;
            }
            void Start() override {
                log.push_back(std::get<Hash>(parameters.at(ops::Key::great_work)));
            }
        };
        struct OpEffects final : ops::Effects {
            int reported = 0;
            void ReportOperation(int, Hash) override { ++reported; }
            void UpdateEndTurnBlockingState(int) override {}
        } opEffects;
        std::vector<Hash> executed;
        GameCore::Player::Operations::Manager registry;
        registry.RegisterHandler(ops::Operation::move_great_work,
            [&] { return std::make_unique<MoveHandler>(executed); });
        ops::Manager opManager{registry, opEffects, 0, true, true, false, false};
        Messages::Manager messages;
        messages.Initialize();
        messages.BindPlayerOperations([&](int owner) { return owner == 0 ? &opManager : nullptr; });
        f.game.messages = &messages;

        opManager.strategic_commands = false;
        gw.requests().push_back(req0);
        gw.ExecuteRequests();
        check(executed.empty() && opEffects.reported == 0 && gw.requests().empty(),
              "ExecuteRequests checks strategic commands before registered handler dispatch");
        opManager.strategic_commands = true;
        moved.ExecuteRequests();
        check(executed == std::vector<Hash>{10u, 20u} && opEffects.reported == 2 && moved.requests().empty(),
              "ExecuteRequests runs startable requests in order, skips rejected ones, and clears queue");

        // Wire through DoTurnActivate: human skips ExecuteRequests, non-human executes it.
        CultureAi gwCulture;
        player.culture_ai = &gwCulture;
        f.config.slots[0].level = init::major;
        f.config.slots[0].status = 3; // human
        gwCulture.Initialize(&player);
        gwCulture.greatWorkManager().requests().push_back(req0);
        gwCulture.DoTurnActivate(Control::ControlPriority{2}, true);
        check(gwCulture.greatWorkManager().requests().size() == 1 && executed.size() == 2,
              "human DoTurnActivate does not execute queued Great Work requests");
        f.config.slots[0].status = 1; // AI major
        gwCulture.DoTurnActivate(Control::ControlPriority{2}, true);
        check(gwCulture.greatWorkManager().requests().empty() && executed == std::vector<Hash>{10u, 20u, 10u},
              "non-human DoTurnActivate executes and clears queued Great Work requests");
        gwCulture.Uninitialize();
        player.culture_ai = nullptr;
        f.game.messages = nullptr;
    }

    // 2. CultureAi::PurchaseAndSlotPolicies (0x20300c0, lambda 0x2031980) & DoTurnActivate / InitializeLists wiring.
    CultureAi culture;
    player.culture_ai = &culture;
    auto& slotCfg = f.config.slots[0];

    // Verify InitializeLists subscribes government_policy_slots_changed and civic_completed (0x2032e00) for NPCs.
    slotCfg.level = Religion::minor_level;
    slotCfg.status = 1;
    culture.Initialize(&player);
    check(player.player_signals && !player.GetSignals().government_policy_slots_changed.Empty() &&
          !player.GetSignals().civic_completed.Empty(),
          "InitializeLists subscribes government_policy_slots_changed and civic_completed");
    // Minor player: PurchaseAndSlotPolicies exits early without changing policies or deferring.
    player.GetSignals().government_policy_slots_changed.Emit(-1);
    check(!ImprovementTimingTest::MustChangePolicies(culture) && units.policies.current == -1,
          "non-major skips PurchaseAndSlotPolicies via government_policy_slots_changed");
    culture.Uninitialize();
    check(player.GetSignals().government_policy_slots_changed.Empty(),
          "Uninitialize unsubscribes government_policy_slots_changed");

    // Non-human major tests.
    slotCfg.level = init::major;
    slotCfg.status = 1;
    culture.Initialize(&player);

    // Human major rejected cleanly.
    slotCfg.status = 3;
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{0});
    check(!ImprovementTimingTest::MustChangePolicies(culture) && units.policies.current == -1,
          "human major skips PurchaseAndSlotPolicies");
    slotCfg.status = 1;

    // Unanalyzed policies (all -1) with completedCivic != -1 defer via m_mustChangePolicies (0x2031980).
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{0});
    check(ImprovementTimingTest::MustChangePolicies(culture) && units.policies.current == -1,
          "unanalyzed policy rows defer and set m_mustChangePolicies");

    // Human DoTurnActivate clears m_mustChangePolicies without enacting government/policies.
    slotCfg.status = 3;
    culture.DoTurnActivate(Control::ControlPriority{2}, true);
    check(!ImprovementTimingTest::MustChangePolicies(culture) && units.policies.current == -1,
          "human DoTurnActivate clears m_mustChangePolicies without purchasing");
    slotCfg.status = 1;

    // Empty policy analyzer vector also defers when completedCivic != -1.
    ImprovementTimingTest::ClearPolicyAnalyzers(culture);
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{0});
    check(ImprovementTimingTest::MustChangePolicies(culture),
          "empty policy analyzer list defers when completedCivic != -1");

    // Re-initialize and evaluate policy rows, then verify deferred DoTurnActivate enacts best government & policies.
    culture.Uninitialize();
    culture.Initialize(&player);
    ImprovementTimingTest::RunPolicyAnalyzers(culture);
    check(culture.GetValueOfPolicy(PolicyTypes{0}) == FixedPoint{0} &&
          culture.GetValueOfPolicy(PolicyTypes{1}) == FixedPoint{250} &&
          culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{250} &&
          culture.GetValueOfPolicy(PolicyTypes{3}) == FixedPoint{250} &&
          culture.GetValueOfPolicy(PolicyTypes{4}) == FixedPoint{-1},
          "policy analyzer scores prepared for slotting checks");

    // Wire SlotsBuilt re-entrancy observer to ensure m_changingGovernment blocks nested calls.
    int reentrantTriggers = 0;
    int govChanges = 0;
    upkeep.culture_turn.policy_signal = [&](const Policies::PlayerPolicies&, Policies::Signal sig, int) {
        if (sig == Policies::Signal::SlotsBuilt) {
            ++reentrantTriggers;
            check(ImprovementTimingTest::ChangingGovernment(culture),
                  "m_changingGovernment is true while government slots are built");
            ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{-1});
        } else if (sig == Policies::Signal::GovernmentAdded) {
            ++govChanges;
        }
    };

    // Defer then trigger via DoTurnActivate: first activation populates BestPolicyValue and runs PurchaseAndSlotPolicies(-1).
    ImprovementTimingTest::SetMustChangePolicies(culture, true);
    culture.DoTurnActivate(Control::ControlPriority{2}, true);
    check(!ImprovementTimingTest::MustChangePolicies(culture) &&
          !ImprovementTimingTest::ChangingGovernment(culture) &&
          reentrantTriggers == 1 && govChanges == 1,
          "deferred DoTurnActivate enacts government once with re-entrancy guard");
    // Gov 1 (GOV_TWO_A) beats Gov 0 (1 slot) and ties Gov 2 (GOV_TWO_B), keeping earlier index 1; Gov 3 is locked.
    check(units.policies.current == 1 && units.policies.GetNumPolicySlots() == 3,
          "strict tie-breaking selects Gov 1 over tied Gov 2 and locked Gov 3");
    // Slot 0 (mil): Policy 1 (+250 beats tied Policy 2 by definition order).
    // Slot 1 (mil): Policy 2 (+250; Policy 1 already active).
    // Slot 2 (wild): Policy 3 (+250 dip card fits wildcard).
    check(units.policies.GetSlotPolicy(0) == 1 &&
          units.policies.GetSlotPolicy(1) == 2 &&
          units.policies.GetSlotPolicy(2) == 3 &&
          units.policies.PolicyChangeMade(5),
          "policies slotted in descending value with earlier-index tie-breaking and wildcard support");

    // Re-running PurchaseAndSlotPolicies with unchanged state performs no redundant government or policy changes.
    units.policies.SetPolicyChangeMade(false, 5);
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{0});
    check(govChanges == 1 && !units.policies.PolicyChangeMade(5) &&
          units.policies.GetSlotPolicy(0) == 1 &&
          units.policies.GetSlotPolicy(1) == 2 &&
          units.policies.GetSlotPolicy(2) == 3,
          "unchanged government and tied current policies do not reissue commands");

    // Obsolete current policy in slot 0 is replaced even by a lower-valued non-obsolete policy (value 0 > -1),
    // while locked/ineligible policy 4 (-1) is never slotted even into an empty slot.
    civics.acquired[1] = true; // Unlock Policy 4 without firing completion handlers.
    // Policy 4 is still scored -1 in m_policyAnalyzers until re-analyzed; Policy 0 has score 0 > -1.
    units.policies.SetPolicyChangeMade(false, 5);
    f.game.SetCurrentGameTurn(6);
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{-1});
    check(units.policies.GetSlotPolicy(0) == 0 &&
          units.policies.GetSlotPolicy(1) == 2 &&
          units.policies.GetSlotPolicy(2) == 3 &&
          units.policies.PolicyChangeMade(6),
          "obsolete policy in slot 0 replaced by zero-valued legal card (0 > -1), not -1 card");

    // If an empty slot only has -1 candidates available, it stays empty and does not set PolicyChangeMade.
    units.policies.ClearPolicySlot(0);
    units.policies.SetPolicyActive(0, true); // block Policy 0 so only Policy 4 (-1) remains for mil slot
    units.policies.SetPolicyChangeMade(false, 6);
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{-1});
    check(units.policies.GetSlotPolicy(0) == -1 && !units.policies.PolicyChangeMade(6),
          "empty slot rejects candidate with value -1 (strict > -1)");
    units.policies.SetPolicyActive(0, false);

    // Zero-valued max policy does not defer when completedCivic != -1 (0 < 0 is false).
    eras.dark[0] = false;
    eras.golden[0] = false;
    policyContext.dark = false;
    policyContext.golden = false;
    ImprovementTimingTest::RunPolicyAnalyzers(culture);
    check(culture.GetValueOfPolicy(PolicyTypes{0}) == FixedPoint{0} &&
          culture.GetValueOfPolicy(PolicyTypes{1}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{2}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{3}) == FixedPoint{-1} &&
          culture.GetValueOfPolicy(PolicyTypes{4}) == FixedPoint{0},
          "non-age policies score 0 while expired dark/golden policies score -1");
    ImprovementTimingTest::PurchasePolicies(culture, CivicTypes{0});
    check(!ImprovementTimingTest::MustChangePolicies(culture) &&
          units.policies.GetSlotPolicy(0) == 0,
          "max policy score of 0 does not defer on civic completion and fills empty slot");

    culture.Uninitialize();
    player.culture_ai = nullptr;
    check(!f.gameplay.calls, "policy and Great Work dispatch consume no gameplay RNG");
    f.control.timing = nullptr;
    player.ai_control = nullptr;
    f.roster.manager.upkeep = nullptr;
    f.roster.manager.player_eras = nullptr;
}

void treeJobs() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    Fixture f;
    UnitDefinitions definitions{f.game};
    definitions.addWeight("PSEUDOYIELD_TECHNOLOGY", 2);
    definitions.addWeight("PSEUDOYIELD_CIVIC", 3);
    definitions.addWeight("PSEUDOYIELD_GOLDENAGE_POINT", 1);
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    auto& units = f.roster.grants;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    f.costs.build_units = {0};
    scores(f.ai().unitValues(), {60 * 256});
    PlayerBuildingProduction buildings;
    buildings.build_buildings = {0};
    owner.EditCities()->production = &buildings;
    auto& unit = definitions.append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_WARRIOR"); });
    auto& building = definitions.append(GetBuildingDefinitions());
    auto& govt = definitions.append(GetGovernmentDefinitions());
    auto& policy = definitions.append(GetPolicyDefinitions());
    policy.SetSlotReference(&definitions.append(GetGovernmentSlotDefinitions()));
    for (int i = 0; i < 6; ++i) {
        auto& tech = definitions.append(GetTechnologyDefinitions(), [i](auto& row) {
            row.SetTechnologyType(("TECH_TEST_" + std::to_string(i)).c_str());
        });
        auto& civic = definitions.append(GetCivicDefinitions());
        tech.SetCost(4);
        civic.SetCost(4);
        tech.SetEraReference(i == 5 ? 2 : 1);
        civic.SetEraReference(i == 5 ? 2 : 1);
        tech.SetIsRepeatable(i == 5);
        civic.SetIsRepeatable(i == 5);
        if (i == 0) {
            GameCore::Definition::GovernmentReferenceCollection governments;
            governments.push_back(&govt);
            civic.SetGovernmentCollection(std::move(governments));
        } else if (i == 1) {
            unit.SetPrereqTechReference(&tech);
            building.SetPrereqTechReference(&tech);
            GameCore::Definition::UnitReferenceCollection unlocked;
            unlocked.push_back(&unit);
            tech.SetUnitCollection(GameCore::Definition::UnitReferenceCollection{unlocked});
            civic.SetUnitCollection(std::move(unlocked));
            GameCore::Definition::BuildingReferenceCollection unlockedBuildings;
            unlockedBuildings.push_back(&building);
            tech.SetBuildingCollectionReference(std::move(unlockedBuildings));
        } else if (i == 3) {
            GameCore::Definition::PolicyReferenceCollection policies;
            policies.push_back(&policy);
            civic.SetPolicyCollection(std::move(policies));
        } else if (i == 5) {
            tech.SetEmbarkUnitReference(&unit);
            tech.SetIsEmbarkAll(true);
        }
        f.techs.definitions.push_back(tech);
        f.culture.definitions.push_back(civic);
        f.techs.iteration.push_back(static_cast<GameCore::TechTypes>(i));
        f.techs.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        f.culture.nodes.emplace_back(GameCore::CivicTypes{i}, true, -1);
    }
    f.techs.nodes[0].m_vPrereqs = {GameCore::TechTypes{1}, GameCore::TechTypes{2}, GameCore::TechTypes{1}, GameCore::TechTypes{3}};
    f.culture.nodes[0].m_vPrereqs = {GameCore::CivicTypes{1}, GameCore::CivicTypes{2}, GameCore::CivicTypes{1}, GameCore::CivicTypes{3}};
    for (int i : {1, 2}) {
        f.techs.nodes[i].m_vPrereqs = {GameCore::TechTypes{4}};
        f.culture.nodes[i].m_vPrereqs = {GameCore::CivicTypes{4}};
    }
    GameCore::Player::Techs techs{f.techs};
    GameCore::Player::Culture civics{f.culture};
    for (int i : {3, 5}) {
        techs.acquired[i] = civics.acquired[i] = true;
        techs.boost_triggered[i] = civics.boost_triggered[i] = true;
    }
    techs.queue = civics.queue = {4};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, techs, units.treasury, f.culture, civics, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    upkeep.science.beliefs_q8 = 2 * 256;
    owner.game = &f.game;
    owner.game_era = 2;
    owner.ever_alive = false;
    GameCore::Game::GreatPeople people;
    Score::Eras eraScores;
    eraScores.current.resize(1);
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, eraScores};
    eras.ChangePlayerEraScorePerCurrentTech(0, 2);
    eras.ChangePlayerEraScorePerCurrentCivic(0, 6);
    GameCore::Player::Eras personal{eras, 0};
    f.roster.manager.player_eras = &personal;
    definitions.catalog.global_ai.m_defaultAiDiscount = 0;
    ImprovementTimingTest::treeJobs(owner, f.techs, f.culture, definitions.catalog.global_ai, upkeep);
    check(techs.queue == std::vector<int>{4} && civics.queue == std::vector<int>{4} && !f.gameplay.calls,
          "tree jobs leave external queues and gameplay RNG untouched");

    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    auto& global = definitions.catalog.global_ai;
    global.m_valueHorizons[1] = 21;
    for (auto& node : f.techs.nodes) node.m_vPrereqs.clear();
    techs.Initialize(f.techs, owner);
    techs.acquired[3] = true;
    techs.boost_triggered[2] = true;
    techs.queue = {4};
    f.turns.players[0].valid = true;
    Control::Manager scheduler;
    scheduler.initialized = true;
    scheduler.player = 0;
    owner.ai_control = &scheduler;
    f.roster.manager.ai_control = &scheduler;
    auto& budget = owner.GetEconomicAI();
    budget.bindSavings({0, 1, 0, 0}, GameCore::YieldTypes{2}, people);
    upkeep.gold.beliefs_q8 = 7 * 256;
    definitions.append(GetRoute_XP2Definitions()).SetPrereqTechReference(GetTechnologyDefinitions().At(1));
    definitions.append(GetRoute_XP2Definitions()).SetPrereqTechReference(GetTechnologyDefinitions().At(1));
    definitions.append(GetRoute_XP2Definitions()).SetPrereqTechReference(GetTechnologyDefinitions().At(0));
    definitions.append(GetRoute_XP2Definitions());
    const auto previousReceivers = owner.GetSignals().received_new_contract.GetSubscriptionCount();
    GameCore::AI::Research science;
    owner.research_ai = &science;
    owner.InitializeAiSystems();
    check(!science.IsInitialized() && !budget.IsInitialized(), "research and savings wait for global AI initialization");
    global.m_eState = InitializationState::INITIALIZED;
    owner.InitializeAiSystems();
    owner.InitializeAiSystems();
    auto& signals = owner.GetSignals();
    check(science.IsInitialized() && science.GetOwner() == GameCore::PlayerTypes{0} &&
          scheduler.owner == &owner && budget.IsInitialized() && signals.off_turn_processing.GetSubscriptionCount() == 3 &&
          !science.HasAnalyzedTechTree() && science.HasTech(GameCore::TechTypes{3}) &&
          science.HasTechBoostFor(GameCore::TechTypes{2}), "research binds one owner and its live technology state");
    scheduler.BeginTurn();
    check(scheduler.HasOutOfTurnProcessing() && !science.HasAnalyzedTechTree(), "start resets the analyzer");
    scheduler.DoTurn(false, f.gameplay);
    check(scheduler.HasOutOfTurnProcessing() && !science.HasAnalyzedTechTree() &&
          budget.incomeBreakdown()[1] == 7 && budget.balance() == 0,
          "economic analysis consumes the first inactive pass before research");
    scheduler.DoTurn(false, f.gameplay);
    check(scheduler.HasOutOfTurnProcessing() && science.HasAnalyzedTechTree() && !global.AreJobsRunning() &&
          science.TechValue(GameCore::TechTypes{5}) == FixedPointT<8>{190} && !f.gameplay.calls,
          "inactive pass joins the populated tech job without making a choice");
    scheduler.DoTurn(false, f.gameplay);
    check(!scheduler.HasOutOfTurnProcessing() && techs.queue == std::vector<int>{4},
          "a third inactive poll is idle");
    science.EditFavoredTechs().assign(6, false);
    science.AddFavoredTech(GameCore::TechTypes{5}, true);
    science.AddFavoredTech(GameCore::TechTypes{5}, true);
    science.DoTurnActivate(Control::ControlPriority{2}, true);
    scheduler.DoTurnActivate(false, f.gameplay);
    check(budget.balance() == 0 && science.TechValue(GameCore::TechTypes{5}) == FixedPointT<8>{190} &&
          !signals.needs_unit_efficiency.Dispatch(GameCore::UnitTypes{0}),
          "wrong priority and later activation skip scoring");
    scheduler.DoTurnActivate(true, f.gameplay);
    check(budget.balance() == 600 && budget.savings()[1] == 600 &&
          science.TechValue(GameCore::TechTypes{5}) == FixedPointT<8>{285} && techs.queue == std::vector<int>{4},
          "first activation applies the favored multiplier once and respects the current task bias");
    scheduler.DoTurnDeactivate(true);
    check(signals.needs_unit_efficiency.Dispatch(GameCore::UnitTypes{0}),
          "deactivation publishes durations for researchable units");

    {
        // Use the duration published by Research itself to admit a locked
        // unit into the production estimates for the following military pass.
        for (auto name : {"PSEUDOYIELD_UNIT_EXPLORER", "PSEUDOYIELD_UNIT_NAVAL_COMBAT",
                          "PSEUDOYIELD_UNIT_COMBAT", "PSEUDOYIELD_NUCLEAR_WEAPON",
                          "PSEUDOYIELD_STANDING_ARMY_VALUE"})
            definitions.addWeight(name, 1);
        GameCore::Player::Congress congress;
        auto stats = GameCore::Player::Stats::Construct(units, congress);
        upkeep.stats = &stats;
        Targets targets;
        owner.external_targets = &targets;
        Military military;
        owner.military_ai = &military;
        military.bind(owner);
        military.pseudoYieldPreferences().resize(GetPseudoYieldDefinitions().GetCount());
        auto& production = city.strategy.GetUnitProduction();
        production.Initialize(&owner);
        f.unit_defs[0].technology = 1;
        f.unit_defs[0].hash = unit.GetUnitTypeHash();
        auto* grants = std::exchange(f.game.grants, nullptr);
        for (bool naval : {true, false}) {
            unit.SetDomain(naval ? "DOMAIN_SEA" : "DOMAIN_LAND");
            production.CalculateBestUnits();
            check(production.IsReady() && !production.begin()->CanBuild &&
                  production.begin()->EfficiencyAgainstAllEnemies.raw == 256,
                  "research duration admits the locked unit with neutral efficiency");
            MilitaryOffTurnTest::Analyze(military);
            check(military.GetDesiredTech() == GameCore::TechTypes{naval ? -1 : 1},
                  "military analysis uses active research rules for land units only");
        }
        f.techs.nodes[1].m_vPrereqs = {GameCore::TechTypes{2}};
        MilitaryOffTurnTest::Analyze(military);
        check(military.GetDesiredTech() == GameCore::TechTypes{-1} && !f.gameplay.calls,
              "a missing prerequisite clears the prior choice without a gameplay draw");
        f.techs.nodes[1].m_vPrereqs.clear();
        f.game.grants = grants;
        f.unit_defs[0].technology = -1;
        production.Uninitialize();
        owner.military_ai = nullptr;
        owner.external_targets = nullptr;
        upkeep.stats = nullptr;
    }

    auto& factory = global.GetControlFactory();
    auto raw = factory.CreateContract(Control::ContractType::ResearchTech);
    auto* request = raw.As<Control::TechResearchContract>();
    request->instance = &owner;
    check(!request->Validate(science), "empty contract cannot be received");
    auto handle = request->Initialize(GameCore::TechTypes{1}, 3, 2000, science.GetOwner());
    scheduler.SubmitContract(handle);
    check(handle->GetProgress() == Progress::CP_ACCEPTED && scheduler.FindContract(handle->GetId()) == request &&
          handle->GetPriority() == 3 && handle->GetPresentValue() == FixedPointT<8>{2000},
          "the research listener accepts a shared factory contract");
    {
        // The player owns these three listeners. Only their intervening siblings are delegated.
        owner.ever_alive = true;
        f.game.player_to_index[0] = 0;
        init::PlayerStream codec{f.config};
        GameCore::Player::Bonuses bonuses{owner};
        init::PlayerRecords::Goodies goodies;
        init::PlayerRecords records{*owner.EditFormations(), goodies, bonuses};
        records.economic_definitions = &f.defs;
        using Part = init::PlayerPart;
        auto external = [](Part part, auto&, auto&) {
            return part != Part::economic && part != Part::governors_ai && part != Part::research;
        };
        auto save = [&] {
            std::ostringstream bytes;
            codec.WritePlayer(bytes, owner, records, external);
            return bytes.str();
        };
        auto load = [&](const std::string& bytes) {
            std::istringstream in(bytes);
            codec.ReadPlayer(in, owner, records, external);
            check(in.peek() == EOF, "all participant slots end at the player boundary");
        };
        auto* governors = GameCore::AI::Governors::Find(owner);
        auto encode = [&](const auto& row) {
            std::ostringstream bytes;
            Serialization::OStream out{bytes, f.defs, {}};
            out << row;
            return bytes.str();
        };
        auto reject = [&](auto& row, std::string bytes) {
            std::istringstream input(bytes);
            Serialization::IStream in{input, f.defs, {}};
            try { in >> row; }
            catch (const std::runtime_error&) { return; }
            check(false, "bad participant data must fail");
        };
        {
            using Simulation::MessageStream::Write;
            auto roundtrip = [&](auto& row, const std::string& bytes) {
                for (int i = 0; i < 2; ++i) {
                    std::istringstream source(bytes);
                    Serialization::IStream input{source, f.defs, {}};
                    input >> row;
                    check(source.peek() == EOF && encode(row) == bytes, "replace ordered child vectors on reload");
                }
            };
            BoostManager boosts;
            std::ostringstream managed;
            for (int word : {1, 0, 3, 2, 0x20001, -997, 0x10000, 144}) Write(managed, word);
            roundtrip(boosts, managed.str());
            check(boosts.boundTo(owner), "boost manager retains the live player");
            GovernorAnalysis row;
            std::ostringstream cities;
            for (int word : {4, 0, -1, 1}) Write(cities, word);
            Write(cities, GameCore::Player::CityID{PlayerTypes{0}, first});
            Write(cities, 1u);
            Write(cities, -257);
            roundtrip(row, cities.str());
        }
        const auto handles = request->m_numHandles;
        const auto saved = save();
        const auto economicBytes = encode(budget), governorBytes = encode(*governors), researchBytes = encode(science);
        check(saved.find(economicBytes + governorBytes) < saved.find(researchBytes) &&
              saved.find(researchBytes) != std::string::npos, "participant order before and after strategic records");
        std::string foreign = economicBytes;
        foreign[4] = 64;
        reject(budget, foreign);
        reject(budget, economicBytes.substr(0, economicBytes.size() - 1));
        reject(*governors, governorBytes.substr(0, governorBytes.size() - 1));
        reject(science, researchBytes.substr(0, researchBytes.size() - 1));
        check(!budget.IsInitialized() && !science.IsInitialized() && !governors->boundTo(owner) &&
              !signals.off_turn_processing.GetSubscriptionCount(), "failed reads disconnect incomplete receivers");
        for (int i = 0; i < 2; ++i) {
            load(saved);
            check(budget.balance() == 600 && budget.savings()[1] == 600 && governors->boundTo(owner) &&
                  science.HasAnalyzedTechTree() && science.IsFavoredTech(GameCore::TechTypes{5}) &&
                  signals.needs_unit_efficiency.Dispatch(GameCore::UnitTypes{0}) &&
                  signals.off_turn_processing.GetSubscriptionCount() == 3 &&
                  request->m_numHandles == handles - 1 && !f.gameplay.calls && !f.map_random.calls,
                  "live savings and research restore once with a deferred contract");
            owner.InitializePostLoad();
            check(request->m_numHandles == handles && save() == saved, "postload resolves research and preserves player bytes");
            budget.Spend(3, GameCore::AI::Economic::SAVINGS_TYPE::PURCHASE_SAVING);
            check(budget.balance() == 597 && budget.savings()[1] == 597, "loaded savings fund spending");
            if (i == 1) load(saved);
        }
        owner.InitializePostLoad();
        // Return to this fixture’s research-only scheduler before the next unit-production pass.
        scheduler.clearTurns();
        owner.ever_alive = false;
    }
    scheduler.BeginTurn();
    check(!science.HasAnalyzedTechTree(), "next start clears completed analysis");
    scheduler.DoTurnActivate(true, f.gameplay);
    check(science.HasAnalyzedTechTree() && !global.AreJobsRunning() && techs.queue == std::vector<int>{1} &&
          FixedPointT<8>{2000} < science.TechValue(GameCore::TechTypes{1}) && !f.gameplay.calls,
          "activation waits for the new job and a contract overcomes the live queue bias");
    check(request->Update(science) && handle->GetProgress() == Progress::CP_IN_PROGRESS, "queue front activates contract");
    units.unit_manager = nullptr;
    check(budget.tradeManager().bestRoad() == GameCore::RouteTypes{-1} &&
          techs.SetResearchProgress(f.techs, 1, 4 * 256, upkeep.research_effects) &&
          budget.tradeManager().bestRoad() == GameCore::RouteTypes{1} &&
          handle->GetProgress() == Progress::CP_COMPLETED && !request->Validate(science) &&
          techs.queue == std::vector<int>{5} && !f.gameplay.calls,
          "completion updates the contract and chooses the next scored technology before queue cleanup");
    scheduler.BeginTurn();
    scheduler.DoTurnActivate(true, f.gameplay);
    scheduler.DoTurnDeactivate(true);
    check(!signals.needs_unit_efficiency.Dispatch(GameCore::UnitTypes{0}) && !f.gameplay.calls,
          "owned technology loses its unit duration after reevaluation");
    science.Uninitialize();
    science.Uninitialize();
    check(signals.off_turn_processing.GetSubscriptionCount() == 2 && budget.IsInitialized(),
          "research teardown preserves Economic and Governors");
    budget.Uninitialize();
    budget.bindSavings({0, 1, 0, 0}, GameCore::YieldTypes{2}, people);
    check(!science.IsInitialized() && signals.off_turn_processing.GetSubscriptionCount() == 1 &&
          signals.received_new_contract.GetSubscriptionCount() == previousReceivers + 1 && signals.tech_added.Empty(),
          "research teardown removes its own subscriptions once");

    f.config.slots[0].level = init::barbarian;
    GameCore::AI::Research barbarian;
    owner.research_ai = &barbarian;
    techs.Reset(f.techs);
    owner.InitializeAiSystems();
    scheduler.BeginTurn();
    scheduler.DoTurn(false, f.gameplay);
    check(!budget.IsInitialized() && scheduler.HasOutOfTurnProcessing() && !barbarian.HasAnalyzedTechTree() && !global.AreJobsRunning(),
          "barbarian pass acknowledges work but never evaluates rows");
    scheduler.DoTurn(false, f.gameplay);
    check(!scheduler.HasOutOfTurnProcessing(), "barbarian acknowledgement occurs only once");
    barbarian.SetResearchTarget(GameCore::TechTypes{2});
    scheduler.DoTurnActivate(true, f.gameplay);
    check(techs.queue.empty() && !f.gameplay.calls, "unowned standing target suppresses a fallback draw");
    barbarian.SetResearchTarget(GameCore::TechTypes{-1});
    scheduler.DoTurnDeactivate(true);
    check(techs.queue == std::vector<int>{0} && f.gameplay.calls == 1 && f.gameplay.seed == 12345,
          "empty queue at deactivation draws from legal technologies in definition order");
    NpcKnowledge knowledge{f.techs, f.culture, techs, civics};
    knowledge.free_techs = {true};
    GameCore::Barbarian::Manager grants;
    grants.knowledge = &knowledge;
    grants.AcquireTechsAndCivics();
    check(budget.tradeManager().bestRoad() == GameCore::RouteTypes{2} &&
          barbarian.HasTech(GameCore::TechTypes{0}) && techs.queue == std::vector<int>{5} &&
          f.gameplay.calls == 2 && f.gameplay.seed == 3554416254u && !f.map_random.calls,
          "barbarian free grant dispatches completion and replaces the queue with one gameplay draw");
    grants.AcquireTechsAndCivics();
    check(f.gameplay.calls == 2, "already acquired free tech produces no completion");
    const auto status = f.config.slots[0].status;
    f.config.slots[0].status = 3;
    techs.queue.clear();
    scheduler.DoTurnActivate(true, f.gameplay);
    scheduler.DoTurnDeactivate(true);
    check(techs.queue.empty() && f.gameplay.calls == 2, "human handoff suppresses automatic orders");
    f.config.slots[0].status = status;
    barbarian.Uninitialize();

    GameCore::AI::Research external;
    owner.research_ai = &external;
    f.config.slots[0].level = init::major;
    techs.queue = {5};
    owner.InitializeAiSystems();
    scheduler.BeginTurn();
    scheduler.DoTurnActivate(true, f.gameplay);
    check(!budget.IsInitialized() && !external.IsInitialized() && !scheduler.HasOutOfTurnProcessing() &&
          techs.queue == std::vector<int>{5} && f.gameplay.calls == 2, "major orders stay external");
    owner.research_ai = nullptr;
    owner.ai_control = nullptr;
    f.roster.manager.ai_control = &f.control;
    GameCore::Context::Globals::ms_pkParameters = definitions.restore.parameters;
    f.roster.manager.upkeep = nullptr;
    f.roster.manager.player_eras = nullptr;
    owner.EditCities()->production = nullptr;
}

void harvestValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions definitions;
    GameCore::Context::Globals::ms_pkParameters = nullptr;
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    auto& units = f.roster.grants;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    auto& terrain = city.map.GetTerrainBuilder();
    f.cities.terrain_builder = &terrain;
    const auto* site = f.map.GetPlot(13, 8);
    const GameCore::Map::Plot::Instance plot{terrain, *site};
    auto& tile = f.rules.plots.at(site->index);
    tile.feature = tile.resource = 0;
    f.defs.features.resize(1);
    f.defs.resources = {{400, 500, "RESOURCECLASS_BONUS"}};
    f.defs.conditions.push_back(py::Condition{400, true});
    f.plot_player.unlocked = {true};
    auto& feature = definitions.append(GetFeatureDefinitions());
    auto& resource = definitions.append(GetResourceDefinitions());
    const GameCore::FeatureTypes woods{0};
    const GameCore::ResourceTypes crop{0};
    const auto featureValue = [&] { return ValueManager::HarvestFeatureValue(woods, {}, &plot, 2, 12, owner).raw; };
    const auto resourceValue = [&] { return ValueManager::HarvestResourceValue(crop, {}, 2, 12, owner).raw; };
    check(ValueManager::GetBuilderType() == GameCore::UnitTypes{-1} && !featureValue() && !resourceValue(),
          "missing standard builder suppresses both harvest bids");
    auto& builder = definitions.append(GetUnitDefinitions());
    builder.SetUnitType("UNIT_BUILDER");
    builder.SetBuildCharges(3);
    f.costs.entries[0].cost = 31;
    units.extra_build_by_type = {1};
    check(ValueManager::GetBuilderType() == GameCore::UnitTypes{0} && !featureValue() && !resourceValue(),
          "nonremovable feature and empty harvest list do not incur a builder cost");

    auto& improvements = definitions.catalog.global_ai.m_improvementModifiers;
    improvements.emplace_back();
    auto& pseudo = definitions.append(GetPseudoYieldDefinitions());
    pseudo.SetPseudoYieldType("PSEUDOYIELD_IMPROVEMENT");
    pseudo.SetDefaultValue(0.5f);
    auto& improvement = definitions.append(GetImprovementDefinitions());
    GameCore::Definition::Improvement_ValidBuildUnit valid;
    valid.SetUnitReference(&builder);
    valid.SetIsConsumesCharge(true);
    improvement.m_ValidBuildUnits.push_back(&valid);
    const auto bid = [&] {
        return ValueManager::NetValue(GameCore::ImprovementTypes{0}, {}, 2, 12, &plot, f.record).raw;
    };
    check(!bid(), "visible incompatible deposit without harvest rejects the improvement");
    GameCore::Definition::Resource_Harvest food, goldRow;
    food.SetYieldReference(GetYieldDefinitions().At(0));
    food.SetAmount(30);
    goldRow.SetYieldReference(GetYieldDefinitions().At(2));
    goldRow.SetAmount(6);
    resource.harvests = {&food, nullptr, &goldRow};
    GameCore::Definition::Resource_YieldChange recurring;
    recurring.SetYieldReference(GetYieldDefinitions().At(0));
    recurring.SetYieldChange(2);
    resource.changes.emplace_back(std::in_place, recurring);
    check(resourceValue() == 6 * 256 && !bid(), "30 food plus three weighted gold less seven production and twenty lost food");
    check(ValueManager::HarvestResourceValue(crop, 2, 1, 1, owner).raw == 26 * 252,
          "equal endpoints cancel the stream and leave the discounted one-time amounts");

    feature.SetIsRemovable(true);
    GameCore::Definition::Feature_Remove removal;
    removal.SetYieldReference(GetYieldDefinitions().At(1));
    removal.SetYield(8);
    feature.removal_yields.push_back(&removal);
    GameCore::Definition::Feature_YieldChange change;
    change.SetYieldReference(GetYieldDefinitions().At(1));
    change.SetYieldChange(1);
    feature.yield_changes.push_back(&change);
    f.grants.economic = Simulation::Economic{50};
    check(featureValue() == 23 * 256 && resourceValue() == 6 * 256 && bid() == 27 * 256,
          "only feature payout scales from eight to eighty then forty, with a third charge for construction");
    feature.SetAppeal(1);
    check(featureValue() == 23 * 256, "appeal has no value without neighboring housing");
    auto& district = definitions.append(GetDistrictDefinitions());
    district.SetHousing(2);
    f.cities.EditCityAttributes(*f.map.GetPlot(center)).district = 1;
    check(featureValue() == 18 * 256 && bid() == 22 * 256, "half food per turn lost beside housing");
    improvement.m_ValidFeatures.push_back(&feature);
    check(bid() == 4 * 256, "valid feature retained while the incompatible deposit is harvested");
    f.plot_player.unlocked[0] = false;
    check(bid() == -2 * 256, "hidden resource has no harvest value");
    f.plot_player.unlocked[0] = true;
    improvement.SetValidFeatures({});

    auto& buildings = definitions.catalog.global_ai.m_buildingModifiers;
    buildings.emplace_back();
    auto& placed = definitions.append(GetBuildingDefinitions());
    placed.SetOuterDefenseStrength(1);
    (void)f.ai(); // Bind the city yield rates used by building valuation.
    const GameCore::BuildingTypes buildingType{0};
    AiMapChanges changes;
    check(ValueManager::Value(buildingType, {}, 2, 12, owner, f.record, site->location, changes).raw == 10 * 256 &&
          changes.size() == 1 && changes[0].AddedWonder == buildingType && changes[0].PlotIndex == site->index,
          "a supplied plot records a single hypothetical building before adjacency valuation");
    const auto buildingBid = [&] {
        return ValueManager::NetValue(buildingType, {}, 2, 12, owner, f.record, site->location).raw;
    };
    check(buildingBid() == 34 * 256, "building adds both harvests without an improvement construction charge");
    f.queue.valid_wonder_features = {true};
    check(buildingBid() == 16 * 256, "queue-authorized feature is retained for building valuation");
    f.queue.valid_wonder_features = {false};
    feature.SetIsRemovable(false);
    check(!buildingBid(), "an incompatible nonremovable feature rejects the placed bid");
    feature.SetIsRemovable(true);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    tile.improvement = 0;
    check(buildingBid() == 29 * 256, "placement loses the existing improvement income");
    tile.pillaged = true;
    check(buildingBid() == 34 * 256, "pillaged improvement has no income to lose");
    tile.improvement = -1;
    tile.pillaged = false;
    GameCore::Definition::Improvement_ValidResource compatible;
    compatible.SetResourceReference(&resource);
    improvement.m_ValidResources.push_back(&compatible);
    check(bid() == -2 * 256, "compatible resource preserves the feature by default");
    compatible.SetIsMustRemoveFeature(true);
    check(bid() == 16 * 256 && tile.feature == 0 && tile.resource == 0 && tile.improvement == -1 &&
          !f.gameplay.calls, "mandatory feature clearing preserves the deposit, plot state and RNG");

    compatible.SetIsMustRemoveFeature(false);
    resource.SetResourceClassType("RESOURCECLASS_LUXURY");
    resource.SetHappiness(1);
    definitions.addWeight("PSEUDOYIELD_RESOURCE_LUXURY", 0.125f);
    definitions.addWeight("PSEUDOYIELD_HAPPINESS", 0.5f);
    f.record.growth.amenities.civics = 1;
    check(bid() == 3 * 256, "first luxury makes the previously negative ten-turn improvement profitable");
    stock.Stock()[0].amounts[1] = 1;
    check(bid() == -192, "imported luxury leaves only the discounted luxury floor");
    stock.ChangeBannedResource(0, 1);
    check(bid() == -2 * 256 && stock.Stock()[0].amounts[1] == 1 && !f.gameplay.calls,
          "a ban suppresses even the duplicate premium without consuming the import or RNG");
}

void luxuryValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions definitions;
    GameCore::Context::Globals::ms_pkParameters = nullptr;
    Fixture f;
    MinorCityCenter centerCity(f);
    auto& owner = f.game.players[0];
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    auto& row = definitions.append(GetResourceDefinitions());
    row.SetResourceClassType("RESOURCECLASS_LUXURY");
    row.SetHappiness(1);
    definitions.addWeight("PSEUDOYIELD_RESOURCE_LUXURY", 0.25f);
    auto& happiness = definitions.addWeight("PSEUDOYIELD_HAPPINESS", 0.5f);
    constexpr GameCore::ResourceTypes luxury{0};
    const auto value = [&](int copies) {
        return ValueManager::GainResourceValue(owner, luxury, copies, {}, 0, 0).raw;
    };

    // The first city is closest to the next band. The second needs more amenities for its population.
    f.record.growth.amenities.civics = 3;
    f.rates.effects[1].change = 0;
    f.ai().CalculateYields();
    auto& second = f.add(131073, {center.x + 2, center.y});
    second.city.population = 7;
    second.growth.amenities.civics = 4;
    (void)f.manager.state(second.GetID());
    check(value(1) == 128 && value(0) == 128 && value(-1) == 256,
          "rank by surplus, take low end on gain or zero and value one positive amenity at high end on loss");
    stock.Stock()[0].amounts[0] = 2;
    check(value(1) == 64 && value(-1) == -64, "duplicates skip city ranking on both paths");
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    check(parameters.MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() && value(1) == 128 && value(-1) == 256,
          "monopoly threshold bypasses both duplicate shortcuts");
    GameCore::Context::Globals::ms_pkParameters = nullptr;
    stock.Stock()[0].reserved = 1;
    check(value(1) == 64 && value(-1) == 256, "last unreserved copy takes the high-surplus path");
    stock.Stock()[0].reserved = 2;
    check(value(1) == 128, "fully reserved luxury provides no duplicate");
    f.config.slots[0].level = init::free_cities;
    check(value(1) == 64 && value(-1) == 64, "Free Cities skip both surplus comparisons");
    f.config.slots[0].level = Religion::minor_level;

    auto& eras = const_cast<GameCore::Definition::EraCollection&>(GetEraDefinitions());
    for (const auto* name : {"ERA_START", "ERA_PEAK", "ERA_END"}) {
        auto era = std::make_unique<GameCore::Definition::Era>();
        era->SetCollectionIndex(eras.GetCount());
        era->SetEraType(name);
        era->SetChronologyIndex(2 * eras.GetCount());
        eras.push_back(std::move(era));
    }
    GameCore::Rules::Economic::Instance rules;
    row.SetPeakEra("ERA_PEAK");
    row.SetHappiness(3);
    check(rules.GetHappinessInEra(luxury, GameCore::EraTypes{0}) == 2 &&
          rules.GetHappinessInEra(luxury, GameCore::EraTypes{1}) == 3 &&
          rules.GetHappinessInEra(luxury, GameCore::EraTypes{-1}) == 3,
          "economic rules resolve peak by name, apply the stock minimum and preserve an unknown current era");
    auto& third = f.add(196610, {center.x + 3, center.y});
    third.growth.amenities.civics = 2;
    (void)f.manager.state(third.GetID());
    check(value(1) == 512, "next era gives three amenities instead of two");
    owner.era = 1;
    check(value(1) == 512, "the current peak beats the next era");
    owner.era = 2;
    check(value(1) == 256, "the last era clamps the lookahead and prices only two cities");
    row.SetHappiness(-1);
    check(!rules.GetHappinessInEra(luxury, GameCore::EraTypes{1}) && value(1) == 64,
          "nonpositive base bypasses the era minimum and leaves the luxury floor");

    row.SetHappiness(3);
    CityKnowledge observed;
    observed.m_expectedYield.resize(6);
    observed.m_ownedResources.edit() = {0};
    GameCore::Player::CulturalIdentity identity;
    identity.id = owner.GetID();
    f.world.pressure.alive = {&identity, 1};
    const auto cityValue = [&] { return f.defs.CityValue(observed, &owner, {}, f.world.pressure).raw; };
    const int baseline = cityValue();
    observed.m_ownedResources.edit()[0] = 7;
    const auto perCity = ValueManager::DiscountTimedIncomeStream(FixedPointT<8>::FromRaw(128), 2, 0, 100);
    check(cityValue() == baseline + 2 * perCity.raw && f.defs.resources.empty() && !f.gameplay.calls,
          "city knowledge counts a positive resource once from the repository and discounts each recipient separately");
    happiness.SetDefaultValue(201);
    check(value(1) == 200 * 256, "cap the combined amenity bid without changing holdings");
    f.roster.manager.upkeep = nullptr;
}

void traderValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions definitions;
    auto& weight = definitions.addWeight("PSEUDOYIELD_UNIT_TRADE", 1.5f);
    definitions.addWeight("PSEUDOYIELD_GOLDENAGE_POINT", 0.5f);
    auto& trader = definitions.append(GetUnitDefinitions());
    trader.SetUnitType("UNIT_TRADER");
    trader.SetIsCanTrain(true);
    trader.SetIsMakeTradeRoute(true);
    trader.SetPseudoYieldReference(&weight);

    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    f.game.turn_state(0).valid = true;
    Targets targets;
    Military military;
    owner.external_targets = &targets;
    owner.military_ai = &military;
    owner.difficulty = 3;
    auto& units = f.roster.grants;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    f.unit_defs[0].hash = trader.GetUnitTypeHash();
    f.unit_defs[0].domain = 2;
    f.unit_defs[0].combat = 0;
    f.unit_defs[0].trader = true;
    f.training.major = false;
    f.costs.build_units = {0};
    f.manager.units.resize(1);
    f.grants.types = {{.trader = true}, {.combat = 15}};
    units.units.try_emplace(1, 0, 1, 1u);
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    scores.current.resize(1);
    Components::Context context;
    Components::Game registry{context, {}};
    registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    registry.eras_index = 0;
    auto& eras = *GameCore::Game::Eras::Edit(registry);
    f.game.components = &registry;
    eras.ChangePlayerEraScorePerTradeRouteCompleted(0, 3);

    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    GameCore::Trade::Manager rules{f.map};
    rules.yield_count = 3;
    rules.base_range = 6;
    auto& trade = rules.players[0];
    trade.Initialize(0, true, {3, 2, 1});
    f.costs.trade = &trade;
    trade.major = false;
    trade.city_state = true;
    upkeep.trade.emplace(rules, 0);
    f.roster.manager.upkeep = &upkeep;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    auto& destination = f.add(131073, {center.x + 2, center.y});
    const auto index = f.map.GetPlotIndex(destination.GetLocation());
    city.visibility.EditVisibility(0).SetGroupRevealed(Visibility::combined, index, true);
    rules.Bind(f.cities);
    rules.Bind(f.rates);
    f.record.EditTrade().plot = f.local.center;
    destination.EditTrade().plot = index;
    destination.EditTrade().districts[1] = 1;
    rules.district_rows = {{1, 0, 0, 2, 0}};
    auto& knowledge = targets.EditKnowledgeBase();
    auto& known = knowledge.m_knownCities.emplace_back();
    known.m_location = destination.GetLocation();
    known.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{0}, destination.GetID());
    knowledge.m_tradeKnowledge.Initialize(GameCore::PlayerTypes{0});
    f.manager.tech_ready = f.manager.policy_ready = f.manager.diplomacy_ready = true;
    ai.DoOffTurn(f.manager.check_time);
    knowledge.m_tradeKnowledge.IncrementTurn(f.game);
    check(ValueManager::GetBestTradeRouteValue(&owner).raw == 512 &&
          !ValueManager::TradeRouteValue(nullptr, {}, 1, 30, 1).raw &&
          !ValueManager::TradeRouteValue(&owner, {}, 1, 30, 0).raw,
          "minor route summary survives a closed capacity gate");
    {
        AdjustTradeRouteCapacityEffect capacity;
        GameEffects::ArgumentList arguments;
        arguments.emplace_back("Amount", "1", "ARGTYPE_IDENTITY", "", "");
        std::unique_ptr<GameEffectAnalysis::AnalysisData> data{capacity.InitializeData(arguments)};
        AiMapChanges changes;
        GameModifierAnalysis analysis;
        analysis.Player = &owner;
        analysis.StartTurn = 1;
        analysis.TimeHorizon = 4;
        analysis.ExpectedBonusValue = 7;
        check(capacity.Analyze(analysis, data.get(), changes) && analysis.ExpectedBonusValue == 37 && !trade.capacity,
              "Foreign Trade values an extra route against live trade knowledge without changing capacity");
    }
    trade.capacity = 1;
    {
        AdjustTradeRouteImmunityEffect immunity;
        AiMapChanges changes;
        GameModifierAnalysis analysis;
        analysis.Player = &owner;
        analysis.TimeHorizon = 40;
        analysis.ExpectedBonusValue = 7;
        check(!immunity.InitializeData({}) && immunity.Analyze(analysis, nullptr, changes) &&
              analysis.ExpectedBonusValue == 7, "immunity requires a selected unit");
        analysis.Unit1 = GameCore::UnitTypes{1};
        check(immunity.Analyze(analysis, nullptr, changes) && analysis.ExpectedBonusValue == 7,
              "matching unit fills capacity");
        analysis.Unit1 = GameCore::UnitTypes{0};
        check(immunity.Analyze(analysis, nullptr, changes) && analysis.ExpectedBonusValue == 8,
              "spare capacity adds the whole part of 246 times Q8 2/256");
    }
    check(ValueManager::TradeRouteValue(&owner, {}, 1, 40, 0).raw == (30 * 512 + 384) * 4 &&
          ValueManager::TradeRouteValue(&owner, {}, 1, 4, 0).raw == (3 * 512 + 384) * 4 &&
          ValueManager::TradeRouteValue(&owner, 2, 1, 1, 0).raw == (504 + 384) * 4,
          "thirty-turn cap, shorter interval and fixed discount before era points");
    const auto value = [&] { return ValueManager::Value(GameCore::UnitTypes{0}, {}, 6, 21, owner, f.record).raw; };
    // (2 + 3 * 0.5) * 4 * 1.5 * 1.5 per turn, for fifteen turns.
    constexpr int expected = 8064 * 15;
    ai.evaluators.front().Execute(0);
    check(value() == expected && ai.UnitValue(0) == expected, "trader reaches the center through both weights");
    {
        AddReligiousUnitEffect effect;
        AddReligiousUnitEffect::UnitData data;
        data.m_religiousUnit = GameCore::UnitTypes{0};
        GameModifierAnalysis analysis;
        analysis.Player = &owner;
        analysis.StartTurn = 6;
        analysis.TimeHorizon = 21;
        AiMapChanges changes;
        check(effect.Analyze(analysis, &data, changes) && analysis.ExpectedBonusValue == 47,
              "religious unit unlock divides city value by ten");
    }
    units.units.try_emplace(2, 0, 0, 2u).first->second.operations.delayed_death = true;
    check(!value() && ValueManager::TradeRouteValue(&owner, {}, 1, 1, 1).raw == 3584,
          "all trader definitions count even without routes, extra capacity reopens the gate");
    trade.capacity = 2;
    auto& resource = definitions.append(GetResourceDefinitions());
    trader.SetStrategicResourceReference(&resource);
    ai.InitializePlotAnalyzers();
    auto& other = f.manager.state(destination.GetID());
    other.InitializePlotAnalyzers();
    stock.Stock()[0].amounts[0] = stock.Stock()[0].reserved = 1;
    check(!value(), "reserved strategic stock is unavailable");
    f.defs.resources = {{400, 500, "strategic"}};
    f.plot_player.unlocked = {true};
    auto& local = f.rules.plots.at(index);
    local.resource = 0;
    local.owner = 0;
    local.city_id = destination.GetID();
    other.evaluators.front().Execute(0);
    other.AnalyzeCityPlots();
    check(value() == expected, "unimproved resource in another city");
    local.resource = -1;
    other.evaluators.front().Execute(0);
    other.AnalyzeCityPlots();
    check(!value(), "losing the unimproved resource closes the gate again");
    stock.Stock()[0].amounts[1] = 1;
    check(value() == expected, "imported strategic stock");
    auto& fuel = definitions.append(GetUnit_XP2Definitions());
    fuel.SetUnitType(trader.GetUnitType());
    fuel.SetResourceReference(&resource);
    ResourceClimate climate;
    UnitActivation activation{0, climate};
    upkeep.unit_activation = &activation;
    activation.demand = {1};
    stock.ChangeAccumulatedResourcesPerTurn(0, 1);
    check(!value(), "zero net fuel clears the stream");
    stock.ChangeAccumulatedResourcesPerTurn(0, 1);
    check(value() == expected && !f.gameplay.calls && f.queue.IsEmpty(), "positive fuel without RNG or orders");
    {
        using GameCore::Utilities::MakeHash;
        using Routes = GameCore::Map::Route::Manager;
        definitions.append(GetImprovementDefinitions()).SetImprovementType("IMPROVEMENT_MOUNTAIN_TUNNEL");
        definitions.addWeight("PSEUDOYIELD_IMPROVEMENT", 1);
        GameEffects::ObjectPool objects;
        Modifiers::EffectBindings bindings;
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash("COLLECTION_OWNER");
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash("EFFECT_MOUNTAIN_PORTAL");
        bindings.modifiers.collections.push_back(collection);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({collection->type, effect->type, MakeHash("MODIFIER_MOUNTAIN_PORTAL")});
        GameEffects::Instance effects(objects, std::move(bindings));
        definitions.active.effects = &effects;
        auto& global = definitions.catalog.global_ai;
        auto& improvements = global.m_improvementModifiers;
        auto& mod = improvements.emplace_back().emplace_back();
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = "MOUNTAIN_PORTAL";
        row->type = MakeHash("MODIFIER_MOUNTAIN_PORTAL");
        check(!global.GetEffectAnalyzer().InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(row), mod) &&
              !mod.EffectAnalyzerData && GameEffectAnalyzer::SupportsImprovementModifier(mod) &&
              !GameEffectAnalyzer::SupportsBuildingModifier(mod), "tunnel retains its stateless analyzer");

        healing_tests::Log health;
        UnitPillage::World pillage{city.builder, health};
        ResourceClimate climate;
        GameCore::Map::Route::Builder roads{pillage, climate};
        auto& map = city.map;
        map.GetTerrainBuilder().world.routes = &roads;
        definitions.catalog.game.map_instance = f.game.map_instance = &map;
        registry.map = registry.CreateMap();
        Routes::RegisterComponent(*registry.map, "Route", [&](auto*) { return Routes::CreateComponent(&map); });
        registry.map->CreateComponents();
        auto& portals = *Routes::Edit(f.game);
        portals.Initialize(f.map, [](std::string_view) {});
        const auto* site = map.BorrowPlot(f.map.GetPlotIndex(18, 8));
        auto& mountain = f.rules.plots.at(f.map.GetPlotIndex(17, 8));
        auto& road = pillage.routes.at(f.map.GetPlotIndex(19, 8));
        AiMapChanges changes;
        changes.emplace_back().PlotIndex = f.local.center;
        GameModifierAnalysis analysis;
        analysis.ExpectedBonusValue = 3;
        check(mod.EffectAnalyzer->Analyze(analysis, nullptr, changes) && analysis.ExpectedBonusValue == 3,
              "tunnel without subjects preserves accumulated value");
        const auto bid = [&] {
            return ValueManager::Value(GameCore::ImprovementTypes{0}, {}, 1, 5, site, f.record, changes).raw;
        };
        road.type = 0;
        road.movement.pillaged = true;
        check(bid() == 4 * 256, "road alone gives no tunnel bonus");
        mountain.terrain = 2;
        check(bid() == 8 * 256, "one route counts even when pillaged, earning half the best trade city");
        portals.AddPortalAtPlot({17, 8}, {17, 8});
        check(bid() == 4 * 256, "adjacent portal blocks a second tunnel");
        pillage.routes.at(f.map.GetPlotIndex(17, 8)).type = 1;
        check(bid() == 12 * 256 && changes.size() == 1 && !f.gameplay.calls,
              "a road takes precedence over a portal on the same mountain");
        definitions.active.effects = nullptr;
        definitions.catalog.game.map_instance = f.game.map_instance = nullptr;
        registry.map.reset();
    }
    owner.external_targets = nullptr;
    f.roster.manager.upkeep = nullptr;
    // An explorer shares the spy mission era bonus, independently of trade route capacity.
    auto& explorer = definitions.addWeight("PSEUDOYIELD_UNIT_EXPLORER", 2);
    auto& scout = definitions.append(GetUnitDefinitions());
    scout.SetUnitType("UNIT_SCOUT");
    scout.SetIsCanTrain(true);
    scout.SetCombat(10);
    scout.SetPseudoYieldReference(&explorer);
    definitions.modifiers.emplace_back();
    f.unit_defs[1].hash = scout.GetUnitTypeHash();
    f.unit_defs[1].domain = 2;
    f.unit_defs[1].combat = 10;
    f.costs.build_units.push_back(1);
    const auto scoutValue = [&] { return ValueManager::Value(GameCore::UnitTypes{1}, {}, 1, 2, owner, f.record).raw; };
    check(scoutValue() == 2 * 256, "base explorer uses the explorer weight");
    eras.ChangePlayerEraScorePerSpySuccessfulMission(0, 3);
    check(scoutValue() == 5 * 256, "explorer weights one plus three half-value golden age points");
    f.game.components = nullptr;
    check(scoutValue() == invalid_value, "missing era component invalidates the explorer estimate");
}

void minorCombatValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    UnitDefinitions defs;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    defs.append(GetCivilizationLevelDefinitions(), [](auto& row) {
        row.m_CivilizationLevelTypeHash = init::free_cities;
    });
    defs.catalog.global_ai.m_valueHorizons[unsigned(ValueHorizon::STANDARD)] = 30;
    defs.addWeight("PSEUDOYIELD_UNIT_COMBAT", 1);
    auto& naval = defs.addWeight("PSEUDOYIELD_UNIT_NAVAL_COMBAT", 1);
    auto& air = defs.addWeight("PSEUDOYIELD_UNIT_AIR_COMBAT", 3);
    defs.addWeight("PSEUDOYIELD_NUCLEAR_WEAPON", 25);
    auto& aerodrome = defs.append(GetDistrictDefinitions(), [](auto& row) {
        row.SetDistrictType("DISTRICT_AERODROME");
        row.SetIsInternalOnly(true);
    });
    const auto add = [&](const char* name, const char* domain, const char* promotion, int cost,
                         int strength, int ranged, int maintenance, const GameCore::Definition::PseudoYield* weight)
                         -> GameCore::Definition::Unit& {
        return defs.append(GetUnitDefinitions(), [&](auto& row) {
            row.SetUnitType(name);
            row.SetDomain(domain);
            row.SetIsCanTrain(true);
            row.SetCombat(strength);
            row.SetRangedCombat(ranged);
            row.SetCost(cost);
            row.SetMaintenance(maintenance);
            row.SetPseudoYieldReference(weight);
            row.SetPromotionClassReference(&defs.append(GetUnitPromotionClassDefinitions(),
                [&](auto& category) { category.SetPromotionClassType(promotion); }));
        });
    };
    add("UNIT_GALLEY", "DOMAIN_SEA", "PROMOTION_CLASS_NAVAL_MELEE", 65, 30, 0, 1, &naval);
    add("UNIT_QUADRIREME", "DOMAIN_SEA", "PROMOTION_CLASS_NAVAL_RANGED", 120, 20, 25, 2, &naval);
    add("UNIT_BATTERING_RAM", "DOMAIN_LAND", "PROMOTION_CLASS_SUPPORT", 65, 0, 0, 1, nullptr);
    add("UNIT_BIPLANE", "DOMAIN_AIR", "PROMOTION_CLASS_AIR_FIGHTER", 430, 80, 75, 6, &air)
        .SetPrereqDistrictReference(&aerodrome);
    add("UNIT_NUCLEAR_SUBMARINE", "DOMAIN_SEA", "PROMOTION_CLASS_NAVAL_RAIDER", 680, 80, 85, 8, &naval)
        .SetIsWMDCapable(true);
    defs.modifiers.resize(5);

    Fixture f;
    MinorCityCenter city(f);
    f.turns.players[0].valid = true;
    auto& owner = f.game.players[0];
    Military military;
    Targets targets;
    targets.EditKnowledgeBase().game = &f.game;
    owner.external_targets = &targets;
    owner.military_ai = &military;
    owner.difficulty = 3;
    auto& units = f.roster.grants;
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{units.treasury, congress};
    stats.player = &units;
    units.statistics = &stats;
    units.max_melee = 25;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    CityTraining creation{f.grants, stats, 0, first, center, &f.cities};
    f.training.creation = &creation;
    f.training.major = false;
    units.build_units = {0, 1, 2, 3, 4};
    for (const auto& row : GetUnitDefinitions()) {
        const auto i = row->GetCollectionIndex();
        auto& def = f.unit_defs[i];
        def.hash = row->GetUnitTypeHash();
        def.combat = row->GetCombat();
        def.ranged = row->GetRangedCombat();
        def.domain = NameToDomainType(row->GetDomainHash());
        f.costs.entries[i].cost = row->GetCost();
    }
    f.unit_defs[3].prerequisite_district = 1;
    auto& production = city.strategy.GetUnitProduction();
    production.Initialize(&owner);
    production.CalculateBestUnits();
    check(production.IsReady() && production.GetUnitEfficiency(GameCore::UnitTypes{0}).raw == 256,
          "unobserved opponents give a neutral naval efficiency");
    auto& ai = f.ai();
    const auto evaluate = [&] { ai.evaluators.front().Execute(0); };
    int best = 0;
    evaluate();
    check(ai.UnitValue(0) == invalid_value && ai.UnitValue(1) == invalid_value &&
          ai.GetBestUnit(best, true, false) == 2 && best == 17 * 256 &&
          ai.GetBestUnit(best, true, true) == -1, "inland support bid is excluded from defense");
    auto& tile = f.cities.plots[f.local.center];
    tile.city = true;
    tile.valid_domains = 1;
    auto& neighbor = f.cities.plots[f.map.GetPlotIndex({13, 8})];
    neighbor.water = true;
    neighbor.landmass = 4;
    f.cities.landmass_sizes[4] = 9;
    evaluate();
    check(f.queue.CanTrain(0, 0, false) && ai.UnitValue(0) == invalid_value &&
          ai.GetBestUnit(best, true, true) == 1 && best == 6 * 256,
          "lake domain permits training but only the ranged ship earns a bid");
    f.cities.landmass_sizes[4] = 10;
    evaluate();
    check(ai.GetBestUnit(best, true, false) == 0 && best == 17 * 384,
          "ocean Galley sets a strength record before the thirteen-turn delay");
    units.max_melee = 30;
    f.queue.units_q8[1] = 55 * 256;
    evaluate();
    check(ai.GetBestUnit(best, true, false) == 0 && best == 17 * 256 &&
          ai.UnitValue(1) == best && ai.UnitValue(2) == best, "equal bids retain the first definition");

    f.config.slots[0].level = init::free_cities;
    f.costs.free_cities = true;
    ai.InitializePlotAnalyzers();
    auto& terrain = city.map.GetTerrainBuilder();
    f.cities.terrain_builder = &terrain;
    neighbor.water = false;
    tile.valid_domains = 0;
    py::DistrictState state{1, true};
    DistrictWork district{state, f.map.GetPlotIndex({14, 8})};
    f.zoning.districts.push_back(&district);
    f.zones[1].hash = MakeHash("DISTRICT_HARBOR");
    f.zones[1].military_domain = "DOMAIN_SEA";
    f.rules.plots[district.plot].terrain = 15;
    f.cities.plots[district.plot].landmass = 4;
    f.cities.landmass_sizes[4] = city.land.lake_max_size;
    evaluate();
    check(ai.UnitValue(0) == invalid_value && ai.UnitValue(1) == 17 * 256,
          "inland Harbor on a lake keeps the ranged exception");
    ++f.cities.landmass_sizes[4];
    evaluate();
    check(ai.GetBestUnit(best, true, true) == 0 && best == 17 * 256, "ocean Harbor restores the Galley");
    f.queue.unit_modifiers[4].extra_copies = 1;
    const auto oneTurn = [&](int i) { return ValueManager::Value(GameCore::UnitTypes{i}, {}, 29, 30, owner, f.record).raw; };
    check(oneTurn(4) == (256 + 128 + 512) * 2, "normalized nuclear bonus precedes extra copies");

    f.zones[1].hash = MakeHash("DISTRICT_AERODROME");
    f.zones[1].military_domain = "DOMAIN_AIR";
    f.rules.plots[district.plot].terrain = 0;
    f.rules.plots[district.plot].owner = 0;
    district.id = 65537;
    GameCore::ObjectPairing::Manager pairs;
    CaptureDistrict base{district.GetComponentID(f.rules), district.plot, 2};
    base.district = &district;
    std::vector<GameCore::Player::ComponentID> keys(f.map.GetPlotCount());
    keys[base.plot] = base.key;
    TrainingDistricts sites{f.map, keys};
    sites.players[0] = {&base, 1};
    creation.district_map = &sites;
    f.queue.units_q8[3] = 365 * 256;
    check(oneTurn(3) == invalid_value, "unbound pairing manager cannot imply an empty base");
    creation.pairing = &pairs;
    evaluate();
    check(ai.GetBestUnit(best, true, true) == 3 && best == 17 * (384 + 30 * 256) * 3,
          "first aircraft earns thirty before air normalization");
    check(pairs.AddChild(base.key, {PlayerTypes(0), 65538, ComponentID::CITY}) && oneTurn(3) == (384 + 5 * 256) * 3,
          "occupied base adds five per remaining slot");
    check(pairs.AddChild(base.key, {PlayerTypes(0), 65539, ComponentID::CITY}), "occupy final slot");
    evaluate();
    check(ai.UnitValue(3) == 17 * 384 * 3 && ai.GetBestUnit(best, true, true) == -1 &&
          !f.gameplay.calls, "full base keeps the forecast but blocks immediate production without gameplay rolls");
}

void unitValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions definitions;
    auto& active = definitions.active;
    auto& global = definitions.catalog.global_ai;
    auto& modifiers = definitions.modifiers;
    auto& weight = definitions.append(GetPseudoYieldDefinitions());
    weight.SetPseudoYieldType("PSEUDOYIELD_UNIT_COMBAT");
    weight.SetDefaultValue(1.5f);
    GameCore::Definition::UnitPromotionClass promotion;
    promotion.SetCollectionIndex(0);
    auto& warrior = definitions.append(GetUnitDefinitions());
    warrior.SetUnitType("UNIT_WARRIOR");
    warrior.SetIsCanTrain(true);
    warrior.SetCombat(20);
    warrior.SetPromotionClassReference(&promotion);
    auto& barracks = definitions.append(GetBuildingDefinitions());
    barracks.m_UnitsPermittedCollection.push_back(&warrior);
    global.m_buildingModifiers.emplace_back();

    Fixture f;
    MinorCityCenter city(f);
    f.turns.players[0].valid = true;
    auto& owner = f.game.players[0];
    Military military;
    owner.military_ai = &military;
    owner.difficulty = 3;
    auto& units = f.roster.grants;
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{units.treasury, congress};
    stats.player = &units;
    units.statistics = &stats;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    auto& def = f.unit_defs[0];
    def.hash = warrior.GetUnitTypeHash();
    def.domain = 2;
    def.combat = 20;
    f.training.major = false;
    f.costs.build_units = {0};
    f.manager.units.resize(1);
    auto& production = city.strategy.GetUnitProduction();
    production.Initialize(&owner);
    const GameCore::UnitTypes type{0};
    production.m_offenseUnits.resize(2);
    auto& firstRow = production.m_offenseUnits[0];
    firstRow.UnitType = type;
    firstRow.RawEfficiency.raw = 257;
    firstRow.EfficiencyAgainstEveryone = 7;
    production.m_offenseUnits[1].UnitType = type;
    production.m_offenseUnits[1].IsObsolete = true;
    check(&global.GetUnitAbilityModifierAnalyzers() == &modifiers &&
          production.GetUnitEfficiency(type).raw == 257 && !production.IsObsoleteUnitOfConcern(type) &&
          !production.GetUnitEfficiency(GameCore::UnitTypes{1}).raw &&
          !production.IsObsoleteUnitOfConcern(GameCore::UnitTypes{1}) &&
          military.GetUnitPreference(GameCore::UnitPromotionClassTypes{0}).raw == 256,
          "first matching raw efficiency and obsolete flag, absent type and default promotion weight");

    auto& ai = f.ai();
    check(ai.evaluation.plots == &ai.evaluators && ai.evaluators.size() == 37,
          "minor city initialization binds its own evaluator job");
    auto& evaluator = ai.evaluators.front();
    ai.CacheCityPseudoYield(FixedPointT<8>::FromRaw(-513), GameCore::PseudoYieldTypes{0});
    check(ai.GetCityPseudoYield(GameCore::PseudoYieldTypes{0}).raw == -513 &&
          !ai.GetCityPseudoYield(GameCore::PseudoYieldTypes{-1}).raw && ai.GetAutoArchive().variables.back().dirty,
          "registered pseudo-yield list keeps signed fractional values separate from the fallback");
    const auto value = [&](int start) { return ValueManager::Value(type, {}, start, 21, owner, f.record).raw; };
    // (257 + 128 for a new strength record) * 1.5 truncates to 577 Q8 per turn.
    check(value(6) == 577 * 15 && value(21) == invalid_value, "combat stream and exclusive horizon");
    check(ValueManager::NetValue(GameCore::BuildingTypes{0}, {}, 6, 21, owner, f.record, PlotCoord::Default()).raw ==
          577 * 15, "a permitted unit contributes its own discounted stream exactly once");
    {
        OwnerAnalyzer ownerCollection;
        AdjustIgnoreZocEffect ignoreZoc;
        auto& ability = modifiers[0].emplace_back();
        check(value(6) == invalid_value, "a missing ability collection remains unsupported");
        ability.CollectionAnalyzer = &ownerCollection;
        ability.EffectAnalyzer = &ignoreZoc;
        ability.EffectAnalyzerData = ignoreZoc.InitializeData({});
        check(value(6) == 577 * 15, "a unit candidate supplies its type but no live unit to ignore ZOC");
        modifiers[0].clear();
    }
    evaluator.Execute(0);
    const auto* bids = static_cast<const CityBuild::Values*>(ai.GetAutoArchive().variables[32].value);
    check(bids->data() == evaluator.GetEvaluation().UnitPresentValue && bids->size() == 1,
          "unit valuation writes directly into the registered city row");
    int best = 0;
    check(evaluator.GetEvaluation().UnitPresentValue[0].raw == 577 * 15 && ai.UnitValue(0) == 577 * 15 &&
          ai.GetBestUnit(best, true, true) == 0 && best == ai.UnitValue(0),
          "thirty production at five per turn publishes a six-turn center unit");
    GameCore::Cache::AI::CityBuild cache(nullptr);
    cache.Initialize(&ai, false);
    const auto& recommendations = cache.GetBuildRecommendations();
    const auto& scores = cache.GetBuildRecommendationScores();
    check(recommendations.size() == 1 && recommendations[0] == def.hash && scores.size() == 1 && scores[0] == 33,
          "city cache publishes the computed unit hash and truncates the final score");

    f.queue.units_q8[0] = 4 * 256;
    f.queue.overflow_q8 = 6 * 256;
    f.queue.unit_modifiers[0].production_q8 = 256;
    f.queue.entries.push_back({unit});
    evaluator.Execute(0);
    check(ai.UnitValue(0) == 577 * 19, "progress and overflow at doubled production without a switch");
    f.queue.entries.front().item = building;
    evaluator.Execute(0);
    check(ai.UnitValue(0) == 577 * 9, "changing production adds ten turns");
    warrior.SetIsMustPurchase(true);
    evaluator.Execute(0);
    check(ai.UnitValue(0) == 577 * 20, "purchase-only units skip the production and switching intervals");
    warrior.SetIsMustPurchase(false);
    f.queue.entries.clear();
    def.technology = def.civic = 0;
    evaluator.Execute(0);
    check(ai.UnitValue(0) == invalid_value, "missing research estimates clear the previous value");
    GameCore::AI::Research science;
    CultureAi culture;
    units.techs.queue = units.culture.queue = {1};
    ImprovementTimingTest::Bind(science, culture, owner);
    owner.research_ai = &science;
    owner.culture_ai = &culture;
    evaluator.Execute(0);
    cache.Update(&ai, false);
    check(ai.UnitValue(0) == 577 * 9 && !recommendations.size() && !scores.size(),
          "five turns after the later prerequisite plus production, unavailable in the immediate queue");
    def.technology = def.civic = -1;
    units.max_melee = 20;
    firstRow.IsObsolete = true;
    f.queue.unit_modifiers[0].extra_copies = 1;
    check(production.IsObsoleteUnitOfConcern(type) && value(20) == 2313,
          "triple obsolete efficiency and double copies before normalization, no tied strength bonus");
    owner.difficulty = 2;
    warrior.SetMaintenance(1);
    check(value(20) == 2185, "low handicap subtracts normalized gold maintenance");
    global.m_defaultAiDiscount = 2;
    evaluator.Execute(0);
    const auto discounted = ValueManager::Value(type, 2, 2, 21, owner, f.record).raw;
    check(discounted > 0 && discounted < 2185 * 19 && ai.UnitValue(0) == discounted,
          "live player discount applies to both ends of the stream");
    military.AllowUnitConstruction(false);
    evaluator.Execute(0);
    check(ai.UnitValue(0) == invalid_value, "military veto invalidates the center row");
    military.AllowUnitConstruction(true);
    f.costs.build_disabled = {true};
    evaluator.Execute(0);
    check(ai.UnitValue(0) == invalid_value, "queue exclusion rejects a disabled unit");
    f.costs.build_disabled.clear();
    f.costs.build_units[0] = -1;
    check(value(2) == invalid_value, "unit replacement table rejects an unavailable unit");
    f.costs.build_units[0] = 0;
    global.m_unitAbilityModifiers = nullptr;
    check(value(2) == invalid_value, "missing ability analyzers do not imply an empty list");
    global.m_unitAbilityModifiers = &modifiers;
    def.domain = 0;
    check(value(2) == invalid_value, "an inland city rejects a sea unit");
    def.domain = 2;
    for (unsigned id = 1; id <= 5; ++id) units.units.try_emplace(id, 0, 0, id);
    check(value(20) == 2185, "a fifth unit leaves room to train");
    units.units.try_emplace(6, 0, 0, 6u);
    GameCore::Game::DiplomaticRelations live{3};
    GameCore::Player::Diplomacy participants[3];
    for (int id : {0, 1, 2}) {
        participants[id].player = id;
        live.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, live, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    f.game.lists.alive = {0, 1};
    f.game.lists.majors = {1};
    evaluator.Execute(0);
    cache.Update(&ai, false);
    check(value(2) == invalid_value && ai.UnitValue(0) == invalid_value &&
          !recommendations.size() && !scores.size() && !f.gameplay.calls, "six-unit minor cap without gameplay RNG");
    barracks.SetOuterDefenseStrength(1);
    check(ValueManager::NetValue(GameCore::BuildingTypes{0}, {}, 6, 21, owner, f.record, PlotCoord::Default()).raw ==
          invalid_value + 15 * 256, "minor cap adds INVALID_PV to the building stream");
    barracks.SetOuterDefenseStrength(0);
    live.war_types[live.index(0, 1)] = 0;
    evaluator.Execute(0);
    cache.Update(&ai, false);
    check(ai.UnitValue(0) == discounted && scores.size() == 1 && scores[0] == (discounted >> 8) &&
          !f.gameplay.calls, "war with a living major lifts the minor unit cap and restores the recommendation");

    // Switch from the deliberately duplicated lookup rows to the player's
    // live begin/off-turn callbacks. A stop must precede city analysis.
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    check(parameters.AI_ZONE_OF_CONTROL_DISCOUNT() == 0.1f, "unit production discount parameter");
    Targets targets;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.game = &f.game;
    owner.external_targets = &targets;
    f.game.turn_state(0).valid = true;
    global.m_defaultAiDiscount = 0;
    f.queue.unit_modifiers[0].extra_copies = 0;
    warrior.SetBaseMoves(2);
    owner.difficulty = 3;
    int checks = 0;
    f.control.check_time = [&] { ++checks; return Status::stop; };
    f.control.BeginTurn();
    check(!production.IsReady() && production.GetUnitEfficiency(type).raw == 257,
          "begin turn invalidates readiness without discarding the old rows");
    owner.game = &f.game;
    military.bind(owner);
    check(!city.strategy.IsDoneOffTurn() &&
          MilitaryOffTurnTest::Run(military, {}) == OffTurnProcessingStatus::NOT_PROCESSED,
          "military waits for unit production before polling");
    check(f.control.DispatchOffTurn() && checks == 1 && !ai.doneOffTurn() && production.IsReady(),
          "bound minor refresh runs before the off-turn stop");
    const auto& rows = production.m_offenseUnits;
    check(rows.size() == 1 && rows.front().UnitType == type && rows.front().NumInUse == 6 &&
          rows.front().MaxDamage == 100 && rows.front().Speed == 2 && rows.front().CanBuild &&
          rows.front().EfficiencyAgainstPlayer.size() == 64 && rows.front().EfficiencyAgainstPlayer.back().raw == 256 &&
          rows.front().EfficiencyAgainstAllEnemies.raw == 256 && production.GetUnitEfficiency(type).raw == 256,
          "no observed combat produces neutral efficiency for every slot");
    check(f.control.DispatchOffTurn() && checks == 1, "ready strategy skips the continuation poll");
    check(city.strategy.IsDoneOffTurn() && production.begin() == rows.data() && production.end() == rows.data() + 1 &&
          !culture.HasAnalyzedPolicyTree() && MilitaryOffTurnTest::Run(military, {}) == OffTurnProcessingStatus::NOT_PROCESSED &&
          !military.HasAnalyzedForces(), "ready unit estimates alone do not release city-state military jobs");
    {
        JobSubmission submission(global.m_aiJobList);
        culture.SubmitPolicyAnalysis(global);
        check(!culture.HasAnalyzedPolicyTree(), "policy submission is not completion");
        global.RunJobs();
        global.WaitForJobs();
        check(culture.HasAnalyzedPolicyTree(), "empty policy batch publishes readiness after execution");
        PolicyAnalyzer job;
        job.Execute(0);
        check(job.IsUpdated(), "unbound policy batch also completes");
        job.ResetTurn();
        check(!job.IsUpdated(), "next turn clears the analyzer result");
    }
    {
        auto& map = city.map;
        definitions.catalog.game.map_instance = &map;
        f.record.districts.world = &f.cities;
        f.record.districts.parent = &f.record;
        f.record.identity.capital = true;
        f.record.city.population = 4;
        const auto& defenses = MilitaryOffTurnTest::Defenses(military);
        check(defenses.empty(), "four population capital needs no defenders");
        f.record.city.population = 5;
        MilitaryOffTurnTest::Defenses(military);
        using Type = MilitaryDefense::DefenseType;
        check(defenses.size() == 1 && defenses.front().IsType(Type::CITY) &&
              defenses.front().GetId() == first && MilitaryOffTurnTest::Needed(defenses.front()) == 1,
              "capital above four creates a city defense");
        f.record.city.population = 1;
        f.record.identity.capital = false;
        MilitaryOffTurnTest::Defenses(military);
        check(defenses.size() == 1 && MilitaryOffTurnTest::Needed(defenses.front()) == 1,
              "non-capital updates existing defense in place");
        MilitaryDefense choke;
        choke.Initialize(&owner, first);
        MilitaryDefense moved(std::move(choke));
        check(moved.IsType(Type::CHOKE) && moved.GetId() == first && choke.IsType(Type::INVALID) &&
              choke.GetId() == UINT32_MAX && !MilitaryOffTurnTest::Needed(choke), "move preserves the defense subject");
        definitions.catalog.game.map_instance = nullptr;
    }
    evaluator.Execute(0);
    cache.Update(&ai, false);
    check(ai.GetBestUnit(best, true, true) == 0 && best == 384 * 19 && scores.size() == 1 &&
          scores[0] == (best >> 8) && !f.gameplay.calls,
          "live efficiency reaches the land unit stream, city selection and cache");

    const auto addUnit = [&](const char* name, int strength) -> GameCore::Definition::Unit& {
        auto& row = definitions.append(GetUnitDefinitions());
        row.SetUnitType(name);
        row.SetCombat(strength);
        f.unit_defs[row.GetCollectionIndex()].hash = row.GetUnitTypeHash();
        return row;
    };
    auto& worker = addUnit("UNIT_BUILDER", 0);
    auto& tie = addUnit("UNIT_TIE", 20);
    auto& locked = addUnit("UNIT_LOCKED", 40);
    worker.SetDomain("DOMAIN_SEA");
    tie.SetBombard(50);
    f.unit_defs[2].domain = 2;
    locked.SetIsZoneOfControl(true);
    f.costs.build_units = {0, 1, 2, 3};
    f.unit_defs[3].technology = 4;
    f.costs.entries[2].cost = 90;
    production.CalculateBestUnits();
    check(rows.size() == 3 && rows[0].UnitType == type && int(rows[1].UnitType) == 2 &&
          rows[1].IsRanged && rows[1].MainCombatStrength == 20 && rows[2].IsNaval,
          "stable strength tie ignores bombard and production cost, locked unit omitted");
    f.manager.units.resize(4);
    f.queue.unit_modifiers[2].extra_copies = 1;
    auto& local = ai.m_cityUnitEfficiencies;
    production.CalculateBestUnitsInCity(&f.record, local);
    production.CalculateBestUnitsInCity(nullptr, local);
    check(local.size() == 3 && int(local[0].UnitType) == 2 && local[0].EfficiencyAgainstEveryone.raw == 512 &&
          local[0].EfficiencyAgainstAllEnemies.raw == 512 && local[0].RawEfficiency.raw == 256 &&
          local[0].EfficiencyAgainstPlayer[0].raw == 256 && rows.front().UnitType == type &&
          rows[1].EfficiencyAgainstEveryone.raw == 256 && ai.GetBestUnitToBuild(-1) == 2,
          "city copy reorders aggregates for extra copies without modifying global or per-player efficiencies");
    if (!owner.player_signals) owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    int requests = 0;
    auto request = owner.GetSignals().needs_unit_efficiency.Subscribe([&](GameCore::UnitTypes requested) {
        ++requests;
        return int(requested) == 3;
    });
    def.obsolete_tech = f.unit_defs[2].obsolete_tech = 5;
    f.training.has_tech = [](int tech) { return tech == 5; };
    production.CalculateBestUnits();
    check(requests == 1 && rows.size() == 3 && rows.front().IsObsolete && rows.front().NumInUse == 6 &&
          !production.IsUnitOfConcern(GameCore::UnitTypes{2}, false) && int(rows.back().UnitType) == 3 &&
          !rows.back().CanBuild && rows.back().HasZoneOfControl,
          "only owned obsolete survives and signal includes locked strength without unlocking it");
    def.obsolete_tech = f.unit_defs[2].obsolete_tech = -1;
    f.costs.build_units = {0, 1, -1, -1};
    GameCore::Definition::Trait trait;
    warrior.SetTraitReference(&trait);
    auto& combatRole = definitions.append(GetUnitAiTypeDefinitions());
    combatRole.SetAiType("UNITAI_COMBAT");
    auto combatInfo = std::make_unique<GameCore::Definition::UnitAiInfo>();
    combatInfo->SetAiType("UNITAI_COMBAT");
    combatInfo->SetUnitAiTypeReference(&combatRole);
    GameCore::Definition::UnitAiInfoReferenceCollection combatRoles;
    combatRoles.push_back(combatInfo.get());
    warrior.SetAiInfoCollection(std::move(combatRoles));
    const_cast<GameCore::Definition::UnitAiInfoCollection&>(GetUnitAiInfoDefinitions()).push_back(std::move(combatInfo));
    global.m_unitEfficiencies.Initialize();
    const auto& matrix = global.GetUnitEfficiencyManager();
    const GameCore::UnitTypes builder{1};
    check(matrix.GetEfficiency(type, builder).raw == 25600 && matrix.GetEfficiency(builder, type).raw == 256 &&
          matrix.GetEfficiency(builder, GameCore::UnitTypes{2}).raw == 2 &&
          matrix.GetEfficiency(type, type).raw == 256, "directional noncombat and diagonal matrix entries");
    auto& enemy = knowledge.m_playerArmies[1];
    enemy.Initialize();
    GameCore::AI::UnitInfo observed;
    observed.KnownDamage = observed.TurnsSinceObservation = observed.AreaId = observed.RegionId = 0;
    observed.MilitaryFormation = GameCore::MilitaryFormationTypes{0};
    for (unsigned id = 1; id <= 3; ++id) {
        observed.UnitId = id;
        enemy.m_armySize[0].push_back(observed);
    }
    knowledge.m_playerArmies[2].Initialize();
    knowledge.m_playerArmies[2].m_armySize[2].push_back(observed);
    production.CalculateBestUnits();
    check(requests == 1 && rows.size() == 2 && rows[0].RawEfficiency.raw == 320 &&
          rows[0].EfficiencyAgainstAllEnemies.raw == 320 && rows[0].EfficiencyAgainstPlayer[1].raw == 256 &&
          !rows[0].EfficiencyAgainstPlayer[2].raw && rows[1].RawEfficiency.raw == 2 &&
          rows[1].EfficiencyAgainstPlayer[1].raw == 2, "living enemy counts and aggregate-only unique bonus");
    live.war_types[live.index(0, 1)] = -1;
    production.CalculateBestUnits();
    check(rows.size() == 2 && !rows.front().EfficiencyAgainstAllEnemies.raw &&
          rows.front().EfficiencyAgainstEveryone.raw == 320, "peace retains observations without war weight");
    f.costs.build_units[2] = 2;
    production.CalculateBestUnits();
    check(rows.empty() && !production.IsReady() && production.calculationIncomplete(),
          "uncomputed scratch combat cannot be replaced with neutral efficiency");
    const GameCore::UnitTypes archer{2}, swordsman{3};
    warrior.SetDomain("DOMAIN_LAND");
    tie.SetUnitType("UNIT_ARCHER");
    f.unit_defs[2].hash = tie.GetUnitTypeHash();
    tie.SetDomain("DOMAIN_LAND");
    tie.SetCombat(15);
    tie.SetRangedCombat(25);
    tie.SetBombard(0);
    tie.SetRange(2);
    tie.SetBaseMoves(2);
    locked.SetUnitType("UNIT_SWORDSMAN");
    f.unit_defs[3].hash = locked.GetUnitTypeHash();
    locked.SetDomain("DOMAIN_LAND");
    locked.SetBaseMoves(2);
    active.gameplay.seed = 0x8af91342;
    active.gameplay.calls = 71;
    global.m_unitEfficiencies.Execute(0);
    // Warrior vs archer deals 36 and takes 25 + 36. The archer's
    // extra turn makes the respective Q8 durations 711 + 256 and 419.
    check(matrix.GetEfficiency(type, archer).raw == 110 && matrix.GetEfficiency(archer, type).raw == 590 &&
          matrix.GetEfficiency(type, swordsman).raw == 54 && matrix.GetEfficiency(swordsman, type).raw == 1212 &&
          matrix.GetEfficiency(archer, swordsman).raw == 161 && matrix.GetEfficiency(swordsman, archer).raw == 406,
          "ranged and melee scratch previews divide independently in each direction");
    live.war_types[live.index(0, 1)] = 0;
    production.CalculateBestUnits();
    check(production.IsReady() && rows.size() == 3 && rows.front().UnitType == archer &&
          rows.front().RawEfficiency.raw == 595 && rows.front().EfficiencyAgainstAllEnemies.raw == 595 &&
          rows.front().EfficiencyAgainstPlayer[1].raw == 595 && rows[1].NumInUse == 6,
          "three observed warriors favor the archer over a unique warrior");
    f.game.lists.alive.push_back(2);
    f.costs.entries[0].multiplier_q8 = 384;
    f.costs.entries[0].extra_copies = 2;
    production.CalculateBestUnits();
    check(rows.size() == 3 && rows[0].UnitType == archer &&
          rows[0].RawEfficiency.raw == 447 && rows[0].EfficiencyAgainstAllEnemies.raw == 595 &&
          rows[0].EfficiencyAgainstPlayer[2].raw == 256 && rows[1].RawEfficiency.raw == 241 &&
          rows[1].EfficiencyAgainstAllEnemies.raw == 320 && rows[1].EfficiencyAgainstPlayer[2].raw == 111,
          "a neutral army affects global and per-owner scores independently of war, copies and cost");
    f.game.lists.alive.pop_back();
    f.costs.entries[0].multiplier_q8 = 256;
    f.costs.entries[0].extra_copies = 0;
    {
        GameCore::Player::Influence influence;
        GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
        PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
        f.roster.manager.upkeep = &upkeep;
        auto& resource = definitions.append(GetResourceDefinitions());
        warrior.SetStrategicResourceReference(&resource);
        stock.Stock()[0].amounts[1] = 4;
        stock.Stock()[0].amounts[0] = stock.Stock()[0].reserved = 1;
        production.CalculateBestUnits();
        check(rows.size() == 3 && rows.back().UnitType == type && !rows.back().CanBuild,
              "imports and reserved copies cannot satisfy the owned stock test");
        stock.Stock()[0].amounts[0] = 2;
        auto& fuel = definitions.append(GetUnit_XP2Definitions());
        fuel.SetUnitType(warrior.GetUnitType());
        fuel.SetResourceReference(&resource);
        fuel.SetResourceMaintenanceAmount(1);
        production.CalculateBestUnits();
        check(rows.empty() && production.calculationIncomplete(), "unavailable unit demand cannot be treated as zero");
        ResourceClimate climate;
        UnitActivation activation{0, climate};
        upkeep.unit_activation = &activation;
        activation.demand = {2};
        stock.ChangeAccumulatedResourcesPerTurn(0, 1);
        production.CalculateBestUnits();
        check(rows.size() == 3 && rows[1].UnitType == type && rows[1].CanBuild &&
              rows[1].RawEfficiency.raw == 160 && rows[1].EfficiencyAgainstEveryone.raw == 160 &&
              rows[1].EfficiencyAgainstAllEnemies.raw == 160 && rows[1].EfficiencyAgainstPlayer[1].raw == 256,
              "shortfall of two halves the three aggregate scores after the unique bonus");
        stock.ChangeAccumulatedResourcesPerTurn(0, 1);
        production.CalculateBestUnits();
        check(rows[1].RawEfficiency.raw == 320, "shortfall of one leaves the aggregate scores intact");
        const auto state = global.m_eState.load();
        global.m_eState = InitializationState::INITIALIZED;
        auto select = [&] { return production.GetBestUnitWith({combatRole.GetAiTypeHash()}, {}, GameCore::PlayerTypes{1}); };
        check(int(select()) == -1, "unit demand equal to supply blocks selection");
        stock.ChangeAccumulatedResourcesPerTurn(0, 1);
        check(select() == type, "positive net supply unlocks selection");
        stock.ChangePowerResourceDemandPerTurn(0, 1);
        production.CalculateBestUnits();
        check(rows[1].RawEfficiency.raw == 320 && int(select()) == -1,
              "power demand enters the strict selection check only");
        global.m_eState = state;
        warrior.SetStrategicResourceReference(nullptr);
        fuel.SetResourceReference(nullptr);
        f.roster.manager.upkeep = nullptr;
    }
    tie.SetRange(1);
    global.m_unitEfficiencies.Execute(0);
    check(matrix.GetEfficiency(type, archer).raw == 150 && matrix.GetEfficiency(archer, type).raw == 434 &&
          active.gameplay.seed == 0x8af91342 && active.gameplay.calls == 71 && !f.gameplay.calls &&
          units.units.size() == 6 && !f.grants.players.contains(init::Initializer::scratch_id),
          "rebuild drops the range advantage without gameplay rolls or live scratch units");
    tie.SetDomain("DOMAIN_AIR");
    global.m_unitEfficiencies.Execute(0);
    production.CalculateBestUnits();
    check(matrix.GetEfficiency(type, archer).raw == 150 && matrix.GetEfficiency(archer, type).raw == 434 &&
          production.IsReady() && rows.size() == 3, "air strike uses ranged strength against land");
    warrior.SetDomain("DOMAIN_AIR");
    tie.SetDomain("DOMAIN_LAND");
    tie.SetAntiAirCombat(40);
    global.m_unitEfficiencies.Execute(0);
    production.CalculateBestUnits();
    check(matrix.hasEfficiency(type, archer) && !matrix.GetEfficiency(type, archer).raw &&
          matrix.GetEfficiency(archer, type).raw > 0 && production.IsReady() && rows.size() == 3,
          "a computed zero after anti-air adjustment is a valid observation");
    warrior.SetDomain("DOMAIN_LAND");
    tie.SetDomain("DOMAIN_UNKNOWN");
    global.m_unitEfficiencies.Execute(0);
    production.CalculateBestUnits();
    check(!matrix.hasEfficiency(type, archer) && !matrix.hasEfficiency(archer, type) &&
          !matrix.GetEfficiency(type, archer).raw && !matrix.GetEfficiency(archer, type).raw &&
          rows.empty() && production.calculationIncomplete(), "unresolved domain invalidates both previews");
    f.game.lists.alive = {0};
    production.CalculateBestUnits();
    check(production.IsReady() && !production.calculationIncomplete() && rows.size() == 3 &&
          rows[0].RawEfficiency.raw == 320 && !f.gameplay.calls, "retry after observations leave the alive list");
    f.turns.players[0].human = true;
    f.control.BeginTurn();
    check(production.IsReady(), "human control leaves strategic readiness alone");
    f.turns.players[0].human = false;
    f.config.slots[0].level = init::major;
    f.control.BeginTurn();
    check(production.IsReady(), "major production remains external");
    f.config.slots[0].level = Religion::minor_level;
    f.control.BeginTurn();
    check(!production.IsReady() && rows.size() == 3, "next NPC turn resets readiness and retains previous rows");
    warrior.SetTraitReference(nullptr);
    global.m_unitEfficiencies.Uninitialize();
    owner.external_targets = nullptr;
}

void plotYieldModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    using Hex = Simulation::FoundCity::CityHexspace;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    defs.append(GetBuildingDefinitions());
    defs.append(GetImprovementDefinitions());
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 0.5f);
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    auto& map = city.map;
    defs.catalog.game.map_instance = f.game.map_instance = &map;
    const auto at = [&](int i) { return Hex::GetPlotFromCityIndex(f.map, f.record, i)->index; };
    auto& north = f.rules.plots.at(at(1));
    auto& blocked = f.rules.plots.at(at(3));
    for (int i : {1, 2, 3, 36}) {
        auto& tile = f.rules.plots.at(at(i));
        tile.owner = i == 2 ? 1 : 0;
        tile.city_id = i == 36 ? first + 1 : first;
    }
    blocked.impassable = true;
    const auto* site = map.BorrowPlot(at(1));
    GameModifierAnalysis analysis;
    analysis.Plot = site;
    analysis.CollectionIndex.FoundItem = true;
    analysis.CollectionIndex.IteratorIndex = 9;
    CityPlotYieldAnalyzer plots;
    plots.Reset(analysis);
    check(!plots.GetNext(analysis) && analysis.Plot == site && !analysis.CollectionIndex.FoundItem &&
          !analysis.CollectionIndex.IteratorIndex, "city plot reset retains the input plot and needs a city");
    analysis.City = &f.record;
    for (int i : {0, 1, 3}) {
        check(plots.GetNext(analysis) && analysis.Plot == map.BorrowPlot(at(i)) &&
              analysis.CollectionIndex.IteratorIndex == i + 1, "city plot order and full component ID");
    }
    check(!plots.GetNext(analysis) && analysis.CollectionIndex.IteratorIndex == 37 &&
          analysis.Plot == map.BorrowPlot(at(3)), "exhausted city keeps its last plot until clear");
    plots.ClearCollection(analysis);
    check(!analysis.Plot && analysis.City == &f.record, "clear touches only plot");

    // Use the stock dynamic modifier keys. Isolate the collection and effect
    // from unrelated coast, governor and adjacency requirements.
    constexpr const char* types[]{"MODIFIER_CITY_PLOT_YIELDS_ADJUST_PLOT_YIELD",
                                  "MODIFIER_PLAYER_ADJUST_PLOT_YIELD", "MODIFIER_SINGLE_PLOT_ADJUST_PLOT_YIELDS"};
    constexpr const char* collections[]{"COLLECTION_CITY_PLOT_YIELDS", "COLLECTION_PLAYER_PLOT_YIELDS",
                                        "COLLECTION_SINGLE_PLOT_YIELDS"};
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    bindings.cities = &f.cities;
    for (int i = 0; i < 3; ++i)
        bindings.modifiers.rows.push_back({MakeHash(collections[i]), MakeHash("EFFECT_ADJUST_PLOT_YIELD"), MakeHash(types[i])});
    GameEffects::Instance effects(objects, std::move(bindings));
    check(&effects.GetPlotYields() == &f.cities.PlotModifiers(), "analysis uses the live plot registry");
    for (const auto* type : types) {
        const auto factory = effects.GetModifierSystem().GetLibrary().GetModifierFactoryByType(MakeHash(type));
        check(factory && factory->collection && factory->collection->create && factory->effect && factory->effect->create,
              "plot forecasts resolve executable collection and effect factories");
    }
    defs.active.effects = &effects;
    auto& system = effects.GetRequirementSystem();
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "DISTRICT", MakeHash("REQUIREMENT_PLOT_HAS_ANY_DISTRICT")));
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"DISTRICT"}, "HAS_DISTRICT", MakeHash("REQUIREMENTSET_TEST_ALL")));
    auto init = [&](ModifierAnalyzer& analyzer, int i, const char* amount, const char* yield, const char* set = "") {
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = types[i];
        row->type = MakeHash(types[i]);
        row->subject_set = set;
        row->arguments.emplace_back("Amount", amount);
        row->arguments.emplace_back("YieldType", yield);
        return global.GetEffectAnalyzer().InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(row), analyzer);
    };
    auto& buildings = global.m_buildingModifiers;
    auto& cityMod = buildings.emplace_back().emplace_back();
    auto& improvements = global.m_improvementModifiers;
    auto& mods = improvements.emplace_back();
    mods.reserve(2);
    ModifierAnalyzer filtered, zero, unknown;
    check(init(cityMod, 0, "2", "YIELD_GOLD") && init(mods.emplace_back(), 1, "1", "YIELD_FOOD") &&
          init(mods.emplace_back(), 2, "2", "YIELD_PRODUCTION") && init(filtered, 0, "1", "YIELD_FOOD", "HAS_DISTRICT") &&
          !init(zero, 1, "0.5", "YIELD_FOOD") && !init(unknown, 2, "2", "UNKNOWN"),
          "plot yield dispatch rejects missing definitions and fractional amounts below one");
    AiMapChanges changes;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 9;
    analysis.ExpectedBonusValue = 19;
    check(!cityMod.EffectAnalyzer->Analyze(analysis, cityMod.EffectAnalyzerData, changes),
          "direct plot analysis needs a plot");
    analysis.Plot = map.BorrowPlot(at(3));
    check(!cityMod.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
          cityMod.EffectAnalyzer->Analyze(analysis, cityMod.EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 19,
          "impassable plot counts as visited without changing accumulated value");
    analysis.Plot = site;
    for (const auto& mod : mods) {
        auto& collection = *mod.CollectionAnalyzer;
        analysis.Plot = nullptr;
        analysis.CollectionIndex.IteratorIndex = 8;
        collection.Reset(analysis);
        check(!collection.GetNext(analysis) && analysis.CollectionIndex.IteratorIndex == 8, "missing preselected plot");
        analysis.Plot = site;
        collection.Reset(analysis);
        check(collection.GetNext(analysis) && !collection.GetNext(analysis), "visit the supplied plot only once");
        collection.ClearCollection(analysis);
        check(analysis.Plot == site && analysis.CollectionIndex.IteratorIndex == 1, "preserve supplied plot on clear");
    }
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, filtered, changes) && analysis.ExpectedBonusValue == 3 &&
          !analysis.Plot, "only the center has a district");
    auto& planned = changes.emplace_back();
    planned.PlotIndex = site->plot.index;
    planned.AddedDistrict = GameCore::DistrictTypes{1};
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, filtered, changes) && analysis.ExpectedBonusValue == 6 &&
          changes.size() == 1, "subject requirements see the planned district");
    changes.clear();
    analysis.TimeHorizon = analysis.StartTurn;
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, cityMod, changes) && !analysis.ExpectedBonusValue,
          "equal plot interval subtracts identical streams");

    f.ai();
    const auto buildingValue = [&] {
        return ValueManager::Value(GameCore::BuildingTypes{0}, {}, 2, 9, owner, f.record, PlotCoord::Default(), changes).raw;
    };
    check(buildingValue() == 6 * 256, "two passable city plots round 3.5 normalized gold down separately");
    AddReligiousBuildingEffect unlock;
    AddReligiousBuildingEffect::BuildingData data;
    data.m_religiousBuilding = GameCore::BuildingTypes{0};
    analysis.Player = &owner;
    analysis.TimeHorizon = 9;
    analysis.ExpectedBonusValue = 1;
    check(unlock.Analyze(analysis, &data, changes) && analysis.ExpectedBonusValue == 7,
          "religious building unlock adds the city valuation");
    north.city_id = first + 1;
    check(buildingValue() == 3 * 256, "loss of one city plot affects the next building bid");
    north.city_id = first;
    blocked.impassable = false;
    check(buildingValue() == 9 * 256, "passability is read from live map state");
    // Seven turns of half a pseudo-yield, plus 3 food and 7 production.
    changes.emplace_back().PlotIndex = at(0);
    check(ValueManager::Value(GameCore::ImprovementTypes{0}, {}, 2, 9, site, f.record, changes).raw == 13 * 256 + 128 &&
          changes.size() == 1, "player and single plot effects add to a real improvement forecast");
    mods[0].SubjectRequirementHash = MakeHash("UNKNOWN_SET");
    check(ValueManager::Value(GameCore::ImprovementTypes{0}, {}, 2, 9, site, f.record, changes).raw == invalid_value &&
          !f.gameplay.calls && f.queue.IsEmpty(), "uncached plot requirements invalidate the bid without orders or RNG");
    defs.active.effects = nullptr;
    defs.catalog.game.map_instance = nullptr;
}

void productionModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    global.m_valueHorizons = {5, 12, 50};
    auto& candidate = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_GRANARY"); });
    candidate.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    auto& workshop = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_WORKSHOP"); });
    defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_ENCAMPMENT"); });

    // Project one row from each stock minor-civ production effect and collection.
    struct Row { const char *id, *type, *collection, *effect, *subject; };
    constexpr Row rows[]{
        {"MINOR_CIV_INDUSTRIAL_BUILDING_PRODUCTION_FOR_CAPITAL", "MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_BUILDING_PRODUCTION",
         "COLLECTION_PLAYER_CAPITAL_CITY", "EFFECT_ADJUST_CITY_PRODUCTION_BUILDING", ""},
        {"MINOR_CIV_INDUSTRIAL_DISTRICT_PRODUCTION_FOR_WORKSHOP", "MODIFIER_PLAYER_CITIES_ADJUST_DISTRICT_PRODUCTION_CHANGE",
         "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT", "BUILDING_IS_WORKSHOP"},
        {"MINOR_CIV_MILITARISTIC_PRODUCTION_FOR_ENCAMPMENT", "MODIFIER_PLAYER_DISTRICTS_ADJUST_UNIT_PRODUCTION",
         "COLLECTION_PLAYER_DISTRICTS", "EFFECT_ADJUST_CITY_PRODUCTION_UNIT", "DISTRICT_IS_ENCAMPMENT"}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (const auto& row : rows) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(row.collection);
        bindings.modifiers.collections.push_back(collection);
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({collection->type, effect->type, MakeHash(row.type)});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& requirements = effects.GetRequirementSystem();
    auto require = [&](const char* set, const char* type, const char* name, const char* value) {
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(value, MakeHash(type));
        leaf->arguments.emplace_back(name, value);
        requirements.AddRequirementDefinition(leaf);
        requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{value}, set, MakeHash("REQUIREMENTSET_TEST_ALL")));
    };
    require(rows[1].subject, "REQUIREMENT_CITY_HAS_BUILDING", "BuildingType", "BUILDING_WORKSHOP");
    require(rows[2].subject, "REQUIREMENT_DISTRICT_TYPE_MATCHES", "DistrictType", "DISTRICT_ENCAMPMENT");

    // Synthetic building list exercises the actual candidate valuation and selection path.
    auto& modifiers = global.m_buildingModifiers;
    modifiers.resize(2);
    auto& list = modifiers[0];
    list.reserve(3);
    for (const auto& row : rows) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = row.id;
        definition->type = MakeHash(row.type);
        definition->subject_set = row.subject;
        definition->arguments.emplace_back("Amount", "2", "ARGTYPE_IDENTITY", "", "");
        check(global.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), list.emplace_back()),
              "minor production dispatch and amount");
    }

    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.districts = &f.zone_player;
    f.cities.players[0].Reserve(1);
    f.manager.buildings.resize(2);
    PlayerBuildingProduction production;
    production.build_buildings = {0, -1};
    f.buildings.player = &production;
    f.building_defs[0].rules.type_hash = candidate.GetBuildingTypeHash();
    f.building_defs[0].rules.prerequisite_district = 0;
    f.building_defs[0].rules.cost = 10;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    AiMapChanges changes;
    GameModifierAnalysis analysis;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    analysis.ExpectedBonusValue = 17;
    for (const auto& mod : list) {
        GameEffects::ArgumentList zero;
        zero.emplace_back("Amount", "0", "ARGTYPE_IDENTITY", "", "");
        check(!mod.EffectAnalyzer->InitializeData({}) && !mod.EffectAnalyzer->InitializeData(zero) &&
              !mod.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              mod.EffectAnalyzer->Analyze(analysis, mod.EffectAnalyzerData, changes) &&
              analysis.ExpectedBonusValue == 17, "no data fails, absent production subject contributes nothing");
    }
    auto* weight = const_cast<GameCore::Definition::Yield*>(GetYieldDefinitions().At(1));
    weight->SetDefaultValue(1.5f);
    GameModifierAnalysis oneTurn;
    oneTurn.City = &f.record;
    oneTurn.StartTurn = oneTurn.TimeHorizon = 1;
    oneTurn.DiscountRate = 50;
    oneTurn.ExpectedBonusValue = INT32_MAX;
    const auto* effect = list[2].EffectAnalyzer;
    const std::unique_ptr<GameEffectAnalysis::AnalysisData> amount(effect->InitializeData({{"Amount", "4.75"}}));
    check(effect->Analyze(oneTurn, amount.get(), changes) && oneTurn.ExpectedBonusValue == INT32_MIN,
          "integer amount, production weight and equal-turn discount precede wrapping addition");
    weight->SetDefaultValue(1);
    oneTurn.DiscountRate = 0;
    const auto* districtEffect = list[1].EffectAnalyzer;
    const std::unique_ptr<GameEffectAnalysis::AnalysisData> loss(districtEffect->InitializeData({{"Amount", "-1"}}));
    check(districtEffect->Analyze(oneTurn, loss.get(), changes) && oneTurn.ExpectedBonusValue == INT32_MAX,
          "negative quarter production floors to minus one");
    analysis.Player = &owner;
    auto score = [&] {
        return ValueManager::Value(GameCore::BuildingTypes{0}, {}, 2, 12, owner, f.record, PlotCoord::Default(), changes).raw;
    };
    check(score() == 0, "no capital, workshop or encampment");
    f.record.identity.capital = true;
    check(score() == 10 * 256, "half the capital building production over ten turns");
    f.record.buildings.entries[1].location = f.local.center;
    check(score() == 15 * 256, "workshop adds quarter district production with no padded city income");
    py::DistrictState state{1, true};
    DistrictWork work{state, f.local.center + 1};
    GameCore::District::Instance district(work, nullptr);
    work.native = &district;
    check(f.zone_player.AddAt(0x30005, work) == &work &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, list[2], changes) &&
          analysis.ExpectedBonusValue == 10 && !analysis.DistrictInstance &&
          analysis.CollectionIndex.IteratorIndex == 6 && score() == 25 * 256,
          "unit bonus from district alone, across holes through the inclusive last slot");
    ai.evaluators.front().Execute(0);
    int best{};
    check(ai.GetBestBuilding(best, true, false) == 0 && best == 25 * 256 && !changes.size() &&
          !f.gameplay.calls && f.queue.IsEmpty(), "production bonuses reach the building bid without orders or rolls");
    state.type = 0;
    check(score() == 15 * 256 && f.zone_player.Remove(work.id), "district type requirement reads current state");
    f.record.buildings.entries[1].location = -1;
    workshop.SetIsIsWonder(true);
    check(score() == 15 * 256, "wonder requirement compares the candidate city ID");

    CityHasBuildingRequirement building;
    using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
    const Data original(building.InitializeData({{"BuildingType", "BUILDING_WORKSHOP"}}, {}));
    check(bool(original), "workshop requirement resolves");
    const Data copy(building.clone(original.get()));
    analysis.City = &f.record;
    check(!building.MeetsRequirement(analysis, nullptr, changes) && !building.InitializeData({}, {}) &&
          !building.InitializeData({{"BuildingType", "UNKNOWN"}}, {}) &&
          copy != original && !building.MeetsRequirement(analysis, copy.get(), changes), "missing building or other city");
    analysis.CityId = f.record.GetComponentID();
    check(building.MeetsRequirement(analysis, copy.get(), changes), "clone keeps the resolved building");
    analysis.Player = nullptr;
    analysis.District = GameCore::DistrictTypes{1};
    PlayerDistrictsAnalyzer districts;
    districts.Reset(analysis);
    check(districts.GetNext(analysis) && !analysis.DistrictInstance && !districts.GetNext(analysis),
          "district type alone yields a single hypothetical subject");
    analysis.District = GameCore::DistrictTypes{-1};
    analysis.CollectionIndex.IteratorIndex = 7;
    districts.Reset(analysis);
    check(!districts.GetNext(analysis) && analysis.CollectionIndex.IteratorIndex == 7,
          "without player or district type reset leaves the cursor alone");
    defs.active.effects = nullptr;
}

void districtRequirements() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::DistrictTypes;
    using GameCore::Utilities::MakeHash;
    using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
    UnitDefinitions defs;
    auto& hub = defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_COMMERCIAL_HUB"); });
    auto& unique = defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_SUGUBA"); });
    GameCore::Definition::DistrictReplace link;
    link.SetReplacementDistrictReference(&unique);
    hub.m_ReplacedByCollection.push_back(&link);
    Fixture f;
    MinorCityCenter city(f);
    f.defs.districts.push_back({hub.GetTypeHash()});
    f.defs.districts[1].replaced_by.push_back(2);
    f.defs.districts.push_back({unique.GetTypeHash()});
    f.zones[0].internal = true;
    f.zones[1].requires_population = true;
    py::DistrictState state{1};
    DistrictWork work{state, f.local.center + 1};
    GameCore::District::Instance district(work, nullptr);
    district.ResetYieldLists(3);
    DistrictYields yields{f.rules, state, *f.map.GetPlot(work.plot)};
    work.native = &district;
    work.yields = &yields;
    state.instance = &work;
    f.zoning.districts.push_back(&work);
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    const GameEffects::ArgumentList type{{"DistrictType", "DISTRICT_COMMERCIAL_HUB"}};
    const GameEffects::ArgumentList high{{"Amount", "4"}, {"YieldType", "YIELD_GOLD"},
                                         {"DistrictType", "DISTRICT_COMMERCIAL_HUB"}};
    CityHasDistrictRequirement has;
    CityHasDistrictsRequirement count;
    CityHasGoodDistrictRequirement good;
    const Data unknown(has.InitializeData({}, {}));
    const Data required(has.InitializeData({}, type));
    const Data number(count.InitializeData({{"Amount", "1"}}, {}));
    const Data quality(good.InitializeData({}, high));
    check(unknown && required && number && quality && !count.InitializeData({}, {}) &&
          !good.InitializeData({}, type) && !good.InitializeData({}, {{"YieldType", "YIELD_GOLD"}}),
          "district type retains the unknown sentinel, adjacency needs both definitions");
    const Data typed(has.clone(required.get())), one(count.clone(number.get())), four(good.clone(quality.get()));
    check(!has.MeetsRequirement(analysis, typed.get(), changes) && !count.MeetsRequirement(analysis, one.get(), changes) &&
          !good.MeetsRequirement(analysis, four.get(), changes), "district requirements need a city");
    analysis.City = &f.record;
    check(!has.MeetsRequirement(analysis, unknown.get(), changes) && !has.MeetsRequirement(analysis, typed.get(), changes) &&
          !count.MeetsRequirement(analysis, one.get(), changes), "incomplete commercial hub");
    for (int candidate : {1, 2}) {
        analysis.District = DistrictTypes(candidate);
        check(has.MeetsRequirement(analysis, typed.get(), changes), "planned base or replacement satisfies district type");
    }
    analysis.District = DistrictTypes{-1};
    state.complete = true;
    state.pillaged = true;
    check(has.MeetsRequirement(analysis, typed.get(), changes) && count.MeetsRequirement(analysis, one.get(), changes),
          "completed pillaged specialty still counts");
    f.zones[1].internal = true;
    check(!count.MeetsRequirement(analysis, one.get(), changes), "internal districts excluded");
    f.zones[1].internal = false;
    state.pillaged = false;
    yields.ChangeBaseYieldChange(2, 3);
    yields.ChangeAdjacencyYieldModifier(2, 100);
    check(yields.GetAdjacencyYield(2, true) == 6 && !good.MeetsRequirement(analysis, four.get(), changes) &&
          !analysis.DistrictInstance, "unmodified gold adjacency below four");
    yields.ChangeBaseYieldChange(2, 1);
    check(good.MeetsRequirement(analysis, four.get(), changes) && analysis.DistrictInstance == &district,
          "threshold equality publishes the actual district");
    state.pillaged = true;
    check(!good.MeetsRequirement(analysis, four.get(), changes) && analysis.DistrictInstance == &district,
          "failure leaves the prior district pointer intact");

    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    auto factory = std::make_shared<Modifiers::EffectFactory>();
    factory->type = MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_BUILDING");
    bindings.modifiers.effects.push_back(factory);
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), factory->type, MakeHash("OWNER_PRODUCTION")});
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& system = effects.GetRequirementSystem();
    const auto add = [&](const char* id, const char* key, const GameEffects::ArgumentList& args) {
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(key));
        leaf->arguments = args;
        system.AddRequirementDefinition(leaf);
    };
    add("HUB", "REQUIREMENT_CITY_HAS_DISTRICT", type);
    add("ONE", "REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS", {{"Amount", "1"}});
    add("GOLD", "REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT", high);
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"HUB", "ONE", "GOLD"}, "HUB_REQUIREMENTS", MakeHash("REQUIREMENTSET_TEST_ALL")));
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "HUB_BONUS";
    definition->type = MakeHash("OWNER_PRODUCTION");
    definition->subject_set = "HUB_REQUIREMENTS";
    definition->arguments.emplace_back("Amount", "2");
    ModifierAnalyzer mod;
    analysis.DistrictInstance = nullptr;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 11;
    check(defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(definition), mod) &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes) && !analysis.ExpectedBonusValue,
          "cached owner set rejects pillaged adjacency");
    state.pillaged = false;
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes) && analysis.ExpectedBonusValue == 10 &&
          analysis.DistrictInstance == &district && !changes.size() && !f.gameplay.calls,
          "repaired district enables owner production through all three requirements");
    defs.active.effects = nullptr;
}

void growthModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    global.m_valueHorizons = {5, 12, 50};
    defs.append(GetBuildingDefinitions());
    defs.append(GetImprovementDefinitions());
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 1);
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 0.5f);

    // Project the Hanging Gardens and Grand Bazaar rows into a simple candidate.
    // Isolate population from the unsupported built-city and nearest-city collections.
    struct Row { const char *id, *type, *collection, *effect, *amount; };
    constexpr Row rows[]{
        {"HANGING_GARDEN_ADDGROWTH", "MODIFIER_PLAYER_CITIES_ADJUST_CITY_GROWTH",
         "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_GROWTH", "15"},
        {"FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER", "MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING",
         "COLLECTION_OWNER", "EFFECT_ADJUST_BUILDING_HOUSING", "2"},
        {"OWNER_POPULATION", "TEST_OWNER_POPULATION", "COLLECTION_OWNER", "EFFECT_ADJUST_CITY_POPULATION", "2"},
        {"CAPITAL_ENTERTAINMENT", "MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_CITY_ENTERTAINMENT",
         "COLLECTION_PLAYER_CAPITAL_CITY", "EFFECT_ADJUST_CITY_ENTERTAINMENT", "1"},
        {"GRANDBAZAAR_AMENITIES_LUXURIES", "MODIFIER_SINGLE_CITY_ADJUST_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY",
         "COLLECTION_OWNER", "EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY", "1"},
        {"OWNER_HOUSING", "MODIFIER_SINGLE_CITY_ADJUST_IMPROVEMENT_HOUSING",
         "COLLECTION_OWNER", "EFFECT_ADJUST_IMPROVEMENT_HOUSING", "2"}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (const auto* key : {"COLLECTION_PLAYER_CITIES", "COLLECTION_PLAYER_CAPITAL_CITY"}) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(key);
        bindings.modifiers.collections.push_back(collection);
    }
    for (const auto& row : rows) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({MakeHash(row.collection), effect->type, MakeHash(row.type)});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    auto& buildings = global.m_buildingModifiers;
    auto& list = buildings.emplace_back();
    list.reserve(5);
    auto& improvements = global.m_improvementModifiers;
    auto& improvement = improvements.emplace_back().emplace_back();
    AiMapChanges changes;
    GameModifierAnalysis analysis;
    auto init = [&](ModifierAnalyzer& analyzer, const Row& row) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = row.id;
        definition->type = MakeHash(row.type);
        definition->arguments.emplace_back("Amount", row.amount);
        check(global.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), analyzer) &&
              !analyzer.EffectAnalyzer->InitializeData({{"Amount", "0"}}) &&
              !analyzer.EffectAnalyzer->Analyze(analysis, nullptr, changes), "growth effect dispatch, amount and data");
    };
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    f.cities.players[0].Reserve(1);
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    auto score = [&] {
        return ValueManager::Value(GameCore::BuildingTypes{0}, {}, 2, 12, owner, f.record, PlotCoord::Default(), changes).raw;
    };
    init(list.emplace_back(), rows[0]);
    analysis.Yield = GameCore::YieldTypes{1};
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    const auto& growth = list[0];
    check(growth.EffectAnalyzer->Analyze(analysis, growth.EffectAnalyzerData, changes) &&
          analysis.Yield == GameCore::YieldTypes{1} && analysis.ExpectedBonusValue == 2,
          "absent city uses two food and preserves the selected yield");
    analysis.Player = &owner;
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, growth, changes) && analysis.Yield == GameCore::YieldTypes{-1} &&
          analysis.ExpectedBonusValue == 18 && score() == 18 * 256,
          "Q8 growth uses seven surplus food plus four separately rounded padded cities");
    init(list.emplace_back(), rows[1]);
    check(score() == (18 + 64) * 256, "housing uses the current food curve and floors after clipping the interval");
    init(list.emplace_back(), rows[2]);
    check(score() == (18 + 64 + 39) * 256, "one-time population adds two successive food thresholds");
    analysis.City = &f.record;
    analysis.DiscountRate = 2;
    analysis.StartTurn = 1;
    analysis.ExpectedBonusValue = 0;
    const auto* population = list[2].EffectAnalyzer;
    check(population->Analyze(analysis, list[2].EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 38,
          "population is discounted once at the start turn");
    const std::unique_ptr<GameEffectAnalysis::AnalysisData> loss(population->InitializeData({{"Amount", "-1"}}));
    check(population->Analyze(analysis, loss.get(), changes) && analysis.ExpectedBonusValue == 38,
          "negative population does not refund food");
    init(list.emplace_back(), rows[3]);
    f.record.identity.capital = true;
    check(score() == 131 * 256, "capital receives one discounted amenity");
    init(list.emplace_back(), rows[4]);
    check(score() == invalid_value, "missing resource plots invalidate the whole bid");
    f.rules.cities.push_back(f.local);
    f.defs.resources = {{400, MakeHash("RESOURCECLASS_LUXURY"), "RESOURCECLASS_LUXURY"}};
    f.plot_player.unlocked = {true};
    f.record.yields.emplace(f.record.city, f.record.citizens, f.record.queue, f.rules, f.local);
    f.record.resources.Initialize(f.record, f.cities.plots);
    for (int direction : {0, 1}) {
        const auto index = f.map.GetAdjacentPlot(center, direction)->index;
        f.rules.plots.at(index).resource = 0;
        f.cities.plots.at(index).owner = 0;
        f.cities.plots.at(index).working = f.record.key;
    }
    check(score() == 151 * 256, "two visible working plots count twice even for the same luxury type");
    f.cities.plots.at(f.map.GetAdjacentPlot(center, 1)->index).working.reset();
    check(score() == 141 * 256, "unworked luxury no longer adds an amenity");

    init(improvement, rows[5]);
    analysis.Player = nullptr;
    check(!improvement.EffectAnalyzer->Analyze(analysis, improvement.EffectAnalyzerData, changes),
          "improvement housing needs the player");
    auto& map = city.map;
    const auto* plot = map.BorrowPlot(f.local.center);
    changes.emplace_back().PlotIndex = f.local.center;
    check(ValueManager::Value(GameCore::ImprovementTypes{0}, {}, 2, 12, plot, f.record, changes).raw == 69 * 256 &&
          changes.size() == 1 && !f.gameplay.calls && f.queue.IsEmpty(),
          "owner improvement adds the same housing forecast to its five pseudo-yields");
    defs.active.effects = nullptr;
}

void buildingValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    struct Restore {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) context = GameCore::Context::Globals::ms_pkCurrentContext;
        GameCore::Game::Instance* game = GameCore::Context::Globals::GetGame();
        ~Restore() {
            GameCore::Context::Globals::ms_pkCurrentContext = context;
            GameCore::Context::Globals::ms_pkCurrentGame = game;
        }
    } restore;
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::Instance active;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    auto& global = catalog.global_ai;
    active.global_ai = &global;
    global.m_valueHorizons = {5, 12, 50};
    auto& modifiers = global.m_buildingModifiers;
    modifiers.emplace_back();
    auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows) -> T& {
        auto row = std::make_unique<T>();
        auto& ref = *row;
        row->SetCollectionIndex(rows.GetCount());
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
        return ref;
    };
    append(GetCivilizationLevelDefinitions()).m_CivilizationLevelTypeHash = Religion::minor_level;
    auto& district = append(GetDistrictDefinitions());
    district.SetIsInternalOnly(true);
    auto& food = append(GetYieldDefinitions());
    food.SetDefaultValue(1.0f);
    append(GetYieldDefinitions()).SetDefaultValue(1.0f);
    append(GetYieldDefinitions()).SetDefaultValue(0.5f);
    GameCore::Definition::Building_YieldChange change;
    change.SetYieldReference(&food);
    change.SetYieldChange(1);
    auto& granary = append(GetBuildingDefinitions());
    granary.SetPrereqDistrictReference(&district);
    granary.m_YieldChanges.push_back(&change);
    granary.SetHousing(2);

    Fixture f;
    f.manager.buildings.resize(1);
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    auto& strategy = city.strategy;
    PlayerBuildingProduction production;
    production.build_buildings = {0};
    f.buildings.player = &production;
    auto& def = f.building_defs[0];
    def.rules.prerequisite_district = 0;
    def.rules.cost = 10;
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    auto& evaluator = ai.evaluators.front();
    const GameCore::BuildingTypes type{0};
    const auto noPlot = PlotCoord::Default();
    AiMapChanges changes;
    // At populations two and three the forecast loses 3.5 and 3.75 food.
    // Two housing restores both, with double weight from turns 3 and 9.
    constexpr int housing = 2 * (6 * 896 + 3 * 960);
    constexpr int score = housing + 10 * 256;
    check(&global.GetBuildingModifierAnalyzers() == &modifiers &&
          ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, 2, 2, 12).GetRaw() == housing &&
          ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, 2, 10, 12).GetRaw() == 4 * 960,
          "housing intervals use forecast loss and clip at production completion");
    check(ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).GetRaw() == score &&
          !changes.size() && ValueManager::NetValue(type, {}, 12, 12, owner, f.record, noPlot).GetRaw() == invalid_value &&
          ValueManager::NetValue(type, {}, 2, 12, owner, f.record, center).GetRaw() == invalid_value,
          "ordinary building leaves the map unchanged, placement and expired horizon are unsupported");
    evaluator.Execute(0);
    int best = 0;
    check(ai.GetBestBuilding(best, true, false) == 0 && best == score && ai.BuildingValue(0, nullptr) == score &&
          !evaluator.GetEvaluation().CanPlaceBuilding, "five production per turn yields a selectable center building");
    auto& planner = strategy.GetCityPlanner();
    auto& preferences = planner.wonderPreferences();
    preferences.push_back(INT32_MAX);
    check(planner.GetWonderPreference(type) == BuildingPreference{1} &&
          ai.GetBestBuilding(best, true, false) == 0 && best == score * 2 &&
          ai.BuildingValue(0, nullptr) == score, "ordinary building uses the live center row and positive planner sign");
    preferences[0] = INT32_MIN;
    check(planner.GetWonderPreference(type) == BuildingPreference{-1} &&
          ai.GetBestBuilding(best, true, false) == 0 && best == score / 2,
          "changing the bound planner affects the next selection without reevaluation");
    preferences[0] = 0;
    granary.SetOuterDefenseStrength(2);
    check(planner.GetWonderPreference(type) == BuildingPreference{0} &&
          ai.GetBestBuilding(best, true, true) == 0 && best == score, "neutral preference and live defensive definition");
    granary.SetOuterDefenseStrength(0);
    granary.SetIsMustPurchase(true);
    check(ai.GetBestBuilding(best, true, false) == -1 && ai.GetBestBuilding(best, false, false) == 0 &&
          best == score, "live purchase restriction only rejects immediate production");
    GameCore::Definition::Yield faith;
    faith.SetCollectionIndex(f.defs.types.faith);
    granary.SetPurchaseYieldReference(&faith);
    granary.SetCost(65);
    f.record.gold.Initialize(f.record, {5, 3, 2, 0});
    f.record.gold.ChangeBuildingCostModifier(0, 20);
    auto& balance = f.faith.players[0].faith_q8;
    balance = 100 * 256 - 1;
    const auto calls = f.gameplay.calls;
    check(ai.GetBestBuilding(best, false, false) == 0 && best == score,
          "one Q8 unit short of the discounted and rounded faith quote");
    ++balance;
    check(ai.GetBestBuilding(best, false, false) == 0 && best == 5 * score &&
          balance == 100 * 256 && f.gameplay.calls == calls,
          "live purchase yield and exact balance select the faith bonus without a debit or draw");
    granary.SetCost(0);
    granary.SetPurchaseYieldReference(nullptr);
    granary.SetIsMustPurchase(false);
    granary.SetIsIsWonder(true);
    def.rules.wonder = true;
    evaluator.Execute(0);
    ai.plots.front().buildings_q8[0] = score;
    ai.plots.front().owned = ai.plots.front().can_place_building = true;
    setCityEvent(ai, 4, "wonder");
    preferences[0] = 1;
    ai.CheckForWonder();
    check(evaluator.GetEvaluation().BuildingAdjacencyBonuses[0].GetRaw() == invalid_value &&
          ai.GetBestBuilding(best, true, false) == -1 && ai.eventTrees()[4] == none,
          "city-state wonder rejection clears the live bid despite a favorable planner and stale published plot");
    granary.SetIsIsWonder(false);
    def.rules.wonder = false;
    preferences[0] = 0;
    f.queue.entries.push_back({unit});
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value, "ten-turn production switch reaches the exclusive horizon");
    f.queue.entries.front().item = building;
    f.queue.buildings_q8[0] = 4 * 256;
    f.queue.overflow_q8 = 256;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == score + 256 && ai.GetBestBuilding(best, true, false) == -1,
          "progress and overflow shorten production without paying the switch penalty or duplicating an order");
    f.queue.entries.clear();
    f.queue.buildings_q8[0] = f.queue.overflow_q8 = 0;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {std::nullopt}};
    auto& stock = resources.Stock()[0];
    const BuildingStartCost costs[]{{0, 0, 3}};
    f.work.costs = costs;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value && ai.GetBestBuilding(best, true, false) == -1 &&
          ValueManager::NetValue(type, {}, 2, 12, owner, f.record, noPlot).GetRaw() == invalid_value,
          "missing resource binding clears the previous forecast before construction checks");
    f.work.resources = &resources;
    stock.amounts[0] = 4;
    stock.reserved = 2;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == score && ai.GetBestBuilding(best, true, false) == -1,
          "shortage retains the forecast but blocks construction");
    stock.reserved = 1;
    check(ai.GetBestBuilding(best, true, false) == 0 && best == score && stock.amounts[0] == 4 && stock.reserved == 1,
          "unreserved stock permits selection without spending resources");
    production.build_buildings[0] = -1;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value, "player replacement table rejects unavailable buildings");
    production.build_buildings[0] = 0;
    auto& existing = f.record.buildings.entries[0];
    existing.location = f.local.center;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value, "intact building blocks a duplicate");
    existing.pillaged = true;
    check(ValueManager::NetValue(type, {}, 2, 12, owner, f.record, noPlot).GetRaw() == 2 * score,
          "repair doubles the entire value including housing");
    existing.location = -1;
    existing.pillaged = false;
    granary.SetHousing(0);
    granary.SetMaintenance(1);
    f.rates.effects[0].modifier_percent = 25;
    f.rates.ChangeYieldModifier(0, 0, 50);
    f.rates.ChangeYieldChange(0, 1, 1);
    owner.era = 1;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == 10 * (480 + 256 + 256 - 128),
          "combined city and building percentages precede extra yields, player era and normalized maintenance");
    changes.emplace_back().PlotIndex = f.local.center;
    check(ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).GetRaw() == ai.BuildingValue(0, nullptr) &&
          changes.size() == 1 && changes[0].PlotIndex == f.local.center, "valuation preserves earlier map changes");
    preferences[0] = -1;
    granary.SetEntertainment(1);
    evaluator.Execute(0);
    check(ai.GetBestBuilding(best, true, false) == -1 && best == invalid_value,
          "halving an unresolved score must not create a selectable building");
    check(ai.BuildingValue(0, nullptr) == invalid_value && !f.gameplay.calls && f.queue.IsEmpty(),
          "unresolved amenity clears the bid without gameplay RNG or construction");

    const auto addWeight = [](const char* name) -> GameCore::Definition::PseudoYield& {
        auto& weights = const_cast<GameCore::Definition::PseudoYieldCollection&>(GetPseudoYieldDefinitions());
        auto row = std::make_unique<GameCore::Definition::PseudoYield>();
        auto& ref = *row;
        row->SetCollectionIndex(weights.GetCount());
        row->SetPseudoYieldType(name);
        weights.push_back(std::move(row));
        return ref;
    };
    auto& happiness = addWeight("PSEUDOYIELD_HAPPINESS");
    addWeight("PSEUDOYIELD_GOLDENAGE_POINT").SetDefaultValue(0.5f);
    amenityValues(f, happiness);
    preferences[0] = 0;
    granary.SetEntertainment(3);
    granary.SetRegionalRange(1);
    const auto base = 10 * (480 + 256 + 256 - 128);
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == base + 30 * 256,
          "local entertainment always adds one amenity even with three on the row");
    granary.SetRegionalRange(2);
    auto& second = f.add(131073, {center.x + 2, center.y});
    second.growth.amenities.civics = 1;
    auto& distant = f.add(196610, {center.x + 3, center.y});
    check(ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).raw == invalid_value,
          "in-range city needs a live build AI");
    (void)f.manager.state(second.GetID());
    check(ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).raw == base + 50 * 256 &&
          !distant.m_pCityBuildAI, "inclusive range ignores unbound distant city and caps discounted sum");
    second.queue.effects.delayed_death = true;
    check(ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).raw == base + 30 * 256 &&
          !f.gameplay.calls && f.queue.IsEmpty(), "dying city receives no regional bonus");

    granary.SetEntertainment(0);
    f.work.costs = {};
    auto& extra = append(GetBuilding_XP2Definitions());
    extra.SetBuildingReference(&granary);
    extra.SetRequiredPower(2);
    const auto buildingValue = [&] {
        return ValueManager::Value(type, {}, 2, 12, owner, f.record, noPlot, changes).raw;
    };
    const auto powerValue = [&](int change) {
        return ValueManager::PowerValue(owner, f.record, change, {}, 2, 12).raw;
    };
    auto& power = f.record.turn.power;
    check(!powerValue(0) && powerValue(1) == invalid_value && powerValue(-2) == invalid_value &&
          buildingValue() == invalid_value, "missing scientist weight or active fuel accounts rejects the affected bid");
    addWeight("PSEUDOYIELD_GPP_SCIENTIST").SetDefaultValue(1.5f);
    power.m_xFreePower.raw = 256;
    power.free_percent = 100;
    check(powerValue(1) == 10 * 384 && !powerValue(-2) && buildingValue() == base * 2,
          "modified free power covers exact demand and ordinary regional buildings include a dying neighbor");
    power.m_xRequiredPowerTotal.raw = 513;
    power.m_xTemporaryPower.raw = 1;
    check(f.rates.GetYield(1) == 1280 && powerValue(1) == 6400 && powerValue(2) == 7680,
          "temporary supply cannot hide a free-power deficit, larger discounted scientist value wins");
    f.rates.locked = true;
    f.rates.cache[1] = 1283;
    check(powerValue(1) == 6410 && ValueManager::PowerValue(owner, f.record, 1, 2, 1, 1).raw == 630,
          "half of odd Q8 production rounds down before stream or fixed discount");
    f.rates.locked = false;

    auto& coal = append(GetResourceDefinitions());
    auto& oil = append(GetResourceDefinitions());
    auto& oilRule = append(GetResource_ConsumptionDefinitions());
    oilRule.SetResourceReference(&oil);
    oilRule.SetPowerProvided(2);
    auto& coalRule = append(GetResource_ConsumptionDefinitions());
    coalRule.SetResourceReference(&coal);
    coalRule.SetPowerProvided(1);
    GameCore::Player::Resources fuels{Simulation::Economic{100}, {coalRule, oilRule}};
    GameCore::Player::Influence influence;
    auto& grants = f.roster.grants;
    PlayerUpkeep upkeep{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, fuels};
    struct RestoreUpkeep {
        PlayerUpkeep*& binding;
        PlayerUpkeep* saved = binding;
        ~RestoreUpkeep() { binding = saved; }
    } restoreUpkeep{f.roster.manager.upkeep};
    f.roster.manager.upkeep = &upkeep;
    f.work.resources = &fuels;
    auto& coalStock = fuels.Stock()[0];
    coalStock.amounts[0] = 4;
    fuels.ChangeAccumulatedResourcesPerTurn(0, 1);
    fuels.ChangeAccumulatedResourcesPerTurn(1, -1);
    check(powerValue(-1) == 0 && powerValue(-2) == -6400 && buildingValue() == 2 * base - 6400,
          "only positive fuel rates cover the added load, stock does not cancel an unscaled regional penalty");
    fuels.ChangeAccumulatedResourcesPerTurn(1, 2);
    check(!powerValue(-3) && powerValue(-4) == -6400, "referenced fuels combine to exactly three power");
    extra.SetResourceTypeConvertedToPowerReference(&coal);
    coalStock.amounts[1] = 8;
    coalStock.reserved = 4;
    check(buildingValue() == 0, "imported and reserved fuel cannot run the plant");
    extra.SetRequiredPower(4);
    check(buildingValue() == -6400, "unavailable fuel clears regional income before applying added demand");
    extra.SetRequiredPower(0);
    coalStock.reserved = 3;
    second.turn.power.m_xRequiredPowerTotal.raw = 1;
    distant.turn.power.m_xRequiredPowerTotal.raw = 256;
    check(buildingValue() == 2 * base, "plant includes its own powered city and the deficient city at range");
    second.turn.power.m_xTemporaryPower.raw = 1;
    evaluator.Execute(0);
    check(buildingValue() == base && ai.BuildingValue(0, nullptr) == base && !f.gameplay.calls &&
          f.queue.IsEmpty() && coalStock.amounts[0] == 4 && coalStock.reserved == 3 && changes.size() == 1,
          "temporary power excludes the neighbor without spending fuel, drawing RNG or ordering construction");
}

void districtValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using Hex = FoundCity::CityHexspace;
    struct Restore {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) context = GameCore::Context::Globals::ms_pkCurrentContext;
        GameCore::Game::Instance* game = GameCore::Context::Globals::GetGame();
        const GameCore::Game::GlobalParameters* parameters = GameCore::Context::Globals::GetParameters();
        ~Restore() {
            GameCore::Context::Globals::ms_pkParameters = parameters;
            GameCore::Context::Globals::ms_pkCurrentContext = context;
            GameCore::Context::Globals::ms_pkCurrentGame = game;
        }
    } restore;
    GameCore::Context::Globals::ms_pkParameters = nullptr;
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::Instance active;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    auto& global = catalog.global_ai;
    active.global_ai = &global;
    global.m_defaultAiDiscount = 0;
    global.m_valueHorizons = {5, 21, 50};
    auto& modifiers = global.m_districtModifiers;
    modifiers.emplace_back();
    modifiers.emplace_back();
    auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows) -> T& {
        auto row = std::make_unique<T>();
        auto& ref = *row;
        row->SetCollectionIndex(rows.GetCount());
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
        return ref;
    };
    auto& level = append(GetCivilizationLevelDefinitions());
    level.m_CivilizationLevelTypeHash = Religion::minor_level;
    append(GetDistrictDefinitions()).SetIsInternalOnly(true);
    auto& district = append(GetDistrictDefinitions());
    district.SetIsOnePerCity(true);
    append(GetEraDefinitions()).SetChronologyIndex(0);
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GetYieldDefinitions());
    for (const auto* name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetCollectionIndex(yields.GetCount());
        row->SetYieldType(name);
        row->SetDefaultValue(yields.GetCount() == 2 ? 1.5f : 1.0f);
        yields.push_back(std::move(row));
    }
    auto& weight = append(GetPseudoYieldDefinitions());
    weight.SetPseudoYieldType("PSEUDOYIELD_DISTRICT");
    weight.SetDefaultValue(2.0f);
    auto& prerequisite = append(GetBuildingDefinitions());
    prerequisite.SetPrereqDistrictReference(&district);
    auto& dependent = append(GetBuildingDefinitions());
    dependent.SetPrereqDistrictReference(&district);
    dependent.SetIsMustPurchase(true);
    prerequisite.m_DependentBuildingCollection.push_back(&dependent);
    auto& wonder = append(GetBuildingDefinitions());
    wonder.SetIsRequiresPlacement(true);
    wonder.SetIsIsWonder(true);
    wonder.SetAdjacentDistrictReference(&district);

    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    f.game.allocation = {0};
    f.game.grants = &f.grants;
    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.era = 0;
    f.record.citizens.parent = &f.record;
    f.defs.districts = {{py::city_center}, {301}};
    f.queue.districts_q8 = {0, 0};
    f.queue.district_multipliers_q8 = {256, 256};
    f.queue.zoning_plots = {-1, -1};
    f.zoning.center = f.local.center;
    f.queue.adjacent_city_river_district_q8 = 512;
    f.zoning.river_crossing = [](int) { return true; };
    PlayerBuildingProduction replacements;
    replacements.build_buildings = {0, 1, 2};
    f.buildings.player = &replacements;
    GameCore::Map::Player::Visibility::Manager visibility(f.game);
    visibility.Initialize(44, 26, true, false);
    visibility.InitializePlayer(0);
    f.game.visibility = &visibility;
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    f.game.GetSignals().build = &builder;
    Wonders::World land{builder};
    Harvest::World harvest{builder, visibility};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    f.cities.terrain_builder = &terrain;
    DistrictConstruction::World placement{land, f.zones};
    placement.players[0] = &f.zone_player;
    DistrictConstruction::Construction sites{placement, f.record};
    f.zoning.sites = &sites;
    py::DistrictState state{0, true};
    DistrictWork cityCenter{state, f.local.center};
    f.zoning.districts.push_back(&cityCenter);
    auto& central = f.rules.plots.at(f.local.center);
    central.owner = 0;
    central.city_id = first;
    central.district = &state;
    const auto* site = Hex::GetPlotFromCityIndex(f.map, f.record, 1);
    auto& tile = f.rules.plots.at(site->index);
    tile.owner = 0;
    tile.city_id = first;
    auto& view = visibility.EditVisibility(0);
    view.SetGroupRevealed(Visibility::combined, f.local.center, true);
    view.SetGroupRevealed(Visibility::combined, site->index, true);
    GrandStrategic strategy;
    owner.grand_strategic_ai = &strategy;
    auto& planner = strategy.GetCityPlanner();
    auto& prefs = planner.EditDistrictPreferences();
    prefs.resize(2);
    prefs[1] = -7;
    const GameCore::DistrictTypes type{1};
    auto& ai = f.ai();
    ai.evaluation.plots = nullptr;
    f.manager.tech_ready = f.manager.policy_ready = f.manager.diplomacy_ready = true;
    ai.DoOffTurn([] { return Status::idle; });
    check(&global.GetDistrictModifierAnalyzers() == &modifiers &&
          ai.GetCityPlanner() == &std::as_const(strategy).GetCityPlanner() &&
          planner.GetDistrictPreference(type) == BuildingPreference{-1} &&
          !ai.plots.at(1).can_build_district && ai.DistrictValue(1, site) == invalid_value,
          "negative planner entry excludes district during city-state off-turn");
    const GameCore::Map::Plot::Instance plot{terrain, *site};
    AiMapChanges changes;
    check(ValueManager::Value(type, {}, 21, 21, &plot, f.record, changes).GetRaw() == invalid_value &&
          !changes.size() && ValueManager::NetValue(type, {}, 22, 21, &plot, f.record).GetRaw() == invalid_value,
          "expired district horizons do not append simulated construction");
    // Forty production at five per turn. The forced plot doubles the rate.
    prefs[1] = 0;
    auto& evaluator = ai.evaluators.at(1);
    evaluator.Execute(0);
    check(planner.GetDistrictPreference(type) == BuildingPreference{0} &&
          ValueManager::Value(type, {}, 4, 21, &plot, f.record, changes).GetRaw() == 34 * 256 &&
          changes.size() == 1 && changes[0].AddedDistrict == type && changes[0].PlotIndex == site->index &&
          ai.DistrictValue(1, site) == 34 * 256 && ai.plots[1].can_build_district && !tile.district,
          "district timing, pseudo-yield stream, hypothetical map change and published neutral bid");
    f.zones[1].technology = f.zones[1].civic = 0;
    evaluator.Execute(0);
    check(ai.DistrictValue(1, site) == invalid_value, "unresolved prerequisites clear the former district bid");
    GameCore::AI::Research science;
    CultureAi culture;
    auto& grants = f.roster.grants;
    grants.techs.queue = grants.culture.queue = {1};
    ImprovementTimingTest::Bind(science, culture, owner);
    owner.research_ai = &science;
    owner.culture_ai = &culture;
    evaluator.Execute(0);
    check(ai.DistrictValue(1, site) == 24 * 256, "five civic turns precede four turns of district production");
    grants.techs.queue = {3};
    evaluator.Execute(0);
    check(ai.DistrictValue(1, site) == 16 * 256, "nine tech turns replace the shorter civic delay");
    f.zones[1].civic = 3;
    grants.culture.queue = {3};
    evaluator.Execute(0);
    check(ai.DistrictValue(1, site) == invalid_value, "late unlock and production exceed the district horizon");
    f.zones[1].technology = f.zones[1].civic = -1;
    grants.techs.queue.clear();
    grants.culture.queue.clear();
    owner.research_ai = nullptr;
    owner.culture_ai = nullptr;

    const auto bid = [&] { return ValueManager::NetValue(type, {}, 4, 21, &plot, f.record).raw; };
    const auto beforePurchase = ValueManager::NetValue(type, 2, 2, 21, &plot, f.record);
    tile.owner = -1;
    tile.city_id = UINT32_MAX;
    f.record.EditGold().plot_cost_modifier = -20;
    f.record.EditGold().terrain_modifiers.assign(3, -50);
    strategy.yieldSensitivityBoosts().resize(3);
    strategy.yieldSensitivityBoosts()[2].raw = 256;
    // At full progress the first ring costs 125, then 100 and 50 after modifiers.
    evaluator.Execute(0);
    check(f.record.GetGold().GetPlotPurchaseCost(site->location, false, f.record, builder) == 50 &&
          ai.plots[1].can_purchase && ai.DistrictValue(1, site) == (34 - 75) * 256 &&
          ValueManager::NetValue(type, 2, 2, 21, &plot, f.record).raw == beforePurchase.raw - 75 * 248,
          "unowned bid subtracts the live quote at start without player gold sensitivity");
    central.owner = -1;
    check(bid() == 34 * 256 + 384, "failed adjacency quote enters district valuation as signed minus one");
    central.owner = 0;
    tile.owner = 0;
    tile.city_id = first;
    strategy.yieldSensitivityBoosts()[2].raw = 0;
    f.record.EditGold().plot_cost_modifier = 0;
    f.record.EditGold().terrain_modifiers.clear();
    prefs[1] = 9;
    evaluator.Execute(0);
    check(planner.GetDistrictPreference(type) == BuildingPreference{1} && ai.DistrictValue(1, site) == 51 * 256,
          "positive preference applies one and a half to the live district bid");
    auto& origin = ai.evaluators.front().GetEvaluation();
    origin.BuildingAdjacencyBonuses[0].SetRaw(513);
    origin.BuildingAdjacencyBonuses[1].SetRaw(261);
    origin.DistrictPresentValue[1].SetRaw(17);
    ai.evaluators[2].GetEvaluation().DistrictPresentValue[1].SetRaw(0);
    ai.evaluators[3].GetEvaluation().DistrictPresentValue[1].SetRaw(-7);
    f.queue.entries.push_back({unit});
    f.manager.DoTurnActivate(ai.priority(), true, f.gameplay);
    PlotCoord chosen = PlotCoord::Default();
    check(ai.GetBestDistrict(chosen, f.gameplay) == 1 && chosen == site->location &&
          ai.DistrictValue(1, site) == 51 * 256 + 513 && ai.plots[0].districts_q8[1] == 513 &&
          ai.plots[2].districts_q8[1] == 0 && ai.plots[3].districts_q8[1] == -7 &&
          ai.BuildingValue(0, nullptr) == 774 && !f.gameplay.calls,
          "first activation aggregates before dependent edit, replaces positive center and skips nonpositive plots");
    f.manager.DoTurnActivate(ai.priority(), false, f.gameplay);
    check(ai.DistrictValue(1, site) == 51 * 256 + 513, "reactivation does not double count district value");
    GameCore::Definition::MutuallyExclusiveBuilding link;
    link.SetMutuallyExclusiveBuildingReference(&dependent);
    prerequisite.m_MutuallyExclusiveBuildingReference.push_back(&link);
    f.record.buildings.entries[1].location = f.local.center;
    ai.CalculateDistrictValues();
    check(ai.BuildingValue(0, nullptr) == 1035 && ai.DistrictValue(1, site) == 51 * 256 + 513,
          "owned exclusion suppresses only district contribution");
    prerequisite.SetMutuallyExclusiveBuildingReference({});

    // Isolate the placement search from the pending wonder value producer.
    auto& firstSite = const_cast<CityPlotInfo&>(evaluator.GetEvaluation());
    auto& secondSite = const_cast<CityPlotInfo&>(ai.evaluators[2].GetEvaluation());
    firstSite.CanPlaceBuilding = secondSite.CanPlaceBuilding = true;
    secondSite.Owned = true;
    firstSite.BuildingAdjacencyBonuses[2].SetRaw(-3);
    secondSite.BuildingAdjacencyBonuses[2].SetRaw(-3);
    auto& neighbor = const_cast<CityPlotInfo&>(ai.evaluators.at(firstSite.Neighbors[0]).GetEvaluation());
    neighbor.CanBuildDistrict = true;
    neighbor.DistrictPresentValue[1].SetRaw(-5);
    FixedPointT<8> current;
    current.SetRaw(99);
    const GameCore::BuildingTypes target{2};
    chosen = center;
    check(!ai.GetBestLocationFor(GameCore::BuildingTypes{0}, &chosen, &current) && current.GetRaw() == 99 &&
          chosen == center, "unplaced building leaves both outputs untouched");
    const auto* found = ai.GetBestLocationFor(target, &chosen, &current);
    check(found && &found->plot == site && current.GetRaw() == -3 && chosen == neighbor.Location &&
          ai.BuildingValue(2, site) == -3 && ai.BuildingValue(2, nullptr) == 0,
          "negative placement bid, first tied site and first valid district neighbor");
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(8)->Initialize(8, &callbacks);
    evaluator.GetReservation().Controller = 8;
    secondSite.CanPlaceBuilding = false;
    current.SetRaw(99);
    check(!ai.GetBestLocationFor(target, nullptr, &current) && current.GetRaw() == 99,
          "active reservation rejects the remaining placement");
    evaluator.GetReservation().Controller = none;
    py::DistrictState completed{1, true};
    DistrictWork existing{completed, site->index};
    f.zoning.districts.push_back(&existing);
    chosen = PlotCoord::Default();
    check(ai.GetBestLocationFor(target, &chosen, nullptr) == found && !chosen.IsValid(),
          "existing required district leaves neighbor output alone");
    ai.CalculateDistrictValues();
    check(ai.DistrictValue(1, site) == 51 * 256 + 513, "complete intact district suppresses prerequisite bonus");
    tile.district = &completed;
    completed.pillaged = true;
    ai.CalculateDistrictValues();
    check(ai.DistrictValue(1, site) == 51 * 256 + 513 + 1296, "all pillaged restores prerequisite bonus");
    check(ValueManager::NetValue(type, {}, 4, 21, &plot, f.record).GetRaw() == 68 * 256,
          "pillaged district doubles the complete net value");
    completed.pillaged = false;
    evaluator.Execute(0);
    check(ai.DistrictValue(1, site) == invalid_value && !ai.plots[1].can_build_district && !f.gameplay.calls,
          "completed district invalidates the former bid");

    tile.district = nullptr;
    f.zoning.districts.pop_back();
    auto& districts = f.zone_player;
    owner.districts = &districts;
    GameCore::YieldTypes yield{1};
    check(!districts.GetDistrictCreationYield(yield, type, &plot) && yield == GameCore::YieldTypes{-1},
          "empty creation list clears the output yield");
    districts.AddDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(0), 20, false, false,
        GameCore::ImprovementTypes(-1));
    districts.AddDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(1), 20, false, true,
        GameCore::ImprovementTypes(1));
    districts.AddDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(1), -5, true, false,
        GameCore::ImprovementTypes(-1));
    districts.AddDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(1), 0, false, false,
        GameCore::ImprovementTypes(-1));
    districts.AddDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(1), 0x40000000, true, true,
        GameCore::ImprovementTypes(0));
    districts.AddDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1), 3, true, true,
        GameCore::ImprovementTypes(0));
    tile.improvement = 0;
    tile.appeal = -2;
    yield = GameCore::YieldTypes{0};
    check(!districts.GetDistrictCreationYield(yield, type, &plot) && yield == GameCore::YieldTypes{-1},
          "negative appeal skips even negative amounts after district and improvement filtering");
    districts.AddDistrictCreateYield(GameCore::YieldTypes(0), GameCore::DistrictTypes(1), 17, false, false,
        GameCore::ImprovementTypes(1));
    tile.appeal = 0;
    check(districts.GetDistrictCreationYield(yield, type, &plot) == 17 && yield == GameCore::YieldTypes{0},
          "zero appeal skips scaled grants and leaves unconditional grants eligible");
    tile.appeal = 2;
    check(districts.GetDistrictCreationYield(yield, type, &plot) == 6 && yield == GameCore::YieldTypes{2},
          "signed 32-bit overflow is skipped and the first positive product wins");

    append(GetImprovementDefinitions());
    auto improvementWeight = std::make_unique<GameCore::Definition::PseudoYield>();
    improvementWeight->SetCollectionIndex(GetPseudoYieldDefinitions().GetCount());
    improvementWeight->SetPseudoYieldType("PSEUDOYIELD_IMPROVEMENT");
    improvementWeight->SetDefaultValue(1.0f);
    const_cast<GameCore::Definition::PseudoYieldCollection&>(GetPseudoYieldDefinitions()).push_back(std::move(improvementWeight));
    auto& improvementModifiers = global.m_improvementModifiers;
    improvementModifiers.emplace_back();
    // Seventeen periods of district income less the displaced improvement, plus six units at 1.5.
    check(ValueManager::NetValue(type, {}, 4, 21, &plot, f.record).raw == (34 - 17 + 9) * 256,
          "intact improvement replacement includes a single normalized creation yield");
    const auto discounted = ValueManager::NetValue(type, FixedPointT<8>{2}, 2, 21, &plot, f.record);
    tile.pillaged = true;
    check(ValueManager::NetValue(type, {}, 4, 21, &plot, f.record).raw == 34 * 256,
          "pillaged improvement skips both displacement and creation yield");
    tile.pillaged = false;
    tile.improvement = -1;
    check(ValueManager::NetValue(type, {}, 4, 21, &plot, f.record).raw == 34 * 256,
          "unimproved plot skips even unconditional creation yields");
    tile.improvement = 0;
    districts.RemoveDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1));
    districts.RemoveDistrictCreateYield(GameCore::YieldTypes(0), GameCore::DistrictTypes(1));
    const auto baseline = ValueManager::NetValue(type, FixedPointT<8>{2}, 2, 21, &plot, f.record);
    check(baseline.raw != invalid_value && discounted.raw == baseline.raw + 9 * 248 &&
          tile.improvement == 0 && !f.gameplay.calls, "one-time bonus discounted at start without a grant or RNG");
    tile.improvement = -1;
    tile.feature = 0;
    f.defs.features.resize(1);
    auto& feature = append(GetFeatureDefinitions());
    feature.SetFeatureType("FEATURE_FOREST");
    check(!bid(), "incompatible permanent feature rejects district placement with zero");
    auto& extra = append(GetFeature_XP2Definitions());
    extra.SetFeatureType("FEATURE_FOREST");
    extra.SetIsValidDistrictPlacement(true);
    check(bid() == 34 * 256, "XP2 placement exception permits an otherwise permanent feature");
    feature.SetIsRemovable(true);
    auto& worker = append(GetUnitDefinitions());
    worker.SetUnitType("UNIT_BUILDER");
    worker.SetBuildCharges(3);
    GameCore::Definition::Feature_Remove removal;
    removal.SetYieldReference(yields.At(1));
    removal.SetYield(4);
    feature.removal_yields.push_back(&removal);
    GameCore::Definition::Feature_YieldChange loss;
    loss.SetYieldReference(yields.At(0));
    loss.SetYieldChange(1);
    feature.yield_changes.push_back(&loss);
    check(bid() == invalid_value, "a missing builder cost cannot become a selectable harvest bid");
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager unitManager{grants, f.training, promotions};
    grants.unit_manager = &unitManager;
    f.costs.entries[0].cost = 31;
    check(bid() == (34 + 40 - 10 - 17) * 256, "district clearing loses recurring food and one builder charge");
    district.m_RequiredFeatures.push_back(&feature);
    check(bid() == 34 * 256, "required feature avoids clearing");
    district.SetRequiredFeatures({});
    f.queue.SetModifierValidFeatureDistricts(1, 0);
    check(bid() == 34 * 256, "queue feature exception avoids clearing");
    f.queue.RemoveModifierValidFeatureDistricts(1, 0);

    tile.resource = 0;
    f.defs.resources = {{400, 500, "RESOURCECLASS_BONUS"}};
    f.defs.conditions.push_back(py::Condition{400, true});
    f.plot_player.unlocked = {false};
    auto& resource = append(GetResourceDefinitions());
    resource.SetResourceClassType("RESOURCECLASS_BONUS");
    check(bid() == 47 * 256, "hidden resource leaves the feature harvest intact");
    f.plot_player.unlocked[0] = true;
    check(!bid(), "unharvestable visible deposit discards the accumulated feature value");
    GameCore::Definition::Resource_Harvest crop;
    crop.SetYieldReference(yields.At(0));
    crop.SetAmount(30);
    resource.harvests = {&crop};
    tile.owner = -1;
    check(bid() == (47 + 30 - 10) * 256 - 125 * 384,
          "both harvests and both builder charges accumulate with the signed purchase cost");
    tile.owner = 0;
    tile.improvement = 0;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
    PlayerUpkeep upkeep{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    check(bid() == (47 + 20 - 17) * 256 && tile.feature == 0 && tile.resource == 0 &&
          tile.improvement == 0 && !tile.district && !stock.Stock()[0].reserved &&
          grants.treasury.GetGoldBalance() == 600 * gold && !f.gameplay.calls,
          "district replacement keeps prior harvests without changing the plot, stock, treasury or RNG");
    auto luxury = std::make_unique<GameCore::Definition::PseudoYield>();
    luxury->SetCollectionIndex(GetPseudoYieldDefinitions().GetCount());
    luxury->SetPseudoYieldType("PSEUDOYIELD_RESOURCE_LUXURY");
    luxury->SetDefaultValue(1.0f);
    const_cast<GameCore::Definition::PseudoYieldCollection&>(GetPseudoYieldDefinitions()).push_back(std::move(luxury));
    resource.SetResourceClassType("RESOURCECLASS_LUXURY");
    stock.Stock()[0].amounts[0] = 2;
    check(bid() == (47 + 20 - 17 + 17) * 256 && stock.Stock()[0].amounts[0] == 2 &&
          !stock.Stock()[0].reserved && !f.gameplay.calls,
          "intact improvement subtracts the signed duplicate luxury loss without spending stock");
    f.plot_player.unlocked[0] = false;
    check(bid() == (47 - 17) * 256, "hidden deposit skips both harvest and displaced access");
    f.roster.manager.upkeep = nullptr;
    grants.unit_manager = nullptr;
    global.m_improvementModifiers.clear();

    tile.improvement = tile.resource = tile.feature = -1;
    const auto* bombTarget = f.map.GetPlot(14, 8);
    const auto* bombSite = f.map.GetPlot(13, 8);
    const GameCore::Map::Plot::Instance bomb{terrain, *bombSite};
    f.rules.plots.at(bombSite->index).owner = 0;
    f.map.IterateRing(bombSite, 1, [&](const auto* p) { f.rules.plots.at(p->index).owner = 0; });
    auto& targetTile = f.rules.plots.at(bombTarget->index);
    targetTile.owner = -1;
    strategy.yieldSensitivityBoosts()[2].raw = 256;
    const auto bombValue = [&] { return ValueManager::CultureBombValue(2, 2, 21, &bomb, f.record).raw; };
    check(bombValue() == 250 * 372, "discount half a player-weighted gold before multiplying by the plot quote");
    grants.culture.AddDistrictCultureBombTrigger(1, false);
    check(ValueManager::NetValue(type, {}, 4, 21, &bomb, f.record).raw == (34 + 375) * 256,
          "triggered district adds the neighbor quote only once outside recurring income");
    targetTile.owner = 1;
    check(bombValue() == -2 * 372, "foreign plot contributes two signed rejected quotes");
    targetTile.improvement = 0;
    targetTile.pillaged = true;
    check(bombValue() == -3 * 372, "foreign improvement repeats the quote even when pillaged");
    targetTile.district = &completed;
    check(!bombValue() && targetTile.owner == 1 && targetTile.pillaged && !f.gameplay.calls,
          "completed district excludes the neighbor without changing ownership or gameplay RNG");
    const auto* edge = f.map.GetPlot(15, 8);
    const GameCore::Map::Plot::Instance outer{terrain, *edge};
    f.map.IterateRing(edge, 1, [&](const auto* p) { f.rules.plots.at(p->index).owner = 0; });
    f.rules.plots.at(edge->index).owner = -1;
    f.rules.plots.at(f.map.GetPlotIndex(16, 8)).owner = -1;
    check(ValueManager::CultureBombValue({}, 4, 4, &outer, f.record).raw == 375 * 384,
          "radius one includes the unowned origin but excludes the fourth ring even with equal endpoints");
}

void recommendationOrder(Fixture& f) {
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    auto& origin = ai.evaluators[0].GetEvaluation();
    auto& firstPlot = const_cast<GameCore::AI::CityPlotInfo&>(ai.evaluators[1].GetEvaluation());
    constexpr int improvements[]{9, 2, 6, 4};
    for (int i = 0; i < 4; ++i) {
        auto& info = const_cast<GameCore::AI::CityPlotInfo&>(ai.evaluators[1 + i].GetEvaluation());
        auto& plot = f.rules.plots.at(f.map.GetPlotIndex(info.Location));
        plot.owner = 0;
        plot.city_id = first;
        plot.feature = plot.improvement = plot.resource = -1;
        plot.terrain = 0;
        info.Owned = info.CanBuildImprovement = true;
        info.ImprovementPresentValue[0] = improvements[i];
    }
    // Rebinding plot rows preserves the previous job's bids. Isolate ranking
    // from the unit, building and project value producers.
    std::fill_n(origin.UnitPresentValue, 5, FixedPointT<8>{});
    std::fill_n(origin.BuildingAdjacencyBonuses, 2, FixedPointT<8>{});
    origin.ProjectPresentValue[0] = 0;
    origin.UnitPresentValue[0] = 4;
    origin.UnitPresentValue[1] = 3;
    origin.UnitPresentValue[4] = 90;
    f.unit_defs[4].prerequisite_population = f.record.city.GetPopulation() + 1;
    f.project_defs[0].outer_repair = false;
    GameCore::AI::CityBuild::HashList hashes;
    GameCore::AI::CityBuild::IntList scores;
    ai.GetBestQueueItems(3, 0, hashes, scores);
    check(hashes.size() == 1 && hashes[0] == 0x81000000u && scores[0] == 4,
          "first legal score raises the cutoff even with two slots open");
    origin.UnitPresentValue[2] = 5;
    origin.UnitPresentValue[3] = 5;
    ai.GetBestQueueItems(3, 0, hashes, scores);
    check(hashes.size() == 3 && hashes[0] == 0x81000002u && hashes[1] == 0x81000003u && hashes[2] == 0x81000000u &&
          scores[0] == 5 && scores[1] == 5 && scores[2] == 4,
          "strict running cutoff before capacity, stable ties and live training legality");
    ai.GetBestQueueItems(3, 5, hashes, scores);
    check(!hashes.size() && !scores.size(), "queue minimum excludes equal scores");
    origin.BuildingAdjacencyBonuses[1] = 7;
    origin.ProjectPresentValue[0] = 8;
    firstPlot.CanPlaceBuilding = true;
    firstPlot.BuildingAdjacencyBonuses[1].SetRaw(8 * 256 + 1);
    auto& secondPlot = const_cast<GameCore::AI::CityPlotInfo&>(ai.evaluators[2].GetEvaluation());
    secondPlot.CanPlaceBuilding = true;
    secondPlot.BuildingAdjacencyBonuses[1] = 6;
    GameCore::Cache::AI::CityBuild cache(nullptr);
    cache.Initialize(&ai, false);
    const auto& recommendations = cache.GetBuildRecommendations();
    const auto& values = cache.GetBuildRecommendationScores();
    check(recommendations.size() == 3 && recommendations[0] == 0x91000001u && recommendations[1] == 0x99000001u &&
          recommendations[2] == 0x81000003u && values[0] == 8 && values[1] == 8 && values[2] == 5,
          "replace first minimum, merge duplicate building by maximum and sort before integer conversion");
    const auto& spots = cache.GetRecommendedImprovementSpots();
    const auto& bids = cache.GetRecommendedImprovementScores();
    check(spots.size() == 3 && spots[0] == f.map.GetPlotIndex(ai.evaluators[4].GetEvaluation().Location) &&
          bids[0] == 4 && bids[1] == 2 && bids[2] == 6 && cache.GetBuilderIndices()[1] == 3,
          "fourth improvement replaces the first address even though the second score is lower");
    f.queue.effects.delayed_death = true;
    cache.Update(&ai, true);
    check(!recommendations.size() && !values.size() && !f.gameplay.calls,
          "legality is rechecked without consuming gameplay RNG");
    f.queue.effects.delayed_death = false;
}

void districtPlotContracts(Fixture& f, GameCore::AI::BehaviorTree::Manager& manager,
                           GameCore::Map::Improvement::Builder& builder) {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    using enum bt::DataTypes;
    using Ability = bt::HasPlayerAbilityDecorator;
    auto& player = f.game.players[0];
    auto& ai = f.ai();
    auto& plot = ai.plots.at(1);
    auto& tile = f.rules.plots.at(f.map.GetPlotIndex(plot.location));
    tile.owner = -1;
    tile.city_id = none;
    plot.can_build_district = plot.can_purchase = true;
    plot.districts_q8 = {0, 8 * 256};
    setCityEvent(ai, 2, "Build City District");
    ai.CheckForDistrict(f.gameplay);
    auto* tree = manager.FindById(ai.eventTrees()[2]);
    check(tree && tree->nodeCount() == 7, "SQL district prefix");
    auto& purchaseNode = tree->editDefinitions()[5];
    auto& purchase = purchaseNode.Data.get<bt::PurchasePlotData>();
    auto& guard = tree->editDefinitions()[4].Data.get<bt::ContractData>();
    auto& decode = tree->editDefinitions()[1].Data.get<bt::DecodeTriggerData>();
    purchaseNode.Data.SyncNodeData(purchaseNode.NodeType, tree->EditBlackboard());
    const auto update = [&] { return bt::PurchasePlotNode::Update(purchaseNode.Data, player, *tree); };
    const auto execute = [&] { bt::PurchasePlotNode::Execute(purchaseNode.Data, *tree, manager, player); };
    check(purchase.Position.Get() == decode.OutputLocation.Get() && purchase.Contract.Get() == guard.Contract.Get() &&
          guard.TurnsUntilRun.Get() && *guard.TurnsUntilRun.Get() == 10, "purchase shares the site and decorator output");
    constexpr GameCore::AI::Control::ControlPriority normal{2};
    check(tree->Update(normal) && tree->actions()[5] == BT_RUNNING && purchase.MakeContract &&
          purchase.PlotContract && *purchase.Contract.Get() == int(purchase.PlotContract) &&
          purchase.ContractOwner == GameCore::PlayerTypes{0}, "unowned plot submits a purchase request");
    auto handle = tree->GetContract(purchase.PlotContract);
    check(handle.As<GameCore::AI::Control::PurchasePlotContract>() && handle->GetOwner() == tree->GetControlId() &&
          handle->GetPriority() == 2 && handle->GetProgress() == Progress::CP_SUBMITTED,
          "tree manages the unaccepted plot request");
    execute();
    check(tree->contracts().size() == 1 && update() == BT_RUNNING && !purchase.MakeContract,
          "live purchase contract suppresses a duplicate");
    auto* tail = manager.CreateOneUseBehaviorTree("District Helpers", "City");
    check(tail && tail->nodeCount() == 5, "SQL builder helper nodes");
    auto& abilityNode = tail->editDefinitions()[1];
    auto& ability = abilityNode.Data.get<bt::HasPlayerAbilityData>();
    auto& decision = tail->editDecisions()[1];
    auto& build = tail->editDefinitions()[2].Data.get<bt::BuildFromCityData>();
    auto& cancel = tail->editDefinitions()[3];
    auto& protect = tail->editDefinitions()[4].Data.get<bt::ProtectUnitData>();
    abilityNode.Data.SyncNodeData(abilityNode.NodeType, tail->EditBlackboard());
    cancel.Data.SyncNodeData(cancel.NodeType, tail->EditBlackboard());
    auto& contract = cancel.Data.get<bt::CancelContractData>().ContractId;
    check(contract.Get() == build.ContractId.Get() && protect.DamagePercentage.Get() &&
          !protect.DamagePercentage.Get()->raw, "builder cancellation shares its contract ID and protection threshold is zero");
    GameCore::XP2::Unit::Commands::Manager commands;
    ProductionCommands::World production{builder};
    commands.worlds.production = &production;
    f.game.commands = &commands;
    auto decide = [&] { return tail->UpdateNode(1, player, abilityNode, decision); };
    check(decide() == BT_SUCCESS && !ability.HasPassed && Ability::Next(1, decision) == decision.Jump,
          "builder without district production skips the child");
    auto* flags = tail->EditBlackboard().GetList<bool>(BOOL_DATA);
    (*flags)[ability.FailIfNone.Index()] = true;
    check(decide() == BT_FAILURE, "explicit failure on missing ability");
    player.EditUnitModifiedDistrictPercent(1);
    check(decide() == BT_READY && ability.HasPassed && Ability::Next(1, decision) == decision.FirstChild,
          "positive production enables builder");
    ability.BuildersMakeWonders.Initialize(flags, int(BOOL_DATA), flags->emplace(true));
    check(decide() == BT_FAILURE, "both requested abilities must pass");
    player.EditUnitModifiedWonderPercent(1);
    check(decide() == BT_READY, "wonder and district charge abilities");
    auto state = BT_SUCCESS;
    check(Ability::ParentUpdate(state, BT_READY, 2, abilityNode.Data, decision) == 0 && state == BT_SUCCESS &&
          Ability::ParentUpdate(state, BT_RUNNING, 2, abilityNode.Data, decision) == decision.Jump && state == BT_RUNNING,
          "ready child leaves parent unchanged, running propagates");
    f.game.commands = nullptr;
    *contract.Get() = int(purchase.PlotContract);
    check(tail->UpdateNode(3, player, cancel, tail->editDecisions()[3]) == BT_SUCCESS,
          "bound ID permits cancellation");
    bt::CancelContractNode::Execute(cancel.Data, *tail, manager, player);
    check(handle->GetProgress() == Progress::CP_SUBMITTED, "other tree cannot cancel this request");
    bt::CancelContractNode::Execute(cancel.Data, *tree, manager, player);
    check(handle->GetProgress() == Progress::CP_CANCELLED && *purchase.Contract.Get() == int(handle->GetId()),
          "cancel does not clear the shared ID");
    tree->RemoveContract(purchase.PlotContract);
    tile.owner = 1;
    check(update() == BT_FAILURE, "cannot buy a foreign site");
    tile.owner = 0;
    tile.city_id = first;
    check(update() == BT_SUCCESS && !purchase.MakeContract, "already owned site succeeds");
    *decode.OutputLocation.Get() = PlotCoord::Default();
    check(update() == BT_SUCCESS, "invalid site skips purchase");
    bt::NodeData empty;
    empty.value.emplace<bt::PurchasePlotData>();
    check(bt::PurchasePlotNode::Update(empty, player, *tree) == BT_ERROR, "missing position field");
    empty.value.emplace<bt::CancelContractData>();
    check(bt::CancelContractNode::Update(empty, BT_READY, false, player, *tree) == BT_ERROR, "missing cancellation ID");
    manager.DestroyTree(tail->GetTreeId(), none);
    manager.DestroyTree(tree->GetTreeId(), none);
    check(!f.gameplay.calls && !f.map_random.calls, "district purchase and cancellation consume no RNG");
}

void plotReservations() {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    using GameCore::FixedPoint;
    UnitDefinitions::Restore restore;
    Fixture f;
    MinorCityCenter minor(f);
    auto& map = minor.map;
    f.game.map_instance = &map;
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.roster = &f.roster;
    player.ai_control = &f.control;
    f.control.initialized = true;
    f.config.slots[0].status = 1;
    auto& ai = f.ai();
    Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    UnitDefinitions::append(GameCore::Definitions::GetCivilizationLevelDefinitions(),
        [](auto& row) { row.m_CivilizationLevelTypeHash = Religion::minor_level; });
    UnitDefinitions::append(GameCore::Definitions::GetImprovementDefinitions());
    UnitDefinitions::append(GameCore::Definitions::GetDistrictDefinitions());
    UnitDefinitions::append(GameCore::Definitions::GetDistrictDefinitions());
    ai.InitializePlotAnalyzers();
    const auto* site = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.record, 1);
    auto& tile = f.rules.plots.at(site->index);
    const auto point = site->GetLocation();
    check(ai.IsReserved(point) && ai.TryReservePlot(point, 5, 8, 7) == -1 &&
          ai.IsReserved(PlotCoord::Default()) && ai.TryReservePlot(PlotCoord::Default(), 5, 8, 7) == -1,
          "unowned and missing plots are unavailable");
    tile.owner = 0;
    tile.city_id = first;
    ai.evaluators.at(1).GetEvaluation().ImprovementPresentValue[0] = FixedPoint::FromRaw(13 * 256 + 240);
    check(!ai.IsReserved(point), "empty reservation on a city plot");

    Test::BehaviorTreeGame active(&catalog.global_ai);
    catalog.global_ai.Initialize();
    // MinorCivCityBuilds selects this tree. Retain stock nodes 0..4 and
    // their original jumps. The fixture ends before the tech decorator.
    Test::CampAttackRules rules(false, false, R"(
        INSERT INTO BehaviorTrees VALUES ('Build City Improvement');
        INSERT INTO NodeDefinitions(NodeType, NodeId, ShapeId) VALUES ('Reserve Plot',35,2);
        INSERT INTO NodeDataDefinitions VALUES ('Reserve Plot',0,'Map Point'), ('Reserve Plot',1,'int'),
            ('Reserve Plot',2,'int'), ('Reserve Plot',3,'string');
        INSERT INTO BehaviorTreeNodes VALUES
            ('Build City Improvement',0,29,'Sequence'), ('Build City Improvement',1,0,'Decode Trigger'),
            ('Build City Improvement',2,29,'Sequence'), ('Build City Improvement',3,19,'Concurrent'),
            ('Build City Improvement',4,0,'Reserve Plot');
        INSERT INTO TreeData(DefnId,NodeId,TreeName,Tag) VALUES
            (2,1,'Build City Improvement','Needed Improvement'), (4,1,'Build City Improvement','City'),
            (5,1,'Build City Improvement','Location'), (8,1,'Build City Improvement','Present Value'),
            (0,4,'Build City Improvement','Location'), (1,4,'Build City Improvement','City'),
            (2,4,'Build City Improvement','Present Value');
        -- District prefix 0..6. The separate helper sequence projects
        -- district nodes 25,31,32 and improvement node 16.
        INSERT INTO BehaviorTrees VALUES ('Build City District'), ('District Helpers');
        INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES
            ('Purchase Plot',16,1), ('Cancel Contract',45,2), ('Has Player Ability',54,3),
            ('Build Unit',4,1), ('Protect Unit',33,1);
        INSERT INTO NodeDataDefinitions VALUES ('Purchase Plot',0,'int'), ('Purchase Plot',1,'Map Point'),
            ('Purchase Plot',2,'int'), ('Has Player Ability',0,'bool'), ('Has Player Ability',2,'bool'),
            ('Build Unit',0,'UnitTypesList'), ('Build Unit',4,'int'), ('Build Unit',7,'Map Point'),
            ('Build Unit',8,'int'), ('Cancel Contract',0,'int'), ('Protect Unit',1,'float');
        INSERT INTO BehaviorTreeNodes VALUES
            ('Build City District',0,35,'Sequence'), ('Build City District',1,0,'Decode Trigger'),
            ('Build City District',2,9,'Concurrent'), ('Build City District',3,7,'Sequence'),
            ('Build City District',4,6,'Contract Manager Decorator'), ('Build City District',5,0,'Purchase Plot'),
            ('Build City District',6,0,'Reserve Plot'), ('District Helpers',0,5,'Sequence'),
            ('District Helpers',1,4,'Has Player Ability'), ('District Helpers',2,0,'Build Unit'),
            ('District Helpers',3,0,'Cancel Contract'), ('District Helpers',4,0,'Protect Unit');
        INSERT INTO TreeData(DefnId,NodeId,TreeName,Tag,DefaultData) VALUES
            (3,1,'Build City District','Needed District',NULL), (4,1,'Build City District','City',NULL),
            (5,1,'Build City District','Location',NULL), (6,1,'Build City District','Needed Tech',NULL),
            (7,1,'Build City District','Needed Civic',NULL), (8,1,'Build City District','Present Value',NULL),
            (0,4,'Build City District','District Purchase Contract',NULL), (2,4,'Build City District',NULL,'10'),
            (1,5,'Build City District','Location',NULL), (2,5,'Build City District','District Purchase Contract',NULL),
            (0,6,'Build City District','Location',NULL), (1,6,'Build City District','City',NULL),
            (2,6,'Build City District','Present Value',NULL), (0,1,'District Helpers',NULL,'0'),
            (2,1,'District Helpers',NULL,'1'), (0,2,'District Helpers','Builder Type',NULL),
            (4,2,'District Helpers','Hurry District Contract',NULL), (7,2,'District Helpers','Location',NULL),
            (8,2,'District Helpers','Present Value',NULL), (0,3,'District Helpers','Hurry District Contract',NULL),
            (1,4,'District Helpers',NULL,'0');
    )");
    bt::Factory::Edit().Initialize();
    bt::BehaviorTree::InitializeUpdateFunctions();
    bt::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    auto& info = const_cast<GameCore::AI::CityPlotInfo&>(ai.evaluators.at(1).GetEvaluation());
    info.Owned = info.CanBuildImprovement = true;
    ai.setBestImprovement(GameCore::ImprovementTypes{0});
    setCityEvent(ai, 3, "Build City Improvement");
    ai.CheckForImprovement();
    ai.CheckForImprovement();
    auto* tree = manager.FindById(ai.eventTrees()[3]);
    check(tree && tree->nodeCount() == 5 && tree->temporary() && tree->GetTrigger().City == &f.record &&
          tree->GetTrigger().Plot && &tree->GetTrigger().Plot->plot == site &&
          tree->GetTrigger().Improvement == GameCore::ImprovementTypes{0} && f.control.controllers.size() == 1,
          "city posts a single improvement tree with the selected site");
    constexpr GameCore::AI::Control::ControlPriority normal{2};
    const auto controller = tree->GetControlId();
    auto& node = tree->editDefinitions()[4];
    auto& state = node.Data.get<bt::ReservePlotData>();
    auto& decode = tree->editDefinitions()[1].Data.get<bt::DecodeTriggerData>();
    node.Data.SyncNodeData(node.NodeType, tree->EditBlackboard());
    check(node.NodeType == bt::NODE_TYPE::NT_RESERVE_PLOT && node.NumSharedData == 3 &&
          state.PlotToCheck.Get() == decode.OutputLocation.Get() &&
          state.ReservationValue.Get() == decode.OutputPresentValue.Get() && !state.ReservationTag.Get(),
          "copied node shares trigger fields");
    const auto& hold = ai.reservations().at(1);
    check(tree->Update(normal) && tree->actions()[4] == BT_SUCCESS &&
          state.CityId == first && state.ReservedLoc == 1 && hold.Controller == controller &&
          hold.Value == FixedPoint{13} && !hold.Tag && ai.IsReserved(point) &&
          ai.GetReservedPlot(controller, 0) == point, "decoded integer bid reserves the live evaluator");
    bt::ReservePlotNode::Execute(node.Data, *tree, manager, player);
    auto decide = [&] { return bt::ReservePlotNode::Update(node.Data, BT_RUNNING, true, player, *tree); };
    f.config.slots[0].status = 3;
    *decode.OutputLocation.Get() = PlotCoord::Default();
    check(decide() == BT_SUCCESS && ai.IsReserved(point), "human returns before releasing");
    f.config.slots[0].status = 1;
    check(decide() == BT_SUCCESS && !ai.IsReserved(point) && state.ReservedLoc == 1 &&
          hold.Controller == none && !hold.Value.raw && !hold.Tag && !ai.GetReservedPlot(controller, 0).IsValid(),
          "absent point releases the old slot and preserves node state");
    auto* strings = tree->EditBlackboard().GetList<String::Basic>(bt::DataTypes::STRING_DATA);
    state.ReservationTag.Initialize(strings, int(bt::DataTypes::STRING_DATA), strings->emplace("District"));
    *decode.OutputLocation.Get() = point;
    *decode.OutputCity.Get() = none;
    check(decide() == BT_SUCCESS && hold.Tag == GameCore::Utilities::MakeHash("District") &&
          ai.GetReservedPlot(controller, hold.Tag) == point, "plot owner fallback and tag hashing");
    check(ai.TryReservePlot(point, controller, -3, 91) == 1 &&
          ai.TryReservePlot(point, 99, 17, 92) == -1 && hold.Controller == controller &&
          hold.Value == FixedPoint{-3} && hold.Tag == 91, "same controller can lower bid, exact delta loses");
    const auto higher = FixedPoint::FromRaw(17 * 256 + 1);
    check(ai.TryReservePlot(point, 99, higher, 92) == 1 && !ai.IsReserved(point),
          "one Q8 step beyond delta wins, stale controller no longer protects the site");
    ai.ReleaseReservation(1, controller);
    check(hold.Controller == 99 && hold.Value == higher && hold.Tag == 92, "old owner cannot release replacement");
    GameCore::AI::CityPlotReservationInfo copy;
    copy = hold;
    auto moved = std::move(copy);
    copy = std::move(moved);
    check(copy.Controller == 99 && copy.Value == higher && copy.Tag == 92 &&
          moved.Controller == copy.Controller && moved.Value == copy.Value && moved.Tag == copy.Tag,
          "copy and move preserve independent reservation values");
    check(ai.TryReservePlot(point, controller, -100, 70) == 1, "stale bid replaced unconditionally");
    tile.owner = 1;
    check(decide() == BT_ERROR && hold.Controller == none, "foreign owner fails after release");
    tile.owner = 0;
    tile.city_id = none;
    check(decide() == BT_FAILURE, "no city to select");
    f.record.SetAiController(controller);
    check(decide() == BT_FAILURE && state.CityId == first && state.ReservedLoc == -1,
          "first controlled city is selected but cannot reserve unowned plot");
    state.CityId = first + 1;
    state.ReservedLoc = 1;
    *decode.OutputLocation.Get() = PlotCoord::Default();
    check(decide() == BT_FAILURE && !f.gameplay.calls && !f.map_random.calls,
          "lost previous city fails even with no new point and consumes no RNG");
    manager.DestroyTree(tree->GetTreeId(), none);
    check(!manager.FindById(ai.eventTrees()[3]), "reservation tree releases shared data");
    districtPlotContracts(f, manager, minor.builder);
    bt::Factory::Edit().Reset();
    player.behavior_trees = nullptr;
}

void cityTreeActions(bool district) {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace control = GameCore::AI::Control;
    namespace ops = Simulation::SkipTurn;
    using namespace GameCore::Definitions;
    using enum bt::ACTION_STATE;
    constexpr control::ControlPriority normal{2};
    UnitDefinitions::Restore restore;
    Fixture f;
    MinorCityCenter minor(f);
    auto& builder = minor.builder;
    auto& map = minor.map;
    auto& land = minor.land;
    f.game.map_instance = &map;
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.roster = &f.roster;
    player.ai_control = &f.control;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    f.control.initialized = true;
    f.config.slots[0].status = 1;
    f.turns.players[0].valid = true;
    auto& ai = f.ai();
    Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    UnitDefinitions::append(GetCivilizationLevelDefinitions(),
        [](auto& row) { row.m_CivilizationLevelTypeHash = Religion::minor_level; });
    auto& worker = UnitDefinitions::append(GetUnitDefinitions(), [](auto& row) {
        row.SetUnitType("UNIT_BUILDER");
        row.SetBuildCharges(3);
    });
    GameCore::Definition::Improvement_ValidBuildUnit valid;
    valid.SetUnitReference(&worker);
    auto& farm = UnitDefinitions::append(GetImprovementDefinitions());
    farm.m_ValidBuildUnits.m_Items.push_back(&valid);
    UnitDefinitions::append(GetDistrictDefinitions());
    UnitDefinitions::append(GetDistrictDefinitions());
    f.techs.district_techs.resize(2);
    f.training.major = false;
    f.unit_defs[0].hash = worker.GetUnitTypeHash();
    f.unit_defs[0].combat = 0;
    f.costs.build_units = {0};
    f.grants.types.resize(1);
    auto& type = f.grants.types[0];
    type.hash = worker.GetUnitTypeHash();
    type.build_charges = 3;
    type.base_moves = 2;
    type.formation_class = 0xf1c32241;
    auto& units = f.roster.grants;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager unitManager{units, f.training, promotions};
    units.unit_manager = &unitManager;
    units.build_units = {0};
    ai.InitializePlotAnalyzers();
    const auto* site = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.record, 1);
    auto& tile = f.rules.plots.at(site->index);
    tile.owner = 0;
    tile.city_id = first;
    auto& info = const_cast<GameCore::AI::CityPlotInfo&>(ai.evaluators.at(1).GetEvaluation());
    info.Owned = info.CanBuildImprovement = true;
    info.ImprovementPresentValue[0] = GameCore::FixedPoint{13};
    ai.setBestImprovement(GameCore::ImprovementTypes{0});
    f.rules.cities.push_back(f.local);
    f.defs.improvements = {{GameCore::Utilities::MakeHash("IMPROVEMENT_FARM"), {{0, 1}}}};
    builder.definitions.resize(1);
    builder.definitions[0].units.push_back({0});
    builder.definitions[0].terrains.push_back({tile.terrain});
    builder.players[0].allowed.insert(0);
    builder.tiles.at(site->index).area = 0;
    builder.areas[0].counts.resize(1);
    DistrictConstruction::World sites{land, f.zones};
    DistrictConstruction::Construction construction{sites, f.record};
    f.defs.districts = {{py::city_center}, {301}};
    f.zones[0].internal = true;
    f.zones[1] = {.type = "DISTRICT_CAMPUS", .hash = 0x71d9cd60, .cost = 40};
    f.queue.parent = &f.record;
    f.queue.zoning_plots.assign(2, -1);
    f.queue.districts_q8.assign(2, 0);
    f.queue.district_multipliers_q8.assign(2, 256);
    construction.Bind(f.zoning);
    auto& plot = ai.plots.at(1);
    plot.owned = plot.can_build_district = true;
    plot.districts_q8 = {0, 8 * 256};

    Test::BehaviorTreeGame active(&catalog.global_ai);
    catalog.global_ai.Initialize();
    Test::CampAttackRules rules(false, false, Test::cityTreeRules);
    bt::Factory::Edit().Initialize();
    bt::BehaviorTree::InitializeUpdateFunctions();
    bt::Manager manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    if (district) {
        setCityEvent(ai, 2, "Build City District");
        ai.CheckForDistrict(f.gameplay);
    } else {
        setCityEvent(ai, 3, "Build City Improvement");
        ai.CheckForImprovement();
    }
    auto* tree = manager.FindById(ai.eventTrees()[district ? 2 : 3]);
    check(tree && tree->nodeCount() == (district ? 35u : 29u), "complete stock minor tree");
    auto node = [&](unsigned index) -> bt::NodeData& { return tree->editDefinitions()[index].Data; };
    for (unsigned index : {district ? 8u : 6u, district ? 11u : 8u, district ? 20u : 18u, district ? 34u : 28u})
        node(index).SyncNodeData(tree->editDefinitions()[index].NodeType, tree->EditBlackboard());
    auto& inspect = node(district ? 11 : 8).get<bt::CheckPlotData>();
    auto& goals = node(district ? 8 : 6).get<bt::AddGoalTechData>();
    auto& guard = node(district ? 7 : 5).get<bt::ContractData>();
    check(goals.ContractIds.Get() && goals.ContractIds.Get() == guard.MultiContracts.Get() &&
          inspect.PlotToCheck.Get() == node(1).get<bt::DecodeTriggerData>().OutputLocation.Get(),
          "research contracts and plot handles shared in the copied tree");

    struct Effects final : ops::Effects {
        std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
        void Send(int, unsigned, ops::Event) override {}
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(int) override {}
    } effects;
    constexpr unsigned id = 262146;
    auto& unit = units.units.try_emplace(id, 0, 0, id).first->second;
    auto& movement = units.movement;
    auto& moving = movement.units.try_emplace(id).first->second;
    f.grants.InitializeUnit(unit);
    f.grants.CreateFormation(unit);
    unit.operations.location = site->location;
    f.grants.occupants.AddUnit({PlayerTypes(0), id, ComponentID::UNIT}, site->location, 0, f.map);
    f.grants.layer_zero_counts[site->index] = 1;
    GameCore::AI::InfluenceMap influence;
    player.influence_map = &influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    auto& group = movement.formations.at(*moving.formation);
    GameCore::Rules::Players::Shared::Instance placement{f.map, group, movement.units, 0, 0};
    placement.players[0].player = &movement;
    placement.players[0].valid = placement.players[0].alive = true;
    placement.definitions[0].formation_class_hash = type.formation_class;
    placement.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::AI::Targets targets;
    GameCore::AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, placement, plots);
    planner.Initialize(&unit, targets, 1);
    planner.AddReachablePosition(site->location, site->location, 1, GameCore::FixedPoint{2}, false);
    unit.SetAiPlanner(&planner);
    GameCore::Unit::Operations::XP2::BuildImprovement improve{builder};
    ops::Context context{0, id, -1, -1, 1, 17, 8, true, true, false, false, false, true, false, 1, 1};
    context.map = &f.map;
    context.handlers[9] = &improve;
    GameCore::Unit::Operations::XP2::RemoveImprovement remove{builder};
    context.handlers[10] = &remove;
    GameCore::Pathfinder::ResultNodeArray cache;
    GameCore::Unit::Operations::Manager orders{moving, unit.operations, &cache, context, effects};
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](auto&) -> auto& { return orders; }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    ProductionCommands::World production{builder};
    commands.worlds.production = &production;
    commands.worlds.formation = &formations;
    commands.Initialize();
    f.game.commands = &commands;
    NpcUnit view{tree->GetControlId(), -1, 3, -1, site->location, &unit};
    unit.SetAiController(view.controller);
    f.control.units.push_back(&view);
    check(tree->Update(normal) && tree->actions()[district ? 8 : 6] == BT_SUCCESS &&
          tree->actions()[district ? 11 : 8] == BT_SUCCESS &&
          ai.GetReservedPlot(tree->GetControlId(), 0) == site->location &&
          inspect.BuilderList.Get()->size() == 1 && inspect.BuilderList.Get()->front().Item == GameCore::UnitTypes{0},
          "reservation, known prerequisites and trainable builder");
    if (district) {
        auto& request = node(24).get<bt::BuildFromCityData>();
        auto handle = tree->GetContract(request.UnitContract);
        check(tree->GetActionState() == BT_RUNNING && tree->actions()[25] == BT_SUCCESS &&
              handle && handle->GetProgress() == Progress::CP_ACCEPTED && handle->GetPriority() == 4 &&
              handle.As<control::UnitRequestContract>()->GetDistrict() == GameCore::DistrictTypes{1},
              "district tree submits an accepted request at stock priority");
        ai.QueueNextBuild();
        check(handle->GetProgress() == Progress::CP_IN_PROGRESS && f.queue.Front() &&
              f.queue.Front()->item == ProductionItem{Kind::district, 1} && f.queue.GetZoningPlot(1) == int(site->index),
              "district contract starts construction on the reserved site");
        auto& charge = node(34);
        check(bt::BuildProductionNode::Update(charge, player, *tree) == BT_FAILURE,
              "production requires a positive player modifier");
        player.modifiers.district_percent = 20;
        check(bt::BuildProductionNode::Update(charge, player, *tree) == BT_SUCCESS &&
              charge.get<bt::BuildProductionData>().ChosenBuilder == id, "district builder selected");
        bt::BuildProductionNode::Execute(charge, *tree, manager, player);
        check(unit.build_charges == 2 && f.queue.districts_q8[1] > 0 && !moving.CanMove(),
              "builder production command spends a charge and increases progress");
        check(f.queue.AddProgress({40, f.zones[1].hash}, 40 * 256) && f.zoning.GetDistrict(1)->IsComplete() &&
              handle->GetProgress() == Progress::CP_COMPLETED, "completion signal closes the tree's contract");
        ai.UpdateWorkingContract();

        auto& decoded = node(1).get<bt::DecodeTriggerData>();
        using enum bt::BEHAVIOR_TREE_PRIORITY;
        auto& techs = *decoded.OutputTech.Get();
        auto& civics = *decoded.OutputCivic.Get();
        techs.emplace_back(GameCore::TechTypes{2}, 1, BTP_LOW_PRIORITY);
        techs.emplace_back(GameCore::TechTypes{3}, 5, BTP_HIGH_PRIORITY);
        techs.emplace_back(GameCore::TechTypes{4}, 3, BTP_HIGH_PRIORITY);
        civics.emplace_back(GameCore::CivicTypes{2}, 1, BTP_NO_PRIORITY);
        auto update = [&] { return bt::AddGoalTechNode::Update(node(8), player, *tree); };
        auto execute = [&] { bt::AddGoalTechNode::Execute(node(8), *tree, manager, player); };
        check(update() == BT_RUNNING && goals.TechToResearch == GameCore::TechTypes{4} &&
              goals.CivicToResearch == GameCore::CivicTypes{2}, "research goals prefer priority then fewer turns");
        execute();
        execute();
        auto tech = tree->GetContract(goals.TechContract);
        auto civic = tree->GetContract(goals.CivicContract);
        check(tech && civic && tech->GetOwner() == tree->GetControlId() && civic->GetOwner() == none &&
              tech.As<control::TechResearchContract>()->GetTech() == goals.TechToResearch &&
              civic.As<control::CivicResearchContract>()->GetCivic() == goals.CivicToResearch &&
              goals.ContractIds.Get()->size() == 2 && goals.ContractIds.Get()->front().Item == tech->GetId() &&
              goals.ContractIds.Get()->back().Item == civic->GetId(), "only the tech is claimed, no duplicate submissions");
        tech->SetStatus(Progress::CP_IN_PROGRESS);
        techs.clear();
        civics.clear();
        check(update() == BT_RUNNING && goals.TechContract == tech->GetId(), "active tech blocks both searches");
        tech->SetStatus(Progress::CP_COMPLETED);
        civic->SetStatus(Progress::CP_FAILED);
        check(update() == BT_SUCCESS && !goals.TechContract && !goals.CivicContract &&
              !tree->GetContract(tech->GetId()) && !tree->GetContract(civic->GetId()),
              "finished research handles released before reevaluation");
    } else {
        auto& build = node(28).get<bt::BuildImprovementData>();
        check(tree->GetActionState() == BT_SUCCESS && tree->actions()[27] == BT_SUCCESS &&
              build.ChosenBuilder == id && !build.Repairing && build.ChosenImprovement == GameCore::ImprovementTypes{0} &&
              unit.GetAiController() == none && view.controller == none && tile.improvement == 0 &&
              unit.build_charges == 2 && !moving.CanMove(), "stock tree constructs the farm and releases the builder");
        check(bt::ClearPlotNode::Update(node(18), player, *tree) == BT_FAILURE, "released builder cannot clear");
        unit.SetAiController(tree->GetControlId());
        view.controller = tree->GetControlId();
        check(bt::ClearPlotNode::Update(node(18), player, *tree) == BT_SUCCESS &&
              node(18).get<bt::ClearPlotData>().ChosenBuilder == id, "clear selects a builder already on the tile");
        builder.definitions[0].removable = true;
        moving.remaining_q8 = 512;
        bt::ClearPlotNode::Execute(node(18), *tree, manager, player);
        check(view.controller == none && tile.improvement == -1 && !moving.CanMove() && unit.build_charges == 2,
              "clearing consumes moves and releases the builder without a build charge");
    }
    check(!f.gameplay.calls && !f.map_random.calls, "city tree actions do not draw random numbers");
    manager.DestroyTree(tree->GetTreeId(), none);
    unit.SetAiPlanner(nullptr);
    f.control.units.clear();
    units.unit_manager = nullptr;
    player.behavior_trees = nullptr;
    player.influence_map = nullptr;
    f.game.commands = nullptr;
}

void plotContracts() {
    using namespace GameCore::AI::Control;
    using GameCore::FixedPoint;
    Fixture f;
    struct RestoreContext {
        GameCore::Context::Instance* saved = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = saved; }
    } restore;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    f.game.player_to_index[0] = 0;
    f.game.grants = &f.grants;
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    Wonders::World land{builder};
    GameCore::Map::Instance map{f.map, land};
    f.game.map_instance = &map;
    auto& economy = f.manager.economy;
    f.ai();
    f.record.EditCulture().Initialize(f.record);
    f.purchase.territory = &f.cities;
    f.purchase.plot_purchase_enabled = true;
    f.cities.EditCityAttributes(*f.map.GetPlot(center)).SetOwningCity(f.record.key);
    auto& other = f.add(first + 1, {14, 8});
    CityPurchase second{other.queue, first + 1, f.purchase.treasury, f.roster.grants.religion, f.faith_inputs, f};
    second.territory = &f.cities;
    second.plot_purchase_enabled = true;
    f.manager.state(first + 1).purchase = &second;
    f.cities.EditCityAttributes(*f.map.GetPlot(other.GetLocation())).SetOwningCity(other.key);
    UnitDefinitions definitions{f.game};
    f.game.turn_state(0).valid = true;
    const PlotCoord target{13, 8};
    const int cost = f.purchase.GetPlotPurchaseCost(target);
    check(cost > 0 && second.GetPlotPurchaseCost(target) == cost && !economy.CanPurchasePlot(center) &&
          !economy.CanPurchasePlot(PlotCoord::Default()), "equal live city quotes and rejected locations");
    Factory factory;
    auto raw = factory.CreateContract(ContractType::PurchasePlot);
    auto* plot = raw.As<PurchasePlotContract>();
    plot->instance = &player;
    auto handle = plot->Initialize(target, GameCore::PlayerTypes{0}, 19, 4);
    check(handle->GetOwner() == 19 && handle->GetPriority() == 4 && handle->GetProgress() == Progress::CP_CLAIMED &&
          handle->Update(economy) && handle->Validate(economy), "plot contract validates without consulting savings");

    GameCore::Game::GreatPeople people;
    economy.bindSavings({3, 4, 1, 1}, GameCore::YieldTypes{2}, people);
    check(economy.Initialize(&player), "initialize the minor plot receiver");
    player.ai_control = &f.control;
    f.control.initialized = true;
    f.control.SubmitContract(handle);
    check(handle->GetProgress() == Progress::CP_ACCEPTED && economy.contracts().size() == 1,
          "valid plot is registered before the level check");
    std::stringstream saved;
    Serialization::OStream output{saved, f.defs, {}};
    output << economy;
    Serialization::IStream input{saved, f.defs, {}};
    input >> economy;
    check(saved.peek() == EOF && economy.contracts().size() == 1 && !economy.contracts()[0].get(),
          "economic read leaves the plot request unresolved");
    economy.InitializePostLoad();
    economy.InitializePostLoad();
    check(economy.contracts()[0].get() == plot, "economic postload reconnects the registered request once");
    const int quarter = cost * gold / 4;
    economy.balance() = 600;
    economy.setSavings({FixedPoint::FromRaw(3 * quarter), 600 - cost, FixedPoint::FromRaw(quarter)});
    player.GetSignals().turn_activate.Emit(3, true);
    check(!handle->Execute(economy) && economy.balance() == 600 && f.purchase.treasury.GetGoldBalance() == 600 * gold,
          "the stock minor level cannot annex with gold even with sufficient savings");
    f.cities.annex_with_gold.insert(Religion::minor_level);
    --economy.savings()[2].raw;
    ++economy.savings()[0].raw;
    check(!economy.TryPurchasePlot(target), "one Q8 step below a quarter fails at full combined cost");
    ++economy.savings()[2].raw;
    economy.savings()[0].raw -= 2;
    check(!economy.TryPurchasePlot(target), "fractional shortfall fails the integer combined test");
    ++economy.savings()[0].raw;
    int reports = 0;
    f.purchase.plot_report = [&](PlotCoord location) {
        ++reports;
        check(location == target && economy.balance() == 600 &&
              f.purchase.treasury.GetGoldBalance() == (600 - cost) * gold,
              "first equal quote wins and treasury is debited before AI accounting");
    };
    player.GetSignals().turn_activate.Emit(3, true);
    check(reports == 1 && economy.balance() == 600 - cost &&
          economy.savings()[2] == 0 && economy.savings()[0] == 0 &&
          f.cities.GetCityAttributes(*f.map.GetPlot(target)).purchased == f.record.key &&
          !handle->Update(economy) && !handle->Validate(economy) && !handle->Execute(economy) &&
          handle->GetProgress() == Progress::CP_ACCEPTED && !f.gameplay.calls && !f.map_random.calls,
          "inclusive contract limits buy once without changing progress or drawing RNG");
    player.GetSignals().turn_activate.Emit(3, true);
    check(economy.contracts().empty(), "the next activation retires the owned location");
    economy.Uninitialize();
}

void plotEvaluations() {
    using namespace GameCore::Definitions;
    using Hex = FoundCity::CityHexspace;
    struct RestoreContext {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) saved = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = saved; }
    } restore;
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows,
                              auto configure) {
        auto row = std::make_unique<T>();
        row->SetCollectionIndex(rows.GetCount());
        configure(*row);
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
    };
    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    f.game.allocation = {0};
    f.game.grants = &f.grants;
    f.game.players[0].id = 0;
    f.record.citizens.parent = &f.record;
    GameCore::Map::Player::Visibility::Manager visibility(f.game);
    visibility.Initialize(44, 26, true, false);
    visibility.InitializePlayer(0);
    f.game.visibility = &visibility;
    auto& view = visibility.EditVisibility(0);
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    f.game.GetSignals().build = &builder;
    auto& ai = f.ai();
    ai.evaluation.plots = nullptr;
    ai.InitializePlotAnalyzers();
    check(ai.evaluators.empty(), "unknown civilization level skips plot initialization");
    for (unsigned i = 0; i < 5; ++i) {
        append(GetUnitDefinitions(), [i](auto& row) {
            row.m_UnitTypeHash = 0x81000000u + i;
            row.SetBuildCharges(i == 0 || i == 2 ? 3 : 0);
        });
    }
    {
        using Cache = GameCore::Cache::AI::CityBuild;
        Cache::Values values;
        auto& data = values.m_kVariants;
        data.CityID = 99;
        data.BuildRecommendationHashes.push_back(42);
        data.BuildRecommendationScores.push_back(10);
        data.BestImprovementSpots.push_back(8);
        data.BestImprovementHashes.push_back(10);
        data.BestImprovementScores.push_back(14);
        Cache::Fill(nullptr, values);
        check(data.CityID == 99 && data.BuildRecommendationHashes.size() == 1 && data.BestImprovementSpots.size() == 1,
              "null city AI leaves cache values untouched");
        Cache::Fill(&ai, values);
        check(data.CityID == f.record.GetID() && data.BuildUnitHashes.size() == 2 &&
              data.BuildUnitHashes[0] == 0x81000000u && data.BuildUnitHashes[1] == 0x81000002u &&
              data.BuilderStartingIndices.size() == 2 && data.BuilderStartingIndices[0] == 0 &&
              data.BuilderStartingIndices[1] == 0 && !data.BestImprovementSpots.size() &&
              !data.BestImprovementHashes.size() && !data.BestImprovementScores.size() &&
              !data.BuildRecommendationHashes.size() && !data.BuildRecommendationScores.size(),
              "attached city publishes builder groups and clears stale bids before evaluation");
    }
    check(ai.BestExpectedYieldFor(GameCore::BuildingTypes{1}).raw == invalid_value, "no building evaluator");
    append(GetCivilizationLevelDefinitions(), [](auto& row) {
        row.m_CivilizationLevelTypeHash = Religion::minor_level;
        row.SetIsCanBuildWonders(false);
    });
    append(GetDistrictDefinitions(), [](auto& row) { row.SetIsInternalOnly(true); });
    append(GetDistrictDefinitions(), [](auto&) {});
    append(GetYieldDefinitions(), [](auto& row) { row.SetDefaultValue(1.0f); });
    append(GetYieldDefinitions(), [](auto& row) { row.SetDefaultValue(1.0f); });
    append(GetPseudoYieldDefinitions(), [](auto& row) {
        row.SetPseudoYieldType("PSEUDOYIELD_IMPROVEMENT");
        row.SetDefaultValue(0.5f);
    });
    append(GetPseudoYieldDefinitions(), [](auto& row) {
        row.SetPseudoYieldType("PSEUDOYIELD_HAPPINESS");
        row.SetDefaultValue(0.5f);
    });
    GameCore::Definition::Unit builders[2];
    GameCore::Definition::Improvement_ValidBuildUnit valid[2];
    for (int i = 0; i < 2; ++i) {
        builders[i].SetCollectionIndex(i);
        valid[i].SetUnitReference(&builders[i]);
        valid[i].SetIsConsumesCharge(true);
    }
    GameCore::Definition::Improvement_YieldChange production;
    production.SetYieldReference(GetYieldDefinitions().At(1));
    production.SetYieldChange(1);
    append(GetImprovementDefinitions(), [&](auto& row) {
        row.m_ImprovementTypeHash = 0x81234567u;
        row.m_YieldChanges.push_back(&production);
        for (const auto& unit : valid) row.m_ValidBuildUnits.push_back(&unit);
    });
    append(GetImprovementDefinitions(), [](auto&) {});
    append(GetProjectDefinitions(), [](auto& row) {
        row.hash = 0x99000001u;
        row.SetIsOuterDefenseRepair(true);
        row.SetMaxPlayerInstances(1);
    });
    append(GetBuildingDefinitions(), [](auto& row) { row.SetIsIsWonder(true); });
    append(GetBuildingDefinitions(), [](auto& row) { row.m_BuildingTypeHash = 0x91000001u; });
    f.defs.districts = {{py::city_center}, {301}};
    append(GetResourceDefinitions(), [](auto&) {});
    append(GetFeatureDefinitions(), [](auto&) {});
    f.defs.features.resize(1);
    f.defs.resources = {{400, 500, "strategic"}};
    f.defs.conditions.push_back(py::Condition{400, true});
    f.plot_player.unlocked = {false};
    f.defs.improvements.resize(2);
    f.grants.types.resize(1);
    builder.definitions.resize(2);
    builder.definitions[0].units = {{0}};
    builder.definitions[0].terrains = {{0}};
    builder.players[0].allowed.insert(0);
    builder.players[0].trainable.insert(0);
    auto& central = f.rules.plots.at(f.local.center);
    central.owner = 0;
    central.city_id = first;
    py::DistrictState state{0, true};
    central.district = &state;
    DistrictWork city_center{state, f.local.center};
    f.zoning.districts.push_back(&city_center);
    const auto* site = Hex::GetPlotFromCityIndex(f.map, f.record, 1);
    auto& tile = f.rules.plots.at(site->index);
    tile.resource = 0;
    tile.improvement = 0;
    tile.pillaged = true;
    f.manager.tech_ready = f.manager.policy_ready = f.manager.diplomacy_ready = true;
    view.SetGroupRevealed(Visibility::combined, f.local.center, true);
    check(ai.DoOffTurn([] { return Status::idle; }) == Status::idle && ai.HasAnalyzedSurroundings() &&
          ai.evaluators.size() == 37 && ai.plots.size() == 37, "minor off-turn runs all plot evaluators");
    auto& evaluator = ai.evaluators.at(1);
    const auto& info = evaluator.GetEvaluation();
    const auto& origin = ai.evaluators.front().GetEvaluation();
    origin.BuildingAdjacencyBonuses[1].raw = 903;
    check(ai.BestExpectedYieldFor(GameCore::BuildingTypes{1}).raw == 903, "first evaluator building bonus");
    origin.BuildingAdjacencyBonuses[1].raw = invalid_value;
    check(origin.Owned && origin.HasDistrict && !origin.CanBuildImprovement && !origin.CanBuildDistrict &&
          std::ranges::all_of(origin.Neighbors, [](short i) { return i > 0 && i <= 6; }) &&
          std::ranges::find(ai.evaluators.back().GetEvaluation().Neighbors, -1) !=
              std::end(ai.evaluators.back().GetEvaluation().Neighbors), "center and outer-ring neighbor indices");
    check(!info.Revealed && !info.HasImprovement && info.Location == site->location &&
          info.DistrictPresentValue == origin.DistrictPresentValue + 2 &&
          info.ImprovementPresentValue == origin.ImprovementPresentValue + 2 &&
          info.BuildingAdjacencyBonuses == origin.BuildingAdjacencyBonuses + 2 &&
          !info.UnitPresentValue && !info.ProjectPresentValue &&
          &evaluator.GetReservation() == ai.reservations().data() + 1 &&
          evaluator.GetReservation().Controller == none && !evaluator.GetReservation().Value.raw &&
          !evaluator.GetReservation().Tag, "hidden location, cache strides and reservation defaults");

    {
        auto copy = evaluator;
        auto moved = std::move(copy);
        const auto& row = moved.GetEvaluation();
        check(&row != &info && row.Location == info.Location && std::ranges::equal(row.Neighbors, info.Neighbors) &&
              row.DistrictPresentValue == info.DistrictPresentValue && row.ImprovementPresentValue == info.ImprovementPresentValue &&
              row.BuildingAdjacencyBonuses == info.BuildingAdjacencyBonuses && &copy.GetReservation() == &evaluator.GetReservation(),
              "moving the copied evaluator keeps borrowed plot rows and neighbor indices");
        moved.GetReservation().Tag = 71;
        const auto reservation = evaluator.GetReservation();
        moved.GetReservation().Tag = 0;
        check(reservation.Tag == 71 && reservation.Controller == none && !reservation.Value.raw &&
              !ai.reservations()[1].Tag, "evaluators share the reservation and reservation copies own their values");
        auto centerCopy = ai.evaluators.front();
        auto centerMove = std::move(centerCopy);
        check(centerMove.GetEvaluation().UnitPresentValue == ai.unitValues().data() &&
              centerMove.GetEvaluation().ProjectPresentValue == ai.projectValues().data() &&
              centerMove.GetEvaluation().HasDistrict && centerMove.GetEvaluation().Owned,
              "center copies preserve the city score buffers and ownership flags");
        view.SetGroupRevealed(Visibility::combined, site->index, true);
        moved.Execute(7);
        check(row.Revealed && !info.Revealed && row.CanPurchase && ai.plots[1].can_purchase,
              "moved evaluator reads the same map and publishes through its city with independent flags");
    }
    check(ai.ImprovementValue(0, site) == invalid_value && ai.BuildingValue(1, nullptr) == invalid_value,
          "uncomputed hidden and center bids start invalid");
    view.SetGroupRevealed(Visibility::combined, site->index, true);
    evaluator.Execute(7);
    check(info.Revealed && !info.Owned && info.CanPurchase && info.HasImprovement && info.HasPillagedImprovement &&
          info.NeighborCanHaveDistrict && info.Resource == GameCore::ResourceTypes{-1} &&
          info.CanBuildImprovement && ai.plots[1].can_improve && ai.plots[1].can_purchase &&
          ai.DistrictValue(0, site) == invalid_value && info.BuildingAdjacencyBonuses[0].raw == invalid_value &&
          info.BuildingAdjacencyBonuses[1].raw == invalid_value, "revealed frontier, builder and definition gates");

    tile.owner = 0;
    tile.city_id = first;
    for (int previous : {0, 800}) {
        info.ImprovementPresentValue[0].raw = previous;
        info.DistrictPresentValue[1].raw = previous;
        evaluator.Execute(0);
        check(info.Owned && info.CanBuildImprovement && ai.ImprovementValue(0, site) == invalid_value &&
              ai.DistrictValue(1, site) == invalid_value && !ai.GetBestLocationFor(0, -1, false),
              "eligible but unvalued plot discards stale bids including zero");
    }
    auto best = GameCore::ImprovementTypes{7};
    bool clear = true;
    check(evaluator.BestNetPresentValue(100, best, clear).raw == invalid_value &&
          best == GameCore::ImprovementTypes{-1} && !clear, "invalid candidates reset both improvement outputs");
    info.ImprovementPresentValue[0].raw = 0;
    info.ImprovementPresentValue[1].raw = 0;
    check(evaluator.BestNetPresentValue(-1, best, clear).raw == 0 &&
          best == GameCore::ImprovementTypes{0} && clear, "real zero tie uses first row and strict placement");
    tile.improvement = -1;
    info.ImprovementPresentValue[0].raw = 510;
    info.ImprovementPresentValue[1].raw = -1;
    check(evaluator.BestNetPresentValue(0, best, clear).raw == 510 &&
          best == GameCore::ImprovementTypes{0} && !clear, "live owner can place without clearing");
    using Improvement = GameCore::ImprovementTypes;
    GameCore::Unit::Instance worker{0, 0, 101};
    const auto choose = [&](bool now) { return ai.GetBestImprovementFor(site->location, &worker, now); };
    check(choose(true) == Improvement{0} && ai.GetBestImprovementFor(site->location, nullptr, true) == Improvement{0} &&
          ai.GetBestImprovementFor({-4, -4}, nullptr, false) == Improvement{-1},
          "trainable and concrete builders use live scores only for matching coordinates");
    auto* bids = info.ImprovementPresentValue;
    bids[0].raw = bids[1].raw = invalid_value;
    check(choose(false) == Improvement{0} && choose(true) == Improvement{-1}, "all-invalid unrestricted maximum keeps row zero");
    bids[0].raw = -2;
    bids[1].raw = -1;
    check(choose(false) == Improvement{1} && choose(true) == Improvement{-1}, "unrestricted maximum includes negative bids");
    bids[0].raw = bids[1].raw = 0;
    check(choose(false) == Improvement{0} && choose(true) == Improvement{-1}, "zero tie and strict positive gate");
    bids[0].raw = 1;
    bids[1].raw = 2;
    check(choose(false) == Improvement{1} && choose(true) == Improvement{0}, "invalid builder row cannot displace a legal bid");
    builder.players[0].allowed.insert(1);
    builder.definitions[1].units = {{0}};
    check(choose(true) == Improvement{0}, "missing terrain excludes otherwise eligible row");
    builder.definitions[1].terrains = {{0}};
    GameCore::Unit::Operations::BuildImprovement base{builder};
    GameCore::Unit::Operations::XP2::BuildImprovement expansion{builder};
    check(choose(true) == Improvement{1} && base.GetBestValidImprovement(site, worker, 0) == 1 &&
          expansion.GetBestValidImprovement(*site, worker, 0) == 1 && ai.ImprovementValue(1, site) == 2 &&
          ai.GetBestLocationFor(1, -1, false) == site, "minor city beats the first placement with a fractional bid");
    worker.type = 1;
    check(choose(true) == Improvement{-1} && base.GetBestValidImprovement(site, worker, 0) == 0 &&
          expansion.GetBestValidImprovement(*site, worker, 0) == 0, "unit mismatch falls back to first legal placement");
    worker.type = 0;
    bids[0].raw = 2;
    check(choose(true) == Improvement{0}, "strict legal tie keeps the first definition");
    tile.improvement = 0;
    check(choose(true) == Improvement{-1} && choose(false) == Improvement{0} &&
          expansion.GetBestValidImprovement(*site, worker, 0) == -1, "strict placement rejects occupied site");
    tile.improvement = -1;
    builder.definitions[1] = {};
    builder.players[0].allowed.erase(1);
    improvementValues(f, catalog.global_ai, builder, visibility, *site);
    view.SetGroupRevealed(Visibility::combined, site->index, false);
    f.plot_player.unlocked[0] = true;
    tile.owner = 0;
    tile.city_id = first;
    tile.improvement = -1;
    auto& attributes = f.cities.EditCityAttributes(*site);
    attributes.SetPlayer(0);
    attributes.SetWorkingCity(f.record.key);
    f.record.citizens.plots[1].ordinary = 1;
    ai.evaluation.ResetTurn();
    ai.evaluation.Execute(2);
    check(info.Revealed && info.Owned && info.Worked && !info.CanPurchase && !info.HasImprovement &&
          info.HasPillagedImprovement && info.Resource == GameCore::ResourceTypes{0} &&
          !info.CanBuildImprovement && ai.ImprovementValue(0, site) == invalid_value &&
          ai.plots[1].owned && ai.plots[1].resource == 0, "sticky reveal, live workers and resource unlock");

    const GameCore::ResourceTypes resource{0};
    ai.AnalyzeCityPlots();
    check(ai.NumUnimprovedResources(resource) == 1 && !ai.GetBestPlotToBuy().IsValid(),
          "owned visible resource without an improvement counts once");
    tile.improvement = 0;
    evaluator.Execute(0);
    ai.AnalyzeCityPlots();
    check(!ai.NumUnimprovedResources(resource), "pillaged improvement still removes the resource from the count");
    tile.improvement = -1;
    tile.owner = -1;
    tile.feature = 0;
    evaluator.Execute(0);
    const auto* second = Hex::GetPlotFromCityIndex(f.map, f.record, 2);
    auto& other = f.rules.plots.at(second->index);
    other.resource = 0;
    view.SetGroupRevealed(Visibility::combined, second->index, true);
    ai.evaluators.at(2).Execute(0);
    f.turns.players[0].human = true;
    ai.DoTurnActivate(ai.priority(), true, f.gameplay);
    f.turns.players[0].human = false;
    check(ai.GetBestPlotToBuy() == second->location && !ai.NumUnimprovedResources(resource),
          "a featureless purchasable resource replaces a featured one even without a positive bid");
    // Reuse the live resource selected by the city evaluator.
    f.record.EditCulture().Initialize(f.record);
    f.purchase.territory = &f.cities;
    f.purchase.plot_purchase_enabled = true;
    f.cities.EditCityAttributes(*f.map.GetPlot(center)).SetOwningCity(f.record.key);
    auto& economy = f.manager.economy;
    const int quote = f.purchase.GetPlotPurchaseCost(second->location);
    check(quote > 0 && economy.CanPurchasePlot(second->location), "the revealed frontier resource has a legal quote");
    const auto half = GameCore::FixedPoint::FromRaw(quote * gold / 2);
    economy.balance() = 600;
    economy.setSavings({half, 600 - quote, half});
    f.cities.annex_with_gold.insert(Religion::minor_level);
    ++economy.savings()[0].raw;
    economy.PurchasePlots();
    economy.savings()[0].raw -= 2;
    ++economy.savings()[2].raw;
    economy.PurchasePlots();
    check(economy.balance() == 600, "automatic expansion requires strictly more than half and more than the total");
    ++economy.savings()[0].raw;
    economy.PurchasePlots();
    check(economy.balance() == 600 - quote && economy.savings()[0].raw == 1 && economy.savings()[2] == 0 &&
          f.purchase.treasury.GetGoldBalance() == (600 - quote) * gold && !economy.CanPurchasePlot(second->location),
          "automatic purchase uses the analyzed resource and preserves fractional surplus");
    tile.feature = -1;
    evaluator.Execute(0);
    ai.AnalyzeCityPlots();
    check(ai.GetBestPlotToBuy() == site->location, "the first eligible resource wins equal nonpositive bids");
    tile.owner = 0;
    other.resource = -1;
    ai.evaluators.at(2).Execute(0);
    tile.city_id = first + 1;
    info.ImprovementPresentValue[0].raw = 800;
    info.BuildingAdjacencyBonuses[0].raw = 900;
    info.DistrictPresentValue[1].raw = 1000;
    evaluator.Execute(0);
    check(info.Owned && !info.CanBuildDistrict && !info.CanPlaceBuilding && !info.CanBuildImprovement &&
          ai.ImprovementValue(0, site) == invalid_value && ai.DistrictValue(1, site) == invalid_value &&
          ai.plots[1].buildings_q8[0] == invalid_value && origin.DistrictPresentValue[1].raw == invalid_value &&
          !f.gameplay.calls, "different city of same owner invalidates only the local rows without RNG");

    ai.AnalyzeCityPlots();
    check(!ai.GetBestPlotToBuy().IsValid() && ai.NumUnimprovedResources(resource) == 1,
          "purchase location clears and the resource count uses player ownership across cities");
    repairProjectValues(f, city_center, catalog.global_ai);
    recommendationOrder(f);
    f.record.identity.location = {12, 0};
    ai.InitializePlotAnalyzers();
    check(ai.plots.size() < ai.evaluators.size() && !ai.evaluators.back().GetEvaluation().Location.IsValid(),
          "map edge leaves unused evaluators invalid");
    unsigned data = 0;
    for (unsigned index = 0; index < Hex::GetNumPlots(); ++index) {
        if (auto* plot = Hex::GetPlotFromCityIndex(f.map, f.record, index)) {
            check(ai.plots.at(data).location == plot->location &&
                  ai.evaluators[data].GetEvaluation().DistrictPresentValue == ai.districtValues().data() + 2 * data,
                  "sparse city index maps to compact cache row");
            ++data;
        }
    }
    check(data == ai.plots.size(), "all valid edge plots visited");
    f.game.GetSignals().build = nullptr;
    f.game.visibility = nullptr;
}

void focus() {
    Fixture f;
    auto& a = f.ai();
    a.yields = nullptr;
    auto& citizens = f.record.citizens;
    Int reports = 0;
    f.manager.report = [&](Id event, WorkerCityID key) {
        check(event == 0xe808a01e && key == f.record.key && citizens.assigned == 1, "focus report after allocation");
        ++reports;
    };
    CityCommandContext context{f.world, f.record, a.focus};
    context.report_focus = f.manager.report;
    context.SetFavoredYield(0, true);
    f.turns.players[0].active = false; // AI starts SetFocus without validation.
    check(context.IsYieldFavored(0) && citizens.GetPlotIndexWorkers(1) == 1, "favor food");
    a.CheckGrowth();
    check(!context.IsYieldFavored(0) && citizens.GetPlotIndexWorkers(2) == 1 && reports == 2, "one surplus drops food focus");
    f.record.growth.food.other_base_q8 = 767;
    a.CheckGrowth();
    a.CheckGrowth();
    check(context.IsYieldFavored(0) && reports == 3, "one Q8 tick below threshold, no duplicate command");
    f.record.growth.housing.water_adjustment = -1;
    a.CheckGrowth();
    check(!context.IsYieldFavored(0) && reports == 4, "no spare housing");
}

struct EfficiencyCase {
    Int unit;
    bool buildable;
    Int everyone, enemies;
};

void setEfficiencies(GameCore::AI::CityBuild& ai, std::initializer_list<EfficiencyCase> cases) {
    ai.m_cityUnitEfficiencies.clear();
    for (const auto& entry : cases) {
        GameCore::AI::UnitEfficiencyInfo row;
        row.UnitType = GameCore::UnitTypes(entry.unit);
        row.CanBuild = entry.buildable;
        row.IsRanged = row.IsNaval = row.HasZoneOfControl = row.CivUnique = row.ExcludeFromEfficiencyCalculation = false;
        row.MaxDamage = row.Speed = row.Range = row.MainCombatStrength = row.Defense = 0;
        row.EfficiencyAgainstEveryone.raw = entry.everyone;
        row.EfficiencyAgainstAllEnemies.raw = entry.enemies;
        ai.m_cityUnitEfficiencies.push_back(row);
    }
}

void strategicUnitPolicies() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    using GameCore::Utilities::MakeHash;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    global.m_defaultAiDiscount = 0;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    defs.addWeight("PSEUDOYIELD_UNIT_COMBAT", 64);
    auto& ancient = defs.append(GetEraDefinitions(), [](auto& row) { row.SetEraType("ERA_ANCIENT"); });
    ancient.SetChronologyIndex(0);
    auto& classical = defs.append(GetEraDefinitions(), [](auto& row) { row.SetEraType("ERA_CLASSICAL"); });
    classical.SetChronologyIndex(2);
    defs.append(GetUnitPromotionClassDefinitions()).SetPromotionClassType("PROMOTION_CLASS_MELEE");
    auto& soldier = defs.append(GetUnitDefinitions());
    soldier.SetUnitType("UNIT_WARRIOR");
    soldier.SetCombat(20);
    soldier.SetCost(40);
    auto& ship = defs.append(GetUnitDefinitions());
    ship.SetUnitType("UNIT_GALLEY");
    auto& horseman = defs.append(GetUnitDefinitions());
    horseman.SetUnitType("UNIT_HORSEMAN");
    auto& xp2 = defs.append(GetUnit_XP2Definitions());
    xp2.SetUnitType("UNIT_HORSEMAN");
    xp2.SetResourceCost(10);
    auto& horses = defs.append(GetResourceDefinitions());
    horses.SetResourceType("RESOURCE_HORSES");
    horses.SetResourceClassType("RESOURCECLASS_STRATEGIC");
    horses.strategic_unit_collection.push_back(&horseman);
    auto& iron = defs.append(GetResourceDefinitions());
    iron.SetResourceType("RESOURCE_IRON");
    iron.SetResourceClassType("RESOURCECLASS_STRATEGIC");
    iron.strategic_unit_collection.push_back(&ship);
    iron.strategic_unit_collection.push_back(&soldier);
    auto& consumption = defs.append(GetResource_ConsumptionDefinitions(), [](auto& row) {
        row.SetResourceType("RESOURCE_HORSES");
        row.SetIsAccumulate(true);
    });

    // Stock XP2 dynamic modifiers and argument names. Use one city and synthetic unit bids.
    struct Row { const char *id, *type, *collection, *effect; GameEffects::ArgumentList args; };
    const Row rows[]{
        {"AGOGE_ANCIENT_MELEE_PRODUCTION", "MODIFIER_PLAYER_CITIES_ADJUST_UNIT_TAG_ERA_PRODUCTION",
         "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION",
         {{"Amount", "50"}, {"EraType", "ERA_ANCIENT"}, {"UnitPromotionClass", "PROMOTION_CLASS_MELEE"}}},
        {"NATIONALIDENTITY_REDUCESTRENGTHREDUCTIONFORDAMAGE",
         "MODIFIER_PLAYER_UNITS_ADJUST_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER",
         "COLLECTION_PLAYER_UNITS", "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER", {{"Amount", "50"}}},
        {"EQUESTRIAN_ORDERS_ADDITIONAL_HORSES_EXTRACTION", "MODIFIER_PLAYER_ADJUST_RESOURCE_ACCUMULATION_MODIFIER",
         "COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER",
         {{"Amount", "1"}, {"ResourceType", "RESOURCE_HORSES"}}},
        {"ARMORY_ADJUST_RESOURCE_STOCKPILE_CAP", "MODIFIER_PLAYER_ADJUST_RESOURCE_STOCKPILE_CAP",
         "COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP", {{"Amount", "10"}}},
        {"MILITARY_ACADEMY_TRAINED_CORPS_ARMY_DISCOUNT", "MODIFIER_CITY_CORPS_ARMY_ADJUST_DISCOUNT",
         "COLLECTION_OWNER", "EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION", {{"Amount", "25"}, {"UnitDomain", "DOMAIN_LAND"}}}
    };
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    constexpr auto ignoreType = "MODIFIER_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENT";
    auto ignoreFactory = std::make_shared<Modifiers::EffectFactory>();
    ignoreFactory->type = MakeHash("EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS");
    bindings.modifiers.effects.push_back(ignoreFactory);
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), ignoreFactory->type, MakeHash(ignoreType)});
    for (const auto* key : {"COLLECTION_PLAYER_CITIES", "COLLECTION_PLAYER_UNITS"}) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(key);
        bindings.modifiers.collections.push_back(collection);
    }
    for (const auto& row : rows) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(row.effect);
        bindings.modifiers.effects.push_back(effect);
        bindings.modifiers.rows.push_back({MakeHash(row.collection), effect->type, MakeHash(row.type)});
    }
    GameEffects::Instance effects(objects, std::move(bindings));
    defs.active.effects = &effects;
    Fixture f;
    MinorCityCenter city(f);
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.game_era = 0;
    f.game.turn_state(0).valid = true;
    f.cities.players[0].Reserve(1);
    f.config.eras = {{ancient.GetTypeHash(), 0}, {classical.GetTypeHash(), 2}};
    defs.catalog.config.start_era = f.config.start_era = ancient.GetTypeHash();
    Components::Context componentContext;
    Components::Game components{componentContext, {}};
    GameCore::Unit::Manager::RegisterComponent(components, "UnitManager", [&] {
        return GameCore::Unit::Manager::CreateComponent(f.cities).release();
    });
    components.AddComponent(components.m_kComponentRegistry.front().m_kCreator(), "UnitManager");
    f.game.components = &components;
    f.unit_defs[0].domain = 2;
    f.unit_defs[1].domain = 0;
    f.training.sea_domain_valid = true;
    f.training.major = false;
    auto& units = f.roster.grants;
    GameCore::Player::Congress congress;
    auto stats = GameCore::Player::Stats::Construct(units, congress);
    Simulation::Stats::UnitDefinition trainingRows[1]{};
    trainingRows[0].promotion_class = 0;
    trainingRows[0].combat = 20;
    stats.definitions = trainingRows;
    units.max_melee = 40;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {consumption, std::nullopt}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    upkeep.stats = &stats;
    f.roster.manager.upkeep = &upkeep;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{units, f.training, promotions};
    units.unit_manager = &manager;
    auto& build = f.ai();
    build.CalculateYields();
    scores(build.unitValues(), {23 * 256, 48 * 256, 17 * 256 + 255});
    setEfficiencies(build, {{0, true, 1, 1}, {1, true, 1, 1}});
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    ValueManager::ModList policyMods;
    policyMods.reserve(3);
    auto& buildings = global.m_buildingModifiers;
    buildings.emplace_back();
    buildings[0].reserve(2);
    auto& building = defs.append(GetBuildingDefinitions());
    building.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    for (unsigned i = 0; i < std::size(rows); ++i) {
        const auto& row = rows[i];
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = row.id;
        definition->type = MakeHash(row.type);
        definition->arguments = row.args;
        effects.GetModifierSystem().AddModifierDefinition(definition);
        auto& mod = (i < 3 ? policyMods : buildings[0]).emplace_back();
        check(global.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), mod) &&
              !mod.EffectAnalyzer->InitializeData({{"Amount", "0"}, {"EraType", "ERA_ANCIENT"}}) &&
              !mod.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              mod.EffectAnalyzer->Analyze(analysis, mod.EffectAnalyzerData, changes) == (i != 4) &&
              GameEffectAnalyzer::SupportsBuildingModifier(mod) == (i >= 3),
              "strategic policy and building registrations, missing subjects and empty amounts");
    }
    analysis.Player = &player;
    analysis.TimeHorizon = 5;
    const auto dispatch = [&](const ModifierAnalyzer& mod) {
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes), "strategic modifier dispatch");
        return analysis.ExpectedBonusValue;
    };
    const auto direct = [&](const ModifierAnalyzer& mod, const GameEffects::ArgumentList& args) {
        std::unique_ptr<GameEffectAnalysis::AnalysisData> data(mod.EffectAnalyzer->InitializeData(args));
        analysis.ExpectedBonusValue = 3;
        check(data && mod.EffectAnalyzer->Analyze(analysis, data.get(), changes), "direct strategic modifier");
        return analysis.ExpectedBonusValue - 3;
    };
    const auto& agoge = policyMods[0];
    check(build.GetCityYield(GameCore::YieldTypes{1}) == FixedPoint{5} && dispatch(agoge) == 8 && !analysis.City &&
          !agoge.EffectAnalyzer->InitializeData({{"Amount", "50"}, {"EraType", "UNKNOWN"}}),
          "Agoge uses the live production ratio and timed income, ignoring padded cities");
    analysis.City = &f.record;
    std::unique_ptr<GameEffectAnalysis::AnalysisData> missing(
        agoge.EffectAnalyzer->InitializeData({{"Amount", "50"}, {"EraType", "ERA_ANCIENT"}}));
    check(missing && !agoge.EffectAnalyzer->Analyze(analysis, missing.get(), changes),
          "unknown promotion class initializes but cannot match a trained unit");
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open Agoge policy database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE PolicyModifiers(PolicyType, ModifierId);
        INSERT INTO PolicyModifiers VALUES ('POLICY_AGOGE','AGOGE_ANCIENT_MELEE_PRODUCTION');
    )", nullptr, nullptr, nullptr), "link Agoge to the ancient melee modifier");
    defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    auto& civic = defs.append(GetCivicDefinitions());
    civic.SetCivicType("CIVIC_CRAFTSMANSHIP");
    f.culture.definitions.push_back(civic);
    f.culture.nodes.emplace_back(GameCore::CivicTypes{0}, true, -1);
    auto& card = defs.append(GetPolicyDefinitions());
    card.SetPolicyType("POLICY_AGOGE");
    card.SetSlotReference(&defs.append(GetGovernmentSlotDefinitions()));
    card.SetPrereqCivicReference(&civic);
    f.policies.policies.push_back({0, 0});
    CultureAi culture;
    player.culture_ai = &culture;
    culture.Initialize(&player);
    PolicyAnalysis job;
    job.Initialize(GameCore::PolicyTypes{0}, &player);
    units.culture.acquired = {true};
    job.Execute(0);
    check(job.Value() == FixedPoint{8}, "a minor with Craftsmanship scores Agoge through the policy job");
    player.era = 1;
    job.Execute(0);
    check(job.Value() == FixedPoint{} && units.policies.slots.empty(), "an out-of-era row no longer scores");
    culture.Uninitialize();
    player.culture_ai = nullptr;
    defs.catalog.context.m_pGameplayDatabase.reset();
    check(!agoge.EffectAnalyzer->Analyze(analysis, agoge.EffectAnalyzerData, changes),
          "owner era must exactly match the card row");
    auto later = rows[0].args;
    later[1].value = "ERA_CLASSICAL";
    std::unique_ptr<GameEffectAnalysis::AnalysisData> advanced(agoge.EffectAnalyzer->InitializeData(later));
    check(advanced && !agoge.EffectAnalyzer->Analyze(analysis, advanced.get(), changes),
          "obsolete best class unit fails chronology");
    auto& technology = defs.append(GetTechnologyDefinitions());
    technology.SetEraReference(1);
    soldier.SetPrereqTechReference(&technology);
    check(direct(agoge, later) == 8, "current class unit clears chronology");
    analysis.City = nullptr;
    auto& live = units.units.try_emplace(1, 0, 0, 1u).first->second;
    live.health.combat = 20;
    auto& dead = units.units.try_emplace(2, 0, 0, 2u).first->second;
    dead.health.combat = 40;
    dead.operations.delayed_death = true;
    check(dispatch(policyMods[1]) == 8 && !analysis.Unit, "National Identity is a fixed bonus for each living unit");
    units.max_melee = 0;
    check(!dispatch(policyMods[1]), "zero maximum uses XP2 float conversion without a denominator clamp");
    units.max_melee = 40;
    auto& production = city.strategy.GetUnitProduction();
    production.Initialize(&player);
    auto& concern = production.m_offenseUnits.emplace_back();
    concern.UnitType = GameCore::UnitTypes{2};
    concern.IsObsolete = false;
    stock.Stock()[0].amounts = {4, 1, 0};
    stock.Stock()[0].reserved = 1;
    check(dispatch(policyMods[2]) == 15 && direct(policyMods[2], {{"Amount", "2"}}) == 30,
          "three unreserved domestic horses at five per copy, ignoring imports");
    ModifierAnalyzer ignore;
    auto ignoreDefinition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    ignoreDefinition->id = "IGNORE_STRATEGICS";
    ignoreDefinition->type = MakeHash(ignoreType);
    ignoreDefinition->arguments = {{"Ignore", "1"}};
    check(global.GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(ignoreDefinition), ignore) &&
          GameEffectAnalyzer::SupportsBuildingModifier(ignore) && !ignore.EffectAnalyzer->InitializeData({}) &&
          !ignore.EffectAnalyzer->InitializeData({{"Ignore", "0"}}) &&
          !ignore.EffectAnalyzer->Analyze(analysis, nullptr, changes) && !dispatch(ignore),
          "strategic exemption requires Ignore and a city to score");
    check(dynamic_cast<const AdjustCityIgnoreStrategicsEffect::IgnoreData&>(*ignore.EffectAnalyzerData).m_shouldIgnore,
          "Ignore stored in the registered data");
    analysis.City = &f.record;
    check(dispatch(ignore) == 20 && direct(ignore, {{"Ignore", "1"}}) == 20,
          "one valuable strategic adds five production payments less the turn zero payment");
    concern.IsObsolete = true;
    check(!dispatch(ignore), "no strategic gain when the concerned unit is obsolete");
    concern.IsObsolete = false;
    analysis.City = nullptr;
    consumption.SetIsAccumulate(false);
    check(!direct(policyMods[2], {{"Amount", "1"}}) && dispatch(policyMods[2]) == 15,
          "only the wildcard checks accumulation metadata");
    player.era = 0; // Isolate modifier value from the ordinary building era income.

    analysis.City = &f.record;
    const auto& cap = buildings[0][0];
    const auto& formations = buildings[0][1];
    check(dispatch(cap) == 48 && direct(cap, {{"Amount", "-10"}, {"ResourceType", "RESOURCE_HORSES"}}) == 17,
          "stockpile capacity takes the highest unit bid once and ignores the signed cap amount");
    check(dispatch(formations) == 10 &&
          direct(formations, {{"Amount", "25"}, {"UnitDomain", "DOMAIN_SEA"}}) == 24 &&
          direct(formations, {{"Amount", "25"}}) == 2,
          "Academy and Seaport truncate each rank independently, unknown domain receives half credit");
    f.costs.SetCorpsArmyUnlockCivic(true, true, 1);
    f.costs.SetCorpsArmyUnlockCivic(true, false, 2);
    int unlocked = 0;
    f.training.has_civic = [&](int id) { return id == unlocked; };
    check(dispatch(formations) == 2, "neither formation available");
    for (int rank : {1, 2}) {
        unlocked = rank;
        check(dispatch(formations) == 5, "either formation alone receives one contribution");
    }
    check(ValueManager::Value(GameCore::BuildingTypes{0}, {}, 0, 5, player, f.record, PlotCoord::Default(), changes) ==
              FixedPoint{53} && !changes.size() && !f.gameplay.calls && f.queue.IsEmpty(),
          "building valuation composes capacity and formation scores without changes, orders or RNG");
}

void scoring() {
    Fixture f;
    auto& a = f.ai();
    Int score = 42;
    check(a.GetBestProject(score) == -1 && a.GetBestBuilding(score, true, false) == -1 &&
          a.GetBestUnit(score, true, false) == -1 && score == 42, "missing evaluation leaves output unchanged");
    scores(a.projectValues(), {4, 4});
    check(a.GetBestProject(score) == 0 && score == 4, "first project wins a tie");
    f.queue.entries.push_back({project});
    check(a.GetBestProject(score) == 1, "front excluded");
    f.queue.entries.clear();
    scores(a.buildingValues(), {500, 250, 175});
    GameCore::AI::CityPlanner planner;
    a.m_cityPlanner = &planner;
    auto& preferences = planner.wonderPreferences();
    preferences.resize(3);
    preferences[1] = 7;
    f.manager.buildings[2].outer_defense = 1;
    check(a.GetBestBuilding(score, true, false) == 0 && score == 500, "equal doubled preference retains earlier building");
    preferences[0] = -4;
    check(a.GetBestBuilding(score, true, false) == 1 && score == 500 &&
          a.GetBestBuilding(score, true, true) == 2 && score == 175, "defense and preference");
    f.manager.buildings[2].must_purchase = f.manager.buildings[2].purchase_with_faith = true;
    check(a.GetBestBuilding(score, false, false) == 2 && score == 875, "affordable faith building bonus");
    preferences[2] = 9;
    check(a.GetBestBuilding(score, false, false) == 2 && score == 1750,
          "positive preference doubles the affordable faith bonus");
    preferences[2] = -2;
    check(a.GetBestBuilding(score, false, false) == 1 && score == 500,
          "negative preference bypasses the affordable faith bonus");
    f.queue.entries.push_back({{Kind::building, 1}});
    check(a.GetBestBuilding(score, true, false) == 0 && score == 250, "queued and purchase-only excluded");
    f.queue.entries.clear();
    f.building_defs[2].rules.prerequisite_district = 0;
    check(a.GetBestBuilding(score, false, false) == 1, "missing district excludes even speculative candidate");
    scores(a.unitValues(), {70, 80, 90, 100, 110});
    auto& units = f.manager.units;
    units[4].founder = units[3].must_purchase = units[1].recon = true;
    units[2].charges = 1;
    check(a.GetBestUnit(score, false, false) == 3 && score == 100 &&
          a.GetBestUnit(score, true, false) == 1 && score == 80 &&
          a.GetBestUnit(score, true, true) == 0 && score == 70, "founder, charge, recon and purchase gates");
    units[0].promotion_class = false;
    check(a.GetBestUnit(score, true, true) == -1 && score == invalid_value, "no valid combat candidate");
    f.unit_defs[1].domain = 0;
    f.training.sea_domain_valid = true;
    std::vector<Int> queries;
    f.training.requirements = [&](Int i, Int formation, bool queued) {
        check(!formation && !queued, "ordinary train check");
        queries.push_back(i);
        return true;
    };
    setEfficiencies(a, {{0, false, 0, 0}, {3, true, -1, -1}, {1, true, 4, 6}, {2, true, 5, 6},
                      {0, true, 4, 6}, {1, true, 8, 8}});
    check(a.GetBestUnitToBuild(-1) == 1 && queries == std::vector<Int>{3, 1, 2, 0}, "first qualifier and early stop");
    check(a.GetBestUnitToBuild(1) == 2 && a.GetBestUnitToBuild(9) == -1, "domain filter");
    setEfficiencies(a, {{1, true, 0, -1}, {0, true, 1, 1}});
    check(a.GetBestUnitToBuild(-1) == -1 && f.gameplay.calls == 0, "negative enemy threshold breaks before selection");
}

void orders() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    check(GetBestFormationFor(q, 0) == 0, "aircraft cannot form an army");
    f.unit_defs[0].domain = 2;
    q.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), 10);
    check(GetBestFormationFor(q, 0) == 2, "army first");
    f.training.requirements = [](Int, Int formation, bool) { return formation < 2; };
    check(GetBestFormationFor(q, 0) == 1 && a.BuildUnit(0, 777) &&
          q.Front()->formation == 1 && a.defaultBuildValue().raw == 777, "corps and accepted order");
    q.Clear();
    f.training.requirements = [](Int, Int, bool) { return false; };
    check(GetBestFormationFor(q, 0) == 0 && !a.BuildUnit(0, 1) && a.defaultBuildValue().raw == 777, "failed training");
    f.training.requirements = {};
    f.record.buildings.entries[0].location = 9;
    check(!a.BuildBuilding(0, 25), "exclude owned building");
    f.record.buildings.entries[0].pillaged = true;
    check(a.BuildBuilding(0, 25, center) && q.Front()->item == building &&
          q.Front()->plot == f.local.center && a.defaultBuildValue().raw == 25, "repair at supplied site");
    q.Clear();
    check(!a.BuildProject(-1, 50) && a.BuildProject(0, 75) && q.Front()->item == project &&
          a.defaultBuildValue().raw == 75, "project admission and command");
    q.Clear();
    Int calls = 0;
    f.training.requirements = [&](Int, Int, bool) { return ++calls < 4; };
    check(a.BuildUnit(0, 90) && q.Front() == nullptr && a.defaultBuildValue().raw == 90 && calls == 4,
          "second manager admission failed after CanStart");
}

// Existing project selection checks supply the three virtual results directly.
struct ProjectRequest final : GameCore::AI::Control::Contract {
    bool valid = true, continuing = true, allowed = true;
    bool Validate(const GameCore::AI::CityBuild&) const override { return valid; }
    bool Update(const GameCore::AI::CityBuild&) override { return continuing; }
    bool Execute(GameCore::AI::CityBuild& build) override { return allowed && build.BuildProject(1, 17); }
};

ProjectRequest& projectRequest(Handle& handle) {
    return static_cast<ProjectRequest&>(*handle.get());
}

Handle contract(Int value) {
    Handle c;
    c.Subscribe(new ProjectRequest);
    c->SetStatus(Progress::CP_ACCEPTED);
    c->SetPresentValue(FixedPointT<8>::FromRaw(value));
    return c;
}

void contracts() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    auto bad = contract(100);
    projectRequest(bad).valid = false;
    check(!a.ReceiveContract(bad) && a.contracts().empty(), "invalid contract rejected");
    bad->FailContract();
    check(bad->GetProgress() == Progress::CP_FAILED, "failed contract flag");
    bad->CancelContract();
    check(bad->GetProgress() == Progress::CP_CANCELLED, "cancelled contract flag");
    auto ok = contract(500);
    auto tie = contract(500);
    f.turns.turn = 5;
    q.entries.push_back({unit});
    check(a.ReceiveContract(ok) && q.Front(), "older city retains production");
    f.turns.turn = 4;
    check(a.ReceiveContract(tie) && !q.Front(), "new city clears inferior production");
    a.contracts().push_back(bad);
    a.contracts().emplace_back();
    scores(a.unitValues(), {756, 0, 0, 0, 0});
    scores(a.buildingValues(), {9999, 0, 0});
    scores(a.projectValues(), {500, 100});
    a.QueueNextBuild();
    check(a.workingContract() == ok.get() && q.Front()->GetProjectType() == 1 && a.contracts().size() == 2,
          "first tied contract beats project tie and one-point unit gap regardless of building value");
    a.UpdateWorkingContract();
    check(a.workingContract() == ok.get(), "valid running contract retained");
    projectRequest(ok).valid = false;
    a.UpdateWorkingContract();
    check(!a.workingContract() && !q.Front() && ok->GetProgress() == Progress::CP_CANCELLED, "invalid contract pops order");
    q.entries.push_back({unit});
    a.workingContract() = tie;
    projectRequest(tie).continuing = false;
    a.UpdateWorkingContract();
    check(!a.workingContract() && q.Front() && tie->GetProgress() == Progress::CP_FAILED, "failed update releases without pop");
    a.workingContract() = tie;
    tie->SetStatus(Progress::CP_COMPLETED);
    a.UpdateWorkingContract();
    check(!a.workingContract() && q.Front() && tie->GetProgress() == Progress::CP_COMPLETED, "completion preserved");
    projectRequest(tie).continuing = true;
    tie->CancelContract();
    a.workingContract() = tie;
    a.UpdateWorkingContract();
    check(!a.workingContract() && !q.Front(), "cancelled after successful update");
    auto rejected = contract(1000);
    projectRequest(rejected).allowed = false;
    a.contracts().push_back(rejected);
    a.QueueNextBuild();
    check(!a.workingContract() && q.Front()->item == building, "failed contract execution resumes default selection");
}

void decodeTrigger() {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    using enum bt::DataTypes;
    static_assert(sizeof(bt::DecodeTriggerData) == 0x90);
    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    bt::Blackboard board;
    bt::BehaviorTree tree;
    tree.editActions().resize(1);
    tree.editDecisions().resize(1);
    tree.editDefinitions().assign(1, {});
    auto& node = tree.editDefinitions().front();
    node = {bt::NODE_SHAPE::NS_DECISION, bt::NODE_TYPE::NT_DECODE_TRIGGER, {bt::DecodeTriggerData{}}};
    auto& data = node.Data.get<bt::DecodeTriggerData>();
    auto bind = [&]<class T>(bt::SharedData<T>& slot, bt::DataTypes type, bt::StoredValue<T> initial = {}) {
        auto* list = board.GetList<T>(type);
        slot.Initialize(list, int(type), list->emplace(initial));
    };
    GameCore::AI::GameModifierAnalysis trigger;
    auto update = [&] {
        tree.AssignTrigger(trigger);
        return bt::DecodeTriggerNode::Update(node.Data, BT_RUNNING, true, player, tree);
    };
    trigger.ExpectedBonusValue = 9;
    check(update() == BT_SUCCESS && tree.GetPresentValue().raw == 9 * 256, "unbound positive bonus");
    bind(data.OutputPresentValue, INT_DATA, 33);
    bind(data.OutputUnits, UNIT_LIST, {{GameCore::UnitTypes{4}, 1, {}}});
    bind(data.OutputCity, INT_DATA, 46);
    bind(data.OutputLocation, MAP_POINT_DATA, center);
    bind(data.OutputImprovements, IMPROVEMENT_LIST);
    trigger.ExpectedBonusValue = -3;
    check(update() == BT_FAILURE && *data.OutputPresentValue.Get() == -3 &&
          tree.GetPresentValue().raw == 9 * 256 && data.OutputUnits.Get()->empty() &&
          *data.OutputCity.Get() == UINT32_MAX && *data.OutputLocation.Get() == PlotCoord::Default(),
          "empty trigger clears outputs before rejecting and retains tree value");
    trigger.Count = -2;
    check(update() == BT_SUCCESS && tree.GetPresentValue().raw == -5 * 256, "negative count forces success");

    auto& ai = f.ai();
    scores(ai.unitValues(), {511, -1});
    trigger = {};
    trigger.City = &f.record;
    trigger.Unit1 = GameCore::UnitTypes{0};
    trigger.Unit2 = GameCore::UnitTypes{1};
    trigger.ExpectedBonusValue = 8;
    tree.AssignTrigger(trigger);
    check(tree.UpdateNode(0, player, node, tree.editDecisions()[0]) == BT_SUCCESS &&
          *data.OutputPresentValue.Get() == 8 && *data.OutputCity.Get() == first &&
          data.OutputUnits.Get()->size() == 2 && data.OutputUnits.Get()->at(0).Item == trigger.Unit1 &&
          data.OutputUnits.Get()->at(1).Item == trigger.Unit2 && data.OutputUnits.Get()->front().NumTurns == -1 &&
          data.OutputUnits.Get()->front().Priority == bt::BEHAVIOR_TREE_PRIORITY::BTP_HIGH_PRIORITY,
          "decision dispatch uses both signed city bids with separate Q8 conversion");
    f.add(first + 1, {18, 8});
    auto& other = f.manager.state(first + 1);
    scores(other.unitValues(), {768, 255});
    trigger.City = nullptr;
    check(update() == BT_SUCCESS && *data.OutputPresentValue.Get() == 11, "best city per unit");

    trigger = {};
    ai.plots = {{{13, 8}, true, true, false, {1024}}};
    other.plots = {{{19, 8}, true, true, false, {256}}};
    for (auto* build : {&ai, &other}) {
        build->setBestImprovement(GameCore::ImprovementTypes{0});
        build->plots[0].can_improve = true;
        build->plots[0].improvements_q8 = {543};
    }
    trigger.Improvement = GameCore::ImprovementTypes{0};
    check(update() == BT_SUCCESS && *data.OutputCity.Get() == first + 1 &&
          *data.OutputLocation.Get() == PlotCoord{19, 8} && *data.OutputPresentValue.Get() == 2 &&
          data.OutputImprovements.Get()->front().Item == trigger.Improvement, "last city wins an explicit tie");
    trigger.Improvement = GameCore::ImprovementTypes{-1};
    trigger.BestImprovement = true;
    check(update() == BT_SUCCESS && *data.OutputCity.Get() == UINT32_MAX &&
          *data.OutputLocation.Get() == PlotCoord{13, 8}, "automatic improvement keeps the first strictly better site");

    struct RestoreContext {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) saved = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = saved; }
    } restore;
    auto catalog = std::make_unique<Test::DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Definition::Technology technology{};
    GameCore::Definition::Civic civic{};
    technology.SetCollectionIndex(4);
    civic.SetCollectionIndex(7);
    auto district = std::make_unique<GameCore::Definition::District>();
    district->SetPrereqTechReference(&technology);
    district->SetPrereqCivicReference(&civic);
    const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions())
        .push_back(std::move(district));
    bind(data.OutputDistricts, DISTRICT_LIST);
    bind(data.OutputTech, TECH_LIST);
    bind(data.OutputCivic, CIVICS_LIST);
    trigger = {};
    trigger.District = GameCore::DistrictTypes{0};
    trigger.Technology = GameCore::TechTypes{4};
    trigger.Civic = GameCore::CivicTypes{3};
    check(update() == BT_SUCCESS && *data.OutputPresentValue.Get() == 4 &&
          data.OutputDistricts.Get()->size() == 1 && data.OutputTech.Get()->size() == 2 &&
          data.OutputTech.Get()->front().Item == trigger.Technology && data.OutputTech.Get()->back().Item == trigger.Technology &&
          data.OutputCivic.Get()->size() == 2 && data.OutputCivic.Get()->front().Item == trigger.Civic &&
          int(data.OutputCivic.Get()->back().Item) == 7, "direct research precedes district prerequisites without deduplication");

    bind(data.OutputBuildings, BUILDING_LIST);
    trigger = {};
    trigger.Building = GameCore::BuildingTypes{0};
    trigger.Count = 5;
    check(update() == BT_SUCCESS && *data.OutputPresentValue.Get() == 5 &&
          data.OutputBuildings.Get()->front().Item == trigger.Building && data.OutputTech.Get()->size() == 1,
          "building binding retains previous district prerequisites and count suppresses yield");
    auto row = std::make_unique<GameCore::Definition::Building>();
    GameCore::Definition::Building prerequisite;
    prerequisite.SetCollectionIndex(2);
    row->m_PrereqBuildingCollection.push_back(nullptr);
    row->m_PrereqBuildingCollection.push_back(&prerequisite);
    const_cast<GameCore::Definition::BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions())
        .push_back(std::move(row));
    *data.OutputLocation.Get() = center;
    trigger.City = &f.record;
    trigger.Count = 0;
    check(update() == BT_SUCCESS && data.OutputBuildings.Get()->size() == 1 &&
          int(data.OutputBuildings.Get()->front().Item) == 2 && *data.OutputLocation.Get() == center &&
          *data.OutputPresentValue.Get() == 0 && !f.gameplay.calls, "building prerequisites preserve point and skip null rows");
    tree.Uninitialize();
    check(board.GetList<int>(INT_DATA)->emplace(0) == 0 &&
          board.GetList<bt::PriorityList<GameCore::UnitTypes>>(UNIT_LIST)->emplace({}) == 0,
          "decode handles released in native order");
}

void contractStream() {
    namespace control = GameCore::AI::Control;
    UnitDefinitions defs;
    auto& building = defs.append(GameCore::Definitions::GetBuildingDefinitions(),
                                 [](auto& row) { row.SetBuildingType("BUILDING_MONUMENT"); });
    Fixture f;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    control::Factory factory;
    auto raw = factory.CreateContract(control::ContractType::CreateUnit);
    auto request = raw.As<control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{0}, center, player, 0xabcd4321, control::ControlPriority{2}, 8, first);
    request->MarkContractAccepted();
    request->SetTimeLimit(19);
    request->SetEstimate(7);
    request->SetPresentValue(FixedPointT<8>::FromRaw(-257));
    auto& fields = request->GetAutoArchive().variables;
    check(fields.size() == 14 && fields[0].name == "m_status" && fields[6].name == "m_player" &&
          fields[7].name == "m_extraPresentValue" && fields[9].name == "m_desiredBuilding" &&
          fields[0].dirty && fields[4].dirty && fields[7].dirty && fields[9].dirty &&
          !fields[8].dirty && !fields[10].dirty, "registered fields own the accepted request");

    std::stringstream bytes;
    Serialization::OStream out{bytes, f.defs, {}};
    request->Write(out);
    std::ostringstream expected;
    for (unsigned word : {3u, 3u, 0u, 2u, 19u, 7u, 1u, 0xabcd4321u, unsigned(-257),
                          1u, UINT32_MAX, unsigned(building.GetTypeHash()), UINT32_MAX,
                          unsigned(center.x), unsigned(center.y), unsigned(first)})
        Simulation::MessageStream::Write(expected, word);
    Simulation::MessageStream::Write(expected, false);
    check(bytes.str() == expected.str(), "version 3 contract then version 1 request with definition hash");
    auto loaded = factory.CreateContract(control::ContractType::CreateUnit);
    Serialization::IStream in{bytes, f.defs, {}};
    loaded->Read(in);
    check(loaded->GetId() == 1 && loaded->GetOwner() == 0xabcd4321 &&
          loaded->GetPlayer() == GameCore::PlayerTypes{0} && loaded->GetProgress() == Progress::CP_ACCEPTED &&
          loaded->GetPriority() == 2 && loaded->GetTimeLimit() == 19 && loaded->TimeEstimate() == 7 &&
          loaded->GetPresentValue().GetRaw() == -257 && loaded->m_numHandles == 1 &&
          loaded->GetAutoArchive().GetID() == request->GetAutoArchive().GetID() &&
          loaded.As<control::UnitRequestContract>()->GetBuilding() == GameCore::BuildingTypes{0},
          "read restores archive key and resolves the building without replacing handles");
    auto& restored = loaded->GetAutoArchive().variables;
    check(!restored[0].dirty && !restored[6].dirty && restored[8].dirty && restored[9].dirty &&
          restored[10].dirty && !restored[11].dirty && !restored[12].dirty && !restored[13].dirty,
          "stream loads bypass edits except for resolved definition assignments");
    std::istringstream shortBytes(bytes.str().substr(0, 35));
    Serialization::IStream truncated{shortBytes, f.defs, {}};
    control::Contract partial;
    bool rejected = false;
    try { partial.Read(truncated); }
    catch (const std::runtime_error&) { rejected = true; }
    check(rejected && partial.GetOwner() == 0xabcd4321 && !partial.GetAutoArchive().GetID() &&
          !f.gameplay.calls && !f.map_random.calls, "short base payload preserves prefix and leaves ID unpublished");
}

void controlStream() {
    namespace control = GameCore::AI::Control;
    UnitDefinitions defs;
    defs.append(GameCore::Definitions::GetBuildingDefinitions(),
                [](auto& row) { row.SetBuildingType("BUILDING_MONUMENT"); });
    defs.append(GameCore::Definitions::GetDistrictDefinitions(),
                [](auto& row) { row.SetDistrictType("DISTRICT_ENCAMPMENT"); });
    auto& game = defs.catalog.game;
    auto& slot = game.config.slots[0];
    slot.level = Simulation::Religion::minor_level;
    slot.SetAsAI();
    game.turn_state(0).valid = true;
    game.player_to_index[0] = 0;
    auto& player = game.players[0];
    player.id = 0;
    player.game = &game;
    player.ever_alive = true;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    auto& signals = player.GetSignals();
    control::Manager manager;
    manager.InitializePostLoad();
    player.ai_control = &manager;
    manager.Initialize(&player);
    manager.priority = 3;
    manager.has_out_of_turn_processing = manager.running_as_human = true;
    control::Callbacks callbacks;
    auto* a = manager.CreateController(&callbacks);
    auto* b = manager.CreateController(&callbacks);
    auto* c = manager.CreateController(&callbacks);
    manager.DestroyController(a);
    manager.DestroyController(c);
    b->run_priority = control::ControlPriority{4};
    b->recruit_priority = control::ControlPriority{0};
    b->MarkForDestroy();
    auto& factory = defs.catalog.global_ai.GetControlFactory();
    auto raw = factory.CreateContract(control::ContractType::CreateUnit);
    auto request = raw.As<control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{0}, center, player, b->GetID(), control::ControlPriority{2}, 8, first);
    request->SetStatus(Progress::CP_IN_PROGRESS);
    manager.DirectlyAddContract(request.get());
    manager.contracts.push_back(std::make_shared<Simulation::AICities::ContractOwner>());
    auto rawDistrict = factory.CreateContract(control::ContractType::CreateUnit);
    auto district = rawDistrict.As<control::UnitRequestContract>()->Initialize(
        GameCore::DistrictTypes{1}, center, player, b->GetID(), control::ControlPriority{1}, 4, first);
    district->MarkContractAccepted();
    manager.DirectlyAddContract(district.get());

    GameCore::AI::ValueManager values{};
    std::ostringstream buffer;
    Serialization::OStream out{buffer, values, {}};
    manager.Write(out);
    const auto bytes = buffer.str();
    std::ostringstream prefix;
    for (unsigned value : {2u, 0u, 3u, 0x10001u, 16u, 8u, 1u, 1u, 2u, 0x20001u, 4u, 0u,
                           0x30000u, 7u, 2u, 7u, 2u, 0u, 3u, 4u, 5u, 6u, 7u})
        Simulation::MessageStream::Write(prefix, value);
    Simulation::MessageStream::Write(prefix, true);
    Simulation::MessageStream::Write(prefix, true);
    Simulation::MessageStream::Write(prefix, 3u);
    const auto typeOffset = prefix.str().size();
    Simulation::MessageStream::Write(prefix, control::ContractType::CreateUnit);
    check(bytes.starts_with(prefix.str()), "control version, generation, sparse free order and contract count");
    auto load = [&](const std::string& payload) {
        std::istringstream input(payload);
        Serialization::IStream in{input, values, {}};
        manager.Read(in);
        check(input.peek() == EOF, "control consumed both requests and a null entry");
    };
    load(bytes);
    auto* saved = manager.Find(0x20001);
    check(saved && !saved->ShouldDestroy() && !saved->IsValid() && !manager.Find(1) &&
          saved->run_priority == control::ControlPriority{4} && saved->GetRecruitPriority() == control::ControlPriority{0} &&
          manager.priority == 3 && manager.HasOutOfTurnProcessing() && manager.running_as_human &&
          manager.IsInitialized() && player.ai_control == &manager && manager.owner == &player &&
          manager.contracts.size() == 2 && !request && !district && manager.FindContract(1)->instance == &player &&
          !signals.unit_created.Empty() && signals.building_created_in_city.Empty(),
          "reuse retires old handles, preserves full IDs and leaves transient pointers unbound");
    manager.InitializePostLoad();
    manager.InitializePostLoad();
    check(!signals.building_created_in_city.Empty() && signals.district_created_in_city.Empty(),
          "only working requests subscribe and repeated postload is idempotent");
    signals.building_created_in_city.Emit(0, first + 1);
    check(manager.FindContract(1)->GetProgress() == Progress::CP_IN_PROGRESS, "wrong city ignored");
    signals.building_created_in_city.Emit(0, first);
    check(manager.FindContract(1)->GetProgress() == Progress::CP_COMPLETED, "postload building completion");
    manager.FindContract(2)->SetStatus(Progress::CP_IN_PROGRESS);
    manager.InitializePostLoad();
    signals.district_created_in_city.Emit(1, first);
    check(manager.FindContract(2)->GetProgress() == Progress::CP_COMPLETED, "postload district completion");
    manager.OnPlayerConnectionChange(PlayerTypes{0});
    slot.SetAsHuman();
    manager.OnPlayerConnectionChange(PlayerTypes{1});
    check(manager.FindContract(1)->GetProgress() == Progress::CP_COMPLETED, "AI and other player changes ignored");
    manager.OnPlayerConnectionChange(PlayerTypes{0});
    check(manager.FindContract(1)->GetProgress() == Progress::CP_CANCELLED &&
          manager.FindContract(2)->GetProgress() == Progress::CP_CANCELLED, "human owner cancels every contract");
    slot.SetAsAI();
    load(bytes);
    check(signals.district_created_in_city.Empty() && signals.building_created_in_city.Empty() &&
          !signals.unit_created.Empty(), "reuse disconnects the previous requests");
    manager.InitializePostLoad();
    struct Request final : control::Contract {
        control::Manager& manager;
        std::vector<int>& order;
        int tag;
        Request(control::Manager& manager, std::vector<int>& order, int tag)
            : manager(manager), order(order), tag(tag) {}
        void InitializePostLoad() override {
            check(manager.turn_cache && manager.Find(0x20001) && !manager.Find(1),
                  "controller and turn slots precede the virtual contract callbacks");
            order.push_back(tag);
        }
    };
    std::vector<int> order;
    manager.DirectlyAddContract(new Request(manager, order, 7));
    manager.contracts.push_back(std::make_shared<Simulation::AICities::ContractOwner>());
    manager.DirectlyAddContract(new Request(manager, order, 3));
    manager.InitializePostLoad();
    check(order == std::vector<int>{7, 3}, "non-null contract hooks run in vector order");
    check(manager.CreateController(&callbacks)->GetID() == 0x40002, "next allocation uses restored head and generation");
    std::vector<int> priorities;
    auto subscription = signals.turn_activate.SubscribeHandle([](int, bool) {
        throw std::runtime_error("postload dispatched the player activation a second time");
    });
    manager.listeners.emplace_back(control::Manager::Listener{[&](int priority, bool first, GameCore::Random&) {
        check(first, "cached activation preserves the first-turn flag");
        priorities.push_back(priority);
    }});
    manager.DoTurnActivate(true, defs.catalog.gameplay);
    check(priorities == std::vector<int>{4, 3, 2, 1, 0} && manager.priority == 4 &&
          !manager.running_as_human && !manager.HasOutOfTurnProcessing() && !defs.catalog.gameplay.calls,
          "loaded control activates each priority once without gameplay draws");
    manager.BeginTurn();
    check(!manager.Find(0x20001) && manager.Find(0x40002), "begin turn removes only controllers without callbacks");

    auto reject = [&](std::string payload) {
        try { load(payload); }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("accepted invalid control record");
    };
    for (auto offset : {std::size_t{0}, std::size_t{4}, std::size_t{28}, std::size_t{32},
                        std::size_t{36}, std::size_t{48}, std::size_t{64}, typeOffset}) {
        auto bad = bytes;
        bad[offset] = char(0xfe);
        reject(bad);
    }
    bool shortRead = false;
    try { load(bytes.substr(0, bytes.size() - 1)); }
    catch (const std::runtime_error&) { shortRead = true; }
    check(shortRead && manager.contracts.size() == 1, "only complete requests enter the manager on short input");
    load(bytes);
    check(manager.contracts.size() == 2 && !signals.unit_created.Empty(),
          "manager remains reusable after an interrupted read");

    // Supply a second saved record independent of the writer. Load each factory
    // type with non-default data and compare every byte before activation.
    using namespace GameCore::Definitions;
    auto& unit = defs.append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_WARRIOR"); });
    auto& pottery = defs.append(GetTechnologyDefinitions(), [](auto& row) { row.SetTechnologyType("TECH_POTTERY"); });
    auto& writing = defs.append(GetTechnologyDefinitions(), [](auto& row) { row.SetTechnologyType("TECH_WRITING"); });
    auto& code = defs.append(GetCivicDefinitions(), [](auto& row) { row.SetCivicType("CIVIC_CODE_OF_LAWS"); });
    auto& craft = defs.append(GetCivicDefinitions(), [](auto& row) { row.SetCivicType("CIVIC_CRAFTSMANSHIP"); });
    auto& action = defs.append(GetDiplomaticActionDefinitions(),
                               [](auto& row) { row.SetDiplomaticActionType("DIPLOACTION_MAKE_PEACE"); });
    std::ostringstream mixed;
    mixed << bytes.substr(0, typeOffset - sizeof(unsigned));
    auto words = [&](std::initializer_list<unsigned> values) {
        for (auto word : values) Simulation::MessageStream::Write(mixed, word);
    };
    words({5});
    auto base = [&](control::ContractType type, unsigned id) {
        words({unsigned(type), 3, unsigned(Progress::CP_IN_PROGRESS), 0, 3, 12, 7, id, 0x20001, 512});
        return std::size_t(mixed.tellp());
    };
    using enum control::ContractType;
    base(CreateUnit, 11);
    words({1, unit.GetTypeHash(), UINT32_MAX, UINT32_MAX, 12, 8, first});
    Simulation::MessageStream::Write(mixed, true);
    const auto techOffset = base(ResearchTech, 12);
    words({2, writing.GetTypeHash(), pottery.GetTypeHash(), 0x43215678});
    const auto civicOffset = base(ResearchCivic, 13);
    words({1, craft.GetTypeHash(), code.GetTypeHash()});
    const auto plotOffset = base(PurchasePlot, 14);
    words({1, unsigned(-1), 29});
    const auto actionOffset = base(DiplomaticAction, 15);
    words({2, 17, action.GetTypeHash()});
    for (auto offset : {techOffset, civicOffset, plotOffset, actionOffset}) {
        auto bad = mixed.str();
        bad[offset] = 0;
        reject(bad);
    }
    auto duplicate = mixed.str();
    duplicate[techOffset - 3 * sizeof(unsigned)] = 11;
    reject(duplicate);
    auto foreign = mixed.str();
    foreign[techOffset - 7 * sizeof(unsigned)] = 1;
    reject(foreign);
    auto negative = mixed.str();
    negative.replace(typeOffset - sizeof(unsigned), sizeof(unsigned), sizeof(unsigned), char(0xff));
    reject(negative);
    load(mixed.str());
    manager.InitializePostLoad();
    manager.InitializePostLoad();
    check(manager.contracts.size() == 5 && !signals.unit_created_in_city.Empty() &&
          signals.building_created_in_city.Empty() && signals.district_created_in_city.Empty() &&
          static_cast<control::TechResearchContract*>(manager.FindContract(12))->GetTech() == GameCore::TechTypes{1} &&
          static_cast<control::CivicResearchContract*>(manager.FindContract(13))->GetCivic() == GameCore::CivicTypes{1},
          "mixed contract tags select the live factory and resolve both research goals");
    std::ostringstream rewritten;
    Serialization::OStream output{rewritten, values, {}};
    manager.Write(output);
    check(rewritten.str() == mixed.str(), "all five derived payloads rewrite exactly after postload");
    GameCore::Unit::Instance warrior{0, 0, 103};
    signals.unit_created_in_city.Emit(&warrior, first);
    check(manager.FindContract(11)->GetProgress() == Progress::CP_COMPLETED && warrior.GetAiController() == 0x20001,
          "saved production subscriptions transfer control to the restored controller");
    manager.Uninitialize();
    check(signals.unit_created.Empty() && signals.unit_created_in_city.Empty(),
          "reuse leaves no stale unit-created subscriptions");
}

void contractDispatch() {
    using namespace GameCore::AI;
    using namespace GameCore::AI::Control;
    using enum ContractType;
    Fixture f;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    auto& city = f.ai();
    CultureAi culture;
    Diplomatic diplomacy;
    GameCore::AI::Research research;
    GameCore::AI::Economic economy;
    Religious religion;
    auto reject = [](Contract& request, auto& controller) {
        const auto progress = request.GetProgress();
        const auto estimate = request.TimeEstimate();
        const auto handles = request.m_numHandles;
        check(!std::as_const(request).Validate(controller) && !request.Update(controller) &&
              !request.Execute(controller), "unhandled controller rejects each operation");
        check(request.GetProgress() == progress && request.TimeEstimate() == estimate &&
              request.m_numHandles == handles, "rejection leaves request state and subscriptions intact");
    };
    Contract base;
    base.SetEstimate(12);
    base.SetStatus(Progress::CP_ACCEPTED);
    base.InitializePostLoad();
    base.LogContract(nullptr, city);
    base.LogContract(nullptr, research);
    base.LogContract(nullptr, economy);
    base.LogContract(nullptr, religion);
    check(base.TimeEstimate() == 12 && base.GetProgress() == Progress::CP_ACCEPTED, "empty base hooks preserve state");
    reject(base, city);
    reject(base, culture);
    reject(base, diplomacy);
    reject(base, economy);
    reject(base, religion);
    reject(base, research);

    GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    auto& prototypes = BehaviorTree::Factory::Edit();
    check(active.components.behavior_tree_factory_index == 1 &&
          &GameCore::Game::GetInstance() == &active.game && &BehaviorTree::Factory::Get() == &prototypes,
          "tree factory belongs to the active component registry");
    auto& field = global.m_syncArchive.variables.back();
    check(field.name == "m_controlFactory" && !field.dirty, "factory initially clean");
    auto& factory = active.game.GetGlobalAi().GetControlFactory();
    check(field.value == &factory && field.dirty, "editing control marks its own archive field");
    check(!factory.CreateContract(ContractType{-1}) && !factory.CreateContract(ContractType{5}),
          "invalid types are rejected before allocating an ID");
    struct Interrupted final : ArchiveSync {
        std::array<std::string_view, 10> names{};
        unsigned count{};
        bool detached{};
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            if (field.name == "m_desiredDistrict") throw std::runtime_error("registration interrupted");
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (count < names.size()) names[count++] = field.name;
        }
        void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
    } interrupted;
    active.context.sync = &interrupted;
    bool unwound = false;
    try { (void)factory.CreateContract(CreateUnit); }
    catch (const std::runtime_error&) { unwound = true; }
    active.context.sync = nullptr;
    check(unwound && interrupted.detached && interrupted.count == 10 &&
          interrupted.names.front() == "m_desiredBuilding" && interrupted.names[1] == "m_desiredUnit" &&
          interrupted.names[2] == "m_extraPresentValue" && interrupted.names.back() == "m_status",
          "failed registration unwinds derived and base variables before detaching");
    auto unitRequest = factory.CreateContract(CreateUnit);
    check(unitRequest && unitRequest->GetId() == 1 && unitRequest->Update(economy) && unitRequest->Update(religion),
          "unit request overrides both purchase updates through a base handle");
    reject(*unitRequest.get(), culture);
    reject(*unitRequest.get(), research);
    reject(*unitRequest.get(), diplomacy);
    {
        GlobalAi other;
        Test::BehaviorTreeGame nested(&other);
        auto request = GameCore::Game::GetInstance().GetGlobalAi().GetControlFactory().CreateContract(CreateUnit);
        check(request->GetId() == 1 && &BehaviorTree::Factory::Get() != &prototypes, "game-local IDs and prototypes");
        nested.game.components = nullptr;
        bool rejected = false;
        try { (void)BehaviorTree::Factory::Get(); }
        catch (const std::logic_error&) { rejected = true; }
        check(rejected, "a detached game cannot borrow another game's prototypes");
    }
    check(&BehaviorTree::Factory::Get() == &prototypes, "enclosing registry restored");

    struct Releases final : ArchiveSync {
        std::array<std::string_view, 12> fields{};
        unsigned count{};
        void Release(FAutoArchive&, const FAutoArchive::Variable& variable) noexcept override {
            if (count < fields.size()) fields[count] = variable.name;
            ++count;
        }
    };
    auto verify = [&]<class T>(ContractType kind, std::initializer_list<std::string_view> expected) {
        Releases released;
        auto handle = GameCore::Game::GetInstance().GetGlobalAi().GetControlFactory().CreateContract(kind);
        check(handle && handle->GetId() == static_cast<unsigned>(kind) + 1 && handle->m_contractType == kind &&
              dynamic_cast<T*>(handle.get()), "factory uses XP2 tag and advances the shared ID");
        auto* request = handle.As<T>();
        check(request == handle.get(), "mutable typed view shares the allocation");
        if constexpr (!std::is_same_v<T, DiplomaticActionContract>)
            check(std::as_const(handle).As<T>() == request, "const view shares the allocation");
        if constexpr (std::is_same_v<T, TechResearchContract>)
            check(request->GetTech() == GameCore::TechTypes{-1}, "empty tech goal");
        if constexpr (std::is_same_v<T, CivicResearchContract>)
            check(request->GetCivic() == GameCore::CivicTypes{-1}, "empty civic goal");
        auto& archive = handle->GetAutoArchive();
        const auto common = base.GetAutoArchive().variables.size();
        check(archive.variables.size() == common + expected.size(), "derived archive extends common fields");
        unsigned i = 0;
        for (auto name : expected) {
            const auto& entry = archive.variables[common + i++];
            check(entry.name == name && !entry.dirty && entry.value, "derived fields registered in native order");
        }
        reject(*handle.get(), city);
        check(!city.ReceiveContract(handle) && city.contracts().empty(), "city ignores requests for other controllers");
        archive.sync = &released;
        auto alias = handle;
        handle.Release();
        check(!handle.As<T>() && alias && !released.count, "one live alias retains all fields");
        alias.Release();
        check(released.count == common + expected.size() && released.fields[expected.size()] == "m_extraPresentValue" &&
              std::equal(expected.begin(), expected.end(), std::make_reverse_iterator(released.fields.begin() + expected.size())),
              "last handle releases derived fields in reverse order before base fields");
    };
    verify.operator()<TechResearchContract>(ResearchTech, {"m_goalTech", "m_nextTech", "m_bestController"});
    verify.operator()<CivicResearchContract>(ResearchCivic, {"m_goalCivic", "m_nextCivic"});
    verify.operator()<PurchasePlotContract>(PurchasePlot, {"m_purchasePlot"});
    verify.operator()<DiplomaticActionContract>(DiplomaticAction, {"m_enemy", "m_action"});
    check(!f.gameplay.calls && !f.map_random.calls, "no RNG during controller rejection or destruction");
}

void contractLifetime() {
    namespace control = GameCore::AI::Control;
    constexpr GameCore::PlayerTypes playerId{0};
    auto game = [] {
        auto f = std::make_unique<Fixture>();
        f->config.slots[0].level = Simulation::Religion::minor_level;
        f->turns.players[0].major = false;
        f->turns.players[0].valid = true;
        f->game.player_to_index[0] = 0;
        auto& player = f->game.players[0];
        player.id = 0;
        player.game = &f->game;
        player.ai_control = &f->control;
        f->control.initialized = true;
        return f;
    };
    auto load = [](Fixture& f) {
        control::Factory factory;
        auto raw = factory.CreateContract(control::ContractType{0});
        auto request = raw.As<control::UnitRequestContract>()->Initialize(
            GameCore::BuildingTypes{0}, center, f.game.players[0], 15, control::ControlPriority{2}, 8, first);
        f.control.DirectlyAddContract(request.get());
        return request;
    };

    {
        auto detached = game();
        detached->control.players = detached->game.player_view.storage;
        auto pending = load(*detached);
        auto allocation = pending->ownership.lock();
        detached->game.player_to_index[0] = -1;
        delete allocation->value.release();
        check(detached->control.contracts.size() == 1 && !pending,
              "unmapped player skips manager removal on destruction");
        detached->control.Uninitialize();
        check(detached->control.contracts.empty(), "shutdown retires an already deleted entry");
    }
    auto firstGame = game();
    firstGame->control.players = firstGame->game.player_view.storage;
    auto secondGame = game();
    auto& f = *firstGame;
    Handle delayed(f.game), restored(f.game), missed(f.game);
    delayed.Subscribe(playerId, 1);
    restored.Subscribe(playerId, 1);
    missed.Subscribe(playerId, 1);
    GameCore::AI::CityBuild saved;
    saved.workingContract() = Handle(f.game);
    saved.workingContract().Subscribe(playerId, 1);
    saved.contracts().reserve(2);
    saved.contracts().emplace_back(f.game).Subscribe(playerId, 1);
    saved.contracts().emplace_back(f.game).Subscribe(playerId, 9);
    saved.InitializePostLoad();
    auto& fields = saved.GetAutoArchive().variables;
    fields[7].dirty = fields[8].dirty = false;
    restored.InitializePostLoad();
    check(!missed.get(), "mutable miss clears the saved key");
    auto second = load(*secondGame);
    check(!std::as_const(delayed).get() && second->m_numHandles == 1, "const lookup leaves the saved key alone");
    f.control.DirectlyAddContract(nullptr);
    check(f.control.contracts.empty(), "null registration ignored");
    auto request = load(f);
    saved.InitializePostLoad();
    saved.InitializePostLoad();
    check(fields[7].dirty && fields[8].dirty &&
          std::as_const(saved.workingContract()).get() == request.get() &&
          std::as_const(saved.contracts()[0]).get() == request.get() &&
          !std::as_const(saved.contracts()[1]).get(), "post-load resolves saved working and managed requests");
    saved.workingContract().Release();
    saved.contracts().clear();
    restored.InitializePostLoad();
    restored.InitializePostLoad();
    check(restored == request.get() && request->m_numHandles == 2 && !missed.get(),
          "post-load retries a miss and subscribes only once");
    check(delayed.get() == request.get() && delayed.get() != second.get() && request->m_numHandles == 3 &&
          second->m_numHandles == 1, "lazy lookup stays in its own game and caches the result");
    {
        Handle alias = request;
        alias = restored;
        auto& self = alias;
        alias = self;
        check(request->m_numHandles == 4, "alias assignment and self-assignment preserve counts");
        alias = std::move(second);
        check(second == request.get() && alias->m_numHandles == 1, "move assignment swaps both live bindings");
        alias.Release();
        check(secondGame->control.contracts.empty() && request->m_numHandles == 4, "move releases the right game");
    }
    second.Release();
    restored.Release();
    delayed.Release();
    check(request->m_numHandles == 1, "each live alias removes one reference");
    request.Release();
    check(!f.control.CheckContract(1), "last owner unregisters the request");

    auto stale = load(f);
    auto invalid = stale;
    f.game.player_to_index[0] = -1;
    invalid.Release();
    check(!invalid && stale->m_numHandles == 2, "invalid mapping suppresses decrement");
    f.game.player_to_index[0] = 0;
    invalid.Subscribe(playerId, 1);
    f.control.initialized = false;
    invalid.Release();
    check(stale->m_numHandles == 3, "uninitialized control suppresses decrement");
    f.control.initialized = true;
    auto retired = stale->ownership.lock();
    f.control.has_out_of_turn_processing = true;
    f.control.Uninitialize();
    check(!retired->value && !f.control.IsInitialized() && f.control.contracts.empty() &&
          !f.control.has_out_of_turn_processing && f.control.priority == -1 && !f.game.players[0].ai_control,
          "control shutdown deletes registered requests before aliases go away");
    f.manager.Initialize(f.control);
    f.game.players[0].ai_control = &f.control;
    f.control.initialized = true;
    auto replacement = load(f);
    check(!stale && stale == nullptr && !(stale != nullptr) && !std::as_const(stale).get() && !stale.get(),
          "retired aliases cannot expose a deleted request or resolve a reused ID");
    stale.Release();
    check(replacement->m_numHandles == 1 && f.control.FindContract(1) == replacement.get(),
          "an old alias cannot release a reused ID");
    auto orphan = replacement;
    f.control.RemoveContract(1);
    orphan.Release();
    check(replacement->m_numHandles == 2, "removed registration suppresses decrement");
    replacement.Release();
    Handle unclaimed(f.game);
    unclaimed.Subscribe(new control::Contract);
    auto original = unclaimed->ownership.lock();
    auto survivor = load(f);
    auto allocation = survivor->ownership.lock();
    firstGame.reset();
    check(!allocation->value && !survivor.get(), "game destruction retires remaining control contracts");
    unclaimed.Release();
    check(original->value && original->value->m_numHandles == 1, "shutdown skips even a playerless decrement");
    survivor.Release();
    check(!survivor, "release after game destruction clears the handle");
}

void buildRequests(bool naval) {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace control = GameCore::AI::Control;
    using enum bt::DataTypes;
    using enum bt::ACTION_STATE;
    constexpr control::ControlPriority normal{2};
    Fixture f;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.ai_control = &f.control;
    f.control.initialized = true;
    GameCore::AI::Military military;
    GameCore::AI::GrandStrategic strategic;
    player.military_ai = &military;
    strategic.bind(player);
    strategic.unitPriorityBoosts().assign(2, 4);
    strategic.unitPriorityBoosts()[1] = -3;
    GameCore::Map::Improvement::Builder build{f.cities, f.rules};
    Wonders::World land{build};
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{build, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    f.cities.terrain_builder = &terrain;
    GameCore::Player::Congress congress;
    Stats::UnitDefinition definitions[5]{};
    GameCore::Player::Stats stats{f.roster.grants.treasury, congress, {}, {}, definitions};
    stats.player = &f.roster.grants;
    CityTraining live{f.grants, stats, 0, first, center, &f.cities};
    f.training.creation = &live;
    f.training.create_unit = {};
    f.training.major = false;
    f.queue.parent = &f.record;
    f.game.grants = &f.grants;
    f.grants.types.resize(5);
    auto& type = f.grants.types[1];
    type.hash = 0x10001;
    type.domain = f.unit_defs[1].domain = naval ? 0 : 2;
    type.combat = f.unit_defs[1].combat;
    type.formation_class = 2;
    f.unit_defs[1].cost = 30;
    f.grants.plot = [&](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot& plot) {
        return init::PlacementPlot{.water = f.rules.plots.at(plot.index).IsWater(f.defs)};
    };
    constexpr PlotCoord port{14, 8};
    py::DistrictState state{0, true};
    DistrictWork harbor{state, f.map.GetPlotIndex(port)};
    f.roster.grants.build_units = {1, 1};
    f.techs.unit_techs.resize(1);
    f.culture.unit_civics.resize(1);
    GameCore::AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame treeGame(&global);
    auto& factory = global.GetControlFactory();
    bt::Manager manager;
    player.behavior_trees = &manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& tree = manager.install(65538, "City request", 1, normal);
    auto& def = tree.editDefinitions()[0];
    def.NodeShape = bt::NODE_SHAPE::NS_LEAF;
    def.NodeType = bt::NODE_TYPE::NT_BUILD_FROM_CITY;
    auto& d = def.Data.value.emplace<bt::BuildFromCityData>();
    auto bind = [&]<class T>(bt::SharedData<T>& field, bt::DataTypes type, bt::StoredValue<T> value) {
        auto* list = manager.EditBlackboard().GetList<T>(type);
        field.Initialize(list, static_cast<int>(type), list->emplace(value));
    };
    auto& city = f.ai();
    auto& signals = player.GetSignals();
    check(signals.received_new_contract.GetSubscriptionCount() == 1, "city is subscribed");
    check(bt::BuildFromCityNode::Update(def.Data, player, tree) == BT_ERROR, "unbound request");
    bind(d.DesiredUnits, UNIT_LIST, {{GameCore::UnitTypes{0}, 5, {}}});
    bind(d.ContractId, INT_DATA, -1);
    bind(d.RequiredCity, INT_DATA, first);
    bind(d.PresentValue, INT_DATA, 9);
    bind(d.ContractPriority, INT_DATA, 5);
    bind(d.ReleaseUnitWhenBuilt, BOOL_DATA, !naval);
    auto execute = [&] { bt::BuildFromCityNode::Execute(def.Data, tree, manager, player); };
    execute();
    f.control.human = true;
    check(bt::BuildFromCityNode::Update(def.Data, player, tree) == BT_RUNNING && d.MakeContract &&
          d.ChosenCity == first, "eligible city and unit prerequisites");
    execute();
    check(!d.UnitContract && f.control.contracts.empty(), "human and unarmed nodes skip creation");
    f.control.human = false;
    treeGame.game.global_ai = nullptr;
    execute();
    check(!d.UnitContract && f.control.contracts.empty(), "no control factory without an active AI");
    treeGame.game.global_ai = &global;
    f.roster.grants.build_units[0] = -1;
    execute();
    check(!d.UnitContract && f.control.contracts.empty(), "unavailable replacement consumes only factory ID");
    f.roster.grants.build_units[0] = 1;
    military.AllowUnitConstruction(false);
    execute();
    check(d.UnitContract == 2 && *d.ContractId.Get() == -1 && !f.control.CheckContract(2) &&
          city.contracts().empty() && tree.contracts().empty(), "rejected request released");
    check(bt::BuildFromCityNode::Update(def.Data, player, tree) == BT_FAILURE, "failed shared request");
    d.UnitContract = 0;
    military.AllowUnitConstruction(true);
    if (naval) {
        auto raw = factory.CreateContract(control::ContractType{0});
        auto probe = raw.As<control::UnitRequestContract>()->Initialize(
            GameCore::UnitTypes{1}, player, tree.GetControlId(), normal, 9, first, false);
        auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
        tile.city = true;
        tile.valid_domains = 1;
        check(f.queue.CanTrain(1, 0, false) && !probe->Validate(city), "inland despite valid domain");
        const int coast = f.map.GetPlotIndex({13, 8});
        f.rules.plots[coast].terrain = 15;
        f.cities.plots[coast].landmass = 4;
        f.cities.landmass_sizes[4] = land.lake_max_size;
        check(!probe->Validate(city), "adjacent lake");
        ++f.cities.landmass_sizes[4];
        check(probe->Validate(city), "adjacent sea");
        f.rules.plots[coast].terrain = 0;
        tile.valid_domains = 0;
        f.zoning.districts = {nullptr, &harbor};
        f.record.districts.Initialize(f.record, f.cities);
        harbor.id = 0x10007;
        f.record.districts.ids = {0x10005, harbor.id};
        f.zone_player.districts.emplace(harbor.id, &harbor);
        f.zones[0].military_domain = "DOMAIN_SEA";
        check(!probe->Validate(city), "dry harbor");
        f.rules.plots[harbor.plot].terrain = 15;
        f.cities.plots[harbor.plot].landmass = 4;
        --f.cities.landmass_sizes[4];
        check(!probe->Validate(city), "harbor on lake");
        ++f.cities.landmass_sizes[4];
        state.complete = false;
        check(!probe->Validate(city), "incomplete harbor");
        state.complete = true;
        check(probe->Validate(city), "completed ocean harbor");
        f.zone_player.districts.erase(harbor.id);
        check(!probe->Validate(city), "a stale production pointer cannot supply naval access");
        f.zone_player.districts.emplace(harbor.id, &harbor);
    }
    scores(city.unitValues(), {10, 2400, 0, 0, 0});
    check(tree.Update(normal) && tree.GetActionState() == BT_RUNNING, "leaf schedules real order");
    const auto id = d.UnitContract;
    auto handle = tree.GetContract(id);
    const auto* request = std::as_const(handle).As<control::UnitRequestContract>();
    check(id == (naval ? 4u : 3u) && request && request->GetId() == id && request->GetUnit() == GameCore::UnitTypes{1} &&
          request->GetOwner() == tree.GetControlId() && request->GetPlayer() == GameCore::PlayerTypes{0} &&
          d.ContractOwner == request->GetPlayer() && request->GetPriority() == 2 &&
          request->GetPresentValue().raw == 2304 && request->GetProgress() == Progress::CP_ACCEPTED &&
          *d.ContractId.Get() == static_cast<int>(id) && request->GetTimeLimit() == -1 &&
          f.control.FindContract(id) == request && std::as_const(tree).GetContract(id) == request &&
          handle->GetAutoArchive().GetID() == ComponentID{PlayerTypes(0), id, ComponentID::AI_CONTRACT}.GetBits(),
          "replacement, signed priority boost, Q8 and shared ID");
    GameCore::Tag::Repository tags;
    f.unit_defs[1].hash = type.hash;
    tags.hash_types = {{type.hash, 0}};
    tags.tag_names = {"CLASS_RECON"};
    tags.type_tags = {{0, 0}};
    f.training.tags = &tags;
    f.manager.war_footing = true;
    check(!request->Validate(city), "defense rejects a unit carrying CLASS_RECON");
    tags.type_tags.clear();
    f.unit_defs[1].bombard = 1;
    check(!request->Validate(city), "defense rejects positive bombard");
    f.unit_defs[1].bombard = 0;
    check(request->Validate(city), "untagged combat unit can defend");
    f.manager.war_footing = false;
    f.training.tags = nullptr;
    f.control.SubmitContract(handle);
    execute();
    tree.Reset(normal, true);
    check(tree.Update(normal) && !d.MakeContract && city.contracts().size() == 1 &&
          f.control.contracts.size() == 1 && handle->m_numHandles == 3, "repeat leaves live handles intact");
    city.plots = {{center, false, true, false, {}, {7, 0, 1}},
                  {{11, 8}, false, true, false, {}, {7, 0, 2}}};
    check(city.GetReservedPlot(7, 1) == center && city.GetReservedPlot(7, 0) == PlotCoord{11, 8},
          "last matching reservation");
    city.QueueNextBuild();
    check(city.workingContract() == request && f.queue.Front() && f.queue.Front()->item == ProductionItem{Kind::unit, 1} &&
          city.defaultBuildValue().raw == 2400 && request->TimeEstimate() >= 0 &&
          request->GetProgress() == Progress::CP_IN_PROGRESS, "contract selects and queues replacement unit");
    NpcUnit view;
    std::string trace;
    auto gameStop = f.game.GetSignals().unit_created_in_city.Subscribe(
        [&](GameCore::Unit::Instance* produced, const GameCore::City::Instance* origin) {
            check(origin == &f.record && f.queue.Front() && stats.GetNumUnitsConstructed(1) == 1 &&
                  request->GetProgress() == Progress::CP_IN_PROGRESS && produced->controller == none &&
                  produced == f.roster.grants.FindByID(produced->GetID()), "game signal after live creation");
            view.record = produced;
            f.control.units.push_back(&view);
            trace += 'G';
        });
    auto playerStop = signals.unit_created_in_city.Subscribe([&](GameCore::Unit::Instance* produced, Id source) {
        check(source == first && produced == view.record && request->GetProgress() == Progress::CP_COMPLETED,
              "player signal completes request before queue removal");
        trace += 'P';
    });
    check(!f.queue.AddProgress({30, type.hash}, 29 * 256, 29 * 256, true) && trace.empty() &&
          f.roster.grants.units.empty(), "unfinished order");
    check(f.queue.AddProgress({30, type.hash}, 256, 256, true) && trace == "GP" && !f.queue.Front() &&
          f.queue.units_q8[1] == 0 && view.record->operations.location == (naval ? port : center) &&
          view.record->controller == (naval ? tree.GetControlId() : none) &&
          view.controller == view.record->controller, "placement and optional controller transfer");
    gameStop();
    playerStop();
    tree.RemoveContract(id);
    check(!tree.GetContract(id) && f.control.CheckContract(id), "city and caller still hold request");
    city.UpdateWorkingContract();
    check(!city.workingContract() && request->GetProgress() == Progress::CP_COMPLETED, "working handle retired");
    city.QueueNextBuild();
    check(city.contracts().empty() && handle->m_numHandles == 1, "queue drops completed request");
    handle.Release();
    check(!f.control.CheckContract(id) && signals.unit_created_in_city.Empty(), "last release disconnects");
    auto raw = factory.CreateContract(control::ContractType{0});
    auto* fresh = raw.As<control::UnitRequestContract>();
    const auto& fields = raw->GetAutoArchive().variables;
    check(fields.size() == 14 && fields[8].name == "m_desiredUnit" && fields[9].name == "m_desiredBuilding" &&
          fields[10].name == "m_desiredDistrict" && fields[11].name == "m_desiredLocation" &&
          fields[12].name == "m_requiredCity" && fields[13].name == "m_keepControl" &&
          fresh->GetUnit() == GameCore::UnitTypes{-1} && fresh->GetBuilding() == GameCore::BuildingTypes{-1} &&
          fresh->GetDistrict() == GameCore::DistrictTypes{-1} &&
          *static_cast<const PlotCoord*>(fields[11].value) == PlotCoord::Default() &&
          *static_cast<const unsigned*>(fields[12].value) == none && !*static_cast<const bool*>(fields[13].value) &&
          !fresh->Validate(city), "factory registers six empty request fields in order");
    auto failed = fresh->Initialize(
        GameCore::UnitTypes{1}, player, tree.GetControlId(), normal, -1, first + 1, false);
    raw.Release();
    check(!failed->Validate(city) && failed->GetPresentValue().raw == -256 &&
          *static_cast<const GameCore::UnitTypes*>(fields[8].value) == GameCore::UnitTypes{1} &&
          *static_cast<const unsigned*>(fields[12].value) == first + 1, "required city and negative Q8");
    failed->SetTimeLimit(4);
    check(failed->GetTimeLimit() == 4, "time limit");
    f.manager.units[1].must_purchase = true;
    f.training.requirements = [](Int, Int, bool) { return false; };
    check(!failed->Execute(city) && failed->GetProgress() == Progress::CP_FAILED &&
          *static_cast<const unsigned*>(fields[12].value) == first + 1 && signals.unit_created_in_city.Empty(),
          "failed build leaves city binding and subscriptions unchanged");
    tree.ManageContract(failed);
    tree.Uninitialize();
    check(failed->GetProgress() == Progress::CP_CANCELLED && f.gameplay.calls == 0, "owner cancels without RNG");
}

void cityBuildStream() {
    using namespace GameCore::Definitions;
    namespace control = GameCore::AI::Control;
    using GameCore::AI::CityManager;
    using Simulation::MessageStream::Write;
    UnitDefinitions defs;
    defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_TEST"); });
    defs.append(GetImprovementDefinitions(), [](auto& row) { row.SetImprovementType("IMPROVEMENT_TEST"); });
    defs.append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_TEST"); });
    defs.append(GetProjectDefinitions(), [](auto& row) { row.SetProjectType("PROJECT_TEST"); });
    defs.addWeight("PSEUDOYIELD_TEST", 1);
    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.config.slots[0].SetAsAI();
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    auto& player = f.game.players[0];
    player.id = 0;
    player.ever_alive = true;
    player.game = &f.game;
    player.ai_control = &f.control;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    f.control.Initialize(&player);
    auto& manager = f.manager;
    auto* unused = manager.Create();
    auto& build = f.ai();
    auto* original = &build;
    auto* another = manager.Create();
    manager.Destroy(unused);
    manager.Destroy(another);
    const auto id = f.record.city_build_ai_id;
    check(id == 0x20001 && manager.m_cityAis.FirstFree() == 2, "city AI saves a nonsequential free chain");
    build.CacheCityPseudoYield(FixedPointT<8>::FromRaw(-257), GameCore::PseudoYieldTypes{0});
    build.setBestImprovement(GameCore::ImprovementTypes{0});
    auto& reservation = build.evaluators.front().GetReservation();
    reservation.Tag = 0x8abc1234;
    reservation.Value.raw = 202;
    build.setDoneOffTurn(true);
    build.buildingValues()[0].raw = 77;
    build.buildingValues()[36].raw = -33;
    build.unitValues()[0].raw = 111;
    build.projectValues()[0].raw = 999;
    build.defaultBuildValue().raw = 101;
    auto& unitInfo = build.m_cityUnitEfficiencies.emplace_back();
    unitInfo.UnitType = GameCore::UnitTypes{0};
    unitInfo.MaxDamage = 100;
    unitInfo.IsRanged = unitInfo.IsNaval = unitInfo.HasZoneOfControl = false;
    unitInfo.CivUnique = unitInfo.ExcludeFromEfficiencyCalculation = false;
    unitInfo.CanBuild = true;
    unitInfo.Speed = 2;
    unitInfo.Range = 1;
    unitInfo.MainCombatStrength = unitInfo.Defense = 20;
    unitInfo.EfficiencyAgainstPlayer.emplace_back().raw = -701;
    unitInfo.RawEfficiency.raw = 512;
    build.workingContract() = Handle(f.game);
    build.workingContract().Subscribe(PlayerTypes{0}, 1);
    build.contracts().reserve(2);
    build.contracts().emplace_back(f.game).Subscribe(PlayerTypes{0}, 1);
    build.contracts().emplace_back(f.game).Subscribe(PlayerTypes{0}, 9);
    f.game.GetSignals().route_started.Emit(f.record.key, WorkerCityID{0, first + 1});
    const auto save = [&] {
        std::ostringstream bytes;
        Serialization::OStream out{bytes, f.defs, {}};
        check(&(out << manager) == &out, "city manager returns its output stream");
        return bytes.str();
    };
    const auto load = [&](const std::string& data) {
        std::istringstream bytes(data + "!");
        Serialization::IStream in{bytes, f.defs, {}, &f.world};
        check(&(in >> manager) == &in, "city manager returns its input stream");
        check(bytes.get() == '!', "city pool stops before the next participant");
    };
    const auto saved = save();
    std::ostringstream prefix;
    for (unsigned value : {2u, 0u, 0x10001u, 16u, 8u, 1u, 1u, 17u, 0x20000u, unsigned(first),
                           unsigned(first), 0u, id, 3u})
        Write(prefix, value);
    check(saved.starts_with(prefix.str()), "pool slot and full city and AI generations use distinct fields");
    {
        std::stringstream body;
        Serialization::OStream out{body, f.defs, {}};
        check(&(out << build) == &out && std::string_view(saved).substr(7 * sizeof(unsigned)).starts_with(body.view()),
              "one city build follows the slot index");
        body.put('!');
        build.defaultBuildValue().raw = -1;
        Serialization::IStream in{body, f.defs, {}, &f.world};
        check(&(in >> build) == &in && body.get() == '!' && save() == saved &&
              player.GetSignals().received_new_contract.GetSubscriptionCount() == 1,
              "direct city read stops before the next slot and preserves one subscription");
    }
    const auto rejected = [&](const std::string& data) {
        bool failed = false;
        try { load(data); } catch (const std::exception&) { failed = true; }
        check(failed && manager.m_cityAis.empty() && !f.record.HasCityBuildAI(),
              "invalid pool releases partially published builds and city pointers");
    };
    auto stale = saved;
    stale.at(38) ^= 1;
    rejected(stale);
    auto mismatched = saved;
    mismatched.at(50) ^= 1;
    rejected(mismatched);
    rejected(saved.substr(0, saved.size() - 50));
    auto broken = saved;
    broken.at(broken.size() - 4) = 1;
    rejected(broken);
    load(saved);
    auto* restored = manager.Find(1);
    check(restored && restored == original && manager.Find(0x90001) == restored &&
          restored->GetComponentID().GetID() == id && restored->GetCity() == &f.record &&
          &f.record.EditCityBuildAI() == restored && restored->evaluation.IsUpdated() &&
          restored->doneOffTurn() && restored->GetTrade().currentRoutes() == 1 &&
          player.GetSignals().received_new_contract.GetSubscriptionCount() == 1 &&
          f.control.update.size() == 1, "manager reuse restores one live city and one subscription");
    const auto& plot = restored->evaluators.front().GetEvaluation();
    check(plot.Reservation == restored->reservations().data() && plot.Reservation->Tag == 0x8abc1234 &&
          plot.BuildingAdjacencyBonuses[0].raw == 77 && restored->plots.at(0).buildings_q8.at(0) == 77 &&
          restored->buildingValues()[36].raw == -33 && restored->GetBestImprovementToMake() == 0 &&
          restored->m_cityUnitEfficiencies[0].EfficiencyAgainstPlayer.at(0).raw == -701 &&
          restored->GetCityPseudoYield(GameCore::PseudoYieldTypes{0}).raw == -257 && save() == saved,
          "hash-indexed scores, linked evaluator rows, unit efficiencies and deferred handles round-trip");
    Test::DefinitionContext live{f.game};
    live.context.m_pkDefinitions = std::move(defs.catalog.context.m_pkDefinitions);
    control::Factory factory;
    auto raw = factory.CreateContract(control::ContractType::CreateUnit);
    auto request = raw.As<control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{0}, center, player, 15, control::ControlPriority{2}, 8, first);
    f.control.DirectlyAddContract(request.get());

    init::PlayerStream stream{f.config};
    GameCore::Player::Bonuses bonuses{player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{*player.EditFormations(), goodies, bonuses};
    records.control_definitions = records.city_ai_definitions = &f.defs;
    GameCore::AI::CultureAi culture;
    player.culture_ai = &culture;
    culture.Initialize(&player);
    culture.greatWorkManager().workingGreatWorkValues().push_back(FixedPointT<8>::FromRaw(813));
    culture.greatWorkManager().DoTurnActivate();
    records.culture_ai_definitions = &f.defs;
    std::stringstream wire;
    auto external = [](init::PlayerPart part, auto&, auto&) {
        return part != init::PlayerPart::control && part != init::PlayerPart::city_manager &&
               part != init::PlayerPart::culture_ai;
    };
    stream.WritePlayer(wire, player, records, external);
    culture.Uninitialize();
    culture.greatWorkManager().workingGreatWorkValues().clear();
    culture.greatWorkManager().DoTurnActivate();
    stream.ReadPlayer(wire, player, records, external);
    restored = manager.Find(1);
    auto* loaded = f.control.FindContract(1);
    check(wire.peek() == EOF && restored && loaded && !request && save() == saved &&
          !std::as_const(restored->workingContract()).get(), "player stream preserves unresolved city requests");
    GameCore::AI::GrandStrategic strategic;
    strategic.bind(player);
    bool linked = false;
    f.game.player_lifecycle.post_load = [&](init::PlayerPostLoad step, int owner) {
        if (step == init::PlayerPostLoad::religious && owner == 0)
            linked = std::as_const(restored->workingContract()).get() == loaded;
    };
    player.InitializePostLoad();
    f.game.player_lifecycle.post_load = {};
    check(linked && std::as_const(restored->contracts()[0]).get() == loaded &&
          !std::as_const(restored->contracts()[1]).get(), "strategic load reattaches city requests before religious AI");
    check(culture.boundTo(player) && culture.GetGreatWorkValue(GameCore::GreatWorkListIndex{0}, true).raw == 813 &&
          player.GetSignals().received_new_contract.GetSubscriptionCount() == 2,
          "player v47 restores culture after the city manager, one contract listener each");
    culture.Uninitialize();
    player.culture_ai = nullptr;
    auto* next = manager.Create();
    check(next->GetComponentID().GetID() == 0x40002, "next city uses saved generation and free-list head");
    manager.Destroy(next);
    restored->workingContract().Release();
    restored->contracts().clear();
    f.control.InitializePostLoad();
    f.control.priority = 2;
    f.control.DoTurn(true, f.gameplay);
    check(f.control.IsDoneTurn() && f.control.update.size() == 1 && f.control.finish.empty() &&
          f.queue.Front() && f.queue.Front()->item == project &&
          restored->defaultBuildValue().raw == 999 && !f.gameplay.calls && !f.map_random.calls,
          "NPC uses restored project valuation with no random draws");
    player.grand_strategic_ai = nullptr;

    manager.Destroy(restored);
    // Archive variables start with the city ID and omit the manager/stream version.
    std::ostringstream data;
    auto emit = [&](auto... fields) { (Write(data, fields), ...); };
    emit(first, 0, 3, true, 2, 1, 0x70001u, 1, -1, none, 0u, 4, true, center, center, none, 71);
    emit(0u, 0u, 0u, 3, f.record.GetComponentID(), 5, 6, 0u, 0u);
    emit(0u, 0u, -90, 270, 0u, 1u);
    Simulation::MessageStream::WriteString(data, "Test event");
    emit(6u, none, none, none, none, none, none, 1u, 1u, 1u);
    emit(0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    FAutoArchiveHeader header{ComponentID{PlayerTypes{0}, id, ComponentID::AI_CITYBUILD}.GetBits(), "AI::CityBuild"};
    std::istringstream bytes(data.str() + "!");
    Serialization::IStream fields{bytes, f.defs, {}, &f.world};
    auto* archive = CityManager::CreateCityBuildAi(header, fields);
    auto* active = manager.Find(1);
    check(archive && active && &active->GetAutoArchive() == archive && active->GetCity() == &f.record &&
          active->GetComponentID().GetID() == 0x70001 && active->priority() == 4 && active->underAttack() &&
          active->GetTrade().currentRoutes() == 5 && active->eventHandles().at(0) == "Test event" &&
          *static_cast<const int*>(archive->variables[14].value) == 71 && active->defaultBuildValue().raw == 270 &&
          bytes.get() == '!', "archive body supplies the generation, events, priority, trade and horizon");
    std::istringstream repeat(data.str());
    Serialization::IStream fieldsAgain{repeat, f.defs, {}, &f.world};
    check(CityManager::CreateCityBuildAi(header, fieldsAgain) == archive &&
          player.GetSignals().received_new_contract.GetSubscriptionCount() == 1,
          "archive reuses an occupied slot without duplicate subscriptions");
    manager.Destroy(active);
    std::istringstream shortBytes(data.str().substr(0, 33));
    Serialization::IStream truncated{shortBytes, f.defs, {}, &f.world};
    bool failed = false;
    try { CityManager::CreateCityBuildAi(header, truncated); } catch (const std::runtime_error&) { failed = true; }
    check(failed && !manager.Find(1) && !f.record.HasCityBuildAI(), "incomplete AI archive releases slot");
    defs.catalog.context.m_pkDefinitions = std::move(live.context.m_pkDefinitions);
    GameCore::Context::Globals::ms_pkCurrentContext = &defs.catalog.context;
}

void cityBuildPlacement() {
    using namespace GameCore::Definitions;
    UnitDefinitions defs;
    defs.append(GetCivilizationLevelDefinitions(), [](auto& row) {
        row.m_CivilizationLevelTypeHash = init::free_cities;
    });
    defs.append(GetBuildingDefinitions());
    defs.append(GetImprovementDefinitions());
    defs.append(GetResourceDefinitions());
    defs.append(GetUnitDefinitions());
    defs.append(GetProjectDefinitions());
    Fixture f;
    f.config.slots[0].level = init::free_cities;
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    auto& owner = f.game.players[0];
    owner.id = 0;
    f.record.identity.location.SetInvalid();
    f.manager.configure = {};
    auto& build = f.ai();
    auto& fields = build.GetAutoArchive().variables;
    const auto& improvements = *static_cast<const GameCore::AI::CityBuild::Values*>(fields[31].value);
    const auto& resources = *static_cast<const GameCore::AI::CityBuild::IntList*>(fields[20].value);
    const auto zero = [](const auto& values, unsigned count) {
        return values.size() == count && std::ranges::all_of(values, [](const auto& value) { return !value.raw; });
    };
    check(build.evaluation.plots == &build.evaluators && build.evaluators.size() == 37 &&
          build.plots.empty() && !build.evaluators.front().GetEvaluation().Location.IsValid() &&
          zero(build.districtValues(), 37) && zero(build.buildingValues(), 37) &&
          zero(improvements, 37) && zero(build.unitValues(), 1) &&
          zero(build.cachedUnits(), 1) && zero(build.projectValues(), 1) &&
          resources.size() == 1 && !resources[0] &&
          build.reservations().size() == 37 && build.reservations()[0].Controller == none &&
          build.m_yields[0].size() == 3 && build.m_yields[1].size() == 3,
          "free city allocates score rows, job, resources and lists before it has coordinates");
    auto& signals = f.game.GetSignals();
    const auto connected = [&] {
        return owner.player_signals && owner.GetSignals().received_new_contract.GetSubscriptionCount() == 1 &&
               owner.GetSignals().start_district_construction.GetSubscriptionCount() == 1 &&
               signals.wonder_started.GetSubscriptionCount() == 1 &&
               !signals.route_started.Empty() && !signals.route_ended.Empty();
    };
    check(connected(), "fresh player and game listeners");
    build.setThreatState(GameCore::AI::Control::ControlPriority{3}, true);
    fields[4].dirty = fields[5].dirty = false;
    build.setDoneOffTurn(true);
    build.m_yields[1][0] = 9;
    build.unitValues()[0].raw = 128;
    build.Initialize(&f.record, true);
    check(connected() && !build.doneOffTurn() && !build.IsUnderThreat() && !build.underAttack() &&
          fields[4].dirty && !fields[5].dirty &&
          build.m_yields[1][0] == 9 && !build.unitValues()[0].raw && !build.reservations()[0].Tag,
          "preload resets scores and desired defense, preserving lists and the distinct defenders-needed field");
    f.record.identity.location = center;
    build.InitializePlotAnalyzers();
    build.evaluators.front().GetReservation().Tag = 35;
    build.unitValues()[0].raw = 257;
    build.InitializePlotAnalyzers();
    build.BindCity(f.record);
    const auto& origin = build.evaluators.front().GetEvaluation();
    check(connected() && origin.Location == center && origin.UnitPresentValue == build.unitValues().data() &&
          origin.UnitPresentValue[0].raw == 257 && origin.Reservation == build.reservations().data() &&
          origin.Reservation->Tag == 35, "placement rebinds live archive rows without visibility or resetting bids");
    const WorkerCityID stale{0, first ^ 0x10000u};
    signals.route_started.Emit(stale, f.record.key);
    check(!build.GetTrade().currentRoutes(), "wrong generation cannot start a route");
    signals.route_started.Emit(f.record.key, stale);
    check(build.GetTrade().currentRoutes() == 1, "repeated attachment retains one start callback");
    signals.route_ended.Emit(f.record.key, stale, false);
    check(!build.GetTrade().currentRoutes(), "one end callback balances the start");
    f.manager.Uninitialize();
    check(!owner.GetSignals().received_new_contract.GetSubscriptionCount() &&
          !owner.GetSignals().start_district_construction.GetSubscriptionCount() &&
          !signals.wonder_started.GetSubscriptionCount() && signals.route_started.Empty() &&
          signals.route_ended.Empty(), "retained pool disconnects before the player releases its signals");
    owner.player_signals.reset();
    f.manager.Initialize(f.control);
    check(!f.record.HasCityBuildAI() && !f.gameplay.calls && !f.map_random.calls,
          "reinitialization releases detached handles without RNG");
}

void reconsiderConstruction() {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace control = GameCore::AI::Control;
    constexpr control::ControlPriority normal{2};
    constexpr GameCore::DistrictTypes campus{1};
    constexpr GameCore::BuildingTypes wonder{0};
    UnitDefinitions definitions;
    auto& row = definitions.append(GameCore::Definitions::GetBuildingDefinitions());
    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.ai_control = &f.control;
    f.control.initialized = true;
    bt::Manager trees;
    player.behavior_trees = &trees;
    trees.grants = &f.grants;
    trees.Initialize(&player);
    auto& city = f.ai();
    auto& other = f.add(first + 1, {10, 12});
    auto* loaded = f.manager.Create();
    loaded->Initialize(&other, true);
    loaded->BindCity(other);
    auto& districts = player.GetSignals().start_district_construction;
    auto& wonders = f.game.GetSignals().wonder_started;
    check(districts.GetSubscriptionCount() == 2 && wonders.GetSubscriptionCount() == 2,
          "new and restored city subscribe once each");

    auto& tree = trees.install(0x10003, "Wonder", 1, normal);
    const auto id = tree.GetTreeId();
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.Building = wonder;
    tree.AssignTrigger(trigger);
    auto& events = loaded->eventTrees();
    events[4] = id;
    auto& fields = loaded->GetAutoArchive().variables;
    fields[25].dirty = false;
    loaded->ReconsiderWonderConstruction(&f.record, wonder);
    row.SetIsIsWonder(true);
    loaded->ReconsiderWonderConstruction(&other, wonder);
    GameCore::City::Instance foreign{WorkerCityID{1, first}, f.roster.grants.religion};
    loaded->ReconsiderWonderConstruction(&foreign, wonder);
    check(!fields[8].dirty && !tree.markedForDestroy(), "ordinary, own and foreign starts skip the contract archive");
    wonders.Dispatch(&f.record, wonder);
    check(fields[8].dirty && !fields[25].dirty && !tree.markedForDestroy(),
          "eligible start edits even an empty list but skips the tree without slots");

    auto& factory = definitions.catalog.global_ai.GetControlFactory();
    auto make = [&](GameCore::DistrictTypes district, Progress progress) {
        auto raw = factory.CreateContract(control::ContractType::CreateUnit);
        auto request = raw.As<control::UnitRequestContract>()->Initialize(
            district, center, player, tree.GetControlId(), normal, 10, first + 1);
        f.control.DirectlyAddContract(request.get());
        request->SetStatus(progress);
        loaded->contracts().push_back(request);
        return request;
    };
    auto waiting = make(campus, Progress::CP_ACCEPTED);
    auto active = make(campus, Progress::CP_IN_PROGRESS);
    auto unrelated = make(GameCore::DistrictTypes{0}, Progress::CP_ACCEPTED);
    auto finished = make(campus, Progress::CP_COMPLETED);
    loaded->workingContract() = active;
    auto& slots = loaded->contracts();
    fields[8].dirty = false;
    districts.Dispatch(campus);
    check(fields[8].dirty && slots.size() == 4 && !slots[0] && slots[1] == active.get() &&
          slots[2] == unrelated.get() && !slots[3] && waiting->GetProgress() == Progress::CP_CANCELLED &&
          finished->GetProgress() == Progress::CP_CANCELLED && waiting->m_numHandles == 1 && finished->m_numHandles == 1 &&
          active->GetProgress() == Progress::CP_IN_PROGRESS && loaded->workingContract() == active.get() &&
          unrelated->GetProgress() == Progress::CP_ACCEPTED, "cancel matching requests in place except active production");
    loaded->ReconsiderDistrictConstruction(GameCore::DistrictTypes{0});
    check(!slots[2] && unrelated->GetProgress() == Progress::CP_CANCELLED && slots[1] == active.get(),
          "later starts traverse released slots");
    while (slots.size() > 1) slots.erase(slots.end() - 1);
    events[4] = id + 0x10000;
    wonders.Dispatch(&f.record, wonder);
    check(!tree.markedForDestroy(), "stale tree generation ignored");
    events[4] = id;
    trigger.Building = GameCore::BuildingTypes{1};
    tree.AssignTrigger(trigger);
    wonders.Dispatch(&f.record, wonder);
    check(!tree.markedForDestroy(), "different wonder trigger survives");
    trigger.Building = wonder;
    tree.AssignTrigger(trigger);
    wonders.Dispatch(&f.record, wonder);
    check(tree.markedForDestroy() && trees.FindById(id) == &tree && events[4] == id && !fields[25].dirty &&
          slots.size() == 1 && !slots.front(), "one released slot still marks the matching tree for deferred removal");
    check(!tree.CheckForDestroy(control::ControlPriority{1}) && tree.CheckForDestroy(normal) &&
          !trees.FindById(id) && events[4] == id, "priority sweep destroys the tree but leaves the city event ID");
    f.manager.Destroy(loaded);
    check(districts.GetSubscriptionCount() == 1 && wonders.GetSubscriptionCount() == 1 &&
          active->GetProgress() == Progress::CP_FAILED, "destroy disconnects restored state and retires working request");
    f.manager.Destroy(&city);
    check(!districts.GetSubscriptionCount() && !wonders.GetSubscriptionCount() &&
          !f.gameplay.calls && !f.map_random.calls, "both construction subscriptions end with the city without RNG");
}

void structureRequests(bool district, bool conflict = false) {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace control = GameCore::AI::Control;
    using enum bt::DataTypes;
    using enum bt::ACTION_STATE;
    constexpr control::ControlPriority normal{2};
    constexpr GameCore::DistrictTypes campus{1};
    constexpr PlotCoord site{13, 8}, desired{11, 8};
    struct RestoreContext {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) previous = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
    } restore;
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto define = []<class Row>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<Row>& rows) {
        auto& collection = const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<Row>&>(rows);
        collection.push_back(std::make_unique<Row>());
        collection.push_back(std::make_unique<Row>());
    };
    define(GameCore::Definitions::GetBuildingDefinitions());
    define(GameCore::Definitions::GetDistrictDefinitions());
    Fixture f;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.ai_control = &f.control;
    f.control.initialized = true;
    f.game.grants = &f.grants;
    f.techs.district_techs.resize(2);
    f.techs.building_techs.resize(2);
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    Wonders::World land{builder};
    DistrictConstruction::World sites{land, f.zones};
    DistrictConstruction::Construction construction{sites, f.record};
    f.rules.cities.push_back(f.local);
    f.defs.districts = {{py::city_center}, {301}};
    const int plot = f.map.GetPlotIndex(site);
    for (auto location : {desired, site}) {
        auto& tile = f.rules.plots.at(f.map.GetPlotIndex(location));
        tile.owner = 0;
        tile.city_id = first;
    }
    f.zones[0].internal = true;
    f.zones[1] = {.type = "DISTRICT_CAMPUS", .hash = 0x71d9cd60, .cost = 40};
    auto& queue = f.queue;
    queue.parent = &f.record;
    queue.zoning_plots.assign(2, -1);
    queue.districts_q8.assign(2, 0);
    queue.district_multipliers_q8.assign(2, 256);
    f.zoning.center = f.local.center;
    construction.Bind(f.zoning);
    PlayerBuildingProduction replacements;
    replacements.build_buildings = {1, 1, 2};
    f.cities.players[0].production = &replacements;
    f.buildings.city = &f.record;
    f.buildings.game = &f.cities;
    f.buildings.player = &replacements;
    f.building_defs[1].rules = {40, 0x1234};
    GameCore::AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame treeGame(&global);
    auto& factory = global.GetControlFactory();
    bt::Manager manager;
    player.behavior_trees = &manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& tree = manager.install(65538, "Construction", 1, normal);
    auto& def = tree.editDefinitions()[0];
    def.NodeShape = bt::NODE_SHAPE::NS_LEAF;
    def.NodeType = bt::NODE_TYPE::NT_BUILD_FROM_CITY;
    auto& d = def.Data.value.emplace<bt::BuildFromCityData>();
    auto bind = [&]<class T>(bt::SharedData<T>& field, bt::DataTypes type, bt::StoredValue<T> value) {
        auto* list = manager.EditBlackboard().GetList<T>(type);
        field.Initialize(list, static_cast<int>(type), list->emplace(value));
    };
    bind(d.RequiredCity, INT_DATA, first);
    bind(d.PresentValue, INT_DATA, 10);
    auto& city = f.ai();
    scores(city.buildingValues(), {0, 3000, 0});
    city.plots = {{desired, true, true, false, {0, 3200}}, {site, true, true, false, {0, 3200}}};
    if (district) {
        bind(d.DesiredDistricts, DISTRICT_LIST, {{campus, 1, {}}});
        bind(d.DesiredLocation, MAP_POINT_DATA, conflict ? desired : site);
        check(city.GetBestLocationFor(campus, true) == f.map.GetPlot(desired), "first tied district plot");
        city.plots.front().owned = false;
        city.plots.front().can_purchase = true;
        city.plots.front().feature = 0;
        check(!city.GetBestLocationFor(campus, true) && city.GetBestLocationFor(campus, false) == f.map.GetPlot(desired),
              "clearance checked after choosing the highest value");
        city.plots.back().reservation.controller = tree.GetControlId();
        check(!city.BuildDistrict(campus, 1, center), "unowned center rejected");
    } else {
        bind(d.DesiredBuildings, BUILDING_LIST, {{GameCore::BuildingTypes{0}, 1, {}}});
        f.record.buildings.entries[0].location = f.local.center;
        check(bt::BuildFromCityNode::Update(def.Data, player, tree) == BT_SUCCESS, "requested building present");
        f.record.buildings.entries[0].location = -1;
    }
    check(tree.Update(normal) && tree.GetActionState() == BT_RUNNING, "structure tree");
    auto request = tree.GetContract(d.UnitContract);
    const ProductionItem item{district ? Kind::district : Kind::building, 1};
    const auto* order = request.As<control::UnitRequestContract>();
    check(order && order->GetUnit() == GameCore::UnitTypes{-1} &&
          int(order->GetDistrict()) == (district ? 1 : -1) && int(order->GetBuilding()) == (district ? -1 : 1) &&
          request->GetPriority() == 2 &&
          request->GetPresentValue().raw == 2560 && request->GetProgress() == Progress::CP_ACCEPTED,
          "structure priority, replacement and present value");
    f.manager.war_footing = true;
    check(!request->Validate(city), "defensive restriction");
    f.zones[1].hit_points = 100;
    f.manager.buildings[1].outer_defense = 2;
    check(request->Validate(city), "defensive structure");
    auto published = std::move(city.plots);
    UnitDefinitions::append(GameCore::Definitions::GetCivilizationLevelDefinitions(), [](auto& row) {
        row.m_CivilizationLevelTypeHash = Religion::minor_level;
    });
    city.InitializePlotAnalyzers();
    check(city.hasPlotAnalyzers() && city.evaluators.front().GetEvaluation().Location == center,
          "bind the city center to the definition repository");
    check(!request->Validate(city), "live defense uses the loaded definition");
    if (district) {
        auto* row = const_cast<GameCore::Definition::District*>(GameCore::Definitions::GetDistrictDefinitions().At(1));
        row->SetHitPoints(1);
    } else {
        auto* row = const_cast<GameCore::Definition::Building*>(GameCore::Definitions::GetBuildingDefinitions().At(1));
        row->SetOuterDefenseStrength(1);
        row->SetIsMustPurchase(true);
        check(!request->Validate(city), "live purchase-only building cannot be ordered");
        row->SetIsMustPurchase(false);
    }
    check(request->Validate(city), "loaded defensive structure can be ordered");
    city.evaluators.clear();
    city.plots = std::move(published);
    scores(city.buildingValues(), {0, 3000, 0});
    f.manager.war_footing = false;
    if (!district) {
        f.manager.buildings[1].must_purchase = true;
        check(!request->Validate(city), "purchase-only building cannot be ordered");
        f.manager.buildings[1].must_purchase = false;
    }
    request->SetTimeLimit(1);
    check(!request->Validate(city), "structure cannot meet deadline");
    request->SetTimeLimit(-1);
    check(request->Update(city) == district && request->TimeEstimate() > 1, "current production check differs");
    if (!district) {
        struct DisabledLog final : GameCore::Context::Globals, GameCore::Interfaces::ILoggingManager1 {
            GameCore::Interfaces::ILoggingManager1* previous = GetLogging();
            unsigned calls = 0;
            DisabledLog() { ms_pkLoggingManager = this; }
            ~DisabledLog() { ms_pkLoggingManager = previous; }
            void SetLogFileName(unsigned, const wchar_t*, unsigned, const char*) override {}
            GameCore::Interfaces::ILogFile1* GetLogFile(unsigned id) override {
                check(id == 0xcbf885ac, "contract log identifier");
                ++calls;
                return nullptr;
            }
        } logging;
        auto raw = factory.CreateContract(control::ContractType{0});
        auto silent = raw.As<control::UnitRequestContract>()->Initialize(
            GameCore::BuildingTypes{1}, PlotCoord::Default(), player, tree.GetControlId(), normal, 10, none);
        check(silent->Execute(city) && logging.calls == 1 && queue.Front() && queue.Front()->item == item &&
              *static_cast<const unsigned*>(silent->GetAutoArchive().variables.at(12).value) == first &&
              player.GetSignals().building_created_in_city.Empty(), "null log file skips completion subscription");
        player.GetSignals().building_created_in_city.Emit(1, first);
        check(silent->GetProgress() == Progress::CP_IN_PROGRESS, "unsubscribed order remains active");
        queue.Clear();
    }
    unsigned starts = 0;
    auto start = player.GetSignals().start_district_construction.Subscribe([&](GameCore::DistrictTypes type) {
        check(type == campus && queue.GetZoningPlot(1) == plot && request->GetProgress() == Progress::CP_IN_PROGRESS &&
              city.contracts().size() == 1 && city.contracts().front() == request.get(),
              "district placement broadcasts after activation and preserves the active city request");
        ++starts;
    });
    city.QueueNextBuild();
    check(starts == unsigned(district), "only district placement emits a district start");
    check(queue.Front() && queue.Front()->item == item && city.workingContract() == request.get() &&
          request->GetProgress() == Progress::CP_IN_PROGRESS && request->Validate(city) != conflict &&
          request->GetPresentValue().raw == (district ? 3200 : 3000), "live structure order");
    if (district) check(queue.GetZoningPlot(1) == plot, "reserved plot takes precedence");
    auto& signals = player.GetSignals();
    auto& signal = district ? signals.district_created_in_city : signals.building_created_in_city;
    signal.Emit(0, first);
    signal.Emit(1, first + 1);
    check(request->GetProgress() == Progress::CP_IN_PROGRESS, "unrelated completions leave the contract active");
    if (conflict) {
        city.UpdateWorkingContract();
        check(!queue.Front() && !city.workingContract() && request->GetProgress() == Progress::CP_CANCELLED,
              "revalidation checks desired site against active placement");
        return;
    }
    std::string trace;
    auto stop = signal.Subscribe([&](int type, unsigned id) {
        check(type == 1 && id == first && request->GetProgress() == Progress::CP_COMPLETED, "player completion");
        trace += 'P';
    });
    auto buildingStop = f.game.GetSignals().building_constructed.Subscribe(
        [&](GameCore::City::Instance* origin, int type, int location, bool built) {
            check(origin == &f.record && type == 1 && location == f.local.center && built &&
                  request->GetProgress() == Progress::CP_IN_PROGRESS, "building game event");
            trace += 'G';
        });
    auto districtStop = f.game.GetSignals().district_constructed.Subscribe([&](DistrictWork* work, bool built) {
        check(work == f.zoning.GetDistrict(1) && work->IsComplete() && work->plot == plot && built &&
              request->GetProgress() == Progress::CP_COMPLETED, "district game event");
        trace += 'G';
    });
    const auto rules = district ? ProductionRules{40, f.zones[1].hash} : f.building_defs[1].rules;
    check(!queue.AddProgress(rules, 39 * 256) && trace.empty(), "unfinished structure");
    auto finished = queue.AddProgress(rules, 256);
    check(finished && !queue.Front() && trace == (district ? "PG" : "GP") &&
          (district ? f.zoning.GetDistrict(1)->IsComplete() : f.record.buildings.HasBuilding(1)),
          "structure completion and native dispatch order");
    stop();
    buildingStop();
    districtStop();
    tree.RemoveContract(d.UnitContract);
    city.UpdateWorkingContract();
    if (district) check(bt::BuildFromCityNode::Update(def.Data, player, tree) == BT_SUCCESS,
                        "complete district satisfies tree");
    city.QueueNextBuild();
    request.Release();
    check(signal.Empty() && !f.gameplay.calls && !f.map_random.calls, "structure cleanup without RNG");
}

void requestPrototype(bool shutdown) {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace control = GameCore::AI::Control;
    using enum bt::DataTypes;
    using enum bt::ACTION_STATE;
    constexpr control::ControlPriority normal{2};
    Fixture f;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    f.turns.players[0].valid = true;
    f.game.player_to_index[0] = 0;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.ai_control = &f.control;
    f.control.initialized = true;
    GameCore::AI::Military military;
    GameCore::AI::GrandStrategic strategic;
    player.military_ai = &military;
    strategic.bind(player);
    strategic.unitPriorityBoosts().assign(2, 4);
    strategic.unitPriorityBoosts()[1] = -3;
    f.roster.grants.build_units = {1};
    f.techs.unit_techs.resize(1);
    f.culture.unit_civics.resize(1);
    GameCore::AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame treeGame(&global);
    auto& factory = global.GetControlFactory();
    GameCore::Definition::BehaviorTreeCollection rows;
    auto row = std::make_unique<GameCore::Definition::BehaviorTree>();
    row->SetTreeName("build");
    row->SetCollectionIndex(0);
    rows.push_back(std::move(row));
    auto& definitions = bt::Factory::Edit();
    auto& source = definitions.configure(rows)[0];
    source.Initialize(1, definitions.prototypeManager(), true);
    auto& def = source.editDefinitions()[0];
    def.NodeShape = bt::NODE_SHAPE::NS_LEAF;
    def.NodeType = bt::NODE_TYPE::NT_BUILD_FROM_CITY;
    auto& d = def.Data.value.emplace<bt::BuildFromCityData>();
    auto* units = source.EditBlackboard().GetList<bt::PriorityList<GameCore::UnitTypes>>(UNIT_LIST);
    bt::PriorityList<GameCore::UnitTypes> list{{GameCore::UnitTypes{0}, 1, {}}};
    d.DesiredUnits.Initialize(units, static_cast<int>(UNIT_LIST), units->emplace(list));
    bt::Manager manager;
    player.behavior_trees = &manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& city = f.ai();
    setCityEvent(city, 1, "build");
    scores(city.unitValues(), {100, 90, 0, 0, 0});
    city.CheckForUnitOrBuilding();
    auto* tree = manager.FindById(city.eventTrees()[1]);
    check(tree && tree->Update(normal) && tree->GetActionState() == BT_RUNNING,
          "configured city event executes copied request");
    auto& copied = tree->editDefinitions()[0].Data.get<bt::BuildFromCityData>();
    check(copied.DesiredUnits.Get() != d.DesiredUnits.Get() && !d.UnitContract &&
          copied.UnitContract == 1 && tree->GetAutoArchive().variables.at(18).dirty,
          "copied blackboard and managed handle archive");
    auto handle = tree->GetContract(1);
    check(handle && handle->GetPriority() == -1 && !handle->GetPresentValue().raw,
          "tree priority plus negative replacement boost, default present value");
    auto empty = factory.CreateContract(control::ContractType{0});
    tree->ManageContract(empty);
    tree->Reset(normal, false);
    check(!tree->GetContract(2) && tree->GetContract(1) == handle.get(), "prune invalid only");
    f.control.SubmitContract(empty);
    check(f.control.CheckContract(2) && empty->GetProgress() == Progress::CP_SUBMITTED, "unclaimed submission");
    empty.Release();
    check(!f.control.CheckContract(2), "unclaimed last release removes manager entry");

    // The tree cancels this same request. The city fails it only after tree teardown.
    city.workingContract() = handle;
    auto waiting = factory.CreateContract(control::ContractType::CreateUnit);
    city.contracts().push_back(waiting);
    const auto id = city.eventTrees()[1];
    const auto controller = tree->GetControlId();
    auto& survivor = manager.install(0x20004, "Other city", 1, normal);
    auto& second = manager.install(0x30005, "Second event", 1, normal);
    city.eventTrees()[0] = 0x10004;
    city.eventTrees()[2] = id;
    city.eventTrees()[3] = 0x10006;
    city.eventTrees()[5] = second.GetTreeId();
    auto header = city.GetAutoArchive().getHeader();
    auto& signal = player.GetSignals().received_new_contract;
    check(signal.GetSubscriptionCount() == 1 && handle->GetProgress() == Progress::CP_ACCEPTED,
          "city owns one receiver and shares the accepted unit request");
    Test::DefinitionContext context{f.game};
    f.game.uninitializing = shutdown;
    check(GameCore::Context::Globals::IsShuttingDown() == shutdown, "active game lifecycle");
    using GameCore::AI::CityManager;
    FAutoArchiveHeader foreign{ComponentID{PlayerTypes(1), f.record.city_build_ai_id, ComponentID::AI_CITYBUILD}.GetBits(), "AI::CityBuild"};
    check(!CityManager::DestroyCityBuildAi(foreign) && f.record.HasCityBuildAI(), "archive owner selects the pool");
    check(CityManager::DestroyCityBuildAi(header) && !CityManager::DestroyCityBuildAi(header) &&
          !f.record.HasCityBuildAI() && !signal.GetSubscriptionCount() && !manager.FindById(id) &&
          !manager.FindById(0x30005) && manager.FindById(0x20004) == &survivor && !f.control.Find(controller),
          "destroy all live events once, preserving a newer tree in a stale slot");
    check(handle->GetProgress() == (shutdown ? Progress::CP_CANCELLED : Progress::CP_FAILED) &&
          handle->m_numHandles == 1 && waiting->GetProgress() == Progress::CP_INVALID && waiting->m_numHandles == 1 &&
          !f.gameplay.calls, "tree cancellation precedes working contract failure and ordinary handle release");
    f.game.uninitializing = false;
    auto& replacement = f.ai();
    check(replacement.GetComponentID().GetID() == 0x20000 && !replacement.workingContract() &&
          replacement.contracts().empty() && replacement.eventHandles().empty() &&
          signal.GetSubscriptionCount() == 1, "fresh archive and receiver in the recycled city AI slot");
    check(CityManager::DestroyCityBuildAi(header) && !f.record.HasCityBuildAI() && !signal.GetSubscriptionCount(),
          "archive removal follows native low-slot lookup even for a previous generation");
}

struct YieldModifierRules {
    struct Row { const char* collection; const char* effect; const char* type; };

    UnitDefinitions defs;
    GameEffects::ObjectPool objects;
    std::unique_ptr<GameEffects::Instance> effects;

    explicit YieldModifierRules(std::initializer_list<Row> rows) {
        using GameCore::Utilities::MakeHash;
        for (const char* name : {"YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"}) {
            defs.append(GameCore::Definitions::GetYieldDefinitions(), [&](auto& yield) {
                yield.SetYieldType(name);
                yield.SetDefaultValue(1);
            });
        }
        Modifiers::EffectBindings bindings;
        for (const auto& row : rows) {
            auto collection = std::make_shared<Modifiers::CollectionFactory>();
            collection->type = MakeHash(row.collection);
            bindings.modifiers.collections.push_back(collection);
            auto factory = std::make_shared<Modifiers::EffectFactory>();
            factory->type = MakeHash(row.effect);
            bindings.modifiers.effects.push_back(factory);
            bindings.modifiers.rows.push_back({collection->type, factory->type, MakeHash(row.type)});
        }
        effects = std::make_unique<GameEffects::Instance>(objects, std::move(bindings));
        defs.active.effects = effects.get();
    }

    bool initialize(GameCore::AI::ModifierAnalyzer& analyzer, const char* id, const char* type,
                    const char* amount, const char* value, const char* subject = "", const char* key = "YieldType") {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = id;
        definition->type = GameCore::Utilities::MakeHash(type);
        definition->subject_set = subject;
        definition->arguments.emplace_back("Amount", amount, "ARGTYPE_IDENTITY", "", "");
        if (key) definition->arguments.emplace_back(key, value, "ARGTYPE_IDENTITY", "", "");
        return defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
            std::make_shared<Modifiers::DefinitionRef>(definition), analyzer);
    }
};

void policyGrowthValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    using GameCore::Utilities::MakeHash;
    constexpr auto amenity = "MODIFIER_PLAYER_CITIES_ADJUST_POLICY_AMENITY";
    constexpr auto housing = "MODIFIER_PLAYER_CITIES_ADJUST_POLICY_HOUSING";
    YieldModifierRules rules({
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_POLICY_AMENITY", amenity},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_POLICY_HOUSING", housing}});
    auto& defs = rules.defs;
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 1);
    auto& system = rules.effects->GetRequirementSystem();
    constexpr auto set = "CITY_HAS_GARRISON_UNIT_REQUIERMENT";
    constexpr auto leaf = "REQUIRES_CITY_HAS_GARRISON_UNIT";
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        leaf, MakeHash("REQUIREMENT_CITY_HAS_GARRISON_UNIT")));
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{leaf}, set, MakeHash("REQUIREMENTSET_TEST_ALL")));

    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    f.game.turn_state(0).valid = true;
    f.cities.players[0].Reserve(1);
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    ModifierAnalyzer retainers, collectivism;
    check(rules.initialize(retainers, "RETAINERS_AMENITYBONUS", amenity, "1", "", set, nullptr) &&
          rules.initialize(collectivism, "COLLECTIVISM_ADD_HOUSING", housing, "2", "", "", nullptr),
          "policy growth registry and Retainers requirement");
    for (const auto* row : {&retainers, &collectivism}) {
        check(!row->EffectAnalyzer->InitializeData({{"Amount", "0.5"}}) &&
              !row->EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              !row->EffectAnalyzer->Analyze(analysis, row->EffectAnalyzerData, changes),
              "policy growth rejects fractional zero, absent data and absent city");
    }
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    analysis.City = &f.record;
    analysis.ExpectedBonusValue = 3;
    const auto forecast = [&](int amount) {
        return ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, amount, 2, 12).AsInt();
    };
    check(forecast(1) > 0 && forecast(1) != forecast(2) &&
          collectivism.EffectAnalyzer->Analyze(analysis, collectivism.EffectAnalyzerData, changes) &&
          analysis.ExpectedBonusValue == 3 + forecast(1), "two policy housing scores as one");
    std::unique_ptr<GameEffectAnalysis::AnalysisData> loss(collectivism.EffectAnalyzer->InitializeData({{"Amount", "-2"}}));
    check(collectivism.EffectAnalyzer->Analyze(analysis, loss.get(), changes) &&
          analysis.ExpectedBonusValue == 3 + forecast(1) + forecast(0), "negative policy housing passes zero");
    analysis.Player = &owner;
    f.record.growth.amenities.civics = 12;
    std::unique_ptr<GameEffectAnalysis::AnalysisData> penalty(
        retainers.EffectAnalyzer->InitializeData({{"Amount", "-1"}}));
    analysis.ExpectedBonusValue = 3;
    check(retainers.EffectAnalyzer->Analyze(analysis, penalty.get(), changes) && analysis.ExpectedBonusValue == -7,
          "the Automated Workforce amenity penalty subtracts from the current score");
    f.record.city.population = 8;
    CityHasGarrisonRequirement garrison;
    check(!garrison.InitializeData({}, {}) && !garrison.MeetsRequirement(analysis, nullptr, changes) &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, retainers, changes) && !analysis.ExpectedBonusValue &&
          !analysis.City && !garrison.MeetsRequirement(analysis, nullptr, changes), "Retainers excludes eight and empty cities");
    f.record.city.population = 9;
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, retainers, changes) && analysis.ExpectedBonusValue == 10,
          "Retainers values population nine without a garrison");

    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "RETAINERS_AMENITYBONUS";
    definition->type = MakeHash(amenity);
    definition->subject_set = set;
    definition->arguments.emplace_back("Amount", "1");
    rules.effects->GetModifierSystem().AddModifierDefinition(definition);
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open Retainers database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE PolicyModifiers(PolicyType, ModifierId);
        INSERT INTO PolicyModifiers VALUES ('POLICY_RETAINERS','RETAINERS_AMENITYBONUS');
    )", nullptr, nullptr, nullptr), "stock Retainers link");
    defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    defs.catalog.global_ai.m_defaultAiDiscount = 0;
    defs.append(GetEraDefinitions()).SetChronologyIndex(0);
    owner.game_era = 0;
    auto& civic = defs.append(GetCivicDefinitions());
    civic.SetCivicType("CIVIC_CIVIL_SERVICE");
    f.culture.definitions.push_back(civic);
    f.culture.nodes.emplace_back(GameCore::CivicTypes{0}, true, -1);
    auto& policy = defs.append(GetPolicyDefinitions());
    policy.SetPolicyType("POLICY_RETAINERS");
    policy.SetSlotReference(&defs.append(GetGovernmentSlotDefinitions()));
    policy.SetPrereqCivicReference(&civic);
    f.policies.policies.push_back({0, 0});
    CultureAi culture;
    owner.culture_ai = &culture;
    culture.Initialize(&owner);
    PolicyAnalysis job;
    job.Initialize(GameCore::PolicyTypes{0}, &owner);
    f.roster.grants.culture.acquired = {true};
    job.Execute(0);
    // DiscountIncomeStream at turn zero returns one installment.
    check(culture.GetPolicyAnalyzers()[0].size() == 1 && job.Value() == FixedPoint{4},
          "Retainers subtracts the turn-zero installment from the five-turn short horizon");
    f.record.city.population = 8;
    job.Execute(0);
    check(job.Value() == FixedPoint{} && !changes.size() && !f.gameplay.calls && f.queue.IsEmpty() &&
          f.roster.grants.policies.slots.empty(), "policy rescoring observes population without changing orders or RNG");
    culture.Uninitialize();
    owner.culture_ai = nullptr;
    defs.catalog.context.m_pGameplayDatabase.reset();
}

void policyBuildingProduction() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::BuildingTypes;
    using GameCore::FixedPoint;
    constexpr auto type = "MODIFIER_PLAYER_CITIES_ADJUST_BUILDING_PRODUCTION";
    YieldModifierRules rules({{"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_BUILDING_PRODUCTION", type}});
    auto& defs = rules.defs;
    auto& walls = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_WALLS"); });
    walls.SetCost(40);
    walls.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    auto& camp = defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_ENCAMPMENT"); });
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    owner.ai_control = &f.control;
    f.game.turn_state(0).valid = true;
    f.cities.players[0].Reserve(1);
    f.defs.districts.push_back({camp.GetTypeHash()});
    f.queue.districts_q8 = {0, 0};
    f.queue.district_multipliers_q8 = {256, 256};
    f.building_defs[0].rules.cost = 40;
    f.rates.effects[1].modifier_percent = 0;
    auto& ai = f.ai();
    ModifierAnalyzer limes, veterancy, zero, multiple;
    check(rules.initialize(limes, "LIMES_WALLSPRODUCTION", type, "100", "BUILDING_WALLS", "", "BuildingType") &&
          rules.initialize(veterancy, "VETERANCY_ENCAMPMENT_BUILDINGS_PRODUCTION", type, "30",
                           "DISTRICT_ENCAMPMENT", "", "DistrictType") &&
          rules.initialize(zero, "ZERO", type, "0", "BUILDING_WALLS", "", "BuildingType") &&
          !limes.EffectAnalyzer->InitializeData({{"Amount", "100"}}), "production accepts zero but requires a target");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    const auto apply = [&](const ModifierAnalyzer& row) {
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    check(!rules.initialize(multiple, "MINOR_CIV_PRODUCTION_WALLS", type, "200",
                            "BUILDING_WALLS,BUILDING_CASTLE,BUILDING_STAR_FORT", "", "BuildingType") &&
          !multiple.EffectAnalyzerData, "the stock minor wall list is not a single building type");
    check(!apply(limes) && !limes.EffectAnalyzer->Analyze(analysis, nullptr, changes), "production needs player and data");
    analysis.Player = &owner;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    check(apply(limes) && !analysis.ExpectedBonusValue, "empty city padding");
    const auto score = [&](const ModifierAnalyzer& row) {
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, row, changes) && !analysis.City, "building policy dispatch");
        return analysis.ExpectedBonusValue;
    };
    const BuildingTypes target{0};
    check(ai.OddsOfBuilding(target, 1).raw == 128 && score(limes) == 20 && score(zero) == 0,
          "Limes scores five turns of four saved production regardless of odds");
    ai.contracts().emplace_back();
    Control::Factory factory;
    auto contract = factory.CreateContract(Control::ContractType{0});
    auto request = contract.As<Control::UnitRequestContract>()->Initialize(
        target, center, owner, 15, Control::ControlPriority{2}, 8, first);
    ai.contracts().push_back(request);
    check(ai.OddsOfBuilding(target, 0).raw == 204 && ai.OddsOfBuilding(BuildingTypes{1}, 12).raw == 128 &&
          score(limes) == 20, "matching request changes odds only");
    f.queue.buildings_q8[0] = 8 * 256;
    check(ai.OddsOfBuilding(target, -1).raw == 256 && score(limes) == 20,
          "stored production precedes requests and shortens both estimates");
    ai.contracts().clear();
    f.queue.buildings_q8[0] = 0;
    f.record.buildings.entries[0].location = f.local.center;
    check(!score(limes), "existing walls skip production");
    f.record.buildings.entries[0].location = -1;
    f.zoning.districts.clear();
    check(!score(limes), "missing exact prerequisite district");
    f.zoning.districts.push_back(&city.cityCenter);
    analysis.TimeHorizon = 5;
    check(score(limes) == 12, "production stream ends at the horizon");

    GameCore::AI::Research science;
    CultureAi culture;
    auto& grants = f.roster.grants;
    grants.techs.queue = grants.culture.queue = {1};
    ImprovementTimingTest::Bind(science, culture, owner);
    owner.research_ai = &science;
    owner.culture_ai = &culture;
    GameCore::Definition::Technology tech;
    GameCore::Definition::Civic civic;
    tech.SetCollectionIndex(0);
    civic.SetCollectionIndex(0);
    walls.SetPrereqTechReference(&tech);
    walls.SetPrereqCivicReference(&civic);
    ModifierAnalyzer delayed;
    check(rules.initialize(delayed, "DELAYED", type, "100", "BUILDING_WALLS", "", "BuildingType") &&
          !score(delayed), "late prerequisites suppress the entire stream");
    analysis.TimeHorizon = 9;
    check(score(delayed) == 8, "later civic delay leaves two production turns");
    Components::Context context;
    Components::Game registry{context, {}};
    registry.AddComponent(std::make_unique<GameCore::Game::Stats>(), "GameStats");
    registry.stats_index = 0;
    defs.active.components = &registry;
    auto& counts = GameCore::Game::Stats::Edit(registry)->buildings.counts;
    counts = {1};
    walls.SetMaxWorldInstances(1);
    ModifierAnalyzer capped;
    check(rules.initialize(capped, "CAPPED", type, "100", "BUILDING_WALLS", "", "BuildingType"),
          "snapshot global building cap");
    counts[0] = 0;
    check(!score(capped) && score(delayed) == 8, "world count is cached during initialization");
    defs.active.components = nullptr;
    owner.research_ai = nullptr;
    owner.culture_ai = nullptr;
    analysis.TimeHorizon = 12;
    const auto district = ProductionItem{Kind::district, 1};
    const auto rate = f.rates.GetProductionYield(0x080d3734u);
    check(f.queue.GetTurnsLeft(district, {}, rate) == 10 && f.queue.GetTurnsLeft(district, {}, rate, 76) == 34 &&
          score(veterancy) == -29, "Veterancy multiplies district production by Q8 0.30 and clips the negative stream");
    py::DistrictState state{1, false};
    DistrictWork work{state, f.local.center + 1};
    f.zoning.districts.push_back(&work);
    check(!score(veterancy) && !changes.size() && f.queue.IsEmpty() && !f.gameplay.calls,
          "even an incomplete encampment suppresses Veterancy without orders or RNG");
}

void constructionEffects() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION", "BAN"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_BUILDING_YIELD_MODIFIER", "PERCENT"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD", "CREATE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_VALID_FEATURES_DISTRICTS", "DISTRICT_FEATURE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL", "APPEAL"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_VALID_BUILDING", "VALID"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLOT_PURCHASE_COST", "QUOTE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION", "RIVER_ZONE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_RIVER_WONDER_PRODUCTION", "RIVER_WONDER"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_VALID_FEATURES_WONDERS", "WONDER_FEATURE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION", "PRODUCTION"},
        {"COLLECTION_OWNER", "EFFECT_FEATURE_ADJACENCY", "FEATURE"},
        {"COLLECTION_OWNER", "EFFECT_TERRAIN_ADJACENCY", "TERRAIN"},
        {"COLLECTION_OWNER", "EFFECT_GRANT_BUILDING_IN_CITY", "GRANT"},
        {"COLLECTION_OWNER", "EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER", "TOKEN"}});
    auto& defs = rules.defs;
    defs.addWeight("PSEUDOYIELD_INFLUENCE", 0.5f);
    defs.append(GetFeatureDefinitions(), [](auto& row) { row.SetFeatureType("FEATURE_FOREST"); });
    defs.append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_GRASS"); });
    auto& district = defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_CAMPUS"); });
    auto& building = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_MONUMENT"); });
    building.SetCost(60);
    building.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    GameCore::Definition::Building_YieldChange change;
    change.SetYieldReference(GetYieldDefinitions().At(1));
    change.SetYieldChange(3);
    building.m_YieldChanges.push_back(&change);
    defs.catalog.global_ai.m_buildingModifiers.emplace_back();

    Fixture f;
    MinorCityCenter city(f);
    defs.catalog.game.map_instance = &city.map;
    f.game.map_instance = &city.map;
    f.defs.districts.push_back({district.GetTypeHash()});
    f.cities.players[0].Reserve(1);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    owner.districts = &f.zone_player;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    influence.points_threshold = 42;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    PlayerBuildingProduction production;
    production.build_buildings = {0};
    f.buildings.player = &production;
    auto& def = f.building_defs[0];
    def.rules.type_hash = building.GetBuildingTypeHash();
    def.rules.prerequisite_district = 0;
    def.rules.cost = 60;
    f.rates.effects[1].modifier_percent = 0;
    f.rates.buildings[0].changes = {{1, 3}};
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    auto& info = const_cast<CityPlotInfo&>(ai.evaluators.front().GetEvaluation());
    info.Feature = GameCore::FeatureTypes{0};
    info.Owned = false;
    info.HasImprovement = true;
    info.HasDistrict = false;
    check(!ai.HasFeature(info.Feature, true, true), "unowned forest excluded");
    info.Owned = true;
    check(!ai.HasFeature(info.Feature, false, false) && ai.HasFeature(info.Feature, false, true),
          "feature checks respect improvement occupancy");

    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.Player = &owner;
    analysis.City = &f.record;
    analysis.TimeHorizon = 4;
    const auto init = [&](ModifierAnalyzer& mod, const char* id, GameEffects::ArgumentList args) {
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = id;
        row->type = MakeHash(id);
        row->arguments = std::move(args);
        check(defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(row), mod) &&
              mod.EffectAnalyzer && mod.EffectAnalyzerData &&
              !mod.EffectAnalyzer->Analyze(analysis, nullptr, changes), id);
        if (std::string_view(id) != "BAN")
            check(!mod.EffectAnalyzer->InitializeData({}), "incomplete construction arguments rejected");
    };
    const auto score = [&](const ModifierAnalyzer& mod) {
        GameModifierAnalysis direct(analysis);
        direct.ExpectedBonusValue = 0;
        AiMapChanges directChanges;
        check(mod.EffectAnalyzer->Analyze(direct, mod.EffectAnalyzerData, directChanges), mod.ModifierId.c_str());
        analysis.ExpectedBonusValue = 123;
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, mod, changes), mod.ModifierId.c_str());
        check(direct.ExpectedBonusValue == analysis.ExpectedBonusValue && direct.Yield == analysis.Yield,
              "owner dispatch resets the incoming score and preserves the direct yield result");
        return analysis.ExpectedBonusValue;
    };
    ModifierAnalyzer ban, percent, grant, valid, token, quote;
    init(ban, "BAN", {{"BuildingType", "BUILDING_MONUMENT"}});
    init(grant, "GRANT", {{"BuildingType", "BUILDING_MONUMENT"}});
    init(valid, "VALID", {{"BuildingType", "BUILDING_MONUMENT"}});
    init(percent, "PERCENT", {{"BuildingType", "BUILDING_MONUMENT"}, {"YieldType", "YIELD_PRODUCTION"}, {"Amount", "150"}});
    init(token, "TOKEN", {{"Amount", "2"}});
    init(quote, "QUOTE", {{"Amount", "-20"}});
    check(!score(ban) && !score(percent) && score(grant) == 60, "unowned constructible building");
    check(score(valid) == 13 && changes.size() == 1, "best city building stream scaled after integer conversion");
    f.record.buildings.entries[0].location = f.local.center;
    analysis.Opponent = GameCore::PlayerTypes{0};
    check(score(ban) == 50 && score(percent) == 9 && !score(grant), "owned building and integer percentage");
    analysis.Opponent = GameCore::PlayerTypes{1};
    check(ban.EffectAnalyzer->Analyze(analysis, ban.EffectAnalyzerData, changes) && !analysis.ExpectedBonusValue,
          "ban overwrites previous score for a different opponent");
    check(score(token) == 42 && !token.EffectAnalyzer->InitializeData({{"Amount", "-1"}}),
          "positive wonder tokens use live threshold and influence weight");
    check(!score(quote) && analysis.Yield == GameCore::YieldTypes{2}, "empty purchase still selects gold");

    auto& offer = const_cast<CityPlotInfo&>(ai.evaluators.at(1).GetEvaluation());
    offer.Location = {13, 8};
    offer.Resource = GameCore::ResourceTypes{0};
    offer.CanPurchase = true;
    ai.AnalyzeCityPlots();
    check(!score(quote), "no gold income leaves the quote unvalued");
    upkeep.gold.beliefs_q8 = 10 * 256;
    const int cost = f.record.GetGold().GetPlotPurchaseCost(ai.GetBestPlotToBuy(), false, f.record, city.builder);
    check(cost > 0 && score(quote) == cost, "full price enters the undiscounted plot forecast");
    analysis.DiscountRate = 0.25f;
    check(score(quote) == int(float(cost) / std::pow(1.25f, float(cost / 10))),
          "plot purchase discount uses whole turns of gold income");
    analysis.DiscountRate = 0;

    ModifierAnalyzer appeal, zone, wonder, create, all, river, placement, feature, terrain;
    init(appeal, "APPEAL", {{"YieldChange", "3"}, {"YieldType", "YIELD_SCIENCE"}, {"RequiredAppeal", "0"}});
    init(zone, "DISTRICT_FEATURE", {{"FeatureType", "FEATURE_FOREST"}, {"DistrictType", "DISTRICT_CAMPUS"}});
    init(wonder, "WONDER_FEATURE", {{"FeatureType", "FEATURE_FOREST"}});
    init(create, "CREATE", {{"Amount", "1"}, {"DistrictType", "DISTRICT_CAMPUS"}, {"YieldType", "YIELD_GOLD"}});
    init(all, "PRODUCTION", {{"Amount", "50"}});
    init(river, "RIVER_ZONE", {{"Amount", "50"}});
    init(placement, "RIVER_WONDER", {{"Amount", "50"}});
    init(feature, "FEATURE", {{"Amount", "2"}, {"DistrictType", "DISTRICT_CAMPUS"},
                              {"FeatureType", "FEATURE_FOREST"}, {"YieldType", "YIELD_SCIENCE"}});
    init(terrain, "TERRAIN", {{"Amount", "1"}, {"DistrictType", "DISTRICT_CAMPUS"},
                              {"TerrainType", "TERRAIN_GRASS"}, {"YieldType", "YIELD_SCIENCE"}});
    ai.plots.clear();
    check(score(zone) == 25 && score(wonder) == 25 && !score(create) && !score(all), "feature-only options");
    info.HasDistrict = true;
    check(!score(zone) && !score(wonder), "district excludes feature placement");
    const auto* site = f.map.GetPlot(13, 8);
    ai.plots.push_back({site->location, true, true, false, {0, 9 * 256 + 128}});
    f.zone_player.AddDistrictCreateYield(GameCore::YieldTypes{1}, GameCore::DistrictTypes{1},
                                         17, false, false, GameCore::ImprovementTypes{-1});
    check(!score(zone) && score(all) == 9 && score(create) == 17 && !score(river) && !score(placement),
          "eligible district uses actual site value and live creation award");
    city.map.GetTerrainBuilder().edges[site->index].river_count = 1;
    check(score(river) == 20, "river site takes half the player district cost");
    building.SetIsRequiresPlacement(true);
    info.Location = site->location;
    info.CanPlaceBuilding = true;
    info.BuildingAdjacencyBonuses[0] = GameCore::FixedPoint{4};
    check(score(placement) == 30, "river wonder uses base building cost");
    f.rules.plots.at(site->index).terrain = 0; // The east neighbor is on ring three after XToPlotX.
    const auto* cell = f.map.GetPlotAtHex(13, 8);
    f.rules.plots.at(cell->index).feature = 0;
    check(score(feature) == 6 && score(terrain) == 111, "city radius includes center and three rings");
    py::DistrictState state{1, true};
    DistrictWork work{state, site->index};
    f.zoning.districts.push_back(&work);
    GameCore::District::Instance campus(work, nullptr);
    check(score(feature) == 6 && score(terrain) == 21 && !score(all), "district radius includes seven hexes");
    info.Owned = false;
    check(!score(feature), "feature requires owned evaluation even for a district");
    analysis.Plot = city.map.BorrowPlot(site->index);
    auto& tile = f.rules.plots.at(site->index);
    tile.owner = 0;
    tile.appeal = -1;
    check(!score(appeal), "appeal below the inclusive threshold");
    tile.appeal = 0;
    check(score(appeal) == 3 && analysis.Yield == GameCore::YieldTypes{3}, "plot publishes raw yield");
    analysis.DistrictInstance = &campus;
    check(score(appeal) == 9 && !f.gameplay.calls, "district appeal discounts the stream without RNG");
}

void policyBuildingYields() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    constexpr auto type = "MODIFIER_PLAYER_CITIES_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT";
    struct Row { const char *id, *district, *yield; int index; };
    constexpr Row policies[]{
        {"FREEMARKET_BUILDING_YIELDS_HIGH_POP", "DISTRICT_COMMERCIAL_HUB", "YIELD_GOLD", 2},
        {"GRANDOPERA_BUILDING_YIELDS_HIGH_POP", "DISTRICT_THEATER", "YIELD_CULTURE", 4},
        {"RATIONALISM_BUILDING_YIELDS_HIGH_POP", "DISTRICT_CAMPUS", "YIELD_SCIENCE", 3},
        {"SIMULTANEUM_BUILDING_YIELDS_HIGH_POP", "DISTRICT_HOLY_SITE", "YIELD_FAITH", 5}};
    for (const auto& row : policies) {
        YieldModifierRules rules({{"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT", type}});
        auto& defs = rules.defs;
        auto& district = defs.append(GetDistrictDefinitions(), [&](auto& def) { def.SetDistrictType(row.district); });
        auto& unique = defs.append(GetDistrictDefinitions());
        GameCore::Definition::DistrictReplace link;
        link.SetBaseDistrictReference(&district);
        unique.m_ReplacesCollection.push_back(&link);
        GameCore::Definition::Building_YieldChange base, extra, unrelated;
        base.SetYieldReference(GetYieldDefinitions().At(row.index));
        base.SetYieldChange(2);
        extra.SetYieldReference(base.GetYieldReference());
        extra.SetYieldChange(1);
        unrelated.SetYieldReference(GetYieldDefinitions().At(1));
        unrelated.SetYieldChange(17);
        for (int index = 0; index < 3; ++index) {
            auto& buildingRow = defs.append(GetBuildingDefinitions());
            district.m_BuildingCollectionReference.push_back(&buildingRow);
            for (auto* change : {&base, &unrelated, &extra}) buildingRow.m_YieldChanges.push_back(change);
        }
        auto& system = rules.effects->GetRequirementSystem();
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(
            "REQUIRES_CITY_HAS_HIGH_POPULATION", MakeHash("REQUIREMENT_CITY_HAS_X_POPULATION"));
        leaf->arguments.emplace_back("Amount", "15");
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{"REQUIRES_CITY_HAS_HIGH_POPULATION"}, "CITY_HAS_HIGH_POPULATION",
            MakeHash("REQUIREMENTSET_TEST_ALL")));
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = row.id;
        definition->type = MakeHash(type);
        definition->subject_set = "CITY_HAS_HIGH_POPULATION";
        definition->arguments.emplace_back("DistrictType", row.district);
        definition->arguments.emplace_back("YieldType", row.yield);
        definition->arguments.emplace_back("Amount", "50");
        ValueManager::ModList list;
        auto& mod = list.emplace_back();
        check(defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), mod) &&
              !mod.EffectAnalyzer->InitializeData({{"Amount", "50"}, {"DistrictType", row.district}}) &&
              !mod.EffectAnalyzer->InitializeData({{"Amount", "0"}, {"DistrictType", row.district}, {"YieldType", row.yield}}),
              "district building yields require both definitions and a nonzero percent");
        Fixture f;
        MinorCityCenter city(f);
        f.cities.players[0].Reserve(1);
        f.defs.districts.push_back({district.GetTypeHash()});
        PlayerBuildingProduction production;
        production.build_buildings = {0, 1, -1};
        f.buildings.player = &production;
        GameModifierAnalysis analysis;
        AiMapChanges changes;
        check(!mod.EffectAnalyzer->Analyze(analysis, mod.EffectAnalyzerData, changes), "yield modifier needs a player");
        analysis.Player = &f.game.players[0];
        analysis.StartTurn = 2;
        analysis.TimeHorizon = 12;
        check(!mod.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              mod.EffectAnalyzer->Analyze(analysis, mod.EffectAnalyzerData, changes), "empty yield subject");
        const auto score = [&] { return ValueManager::ModifierValue(analysis, list, changes).AsInt(); };
        f.record.city.population = 15;
        check(!score(), "high population alone supplies no district");
        py::DistrictState state{1, true};
        DistrictWork work{state, f.local.center + 1};
        f.zoning.districts.push_back(&work);
        f.record.city.population = 14;
        check(!score(), "stock high population threshold excludes fourteen");
        f.record.city.population = 15;
        const bool goldYield = row.index == 2;
        check(score() == (goldYield ? 6 : 14), "unbuilt candidates halve and truncate individually");
        f.record.buildings.entries[0].location = f.local.center;
        check(score() == (goldYield ? 10 : 22), "owned building receives full yield, unavailable candidate skipped");
        auto& priorities = city.strategy.GetYieldPriorityBoosts();
        priorities.resize(6);
        priorities[row.index].raw = 256;
        f.zoning.districts.clear();
        state.type = 2;
        GameCore::District::Instance supplied(work, nullptr);
        analysis.DistrictInstance = &supplied;
        check(score() == (goldYield ? 22 : 45) && !changes.size() && !f.gameplay.calls,
              "explicit replacement uses base buildings and live player weights without RNG");
    }
}

void diplomacyAnalyzers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::PlayerTypes;
    // Collection and arguments projected from native-npc-full-game-10 gameplay.sqlite.
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES", "ENVOYS"},
        {"COLLECTION_ALLIANCE_COMBATS", "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER", "STRENGTH"},
        {"COLLECTION_OWNER", "EFFECT_ALLIANCE_RESEARCH_AGREEMENT", "RESEARCH"},
        {"COLLECTION_OWNER", "EFFECT_ALLIANCE_SCIENCE_SHARING", "SCIENCE"},
        {"COLLECTION_OWNER", "EFFECT_ALLIANCE_TOURISM_SHARING", "TOURISM"},
        {"COLLECTION_OWNER", "EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION", "FAITH"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_BUILDING_FAVOR", "BUILDING"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS", "POINTS"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION", "GENERATION"},
        {"COLLECTION_ALL_PLAYERS", "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE", "BORDERS"},
        {"COLLECTION_OWNER", "EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY", "DECAY"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER", "FAVOR"}});
    for (const char* name : {"PSEUDOYIELD_INFLUENCE", "PSEUDOYIELD_DIPLOMATIC_FAVOR", "PSEUDOYIELD_TOURISM",
                             "PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT", "PSEUDOYIELD_DIPLOMATIC_GRIEVANCE",
                             "PSEUDOYIELD_TECHNOLOGY"})
        rules.defs.addWeight(name, 1);
    constexpr auto centerType = "BUILDING_BROADCAST_CENTER";
    rules.defs.append(GetBuildingDefinitions(), [&](auto& row) { row.SetBuildingType(centerType); });
    ModifierAnalyzer envoys, strength, research, science, tourism, faith, building, points, loss;
    ModifierAnalyzer positive, negative, borders, decay, favor, zero, disabled, missing;
    check(rules.initialize(envoys, "ALLIANCE_ENVOY_POINTS_FROM_ALLIANCE", "ENVOYS", "1", "", "", nullptr) &&
          rules.initialize(strength, "ALLIANCE_ADJUST_COMBAT_STRENGTH", "STRENGTH", "5", "", "", nullptr) &&
          rules.initialize(research, "ALLIANCE_RESEARCH_AGREEMENT", "RESEARCH", "30", "", "", nullptr) &&
          rules.initialize(science, "ALLIANCE_SCIENCE_SHARING_FROM_ALLY", "SCIENCE", "10", "", "", nullptr) &&
          rules.initialize(tourism, "ALLIANCE_TOURISM_SHARING_FROM_ALLY", "TOURISM", "20", "", "", nullptr) &&
          rules.initialize(faith, "ALLIANCE_YIELDS_FROM_FOLLOWING_ALLY_RELIGION", "FAITH", "1", "YIELD_FAITH"),
          "stock alliance analyzer registrations");
    check(rules.initialize(points, "ADD_DIPLOMATIC_VICTORY_POINTS", "POINTS", "2", "", "", nullptr) &&
          rules.initialize(loss, "REMOVE_DIPLOMATIC_VICTORY_POINTS", "POINTS", "-2", "", "", nullptr) &&
          rules.initialize(positive, "WC_RES_PLAYER_GRIEVANCES_BUFF", "GENERATION", "100", "", "", nullptr) &&
          rules.initialize(negative, "WC_RES_PLAYER_GRIEVANCES_DEBUFF", "GENERATION", "-50", "", "", nullptr) &&
          rules.initialize(decay, "CYBER_WARFARE_DISABLE_GRIEVANCE_DECAY", "DECAY", "0", "1", "", "Disable") &&
          rules.initialize(favor, "ORSZAGHAZ_DOUBLE_FAVOR_SUZERAIN", "FAVOR", "100", "", "", nullptr) &&
          rules.initialize(building, "TEST_BUILDING", "BUILDING", "3", centerType, "", "BuildingType"),
          "diplomacy analyzer registrations");
    check(!rules.initialize(borders, "GUNBOATDIPLOMACY_OPENBORDERS", "BORDERS", "0", "", "", nullptr) &&
          borders.EffectAnalyzer && borders.CollectionAnalyzer && !borders.EffectAnalyzerData &&
          !rules.initialize(zero, "ZERO", "SCIENCE", "0.5", "", "", nullptr) &&
          !rules.initialize(disabled, "OFF", "DECAY", "1", "0", "", "Disable") &&
          !rules.initialize(missing, "MISSING", "BUILDING", "3", "MISSING", "", "BuildingType"),
          "no payload for open borders, fractional whole amount, disabled flag or missing building");
    GameEffects::ArgumentList stock;
    stock.emplace_back("BuildingType", centerType, "ARGTYPE_IDENTITY", "", "");
    stock.emplace_back("Favor", "3", "ARGTYPE_IDENTITY", "", "");
    check(!building.EffectAnalyzer->InitializeData(stock), "Disinformation Campaign supplies Favor instead of Amount");

    GameModifierAnalysis analysis;
    AiMapChanges changes;
    const auto run = [&](const ModifierAnalyzer& row) {
        analysis.ExpectedBonusValue = 7;
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    const auto score = [&](const ModifierAnalyzer& row) {
        check(run(row), "bound diplomacy analyzer accepts the target");
        return analysis.ExpectedBonusValue;
    };
    for (const auto* row : {&envoys, &strength, &research, &science, &tourism, &faith, &building, &points,
                            &positive, &negative, &favor}) {
        check(!row->EffectAnalyzer->Analyze(analysis, nullptr, changes) && score(*row) == 7,
              "null data fails before absent target succeeds");
    }
    check(score(decay) == 7 && score(borders) == 7, "no player preserves score");
    Fixture f;
    MinorCityCenter city(f);
    CityTransfer::Player opponent{f.world, 1};
    CityTransfer::Roster otherRoster{opponent};
    auto& owner = f.game.players[0];
    auto& other = f.game.players[1];
    other.id = 1;
    owner.game = other.game = &f.game;
    f.game.turn_state(1).valid = true;
    GameCore::Game::DiplomaticRelations relations{3};
    GameCore::Player::Diplomacy participants[3];
    for (int id : {0, 1, 2}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    analysis.Player = &owner;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 3;
    check(score(science) == 7 && score(research) == 7 && score(faith) == 7, "missing alliance partner");
    analysis.Opponent = PlayerTypes{1};
    check(score(science) == 17 && GameEffectAnalyzer::AnalyzeModifier(analysis, science, changes) &&
          analysis.ExpectedBonusValue == 10,
          "owner dispatch adds half of ten science for two turns");
    check(score(building) == 7, "missing Broadcast Center");
    f.record.buildings.entries[0].location = f.local.center;
    check(score(building) == 13, "building contributes per-turn favor");
    analysis.TimeHorizon = 1;
    check(score(building) == 7 && score(science) == 12, "building endpoints cancel while timed streams retain one turn");
    analysis.TimeHorizon = 3;

    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    rules.defs.append(GetUnitDefinitions()).SetCombat(20);
    GameCore::Unit::Instance warrior{0, 0, 103};
    analysis.Unit = &warrior;
    analysis.Unit1 = GameCore::UnitTypes{0};
    analysis.Count = 6;
    warrior.health.combat = 19;
    check(score(strength) == 7, "negative alliance combat difference");
    warrior.health.combat = 22;
    check(score(strength) == 20, "uncapped advantage includes 5 times combat power scaling before truncation");
    analysis.Unit = nullptr;

    Influence::EnvoyOrders orders{relations};
    f.game.GetSignals().envoys = &orders;
    DismissalCommands::Player levy[3];
    GameCore::Player::Influence influence[3];
    for (int i : {1, 2})
        orders.players.emplace(i, Influence::EnvoyPlayer{influence[i], levy[i], Influence::Kind::minor});
    orders.alive = f.game.lists.minors = {1, 2};
    check(!run(envoys) && !run(favor) && score(borders) == 27, "no tributaries and two available open borders");
    levy[1].suzerain = 0;
    levy[2].suzerain = 1;
    check(score(envoys) == 7 && score(favor) == 7 && score(borders) == 17,
          "nonzero tributary streams only set return flags, own suzerainty excludes a border");
    levy[2].suzerain = -1;
    check(!run(envoys) && score(favor) == 7, "envoy count uses ally while favor uses owner");

    f.game.lists.majors = {1, 2};
    auto& firstPair = relations.pairs.at(relations.index(0, 1));
    firstPair.holder = 1;
    firstPair.grievance = 20;
    auto& secondPair = relations.pairs.at(relations.index(0, 2));
    secondPair.holder = 0;
    secondPair.grievance = 4;
    check(score(negative) == -3 && score(positive) == 7 && score(decay) == 23,
          "foreign grievance percentage and positive signed total from majors");
    analysis.Opponent = PlayerTypes{0};
    check(score(positive) == 7 && score(negative) == 7, "negative self total is skipped");
    firstPair.holder = 0;
    check(score(positive) == 31 && score(negative) == 7 && score(decay) == 7, "reverse perspective and positive self total");

    GameCore::Player::Congress congress;
    GameCore::Player::Stats ours{f.roster.grants.treasury, congress};
    GameCore::Player::Stats theirs{otherRoster.grants.treasury, congress};
    f.roster.grants.statistics = &ours;
    otherRoster.grants.statistics = &theirs;
    ours.ChangeDiplomaticVictoryPointsBasedOnTooltip("OWN", 18);
    theirs.ChangeDiplomaticVictoryPointsBasedOnTooltip("OTHER", 15);
    check(score(points) == 31 && score(loss) == 7, "double positive own points and clamp distance to one");
    analysis.Opponent = PlayerTypes{1};
    check(score(points) == 7 && score(loss) == 11, "negative opponent points and squared distance");
    Congress::EmergencyStore store;
    diplomacy.emergencies = &store;
    auto& event = store.entries.emplace_back(0, 0, 0, 10);
    event.members = {1};
    event.scores[1] = 1;
    check(score(loss) == 14, "top bracket shrinks distance before squaring");
    event.end = -1;
    check(score(loss) == 11, "pending emergency excluded");

    check(score(faith) == 7, "ally without a religion");
    f.religions.religions.Edit().push_back({.type = 2, .founder = 1});
    f.record.EditReligion().entries.push_back({GameCore::ReligionTypes{2}, 4, GameCore::FixedPoint{0}, false});
    check(score(faith) == 15, "faith from the ally's followers in the owner's cities");
    f.record.EditCulture().Initialize(f.record);
    Relics::Rules works;
    works.definitions = {{0}};
    Relics::Culture culture{f.gameplay, works};
    culture.works.emplace_back(0, 0, "", 1);
    Relics::Buildings slots{f.record.identity, f.record.buildings, {{0, {{0, 0}}}}};
    Tourism::Rules inputs{f.cities};
    inputs.works = {{4}};
    inputs.great_works = &culture;
    inputs.buildings.resize(1);
    Tourism::City source{f.record, inputs, &slots};
    Tourism::Player visitor{1, {&source, 1}};
    diplomacy.tourism[1] = &visitor;
    check(score(tourism) == 167, "tourism uses amount as a direct multiplier");
    ModifierAnalyzer fractional;
    check(rules.initialize(fractional, "HALF", "TOURISM", "0.5", "", "", nullptr) &&
          score(fractional) == 11, "fractional tourism survives Q8 conversion");

    auto& tech = rules.defs.append(GetTechnologyDefinitions());
    tech.SetEraReference(0);
    f.techs.definitions.push_back(tech);
    f.techs.iteration.push_back(GameCore::TechTypes{0});
    f.techs.nodes.emplace_back(GameCore::TechTypes{0}, true, -1);
    GameCore::Player::Techs self{f.techs}, partner{f.techs};
    relations.technologies = &f.techs;
    relations.sources[0].techs = &self;
    relations.sources[1].techs = &partner;
    owner.game_era = 1;
    analysis.TimeHorizon = 34;
    check(score(research) == 7, "no eligible partner tech");
    partner.acquired[0] = true;
    check(score(research) == 10 && !changes.size() && !f.gameplay.calls,
          "research agreement delays by thirty turns then halves the earlier-era tech value without RNG");
}

void treeGrantValues() {
    using namespace GameCore::AI;
    constexpr auto governorType = "MODIFIER_PLAYER_ADJUST_GOVERNOR_POINTS";
    constexpr auto pointsType = "MODIFIER_PLAYER_ADJUST_DIPLOMATIC_VICTORY_POINTS";
    constexpr auto spyType = "MODIFIER_PLAYER_GRANT_SPY";
    constexpr auto favorType = "MODIFIER_PLAYER_ADD_FAVOR";
    constexpr auto combatType = "MODIFIER_PLAYER_GRANT_COMBAT_ADJACENCY";
    constexpr auto tourismType = "MODIFIER_PLAYER_ADJUST_TOURISM";
    constexpr auto workType = "MODIFIER_PLAYER_CITIES_ADJUST_TOURISM";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS", governorType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS", pointsType},
        {"COLLECTION_OWNER", "EFFECT_GRANT_SPY", spyType},
        {"COLLECTION_OWNER", "EFFECT_ADD_PLAYER_FAVOR", favorType},
        {"COLLECTION_OWNER", "EFFECT_GRANT_COMBAT_ADJACENCY", combatType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TOURISM", tourismType},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_TOURISM", workType}});
    rules.defs.addWeight("PSEUDOYIELD_UNIT_SPY", 3);
    rules.defs.addWeight("PSEUDOYIELD_DIPLOMATIC_FAVOR", 0.5f);
    rules.defs.addWeight("PSEUDOYIELD_TOURISM", 2);
    rules.defs.append(GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), [](auto& row) {
        row.SetGreatWorkObjectType("GREATWORKOBJECT_WRITING");
    });
    ValueManager::ModList computers;
    computers.reserve(2);
    auto& tourism = computers.emplace_back();
    auto& spy = computers.emplace_back();
    ModifierAnalyzer governor, points, zero;
    check(rules.initialize(governor, "CIVIC_GRANT_PLAYER_GOVERNOR_POINTS", governorType, "0", "1", "", "Delta") &&
          !rules.initialize(zero, "ZERO_DELTA", governorType, "2", "0.5", "", "Delta") &&
          rules.initialize(points, "TECH_SEASTEADS_DIPLOVP", pointsType, "0", "", "", nullptr),
          "governor titles reject fractional Delta and diplomatic points retain zero Amount");
    ModifierAnalyzer favor, empty, combat, printing, disabled;
    check(rules.initialize(spy, "TECH_GRANT_SPY", spyType, "1", "", "", nullptr) &&
          rules.initialize(favor, "CIVIC_GRANT_FAVOR", favorType, "50", "", "", nullptr) &&
          rules.initialize(empty, "EMPTY", favorType, "0.5", "", "", nullptr) &&
          rules.initialize(combat, "CIVIC_GRANT_COMBAT_ADJACENCY_BONUS", combatType, "0", "1", "", "Enable") &&
          !rules.initialize(disabled, "OFF", combatType, "1", "0", "", "Enable") &&
          rules.initialize(tourism, "COMPUTERS_BOOST_ALL_TOURISM", tourismType, "25", "", "", nullptr),
          "stock technology and civic owner registrations");
    check(!rules.initialize(printing, "PRINTING_BOOST_WRITING_TOURISM", workType, "1", "GREATWORKOBJECT_WRITING",
                            "", "GreatWorkObjectType"), "Printing needs ScalingFactor, ignores Amount");
    GameEffects::ArgumentList args;
    args.emplace_back("ScalingFactor", "200", "ARGTYPE_IDENTITY", "", "");
    args.emplace_back("GreatWorkObjectType", "GREATWORKOBJECT_WRITING", "ARGTYPE_IDENTITY", "", "");
    printing.EffectAnalyzerData = printing.EffectAnalyzer->InitializeData(args);
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.ExpectedBonusValue = 7;
    for (auto* row : {&spy, &favor, &empty, &combat, &tourism, &printing, &governor, &points}) {
        const auto* effect = row->EffectAnalyzer;
        check(row->EffectAnalyzerData && !effect->Analyze(analysis, nullptr, changes) &&
              effect->Analyze(analysis, row->EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 7,
              "absent data fails, absent target preserves running score");
    }
    GameEffects::ArgumentList fractional;
    fractional.emplace_back("Amount", "0.5", "ARGTYPE_IDENTITY", "", "");
    check(!spy.EffectAnalyzer->InitializeData(fractional) && !tourism.EffectAnalyzer->InitializeData(fractional),
          "spy and tourism reject zero after whole-unit conversion");
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{f.roster.grants.treasury, congress};
    f.roster.grants.statistics = &stats;
    stats.history.military = 41;
    stats.history.gold_strength = 11;
    analysis.Player = &owner;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 3;
    const auto score = [&](const ModifierAnalyzer& row) {
        analysis.ExpectedBonusValue = 7;
        check(row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes), "live minor grant");
        return analysis.ExpectedBonusValue;
    };
    check(score(points) == 7, "tree analysis has no diplomatic target");
    check(score(spy) == 13 && score(favor) == 57 && score(empty) == 7 && score(combat) == 67,
          "two turns of normalized spies, favor and non-gold strength");
    analysis.TimeHorizon = 1;
    check(score(spy) == 10 && score(favor) == 32, "equal endpoints keep one discounted payment");

    check(ValueManager::ModifierValue(analysis, computers, changes).raw == invalid_value,
          "Computers cannot be scored without live tourism");
    f.roster.grants.statistics = nullptr;
    check(!GameEffectAnalyzer::AnalyzeModifier(analysis, combat, changes),
          "missing military stats invalidate the combat forecast");
    f.roster.grants.statistics = &stats;
    f.record.EditCulture().Initialize(f.record);
    Relics::Rules works;
    works.definitions = {{0}, {1}};
    works.buildings = {{{{0, 3}}}};
    Relics::Culture game{f.gameplay, works};
    for (int type : {0, 1, 0}) game.works.emplace_back(type, 0, "", 1);
    Relics::Buildings slots{f.record.identity, f.record.buildings, {{0, {{0, 0}, {0, 1}, {0, 2}}}}};
    Tourism::Rules inputs{f.cities};
    inputs.writing = 0;
    inputs.music = 1;
    inputs.works = {{4}, {5}};
    inputs.great_works = &game;
    inputs.buildings.resize(1);
    Tourism::City source{f.record, inputs, &slots};
    f.record.yields.emplace(f.rates).great_work_source = &source;
    analysis.City = &f.record;
    check(source.GetTourism() == 13 && score(tourism) == 13 && score(printing) == 31,
          "Computers scales the total, Printing divides all work tourism by writing count before scaling");
    analysis.City = nullptr;
    check(ValueManager::ModifierValue(analysis, computers, changes).raw == 9 * 256 &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, printing, changes) &&
          analysis.ExpectedBonusValue == 24 && !analysis.City,
          "Computers combines both owner rows, Printing visits the live city and ignores padding");
    analysis.City = &f.record;
    slots.works[0].slots[0].work = slots.works[0].slots[2].work = -1;
    check(score(printing) == 7 && score(tourism) == 9 && !changes.size() && !f.gameplay.calls,
          "a city with only music receives no writing bonus and consumes no RNG");
}

void governmentModifiers() {
    using namespace GameCore::AI;
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_FLAT_BONUS", "FLAT"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE", "TO"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE", "FROM"},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION", "LOCAL"}});
    ModifierAnalyzer bonus, incoming, outgoing, local, empty, zero, missing;
    check(rules.initialize(bonus, "DISTRICTS", "FLAT", "-15", "GOVERNMENTBONUS_DISTRICT_PRODUCTION", "", "BonusType") &&
          rules.initialize(incoming, "INCOMING", "TO", "4", "YIELD_FOOD") &&
          rules.initialize(outgoing, "OUTGOING", "FROM", "-2", "YIELD_PRODUCTION") &&
          rules.initialize(local, "EXTRA", "LOCAL", "1", "", "", nullptr) &&
          !rules.initialize(empty, "EMPTY", "FLAT", "10", "", "", "BonusType") &&
          !rules.initialize(zero, "ZERO", "LOCAL", "0.5", "", "", nullptr) &&
          !rules.initialize(missing, "INVALID", "FROM", "2", "UNKNOWN"),
          "government analyzer registrations and argument rejection");
    const auto* data = dynamic_cast<const AdjustGreatPersonBonusEffect::GpBonusData*>(bonus.EffectAnalyzerData);
    check(data && unsigned(data->m_bonusType) == 0x0112d393u &&
          data->m_percentageBonus == GameCore::FixedPoint{-15.0f * 0.01f}, "signed percentage and bonus hash");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.ExpectedBonusValue = 17;
    for (const auto* row : {&bonus, &incoming, &outgoing, &local}) {
        check(!row->EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              row->EffectAnalyzer->Analyze(analysis, row->EffectAnalyzerData, changes) == (row != &local),
              "missing data and missing player");
    }
    CityHasGovernorRequirement requirement;
    analysis.Governor = GameCore::GovernorTypes{0};
    check(!requirement.InitializeData({}, {}) && !requirement.MeetsRequirement(analysis, nullptr, changes),
          "hypothetical governor still requires a city");
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    GameCore::Player::Governors titles;
    upkeep.governors = &titles;
    f.roster.manager.upkeep = &upkeep;
    analysis.Player = &owner;
    analysis.City = &f.record;
    check(requirement.MeetsRequirement(analysis, nullptr, changes), "hypothetical governor overrides missing assignment");
    analysis.Governor = GameCore::GovernorTypes{-1};
    check(!requirement.MeetsRequirement(analysis, nullptr, changes), "empty assignment");
    titles.Add()->assigned = f.record.key;
    check(requirement.MeetsRequirement(analysis, nullptr, changes), "assignment before establishment");
    analysis.Yield = GameCore::YieldTypes{2};
    for (const auto* row : {&bonus, &incoming, &outgoing, &local})
        check(row->EffectAnalyzer->Analyze(analysis, row->EffectAnalyzerData, changes) &&
              analysis.ExpectedBonusValue == 17, "unhandled district bonus hash, other yield and empty resource list");
}

void tradeRouteAnalyzers() {
    using namespace GameCore::AI;
    using GameCore::PlayerTypes;
    using GameCore::Utilities::MakeHash;
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR", "FAVOR"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED", "TOKEN"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER", "TOURISM"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY", "IMMUNE"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE", "IN"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE", "OUT"},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_LUXURY_RESOURCE_FOR_INTERNATIONAL", "LUX"},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL", "STRAT"}});
    rules.defs.addWeight("PSEUDOYIELD_DIPLOMATIC_FAVOR", 0.5f);
    rules.defs.addWeight("PSEUDOYIELD_INFLUENCE", 0.5f);
    rules.defs.addWeight("PSEUDOYIELD_TOURISM", 1);
    auto& requirements = rules.effects->GetRequirementSystem();
    requirements.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "PATH", MakeHash("REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS")));
    requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"PATH"}, "PATH_SET", MakeHash("REQUIREMENTSET_TEST_ALL")));
    ModifierAnalyzer favor, token, tourism, immune, incoming, outgoing, luxury, strategic, invalid;
    check(rules.initialize(favor, "F", "FAVOR", "3", "", "PATH_SET", nullptr) &&
          rules.initialize(token, "T", "TOKEN", "-2", "", "", nullptr) &&
          rules.initialize(tourism, "V", "TOURISM", "25", "", "", nullptr) &&
          rules.initialize(incoming, "I", "IN", "4", "YIELD_SCIENCE") &&
          rules.initialize(outgoing, "O", "OUT", "2", "YIELD_SCIENCE") &&
          rules.initialize(luxury, "L", "LUX", "3", "YIELD_SCIENCE") &&
          rules.initialize(strategic, "S", "STRAT", "-2", "YIELD_SCIENCE") &&
          !rules.initialize(invalid, "BAD", "LUX", "1", "UNKNOWN") &&
          !rules.initialize(immune, "IMMUNITY", "IMMUNE", "1", "", "", nullptr) &&
          dynamic_cast<const AdjustTradeRouteImmunityEffect*>(immune.EffectAnalyzer) && !immune.EffectAnalyzerData,
          "trade registry resolves the no-data immunity handler even though modifier initialization rejects null data");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.ExpectedBonusValue = 7;
    for (const auto* row : {&favor, &token, &tourism, &luxury, &strategic, &incoming, &outgoing}) {
        check(!row->EffectAnalyzer->InitializeData({{"Amount", "0.5"}, {"YieldType", "YIELD_SCIENCE"}}) &&
              !row->EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
              row->EffectAnalyzer->Analyze(analysis, row->EffectAnalyzerData, changes) &&
              analysis.ExpectedBonusValue == 7, "zero whole amount, absent payload and absent subject");
    }
    AllianceTradeRouteRequirement path;
    check(!path.MeetsRequirement(analysis, nullptr, changes), "registered route requirement rejects absent player");

    Fixture f;
    MinorCityCenter city(f);
    city.strategy.GetYieldPriorityBoosts().resize(6);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    influence.points_threshold = 31;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    GameCore::Trade::Manager routes{f.map};
    upkeep.trade.emplace(routes, 0);
    f.roster.manager.upkeep = &upkeep;
    auto& origin = f.add(131073, {center.x + 2, center.y});
    const WorkerCityID away{1, first};
    auto& foreign = f.cities.players[1].cities.try_emplace(first, away, units.religion).first->second;
    for (auto* record : {&origin, &foreign, &f.record}) record->EditTrade().Initialize(record, 6);
    routes.Bind(f.cities);
    const auto connect = [&](WorkerCityID from, WorkerCityID to) {
        GameCore::Trade::Route route;
        route.origin = from;
        route.destination = to;
        routes.graph.AddPath(from, to, {1, 3});
        routes.graph.AddRoute(from, to, route);
    };
    connect(f.record.key, away);
    connect(away, origin.key);
    analysis.Player = &owner;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 5;
    const auto score = [&](const ModifierAnalyzer& row) {
        analysis.ExpectedBonusValue = 7;
        check(row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes), "trade effect accepts bound data");
        return analysis.ExpectedBonusValue;
    };
    check(score(favor) == 7 && !path.MeetsRequirement(analysis, nullptr, changes), "no opponent");
    analysis.Opponent = PlayerTypes{0};
    check(score(favor) == 7, "domestic opponent excluded");
    analysis.Opponent = PlayerTypes{1};
    check(score(favor) == 13 && GameEffectAnalyzer::AnalyzeModifier(analysis, favor, changes) &&
          !analysis.ExpectedBonusValue,
          "one outgoing route yields four turns of 1.5 favor without an AI path");
    analysis.DiscountRate = 2;
    check(score(token) == -24, "token uses threshold and influence weight without discount");
    analysis.DiscountRate = 0;
    GameCore::Player::Culture rival{f.culture};
    Civics::Major majors[]{{0, 0, units.culture}, {1, 1, rival}, {2, 2, rival}};
    Civics::TourismCity sights[]{{.nonreligious = 80}};
    Civics::TourismWorld world{majors[0], majors, 3, sights};
    upkeep.culture_turn.tourism = &world;
    f.game.lists.majors = {0, 2};
    check(score(tourism) == 7, "a stale tourism record for a dead trade partner earns nothing");
    f.game.lists.majors = {2, 1, 0};
    check(score(tourism) == 26 && !majors[1].trade_route,
          "100 tourism on the connected major times 25 times Q8 2/256, once despite reciprocal routes");
    connect(origin.key, f.record.key);

    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy participants[2];
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    check(score(incoming) == 7 && score(outgoing) == 7, "non-allied routes ignored");
    relations.SetIsAllied(0, 1, 0, 1);
    check(score(incoming) == 23 && score(outgoing) == 15, "one foreign allied route in each direction");
    f.rules.cities.push_back(f.local);
    f.defs.resources = {{400, MakeHash("RESOURCECLASS_LUXURY"), "RESOURCECLASS_LUXURY"},
                        {401, MakeHash("RESOURCECLASS_STRATEGIC"), "RESOURCECLASS_STRATEGIC"}};
    f.plot_player.unlocked = {true, true};
    f.record.yields.emplace(f.record.city, f.record.citizens, f.record.queue, f.rules, f.local);
    f.record.resources.Initialize(f.record, f.cities.plots);
    for (int direction : {0, 1, 2}) {
        const auto index = f.map.GetAdjacentPlot(center, direction)->index;
        f.rules.plots.at(index).resource = direction == 2 ? 1 : 0;
        f.cities.plots.at(index).owner = 0;
        f.cities.plots.at(index).working = f.record.key;
    }
    analysis.City = &origin;
    check(score(luxury) == 31 && score(strategic) == -1,
          "outgoing domestic route still counts two luxury plots and one strategic plot");
    analysis.Yield = GameCore::YieldTypes{1};
    check(score(luxury) == 7 && score(strategic) == 7 && !changes.size() && !f.gameplay.calls,
          "yield filter skips both callbacks without RNG or map changes");
    f.game.player_lifecycle.diplomacy = nullptr;
    f.roster.manager.upkeep = nullptr;
}

void tradeInfluenceValues() {
    using namespace GameCore::AI;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    using GameCore::YieldTypes;
    constexpr auto capacity = "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_CAPACITY";
    constexpr auto route = "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_YIELD";
    constexpr auto domestic = "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC";
    constexpr auto foreign = "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL";
    constexpr auto points = "MODIFIER_PLAYER_ADJUST_INFLUENCE_POINTS_PER_TURN";
    constexpr auto firstToken = "MODIFIER_PLAYER_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN";
    constexpr auto rival = "MODIFIER_PLAYER_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT";
    constexpr auto token = "MODIFIER_PLAYER_ADJUST_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN";
    constexpr auto tributary = "MODIFIER_PLAYER_ADJUST_YIELD_CHANGE_PER_TRIBUTARY";
    constexpr auto percent = "MODIFIER_PLAYER_ADJUST_YIELD_MODIFIER_PER_TRIBUTARY";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_TRADE_ROUTE_CAPACITY", capacity},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_TRADE_ROUTE_YIELD", route},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE", "ROUTE_ALIAS"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC", domestic},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL", foreign},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN", points},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN", firstToken},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT", rival},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN", token},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY", tributary},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY", percent},
    });
    rules.defs.addWeight("PSEUDOYIELD_INFLUENCE", 0.5f);
    rules.defs.append(GameCore::Definitions::GetPolicyDefinitions()).SetPolicyType("POLICY_CARAVANSARIES");
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{units.treasury, congress};
    upkeep.stats = &stats;
    f.roster.manager.upkeep = &upkeep;
    GameCore::Trade::Manager manager{f.map};
    auto& trade = manager.players[0];
    trade.Initialize(0, true, {3, 2, 1});
    upkeep.trade.emplace(manager, 0);
    auto& priorities = city.strategy.GetYieldPriorityBoosts();
    priorities.resize(6);
    priorities[1].raw = 128;

    ModifierAnalyzer market, alias, internal, external, influencePoints, first, rivalToken, sent, raj, science;
    ValueManager::ModList cards;
    auto& caravansaries = cards.emplace_back();
    check(rules.initialize(market, "MARKET_TRADE_ROUTE_CAPACITY", capacity, "1", "", "", nullptr) &&
          GameEffectAnalyzer::SupportsBuildingModifier(market) &&
          rules.initialize(caravansaries, "CARAVANSARIES_TRADEROUTEGOLD", route, "2", "YIELD_GOLD") &&
          rules.initialize(alias, "ALIAS", "ROUTE_ALIAS", "2", "YIELD_GOLD") &&
          alias.EffectAnalyzer == caravansaries.EffectAnalyzer &&
          rules.initialize(internal, "COLLECTIVIZATION_INTERNAL_TRADE_PRODUCTION", domestic, "2", "YIELD_PRODUCTION") &&
          rules.initialize(external, "TRADECONFEDERATION_TRADEROUTESCIENCE", foreign, "1", "YIELD_SCIENCE") &&
          rules.initialize(influencePoints, "CHARISMATICLEADER_INFLUENCEPOINTS", points, "2", "", "", nullptr) &&
          rules.initialize(first, "DIPLOMATICLEAGUE_DUPLICATEFIRSTINFLUENCETOKEN", firstToken, "1", "", "", nullptr) &&
          rules.initialize(rivalToken, "CONTAINMENT_DUPLICATETOKENWHENRIVALGOVERNMENT", rival, "1", "", "", nullptr) &&
          rules.initialize(sent, "MERCHANTCONFEDERATION_INFLUENCETOKENGOLD", token, "1", "YIELD_GOLD") &&
          rules.initialize(raj, "RAJ_SCIENCEPERTRIBUTARY", tributary, "2", "YIELD_SCIENCE") &&
          rules.initialize(science, "INTERNATIONALSPACEAGENCY_SCIENCEPERTRIBUTARY", percent, "5", "YIELD_SCIENCE"),
          "stock owner effects initialize through the registry");
    AiMapChanges changes;
    GameModifierAnalysis analysis;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 5;
    analysis.ExpectedBonusValue = 7;
    GameEffects::ArgumentList zero;
    zero.emplace_back("Amount", "0.5", "ARGTYPE_IDENTITY", "", "");
    zero.emplace_back("YieldType", "YIELD_SCIENCE", "ARGTYPE_IDENTITY", "", "");
    for (const auto* row : {&market, &caravansaries, &internal, &external, &influencePoints, &first,
                            &rivalToken, &sent, &raj, &science}) {
        const auto* effect = row->EffectAnalyzer;
        check(!effect->InitializeData(zero) && !effect->Analyze(analysis, nullptr, changes) &&
              effect->Analyze(analysis, row->EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 7,
              "fractional amount, absent analysis data and absent player");
    }
    ModifierAnalyzer missing;
    check(!rules.initialize(missing, "BAD_YIELD", foreign, "2", "YIELD_UNKNOWN"), "unknown route yield");
    analysis.Player = &owner;
    auto score = [&](const ModifierAnalyzer& row, int initial = 0) {
        analysis.ExpectedBonusValue = initial;
        check(row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes), "initialized score");
        return analysis.ExpectedBonusValue;
    };
    trade.capacity = 0;
    check(!score(caravansaries) && !score(internal) && !score(external) && score(influencePoints) == 4,
          "minor without outgoing capacity still values recurring influence");
    trade.capacity = 3;
    check(score(caravansaries, 7) == 19 && score(internal) == 36 && score(external) == 12 &&
          ValueManager::Value(GameCore::PolicyTypes{0}, {}, 1, 5, owner, &cards) == FixedPoint{12},
          "live capacity and strategy weight flow through policy modifier valuation");
    analysis.TimeHorizon = 1;
    check(score(caravansaries) == 3 && !score(internal) && !score(external) && !score(influencePoints),
          "only timed route income retains equal endpoints");
    analysis.DiscountRate = 2;
    check(score(caravansaries) == 2, "Q8 discount before the whole-unit conversion");
    analysis.DiscountRate = 0;
    analysis.TimeHorizon = 5;
    GameEffects::ArgumentList args;
    args.emplace_back("Amount", "2", "ARGTYPE_IDENTITY", "", "");
    args.emplace_back("YieldType", "YIELD_GOLD", "ARGTYPE_IDENTITY", "", "");
    args.emplace_back("AffectOrigin", "0", "ARGTYPE_IDENTITY", "", "");
    args.emplace_back("AffectDestination", "1", "ARGTYPE_IDENTITY", "", "");
    ModifierAnalyzer destination;
    destination.EffectAnalyzer = caravansaries.EffectAnalyzer;
    destination.EffectAnalyzerData = destination.EffectAnalyzer->InitializeData(args);
    check(!score(destination), "destination requires an opponent");
    analysis.Opponent = PlayerTypes{1};
    f.game.lists.majors = {1, 2};
    check(score(destination, 5) == 5 && score(caravansaries, 5) == 8,
          "half destination before dividing the entire running score by live majors");
    args.pop_back();
    ModifierAnalyzer neither;
    neither.EffectAnalyzer = destination.EffectAnalyzer;
    neither.EffectAnalyzerData = neither.EffectAnalyzer->InitializeData(args);
    check(score(neither, -7) == -3, "signed division even when both endpoints are off");
    f.game.lists.majors.clear();
    check(!score(caravansaries, 9), "no majors clears the opponent score");
    analysis.Opponent = PlayerTypes{-1};

    GameCore::Game::DiplomaticRelations relations{4};
    Influence::EnvoyOrders orders{relations};
    f.game.GetSignals().envoys = &orders;
    std::array<DismissalCommands::Player, 4> levy{};
    std::array<GameCore::Player::Influence, 4> players{};
    for (int i = 0; i < 4; ++i) {
        levy[i].level = Influence::CivilizationLevel{false, true};
        orders.players.emplace(i, Influence::EnvoyPlayer{i ? players[i] : influence, levy[i], Influence::Kind::minor});
    }
    orders.alive = {0, 1, 2};
    f.game.lists.minors = {1, 2};
    influence.points_threshold = 31;
    stats.yields_q8[3] = 100 * 256;
    orders.players.at(3).received[0] = 10;
    levy[3].suzerain = 0;
    check(!score(first) && !score(rivalToken) && !score(sent) && !score(raj) && !score(science),
          "stock non-giver and no live envoy receipts or tributaries");
    // Synthetic eligibility exercises the shared formulas without issuing orders.
    levy[1].suzerain = 3;
    Policies::PlayerPolicies other(f.policies);
    other.current = 1;
    orders.players.at(3).policies = &other;
    check(!score(rivalToken), "non-giver ignores a rival-government suzerain");
    levy[0].level = Influence::CivilizationLevel{true, false};
    check(score(first) == 31 && score(rivalToken) == 15, "one threshold per minor or per rival suzerain");
    levy[2].suzerain = 3;
    check(score(rivalToken) == 30, "rival discounts and truncates each matching minor separately");
    orders.players.at(0).policies = &other;
    check(!score(rivalToken), "matching governments are skipped");
    levy[1].suzerain = levy[2].suzerain = 0;
    orders.players.at(1).received[0] = 1;
    orders.players.at(2).received[0] = 3;
    check(score(sent) == 8 && score(raj) == 16 && score(science) == 37,
          "live sender column, tributary count and cached yield times 12/256 per tributary");
    analysis.TimeHorizon = 1;
    analysis.Yield = YieldTypes{3};
    check(!score(sent) && !score(raj) && score(science) == 9, "yield filter and equal-endpoint tributary streams");
    analysis.Yield = YieldTypes{2};
    analysis.TimeHorizon = 5;
    check(score(sent) == 8 && !score(raj) && !score(science) && !f.gameplay.calls,
          "nonmatching tributary yield is a successful no-op without gameplay RNG");
    f.game.GetSignals().envoys = nullptr;
}

void minorMilitaryRequirements(GameEffects::RequirementSystem& requirements) {
    using GameCore::Utilities::MakeHash;
    auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_PLAYER_HAS_SMALL_MILITARY", MakeHash("REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS"));
    leaf->inverse = true;
    leaf->arguments.emplace_back("Amount", "10", "ARGTYPE_IDENTITY", "", "");
    requirements.AddRequirementDefinition(leaf);
    requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"REQUIRES_PLAYER_HAS_SMALL_MILITARY"}, "PLAYER_HAS_SMALL_MILITARY",
        MakeHash("REQUIREMENTSET_TEST_ALL")));
}

void minorMilitaryProduction() {
    using GameCore::Utilities::MakeHash;
    using namespace GameCore::Definitions;
    namespace col = Modifiers::Collections;
    UnitDefinitions::Restore restore;
    Fixture f;
    MinorCityCenter center(f);
    Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Components::Context parent;
    Components::Game components{parent, {}};
    GameCore::Game::Instance active;
    active.components = f.game.components = &components;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    UnitDefinitions::append(GetEraDefinitions(), [](auto& era) { era.SetEraType("ERA_ANCIENT"); });
    UnitDefinitions::append(GetUnitDefinitions(), [](auto& row) {
        row.SetUnitType("UNIT_WARRIOR");
        row.SetFormationClass("FORMATION_CLASS_LAND_COMBAT");
    });
    UnitDefinitions::append(GetUnitDefinitions(), [](auto& row) {
        row.SetUnitType("UNIT_BUILDER");
        row.SetFormationClass("FORMATION_CLASS_CIVILIAN");
    });
    f.game.player_to_id[0] = f.game.player_to_index[0] = 0;
    f.game.turn_state(0).valid = true;
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    owner.ever_alive = true;
    GameCore::Player::Congress congress;
    auto stats = GameCore::Player::Stats::Construct(f.roster.grants, congress);
    f.roster.grants.statistics = &stats;
    f.grants.types.resize(2);
    f.grants.types[0].combat = 20;
    for (int i = 0; i < 9; ++i) check(f.grants.Create(0, 0), "minor starting military");
    Modifiers::Events::Objects objects{f.cities, f.rules, {}};
    col::Roster roster;
    Modifiers::EffectBindings bindings;
    const auto cities = MakeHash("COLLECTION_PLAYER_CITIES");
    const auto military = MakeHash("MODIFIER_PLAYER_CITIES_ADJUST_MILITARY_UNITS_PRODUCTION");
    bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(
        roster.Factory(cities, "COLLECTION_PLAYER_CITIES").value()));
    bindings.modifiers.rows.push_back({cities, MakeHash("EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION"), military});
    GameEffects::Instance effects(objects.pool, std::move(bindings));
    active.effects = &effects;
    auto& system = effects.GetModifierSystem();
    minorMilitaryRequirements(effects.GetRequirementSystem());
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "MINOR_CIV_PRODUCTION_MILITARY";
    definition->type = military;
    definition->subject_set = "PLAYER_HAS_SMALL_MILITARY";
    definition->arguments.emplace_back("Amount", "200", "ARGTYPE_IDENTITY", "", "");
    system.AddModifierDefinition(definition);
    col::City city{objects.MakeObject(&f.record), f.record.key};
    col::Player player{objects.MakeObject(&owner), 0, false, true, true, -1, {&city}};
    roster.player = [&](int id) { return id == 0 ? &player : nullptr; };
    const auto akkad = MakeHash("LEADER_MINOR_CIV_AKKAD");
    const auto militaristic = MakeHash("LEADER_MINOR_CIV_MILITARISTIC");
    const auto base = MakeHash("LEADER_MINOR_CIV_DEFAULT");
    f.config.slots[0].leader = akkad;
    f.config.leaders = {{akkad, 0}, {militaristic, 1}, {base, 2}};
    Modifiers::EventRules rules{objects, system};
    rules.inherit_from = {{akkad, militaristic}, {militaristic, base}};
    rules.traits = {{base, {}, definition->id}};
    effects.GetGameEventHandler().BindPlayerInitialization(rules, roster);
    roster.player_initialized.Emit(player);
    const auto turns = [&](int index) {
        return f.queue.GetTurnsLeft({Kind::unit, index}, {.cost = 30}, 5 * 256);
    };
    check(player.object->GetOwnedModifiers().size() == 1 && turns(0) == 2 && turns(1) == 6,
          "Akkad inherits +200 percent military production at nine units");
    auto* builder = f.grants.Create(0, 1, first);
    auto* foreign = f.grants.Create(1, 0);
    check(builder && foreign && turns(0) == 2, "builder and foreign combat unit keep bonus active");
    auto* tenth = f.grants.Create(0, 0, first);
    check(tenth && turns(0) == 6 && turns(1) == 6, "tenth combat unit removes military bonus");
    f.cities.Destroy(builder);
    f.cities.Destroy(foreign);
    check(turns(0) == 6, "foreign or civilian loss cannot restore bonus");
    f.cities.DelayedDestroy(tenth);
    check(turns(0) == 2 && turns(1) == 6, "delayed combat death restores bonus before removal");
    f.cities.Destroy(tenth);
    system.ClearAllModifiers();
    check(turns(0) == 6 && player.object->GetOwnedModifiers().empty() && !f.gameplay.calls,
          "release reverses the bonus without gameplay RNG");
}

void minorTraitEffects() {
    using namespace GameCore::AI;
    using GameCore::Utilities::MakeHash;
    constexpr auto military = "MODIFIER_PLAYER_CITIES_ADJUST_MILITARY_UNITS_PRODUCTION";
    constexpr auto send = "MODIFIER_PLAYER_CITIES_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS";
    YieldModifierRules rules({
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION", military},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS", send},
    });
    auto& requirements = rules.effects->GetRequirementSystem();
    minorMilitaryRequirements(requirements);
    auto& eras = GameCore::Definitions::GetEraDefinitions();
    rules.defs.append(eras, [](auto& era) { era.SetEraType("ERA_ANCIENT"); });
    rules.defs.append(eras, [](auto& era) { era.SetEraType("ERA_CLASSICAL"); });
    ValueManager::ModList inherited;
    inherited.reserve(2);
    check(rules.initialize(inherited.emplace_back(), "MINOR_CIV_MILITARISTIC_SEND_TRADE_ROUTE_BONUS",
                           send, "1", "YIELD_PRODUCTION") &&
          rules.initialize(inherited.emplace_back(), "MINOR_CIV_PRODUCTION_MILITARY",
                           military, "200", "", "PLAYER_HAS_SMALL_MILITARY", nullptr),
          "Akkad inherits both the militaristic and default minor traits");
    ModifierAnalyzer invalid, missing, bounded;
    check(!rules.initialize(invalid, "ZERO_MILITARY", military, "0.5", "", "", nullptr) &&
          !rules.initialize(missing, "BAD_SEND", send, "1", "YIELD_UNKNOWN"), "invalid trait data");
    bounded.EffectAnalyzer = inherited[1].EffectAnalyzer;
    bounded.EffectAnalyzerData = bounded.EffectAnalyzer->InitializeData(
        {{"Amount", "50"}, {"StartEra", "ERA_CLASSICAL"}, {"EndEra", "ERA_CLASSICAL"}});
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    f.roster.manager.upkeep = &upkeep;
    GameCore::Trade::Manager manager{f.map};
    auto& trade = manager.players[0];
    trade.Initialize(0, true, {3, 2, 1});
    upkeep.trade.emplace(manager, 0);
    f.record.yields.emplace(f.rates);
    auto& priorities = city.strategy.GetYieldPriorityBoosts();
    priorities.resize(6);
    priorities[1].raw = 128;
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 5;
    const auto apply = [&](const ModifierAnalyzer& row) {
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    check(!apply(invalid) && !apply(missing) && !apply(inherited[1]) && apply(inherited[0]) &&
          !analysis.ExpectedBonusValue, "null trait data, absent city and absent trade owner");
    analysis.Player = &owner;
    trade.capacity = 0;
    check(ValueManager::ModifierValue(analysis, inherited, changes).raw == 30 * 256,
          "one city scores five production at 200 percent, weighted by strategy, then halved");
    trade.capacity = 2;
    check(ValueManager::ModifierValue(analysis, inherited, changes).raw == 90 * 256,
          "five trade visits include four null cities while production skips those visits");
    analysis.City = &f.record;
    analysis.Player = nullptr;
    check(apply(bounded) && !analysis.ExpectedBonusValue, "before the starting era");
    owner.era = 1;
    check(apply(bounded) && analysis.ExpectedBonusValue == 5, "owner era fallback leaves normalization unweighted");
    owner.era = 2;
    check(apply(bounded) && analysis.ExpectedBonusValue == 5 && !f.gameplay.calls,
          "after the ending era without consuming gameplay RNG");
}

void buildingResearchTurns() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    global.m_valueHorizons = {5, 100, 150};
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    PlayerBuildingProduction production;
    production.build_buildings = {0, 1, 2};
    f.buildings.player = &production;
    // Stock costs and alternative prerequisites. Use one synthetic technology
    // for all three, a completed district and one income per turn.
    GameCore::Definition::Technology technology;
    technology.SetCollectionIndex(0);
    GameCore::Definition::Building_YieldChange change;
    change.SetYieldReference(GetYieldDefinitions().At(0));
    change.SetYieldChange(1);
    const auto add = [&](const char* name, int cost) -> GameCore::Definition::Building& {
        auto& row = defs.append(GetBuildingDefinitions(), [&](auto& item) { item.SetBuildingType(name); });
        row.SetPrereqTechReference(&technology);
        row.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
        row.m_YieldChanges.push_back(&change);
        auto& def = f.building_defs[row.GetCollectionIndex()];
        def.technology = 0;
        def.rules.type_hash = row.GetBuildingTypeHash();
        def.rules.cost = cost;
        def.rules.prerequisite_district = 0;
        global.m_buildingModifiers.emplace_back();
        return row;
    };
    auto& armory = add("BUILDING_ARMORY", 195);
    armory.m_PrereqBuildingCollection.push_back(&add("BUILDING_BARRACKS", 90));
    armory.m_PrereqBuildingCollection.push_back(&add("BUILDING_STABLE", 120));
    const int alternatives[]{1, 2};
    f.building_defs[0].prerequisites = alternatives;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    auto& evaluator = ai.evaluators.front();
    const auto calls = f.gameplay.calls;
    GameCore::AI::Research science;
    CultureAi culture;
    auto& grants = f.roster.grants;
    grants.techs.queue = grants.culture.queue = {1};
    ImprovementTimingTest::Bind(science, culture, owner);
    owner.research_ai = &science;
    owner.culture_ai = &culture;
    evaluator.Execute(0);
    int best = 0;
    // Production takes 39 + 18 + 24 turns, research takes 3 + 3 + 3.
    // The first prerequisite increases gross income by a factor of three.
    check(ai.BuildingValue(0, nullptr) == 10 * 3 * 256 && ai.BuildingValue(1, nullptr) == 79 * 256 &&
          ai.GetBestBuilding(best, true, false) == -1 && ai.GetBestBuilding(best, false, false) == 1 &&
          best == 79 * 256, "research delays the forecast without permitting immediate construction");
    GameCore::Definition::Civic civic;
    civic.SetCollectionIndex(0);
    armory.SetPrereqCivicReference(&civic);
    f.building_defs[0].civic = 0;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == 8 * 3 * 256, "five civic turns replace three technology turns");
    f.queue.entries.push_back({unit});
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value, "switch delay pushes the Armory past the horizon");
    f.record.buildings.entries[1].location = f.local.center;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == 19 * 3 * 256,
          "owning Barracks skips its research and production but still counts Stable");
    grants.techs.queue = {3};
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == 9 * 3 * 256, "off-path research extends both remaining delays");
    owner.culture_ai = nullptr;
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value && ai.BuildingValue(2, nullptr) == 57 * 256 &&
          f.gameplay.calls == calls, "missing civic analysis clears only the affected forecast without a draw");
    owner.research_ai = nullptr;
}

void defensiveBuildingValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions defs;
    auto& row = defs.append(GetBuildingDefinitions(), [](auto& building) { building.SetBuildingType("BUILDING_WALLS"); });
    row.SetOuterDefenseHitPoints(100);
    row.SetOuterDefenseStrength(3);
    row.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    auto& global = defs.catalog.global_ai;
    global.m_buildingModifiers.emplace_back();
    global.m_valueHorizons = {5, 12, 50};
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    f.game.turn_state(0).valid = f.game.turn_state(0).alive = true;
    auto& def = f.building_defs[0];
    def.rules.type_hash = row.GetBuildingTypeHash();
    def.rules.prerequisite_district = 0;
    def.rules.cost = 10;
    def.outer_defense_strength = 3;
    PlayerBuildingProduction production;
    production.build_buildings = {0};
    f.buildings.player = &production;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    auto& evaluator = ai.evaluators.front();
    evaluator.Execute(0);
    check(ai.BuildingValue(0, nullptr) == invalid_value, "wall forecast requires live center combat");
    GameCore::District::Combat combat{200};
    city.cityCenter.defenses = &combat;
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, f.roster.grants.movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Movement::Occupants{}; };
    const int walls[]{3}, bonuses[]{0, 2};
    CityRangeAttack::DistrictStrength strength{f.grants, placement, walls, bonuses};
    f.manager.district_strength = &strength;
    f.roster.grants.max_melee = 25;
    evaluator.Execute(0);
    int best = 0;
    check(ai.GetBestBuilding(best, true, true) == 0 && best == 40 * 256 &&
          ai.BuildingValue(0, nullptr) == best, "two turns to build, ten turns of one priority and three strength");
    const GameCore::BuildingTypes type{0};
    const auto noPlot = PlotCoord::Default();
    const auto bid = [&] { return ValueManager::NetValue(type, {}, 2, 12, owner, f.record, noPlot).raw; };
    check(ValueManager::NetValue(type, {}, 13, 12, owner, f.record, noPlot).raw == invalid_value,
          "an expired net bid returns INVALID_PV");
    f.record.city.population = 10;
    f.record.identity.capital = true;
    f.building_defs[1].rules.wonder = true;
    f.record.buildings.entries[1].location = f.local.center;
    ai.setThreatState(Control::ControlPriority{3}, false);
    py::DistrictState state{1, false};
    GameCore::District::Combat other{100};
    DistrictWork outpost{state, f.local.center + 1};
    outpost.defenses = &other;
    f.zoning.districts.push_back(&outpost);
    f.record.districts.Initialize(f.record, f.cities);
    city.cityCenter.id = 0x10001;
    outpost.id = 0x10002;
    f.zone_player.districts.emplace(city.cityCenter.id, &city.cityCenter);
    f.zone_player.districts.emplace(outpost.id, &outpost);
    f.record.districts.ids = {city.cityCenter.id, outpost.id};
    check(bid() == 130 * 256, "district count includes incomplete sites, plus capital, wonder, population and threat");

    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy participants[2];
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    f.manager.district_relations = &relations;
    auto& enemy = f.game.players[1];
    enemy.id = 1;
    enemy.game = &f.game;
    f.config.slots[1].level = init::major;
    f.game.turn_state(1).alive = f.game.turn_state(1).valid = true;
    f.game.lists.majors = {1};
    CityTransfer::Player opponent{f.world, 1};
    CityTransfer::Roster roster{opponent};
    GameCore::Player::Congress congress;
    auto stats = GameCore::Player::Stats::Construct(roster.grants, congress);
    roster.grants.statistics = &stats;
    roster.grants.max_melee = 15;
    relations.war_types[0] = 0;
    check(bid() == 190 * 256, "major war adds two and first threatened city adds four, defense tie stays undoubled");
    roster.grants.max_melee = 16;
    check(bid() == 350 * 256, "stronger hostile major doubles priority before outer strength");
    relations.war_types[0] = -1;
    participants[1].denounced_turn[0] = 1;
    check(bid() == 230 * 256, "reverse denunciation preserves doubling without war bonuses");
    participants[1].ResetDenouncement(0);
    participants[0].denounced_turn[1] = 1;
    f.record.turn.combat.ChangeInnerDefenseStrengthModifier(1);
    check(bid() == 130 * 256, "live inner defense restores a tie against a denounced major");
    f.record.turn.combat.ChangeInnerDefenseStrengthModifier(-1);
    check(bid() == 230 * 256, "outgoing denunciation uses the same strict comparison");
    f.record.buildings.entries[0].location = f.local.center;
    strength.outer_strength = {};
    other.outer_damage = 11;
    check(bid() == 130 * 256, "existing walls raise defense, unfinished district damage is ignored");
    state.complete = true;
    check(bid() == 860 * 256, "damage elsewhere quadruples wall priority and doubles the entire repair bid");
    row.SetOuterDefenseHitPoints(0);
    check(bid() == 430 * 256, "valid zero hits still price defense but cannot trigger the net premium");
    row.SetOuterDefenseHitPoints(100);
    TurnDistrict damage{outpost.id, other.damage, other.outer_damage};
    outpost.combat = &damage;
    RepairEffects effects;
    OuterDefenseRepair repair{f.zoning.districts, effects, 2, 100, 10, 3};
    f.buildings.defense = &repair;
    f.record.buildings.entries[0].pillaged = true;
    check(bid() == 860 * 256, "pillaging and damage do not stack net repair multipliers");
    check(ValueManager::NetValue(type, {}, 12, 12, owner, f.record, noPlot).raw == 2 * invalid_value,
          "equal turns still reach the repair multiplier after gross horizon rejection");
    other.outer_damage = 0;
    check(bid() == 260 * 256 && !f.gameplay.calls && f.queue.IsEmpty(),
          "repair binding observes healed outer damage without RNG or construction");
}

void palaceValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    constexpr auto type = "MODIFIER_PLAYER_CITIES_ADJUST_INNER_DEFENSE";
    YieldModifierRules rules({{"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_INNER_DEFENSE", type}});
    auto& defs = rules.defs;
    auto& row = defs.append(GetBuildingDefinitions(), [](auto& building) { building.SetBuildingType("BUILDING_PALACE"); });
    auto& list = defs.catalog.global_ai.m_buildingModifiers.emplace_back();
    check(rules.initialize(list.emplace_back(), "PALACE_ADJUST_GARRISON_STRENGTH", type, "3", "", "", nullptr),
          "Palace owner modifier registration");
    defs.append(GetGreatWorkSlotTypeDefinitions(), [](auto& slot) { slot.SetGreatWorkSlotType("GREATWORKSLOT_PALACE"); });
    GameCore::Definition::Building_GreatWork slots;
    slots.SetNumSlots(1);
    slots.SetGreatWorkSlotType("GREATWORKSLOT_PALACE");
    GameCore::Definition::GreatWorkObjectType art, music;
    art.SetPseudoYieldReference(&defs.addWeight("PSEUDOYIELD_GREATWORK_ART", 2));
    music.SetPseudoYieldReference(&defs.addWeight("PSEUDOYIELD_GREATWORK_MUSIC", 1));
    slots.m_ValidObjectTypes.push_back(&art);
    slots.m_ValidObjectTypes.push_back(&music);
    row.m_GreatWorkCollection.push_back(&slots);
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    f.turns.players[0].valid = true;
    (void)f.ai();
    f.config.slots[0].level = init::free_cities;
    f.building_defs[0].rules.type_hash = row.GetBuildingTypeHash();
    f.record.identity.original_owner = 1;
    auto& original = f.grants.State(1);
    original.max_melee = 11;
    f.roster.grants.max_melee = 10;
    f.roster.grants.max_ranged = 17;
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, f.roster.grants.movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Movement::Occupants{}; };
    CityRangeAttack::DistrictStrength strength{f.grants, placement};
    f.manager.district_strength = &strength;
    GameCore::District::Combat combat{200};
    city.cityCenter.defenses = &combat;
    Simulation::Relics::Buildings works{f.record.identity, f.record.buildings};
    f.buildings.great_works = &works;
    const auto bid = [&] {
        return ValueManager::NetValue(GameCore::BuildingTypes{0}, {}, 2, 12, owner, f.record, PlotCoord::Default()).raw;
    };
    check(bid() == invalid_value, "Free Cities urban defenses require a binding");
    Components::Context context;
    Components::Game registry{context, {}};
    registry.free_cities_index = 0;
    registry.AddComponent(std::make_unique<GameCore::FreeCities::Manager>(), "FreeCities");
    f.game.components = &registry;
    auto& rebel = GameCore::FreeCities::Manager::Edit(registry)->cities.emplace_back();
    rebel.alive = true;
    rebel.location = center;
    // 35 percent of one slot is 89 raw. Only the best valid object contributes.
    check(bid() == 1780, "an unfortified Free City has no Palace combat bonus");
    rebel.urban_defenses = 100;
    check(bid() == 1780 + 3 * 256, "Free City uses original owner melee, current owner ranged and live urban defenses");
    works.works.emplace_back(1, std::vector<Simulation::Relics::Slot>{{0, -1}});
    check(bid() == 1420 + 3 * 256, "free compatible slot scales 89 raw by 80 percent before pseudo-yield weighting");
    original.max_melee = 10;
    check(bid() == 1420, "whole defense must exceed zero");
    original.max_melee = 11;
    combat.outer_damage = 100;
    check(bid() == 1420 && f.queue.IsEmpty() && !f.gameplay.calls, "destroyed urban defenses suppress Palace bonus");
    f.game.components = nullptr;
}

void placedBuildingValues() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions defs;
    auto& wonder = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_PYRAMIDS"); });
    wonder.SetIsIsWonder(true);
    wonder.SetIsRequiresPlacement(true);
    auto& barrier = defs.append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_FLOOD_BARRIER"); });
    barrier.SetOuterDefenseStrength(1);
    defs.append(GetBuilding_XP2Definitions(), [](auto& row) {
        row.SetBuildingType("BUILDING_FLOOD_BARRIER");
        row.SetIsBlocksCoastalFlooding(true);
    });
    defs.addWeight("PSEUDOYIELD_WONDER", 2);
    defs.addWeight("PSEUDOYIELD_GOLDENAGE_POINT", 0.5f);
    auto& global = defs.catalog.global_ai;
    global.m_buildingModifiers.emplace_back();
    global.m_buildingModifiers.emplace_back();
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    (void)f.ai();
    auto& land = city.land;
    land.definitions[0] = {};
    Wonders::Construction construction{land, f.record};
    f.buildings.wonders = &construction;
    f.building_defs[0].rules.type_hash = wonder.GetBuildingTypeHash();
    f.building_defs[0].rules.wonder = f.building_defs[0].requires_placement = true;
    f.building_defs[1].rules.type_hash = barrier.GetBuildingTypeHash();
    f.game.GetSignals().buildings = f.building_defs;
    auto& map = city.map;
    defs.catalog.game.map_instance = f.game.map_instance = &map;
    f.rules.cities.push_back(f.local);
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    scores.current.resize(1);
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    TrainingDistricts districts{f.map, {}};
    TeleportOperations::World lookup{land, districts};
    GameCore::Game::DiplomaticRelations relations{2};
    Requirements::RelationQueries queries{relations, f.turns.turn, {}, {}};
    Components::Context context;
    Components::Game registry{context, {}};
    registry.history_index = 0;
    registry.AddComponent(std::make_unique<GameCore::Game::History::Manager>(eras, lookup, queries), "HistoryManager");
    f.game.components = &registry;
    auto& moments = GameCore::Game::History::Manager::Edit(registry)->definitions;
    moments[0xd455d571].era_score = 2;
    moments[0xd26a4edd].era_score = 4;
    const auto* neighbor = f.map.GetPlot(13, 8);
    auto& tile = f.rules.plots.at(neighbor->index);
    tile.owner = 0;
    tile.city_id = first;
    tile.wonder = 0;
    const auto bid = [&](int type, PlotCoord location) {
        AiMapChanges changes;
        return ValueManager::Value(GameCore::BuildingTypes{type}, {}, 2, 12, owner, f.record, location, changes).raw;
    };
    check(bid(0, neighbor->GetLocation()) == 30 * 256, "wonder without prerequisites uses the older moment");
    AiMapChanges proposed;
    proposed.emplace_back().PlotIndex = f.local.center;
    check(!ValueManager::AdjacenciesWithChanges(center, proposed, {}, 12, 12, owner, f.record).raw,
          "equal-turn adjacent wonder quotes both return INVALID_PV and cancel");
    f.config.eras = {{100, 0}};
    owner.game_era = f.building_defs[0].tech_era = 0;
    GameCore::Player::Eras personal{eras, 0};
    f.roster.manager.player_eras = &personal;
    check(bid(0, neighbor->GetLocation()) == 40 * 256, "current wonder moment contributes to recurring income");
    GameCore::Map::Terrain::Manager lowlands{&f.map};
    map.terrain_manager = &lowlands;
    auto& plots = lowlands.EditCoastalLowlands().EditList();
    plots.emplace_back(0, f.local.center);
    plots.emplace_back(1, neighbor->index);
    check(bid(1, center) == 1710 * 256, "two lowlands and one district add once, neighboring wonder cancels against baseline");
    plots[1].submerged = true;
    check(bid(1, center) == 1610 * 256, "submerged plots are omitted");
    plots[0].submerged = true;
    check(!bid(1, center) && tile.wonder == 0 && !f.gameplay.calls, "without protectable land the income subtotal is cleared");
    f.map.IterateRing(f.map.GetPlot(center), 1, [&](const auto* site) { f.rules.plots.at(site->index).owner = 0; });
    f.rules.plots.at(f.map.GetPlot(11, 8)->index).owner = 1;
    f.roster.grants.culture.AddBuildingCultureBombTrigger(1, false);
    check(bid(1, PlotCoord::Default()) == -128, "ordinary building culture bomb uses city center and two foreign quotes");
    f.roster.manager.player_eras = nullptr;
    f.game.components = nullptr;
    map.terrain_manager = nullptr;
    defs.catalog.game.map_instance = f.game.map_instance = nullptr;
}

void cityIncomeEffects() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    constexpr auto religion = "MODIFIER_SINGLE_CITY_ADJUST_CITY_AMENITIES_FROM_RELIGION";
    constexpr auto governor = "MODIFIER_SINGLE_CITY_ADJUST_AMENITIES_FROM_GOVERNORS";
    constexpr auto people = "MODIFIER_CITY_INCREASE_GREAT_PERSON_POINT_BONUS";
    constexpr auto population = "MODIFIER_CITY_ADJUST_CITIZEN_GOLD_PER_TURN";
    constexpr auto property = "MODIFIER_SINGLE_CITY_ADJUST_PROPERTY";
    constexpr auto pressure = "MODIFIER_SINGLE_CITY_RELIGION_PRESSURE";
    constexpr auto improvements = "MODIFIER_SINGLE_CITY_ADJUST_IMPROVEMENT_TOURISM";
    constexpr auto late = "MODIFIER_SINGLE_CITY_ADJUST_TOURISM_LATE_ERAS";
    constexpr auto features = "MODIFIER_SINGLE_CITY_ADJUST_TOURISM_PER_FEATURE";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION", religion},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS", governor},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER", people},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS", population},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_PROPERTY", property},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_RELIGION_PRESSURE", pressure},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM", improvements},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS", late},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE", features},
    });
    auto& defs = rules.defs;
    auto& scientist = defs.addWeight("PSEUDOYIELD_GPP_SCIENTIST", 1);
    auto& admiral = defs.addWeight("PSEUDOYIELD_GPP_ADMIRAL", 2);
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 3);
    defs.addWeight("PSEUDOYIELD_TOURISM", 1);
    defs.append(GetEraDefinitions(), [](auto& row) { row.SetEraType("ERA_MODERN"); });
    ModifierAnalyzer zen, promoter, educator, tax, shrine, bishop, bridge, film, marae;
    const auto initialize = [&](ModifierAnalyzer& row, const char* id, const char* type, const char* amount) {
        return rules.initialize(row, id, type, amount, "", "", nullptr);
    };
    check(initialize(zen, "ZEN_MEDITATION_AMENITY_MODIFIER", religion, "1") &&
          initialize(promoter, "PROMOTER_ADDITIONAL_CITY_AMENITIES", governor, "4") &&
          initialize(educator, "EDUCATOR_INCREASE_CITY_GREAT_PERSON_POINT_BONUS", people, "100") &&
          initialize(tax, "TAX_COLLECTOR_ADJUST_CITIZEN_GPT", population, "2") &&
          rules.initialize(shrine, "MODIFIER_SHRINE_CITY_HERO_EXTRA_LIFESPAN", property, "10",
                           "CityHeroExtraLifespan", "", "Key") &&
          initialize(bishop, "CARDINAL_BISHOP_PRESSURE", pressure, "100") &&
          initialize(bridge, "GOLDENGATE_IMPROVEMENT_TOURISM", improvements, "100") &&
          initialize(marae, "MARAE_TOURISM_FEATURES", features, "1"), "stock city modifier registration");
    auto studio = std::make_shared<GameEffects::SimpleModifierDefinition>();
    studio->id = "FILMSTUDIO_ENHANCEDLATETOURISM";
    studio->type = GameCore::Utilities::MakeHash(late);
    studio->arguments = {{"Modifier", "100"}, {"MinimumEra", "ERA_MODERN"}};
    check(defs.catalog.global_ai.GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(studio), film), "Film Studio registration");
    const auto& key = dynamic_cast<const AdjustCityPropertyEffect::CityPropertyData&>(*shrine.EffectAnalyzerData);
    const auto& era = dynamic_cast<const AdjustCityTourismInEraEffect::CityTourismData&>(*film.EffectAnalyzerData);
    check(key.m_amount == 10 && key.m_key == GameCore::Utilities::MakeHash("CityHeroExtraLifespan") &&
          era.m_multiplier == 100 && int(era.m_era) == 0 &&
          dynamic_cast<const AdjustCityAmenetiesEffect::CityAmenetiesData&>(*zen.EffectAnalyzerData).m_amount == 1 &&
          dynamic_cast<const AdjustCityAmenetiesGovEffect::CityAmenetiesData&>(*promoter.EffectAnalyzerData).m_amount == 4 &&
          dynamic_cast<const AdjustCityGreatPersonEffect::GreatPersonData&>(*educator.EffectAnalyzerData).m_percentIncrease.raw == 2 &&
          dynamic_cast<const AdjustCityPopulationGoldEffect::PopulationGoldData&>(*tax.EffectAnalyzerData).m_amount == 2 &&
          dynamic_cast<const AdjustCityReligiousPressureEffect::CityReligionData&>(*bishop.EffectAnalyzerData).m_amount.raw == 256 &&
          dynamic_cast<const AdjustCityTourismImprovementsEffect::CityTourismImprovementData&>(*bridge.EffectAnalyzerData).m_amount == 100 &&
          dynamic_cast<const AdjustCityTourismPerFeatureEffect::CityTourismFeatureData&>(*marae.EffectAnalyzerData).m_Amount == 1,
          "city argument data retains both percent scales and the key hash");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.ExpectedBonusValue = 7;
    for (auto* row : {&zen, &promoter, &educator, &tax, &shrine, &bishop, &bridge, &film, &marae}) {
        const auto& effect = *row->EffectAnalyzer;
        check(!effect.InitializeData({{"Amount", "0.5"}, {"Key", "x"}, {"Modifier", "0"}}) &&
              !effect.Analyze(analysis, nullptr, changes), "reject fractional zero and missing data");
        check(effect.Analyze(analysis, row->EffectAnalyzerData, changes) ==
              (row != &zen && row != &promoter && row != &educator) && analysis.ExpectedBonusValue == 7,
              "city callback guards and no-op property analysis");
        check(GameEffectAnalyzer::SupportsBuildingModifier(*row), "city modifier preflight");
    }
    check(!shrine.EffectAnalyzer->InitializeData({{"Amount", "1"}}) &&
          !shrine.EffectAnalyzer->InitializeData({{"Amount", "-2"}, {"Key", ""}}) &&
          !film.EffectAnalyzer->InitializeData({{"Amount", "100"}}), "required key and modifier names");

    Fixture f;
    MinorCityCenter city(f);
    defs.catalog.game.map_instance = f.game.map_instance = &city.map;
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    f.turns.players[0].valid = true;
    analysis.StartTurn = analysis.TimeHorizon = 0;
    const auto score = [&](const ModifierAnalyzer& row, GameEffects::ArgumentList args = {}) {
        std::unique_ptr<GameEffectAnalysis::AnalysisData> direct;
        if (!args.empty()) {
            direct.reset(row.EffectAnalyzer->InitializeData(args));
            check(bool(direct), "direct city data");
        }
        analysis.ExpectedBonusValue = 7;
        check(row.EffectAnalyzer->Analyze(analysis, direct ? direct.get() : row.EffectAnalyzerData, changes),
              row.ModifierId.c_str());
        return analysis.ExpectedBonusValue;
    };
    f.record.growth.amenities.civics = 1;
    auto& cityAI = f.ai();
    city.cityCenter.SetCityID(first);
    GameCore::District::Instance district(city.cityCenter, nullptr);
    analysis.DistrictInstance = &district;
    check(score(zen) == 10 && score(promoter) == 10, "district owner fallback values one amenity");
    check(GameEffectAnalyzer::SupportsDistrictModifier(promoter) &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, promoter, changes) && analysis.ExpectedBonusValue == 3,
          "owner collection visits the district once");
    analysis.Player = &owner;
    check(score(promoter, {{"Amount", "-3"}}) == 10, "signed amount gates a fixed amenity");
    analysis.DistrictInstance = nullptr;
    analysis.City = &f.record;
    check(score(educator) == 7, "no great person classes preserves the bonus");
    defs.append(GetGreatPersonClassDefinitions()).SetPseudoYieldReference(&scientist);
    defs.append(GetGreatPersonClassDefinitions()).SetPseudoYieldReference(&admiral);
    defs.append(GetGreatPersonClassDefinitions());
    cityAI.CacheCityPseudoYield(FixedPoint{128}, GameCore::PseudoYieldTypes{0});
    cityAI.CacheCityPseudoYield(FixedPoint{256}, GameCore::PseudoYieldTypes{1});
    check(score(educator) == 4 && score(educator, {{"Amount", "1"}}) == 0,
          "last valid pseudo-yield overwrites earlier scores even for a Q8 zero increase");
    f.record.city.population = 5;
    check(score(tax) == 12 && score(tax, {{"Amount", "-4"}}) == 12, "zero rate adds population alone");
    analysis.DiscountRate = 0.001f;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 4;
    check(score(tax) == 22 && score(tax, {{"Amount", "-4"}}) == -23,
          "nonzero float rate enters the gold stream before Q8 rate truncation");
    analysis.DiscountRate = 0;
    analysis.StartTurn = analysis.TimeHorizon = 0;
    defs.catalog.processor.players[0].valid = true;
    defs.catalog.game.players[0].id = 0;
    defs.catalog.global_ai.GetReligiousManager().OnPlayerIntroduced(GameCore::PlayerTypes{0});
    f.record.districts.world = &f.cities;
    f.religions.religions.Edit().push_back({.type = 1, .holy_city = {2, 2}});
    f.religions.rules.adjacent_per_turn = 6;
    f.record.faith.SetMajorityReligion(1);
    check(score(bishop) == 7, "no favored religion");
    owner.GetReligiousAI().SetFavoredReligion(GameCore::ReligionTypes{2});
    check(score(bishop) == 7, "different majority religion");
    owner.GetReligiousAI().SetFavoredReligion(GameCore::ReligionTypes{1});
    check(score(bishop) == 13 && score(bishop, {{"Amount", "-50"}}) == 4,
          "signed multiplier on pressure from the favored city");
    f.record.EditCulture().Initialize(f.record);
    Relics::Rules works;
    works.definitions = {{0}, {1}};
    works.buildings = {{{{0, 2}}}};
    Relics::Culture game{f.gameplay, works};
    for (int type : {0, 1}) game.works.emplace_back(type, 0, "", 1);
    Relics::Buildings slots{f.record.identity, f.record.buildings, {{0, {{0, 0}, {0, 1}}}}};
    Tourism::Rules inputs{f.cities};
    inputs.writing = 0;
    inputs.music = 1;
    inputs.works = {{12}, {8, true}};
    inputs.great_works = &game;
    inputs.buildings.resize(1);
    Tourism::City source{f.record, inputs, &slots};
    f.record.yields.emplace(f.rates).great_work_source = &source;
    check(score(bridge) == 107 && score(film) == 27, "flat improvement bonus and full era tourism");
    owner.era = 5;
    check(score(film) == 37 && score(film, {{"Modifier", "-50"}, {"MinimumEra", "UNKNOWN"}}) == -3,
          "era distance magnifies past eras and unknown minimum leaves the factor at one");
    analysis.Player = nullptr;
    check(score(film) == 7 && score(film, {{"Modifier", "50"}}) == 17 && score(bridge) == 7,
          "era-free tourism permits an absent player");
    f.rules.plots.at(f.local.center).feature = 0;
    f.rules.plots.at(f.map.GetPlotIndex(13, 8)).feature = 1;
    check(score(marae) == 10 && score(marae, {{"Amount", "-3"}}) == 6 && !changes.size() && !f.gameplay.calls,
          "count all features including unowned plots, add the amount and preserve map and RNG");
    defs.catalog.game.map_instance = f.game.map_instance = nullptr;
}

void citySecurityEffects() {
    using namespace GameCore::AI;
    constexpr auto airType = "MODIFIER_CITY_ADJUST_AIR_DEFENSE_BONUS";
    constexpr auto attacksType = "MODIFIER_CITY_ADJUST_ATTACKS_PER_TURN";
    constexpr auto combatType = "MODIFIER_CITY_ADJUST_CITY_COMBAT_BONUS";
    constexpr auto borderType = "MODIFIER_SINGLE_CITY_CULTURE_BORDER_EXPANSION";
    constexpr auto siegeType = "MODIFIER_CITY_ADJUST_SIEGE_PROTECTION";
    constexpr auto spyType = "MODIFIER_CITY_ADJUST_SPY_BONUS";
    constexpr auto stealType = "MODIFIER_PLAYER_ADJUST_TARGET_CITY_SPY_YIELD_PERCENT";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS", airType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_ATTACKS_PER_TURN", attacksType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_COMBAT_BONUS", combatType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION", borderType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_SIEGE_PROTECTION", siegeType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_SPY_BONUS", spyType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT", stealType},
    });
    rules.defs.addWeight("PSEUDOYIELD_CITY_BASE", 512);
    ModifierAnalyzer air, attacks, combat, border, siege, spy, steal, informants;
    check(rules.initialize(air, "AIR_DEFENSE_INITIATIVE_ANTI_AIR_BONUS", airType, "25", "", "", nullptr) &&
          rules.initialize(attacks, "CITY_DEFENDER_ADJUST_ATTACKS_PER_TURN", attacksType, "1", "", "", nullptr) &&
          rules.initialize(combat, "GARRISON_COMMANDER_ADJUST_CITY_COMBAT_BONUS", combatType, "5", "", "", nullptr) &&
          rules.initialize(border, "LAND_ACQUISITION_FASTER_PLOT_ANNEXING", borderType, "20", "", "", nullptr) &&
          rules.initialize(siege, "DEFENSE_LOGISTICS_SIEGE_PROTECTION", siegeType, "0", "true", "", "Protected") &&
          !rules.initialize(informants, "LOCAL_INFORMANTS_SPY_DEFENSE_BONUS", spyType, "3", "", "", nullptr) &&
          rules.initialize(spy, "SPY", spyType, "0", "1", "", "Protected") &&
          rules.initialize(steal, "STEAL", stealType, "0", "25", "", "Percent"),
          "stock Local Informants supplies Amount but the registered spy callback reads Protected");
    check(!dynamic_cast<const AdjustCityAirDefenseEffect::AirDefenseData&>(*air.EffectAnalyzerData).m_amount.raw &&
          dynamic_cast<const AdjustCityAttacksEffect::CityAttacksData&>(*attacks.EffectAnalyzerData).m_amount == 1 &&
          dynamic_cast<const AdjustCityCombatBonusEffect::CityCombatData&>(*combat.EffectAnalyzerData).m_amount == 5 &&
          dynamic_cast<const AdjustCityBorderEffect::CultureYieldData&>(*border.EffectAnalyzerData).m_percentIncrease.raw == 51 &&
          dynamic_cast<const AdjustCitySiegeProtectionEffect::CitySiegeData&>(*siege.EffectAnalyzerData).m_protect &&
          dynamic_cast<const AdjustCitySpyDefenseEffect::CitySpyData&>(*spy.EffectAnalyzerData).m_amount.raw == 2 &&
          dynamic_cast<const AdjustCitySpyYieldEffect::SpyYieldData&>(*steal.EffectAnalyzerData).m_yield == GameCore::YieldTypes{-1},
          "registered data preserves integer division, Q8 percentages, protection flags and missing yield");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.ExpectedBonusValue = 7;
    for (auto* row : {&air, &attacks, &combat, &border, &siege, &spy, &steal}) {
        const auto& effect = *row->EffectAnalyzer;
        check(!effect.InitializeData({}) && !effect.Analyze(analysis, nullptr, changes),
              "missing arguments and missing analysis data");
        check(effect.Analyze(analysis, row->EffectAnalyzerData, changes) ==
                  (row == &siege || row == &spy || row == &steal) && analysis.ExpectedBonusValue == 7,
              "callback-specific player guard");
        if (row != &steal) check(GameEffectAnalyzer::SupportsBuildingModifier(*row), "city modifier preflight");
    }
    check(!air.EffectAnalyzer->InitializeData({{"Amount", "0.5"}}) &&
          !attacks.EffectAnalyzer->InitializeData({{"Amount", "0"}}) &&
          !combat.EffectAnalyzer->InitializeData({{"Amount", "0"}}) &&
          !border.EffectAnalyzer->InitializeData({{"Amount", "0"}}) &&
          !siege.EffectAnalyzer->InitializeData({{"Protected", "0"}}) &&
          !spy.EffectAnalyzer->InitializeData({{"Amount", "2"}}) &&
          !steal.EffectAnalyzer->InitializeData({{"Percent", "0"}, {"YieldType", "YIELD_GOLD"}}),
          "zero whole amounts, false flags and mismatched keys");
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    Targets targets;
    owner.external_targets = &targets;
    auto& knowledge = targets.EditKnowledgeBase();
    analysis.Player = &owner;
    const auto score = [&](const ModifierAnalyzer& row) {
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, row, changes), row.ModifierId.c_str());
        return analysis.ExpectedBonusValue;
    };
    const auto direct = [&](const ModifierAnalyzer& row, const GameEffects::ArgumentList& args) {
        std::unique_ptr<GameEffectAnalysis::AnalysisData> data(row.EffectAnalyzer->InitializeData(args));
        analysis.ExpectedBonusValue = 7;
        check(data && row.EffectAnalyzer->Analyze(analysis, data.get(), changes), "direct city security callback");
        return analysis.ExpectedBonusValue - 7;
    };
    check(!score(steal) && direct(steal, {{"Percent", "25"}, {"YieldType", "YIELD_GOLD"}}) == 12 &&
          direct(steal, {{"Percent", "-1"}, {"YieldType", "YIELD_CULTURE"}}) == -2 &&
          !direct(steal, {{"Percent", "25"}, {"YieldType", "UNKNOWN"}}),
          "spy percent quantizes before scaling, missing and unknown yields normalize to zero");
    check(!score(air) && !score(attacks) && !score(combat) && !score(siege) && !score(spy) && !score(border),
          "no city gives no city bonus");
    analysis.City = &f.record;
    check(!score(air) && !score(attacks) && !score(combat) && !score(siege) && !score(spy),
          "no observed city gives no defensive value");
    f.record.yields.emplace(f.rates);
    f.record.yields->locked = true;
    f.record.yields->cache = {0, 0, 0, 0, 9 * 256 + 128, 0};
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 5;
    check(score(border) == 3 && direct(border, {{"Amount", "50"}}) == 9 &&
          direct(border, {{"Amount", "-50"}}) == -10,
          "border values half the fractional culture change across four turns");
    analysis.StartTurn = 5;
    check(!score(border), "equal border income endpoints cancel");
    GameCore::Player::CulturalIdentity identity;
    identity.id = 0;
    f.world.pressure.alive = {&identity, 1};
    auto& known = knowledge.m_knownCities.emplace_back();
    known.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{0}, first);
    known.m_location = center;
    known.m_expectedYield.resize(6);
    known.m_hasBuildings.resize(3);
    known.m_buildingsInProgress.resize(3);
    check(f.defs.CityValue(known, &owner, f.building_defs, f.world.pressure).raw == 512 * 256,
          "observed base value without yields or loyalty pressure");
    auto& build = f.ai();
    check(score(air) == 4 && direct(air, {{"Amount", "-250"}}) == 4 && score(attacks) == 4 &&
          score(siege) == 4 && !score(spy), "fixed one percent share and sub-Q8 spy coefficient");
    check(!score(combat) && direct(combat, {{"Amount", "-29"}}) == -8 &&
          direct(combat, {{"Amount", "31"}}) == 12, "combat amount uses signed integer division");
    Movement::Relations wars{2, {-1}};
    knowledge.relations = &wars;
    f.game.map_instance = &city.map;
    f.game.turn_state(1).valid = f.game.turn_state(1).alive = true;
    f.game.players[1].id = 1;
    auto& enemy = knowledge.m_knownCities.emplace_back();
    enemy.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{1}, first);
    enemy.m_location = {center.x + 5, center.y};
    check(score(attacks) == 4, "nearby peaceful city ignored");
    wars.war_types[0] = 0;
    check(score(attacks) == 60 && direct(attacks, {{"Amount", "-3"}}) == 60,
          "distance five multiplies by fifteen irrespective of nonzero amount");
    auto& closer = knowledge.m_knownCities.emplace_back();
    closer.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{1}, first + 1);
    closer.m_location = {center.x + 2, center.y};
    check(score(attacks) == 72, "nearest wartime city wins");
    build.setThreatState(Control::ControlPriority{0}, false);
    check(score(attacks) == 80 && score(siege) == 102 && score(air) == 4 && !f.gameplay.calls,
          "threat replaces distance and siege uses an independently quantized twenty percent");
    owner.external_targets = nullptr;
    f.game.map_instance = nullptr;
}

void cityOwnerEffects() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    constexpr auto defense = "MODIFIER_PLAYER_CITIES_ADJUST_INNER_DEFENSE";
    constexpr auto favor = "MODIFIER_PLAYER_ADJUST_EXTRA_FAVOR_PER_TURN";
    constexpr auto domain = "MODIFIER_CITY_ADJUST_UNIT_DOMAIN_PRODUCTION";
    constexpr auto cost = "MODIFIER_SINGLE_CITY_ADJUST_ALL_UNITS_PURCHASE_COST";
    constexpr auto tokens = "MODIFIER_PLAYER_GRANT_INFLUENCE_TOKEN";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_INNER_DEFENSE", defense},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN", favor},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION", domain},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST", cost},
        {"COLLECTION_OWNER", "EFFECT_GRANT_INFLUENCE_TOKEN", tokens},
    });
    rules.defs.addWeight("PSEUDOYIELD_DIPLOMATIC_FAVOR", 1.5f);
    rules.defs.addWeight("PSEUDOYIELD_INFLUENCE", 0.5f);
    ModifierAnalyzer palace, pagoda, ministry, cothon, naval, acropolis, zero;
    ValueManager::ModList purchases;
    auto& suguba = purchases.emplace_back();
    check(rules.initialize(palace, "PALACE_ADJUST_GARRISON_STRENGTH", defense, "3", "", "", nullptr) &&
          rules.initialize(pagoda, "PAGODA_ADJUST_FAVOR", favor, "1", "", "", nullptr) &&
          rules.initialize(ministry, "GOVCITYSTATES_ADJUST_FAVOR", favor, "3", "", "", nullptr) &&
          rules.initialize(cothon, "COTHON_NAVAL_UNIT_PRODUCTION", domain, "50", "DOMAIN_SEA", "", "Domain") &&
          rules.initialize(naval, "UNIT_DOMAIN", domain, "-1", "DOMAIN_SEA", "", "UnitDomain") &&
          rules.initialize(suguba, "SUGUBA_CHEAPER_UNIT_PURCHASE", cost, "20", "1", "", "IncludeCivilian") &&
          rules.initialize(acropolis, "CIVIC_AWARD_ONE_INFLUENCE_TOKEN", tokens, "1", "", "", nullptr) &&
          rules.initialize(zero, "ZERO_FAVOR", favor, "0.5", "", "", nullptr),
          "stock owner rows initialize through shared effect registrations");
    for (const auto* row : {&palace, &pagoda, &ministry})
        check(GameEffectAnalyzer::SupportsBuildingModifier(*row) &&
              !GameEffectAnalyzer::SupportsDistrictModifier(*row), "owner building preflight");
    for (const auto* row : {&cothon, &suguba, &acropolis})
        check(GameEffectAnalyzer::SupportsDistrictModifier(*row) &&
              !GameEffectAnalyzer::SupportsBuildingModifier(*row), "owner district preflight");

    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 5;
    analysis.ExpectedBonusValue = 7;
    const auto apply = [&](const ModifierAnalyzer& row) {
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    for (const auto* row : {&palace, &cothon, &suguba, &acropolis}) {
        check(!row->EffectAnalyzer->InitializeData({{"Amount", "0.5"}}) &&
              !row->EffectAnalyzer->Analyze(analysis, nullptr, changes), "whole amount and analysis data required");
    }
    check(!pagoda.EffectAnalyzer->Analyze(analysis, nullptr, changes) && apply(palace) && apply(pagoda) &&
          apply(suguba) && !apply(cothon) && analysis.ExpectedBonusValue == 7 &&
          apply(acropolis) && analysis.ExpectedBonusValue == 22,
          "domain needs a city, influence alone scores without a player at the fallback threshold");

    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    auto& units = f.roster.grants;
    GameCore::Player::Influence influence;
    influence.points_threshold = 42;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, influence, stock};
    analysis.Player = &owner;
    analysis.City = &f.record;
    check(ValueManager::ModifierValue(analysis, purchases, changes).raw == invalid_value,
          "missing treasury inputs invalidate the modifier forecast");
    f.roster.manager.upkeep = &upkeep;
    const auto score = [&](const ModifierAnalyzer& row) {
        check(GameEffectAnalyzer::AnalyzeModifier(analysis, row, changes), row.ModifierId.c_str());
        return analysis.ExpectedBonusValue;
    };
    check(score(pagoda) == 6 && score(ministry) == 18 && !score(zero) && score(acropolis) == 21,
          "minor values recurring favor and a one-time token at the live threshold");
    analysis.TimeHorizon = 1;
    check(!score(pagoda) && score(acropolis) == 21, "favor streams cancel at equal endpoints");
    f.record.yields.emplace(f.rates);
    auto& rates = *f.record.yields;
    rates.locked = true;
    rates.cache = {0, 5 * 256, 0, 0, 0, 0};
    check(!score(cothon) && score(naval) == -3,
          "stock Domain misses UnitDomain and a signed odd production score shifts down");
    rates.cache[1] = 5 * 256 + 128;
    auto& priorities = city.strategy.GetYieldPriorityBoosts();
    priorities.resize(6);
    priorities[1].raw = 128;
    analysis.TimeHorizon = 5;
    check(score(naval) == -17, "full fractional city production is weighted before discount and halving");
    units.treasury.SetGoldBalance(7 * 256);
    upkeep.gold.beliefs_q8 = 3 * 256;
    check(ValueManager::ModifierValue(analysis, purchases, changes).raw == 47 * 256,
          "quarter balance and four turns of quarter income use whole Amount");
    analysis.TimeHorizon = 1;
    check(score(suguba) == 25, "combine fractional principal and one payment before conversion");

    rules.defs.append(GetBuildingDefinitions()).SetOuterDefenseHitPoints(100);
    f.record.buildings.entries[0].location = f.local.center;
    GameCore::District::Combat combat{200};
    city.cityCenter.defenses = &combat;
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, units.movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Movement::Occupants{}; };
    CityRangeAttack::DistrictStrength strength{f.grants, placement};
    f.ai().manager().district_strength = &strength;
    units.max_melee = 10;
    units.max_ranged = 17;
    check(!score(palace), "positive ranged attack with zero defense");
    units.max_melee = 11;
    check(score(palace) == 3, "live positive attack and defense grant the flat Palace amount");
    combat.outer_damage = 100;
    check(!score(palace) && !changes.size() && !f.gameplay.calls,
          "destroyed walls suppress defense valuation without map or gameplay RNG changes");
    PlayerBuildingProduction production;
    f.buildings.player = &production;
    production.urban_defenses = 200;
    check(score(palace) == 3, "player urban defenses supersede the lost wall hit points");
    production.urban_defenses = 0;
    check(!score(palace), "removing urban defenses returns to the damaged building total");
}

void cityYieldModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    constexpr auto ownerType = "MODIFIER_SINGLE_CITY_ADJUST_CITY_YIELD_MODIFIER";
    constexpr auto citiesType = "MODIFIER_PLAYER_CITIES_ADJUST_CITY_YIELD_MODIFIER";
    constexpr auto districtType = "MODIFIER_CITY_ADJUST_CITY_YIELD_PER_DISTRICT";
    constexpr auto populationType = "MODIFIER_SINGLE_CITY_ADJUST_CITY_YIELD_PER_POPULATION";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_YIELD_MODIFIER", ownerType},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_YIELD_MODIFIER", citiesType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT", districtType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_YIELD_PER_POPULATION", populationType},
    });
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    f.record.city.population = 3;
    f.record.yields.emplace(f.rates);
    auto& rates = *f.record.yields;
    rates.effects[1].change = 5;
    auto& priorities = city.strategy.GetYieldPriorityBoosts();
    priorities.resize(6);
    priorities[1].raw = priorities[4].raw = priorities[5].raw = 128;

    auto& buildingRow = rules.defs.append(GetBuildingDefinitions());
    buildingRow.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    f.building_defs[0].rules.prerequisite_district = 0;
    f.building_defs[0].rules.type_hash = buildingRow.GetBuildingTypeHash();
    PlayerBuildingProduction buildings;
    buildings.build_buildings = {0};
    f.buildings.player = &buildings;
    auto& modifiers = rules.defs.catalog.global_ai.m_buildingModifiers;
    auto& list = modifiers.emplace_back();
    check(rules.initialize(list.emplace_back(), "RUHRVALLEY_ADDPRODUCTIONYIELD", ownerType, "20", "YIELD_PRODUCTION"),
          "city yield percentage initializes through the registry");
    GameModifierAnalysis analysis;
    analysis.City = &f.record;
    analysis.Player = &owner;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    analysis.ExpectedBonusValue = 7;
    AiMapChanges changes;
    const auto& percent = list[0];
    const auto apply = [&](const ModifierAnalyzer& row) {
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    // 6.25 production floors to 6. The 20% Q8 amount is 307, then 460 with player weighting.
    check(rates.GetYield(1) == 1600 && apply(percent) && analysis.ExpectedBonusValue == 24 &&
          ValueManager::Value(GameCore::BuildingTypes{0}, {}, 2, 12, owner, f.record,
                              PlotCoord::Default(), changes).raw == 17 * 256,
          "building valuation uses whole production, player strategy and timed income");
    analysis.Yield = GameCore::YieldTypes{0};
    check(!apply(percent) && analysis.ExpectedBonusValue == 24, "percentage rejects a mismatched yield");
    analysis.Yield = GameCore::YieldTypes{1};
    rates.effects[1].change = 120;
    check(apply(percent) && analysis.ExpectedBonusValue == 324, "city percentage caps at 100 before weighting");
    rates.effects[1].change = 5;
    analysis.Yield = GameCore::YieldTypes{-1};
    ValueManager::ModList penalties;
    check(rules.initialize(penalties.emplace_back(), "MINOR_CIV_PRODUCTION_PENALTY", citiesType,
                           "-50", "YIELD_PRODUCTION") &&
          ValueManager::ModifierValue(analysis, penalties, changes).raw == -45 * 256 &&
          analysis.City == &f.record && analysis.ExpectedBonusValue == 324,
          "player cities apply the signed penalty once and ignore empty padded visits");

    ModifierAnalyzer districts, population, zero, missing;
    check(rules.initialize(districts, "CARDINAL_BISHOP_FAITH_DISTRICT", districtType, "2", "YIELD_FAITH") &&
          rules.initialize(population, "CONNOISSEUR_CULTURE_CITIZEN", populationType, "1", "YIELD_CULTURE") &&
          !rules.initialize(zero, "FRACTION", populationType, "0.6", "YIELD_PRODUCTION") &&
          !rules.initialize(missing, "MISSING", districtType, "1", "YIELD_UNKNOWN") &&
          !apply(zero) && !apply(missing), "yield data needs a nonzero whole amount and valid definition");
    f.zones[0].internal = true;
    f.zones[1].requires_population = true;
    py::DistrictState complete{1, true, true}, unfinished{1, false};
    DistrictWork campus{complete, 1}, harbor{unfinished, 2};
    f.zoning.districts.insert(f.zoning.districts.end(), {&campus, &harbor});
    analysis.City = nullptr;
    check(!apply(percent) && apply(districts) && apply(population) && analysis.ExpectedBonusValue == 324,
          "only the percentage requires an actual city");
    analysis.City = &f.record;
    analysis.ExpectedBonusValue = 0;
    analysis.Yield = GameCore::YieldTypes{0};
    check(apply(districts) && analysis.ExpectedBonusValue == 1 &&
          apply(population) && analysis.ExpectedBonusValue == 4,
          "zero rate adds unscaled counts including complete pillaged population districts");
    analysis.DiscountRate = 2;
    check(apply(districts) && analysis.ExpectedBonusValue == 22 &&
          apply(population) && analysis.ExpectedBonusValue == 49,
          "discounted counts ignore player priorities and the explicit yield filter");
    analysis.TimeHorizon = 2;
    check(apply(population) && analysis.ExpectedBonusValue == 49 && !changes.size() && !f.gameplay.calls,
          "equal stream endpoints cancel without map changes or gameplay rolls");
}

void districtYieldModifiers() {
    using namespace GameCore::AI;
    using GameCore::Utilities::MakeHash;
    constexpr auto baseType = "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE";
    constexpr auto percentType = "MODIFIER_CITY_DISTRICTS_ADJUST_YIELD_MODIFIER";
    constexpr auto changeType = "MODIFIER_TEST_CITY_DISTRICTS_ADJUST_YIELD_CHANGE";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", baseType},
        {"COLLECTION_CITY_DISTRICTS", "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER", percentType},
        {"COLLECTION_CITY_DISTRICTS", "EFFECT_ADJUST_DISTRICT_YIELD_CHANGE", changeType},
    });
    rules.defs.append(GameCore::Definitions::GetDistrictDefinitions(), [](auto& district) {
        district.SetDistrictType("DISTRICT_HARBOR");
    });
    auto& system = rules.effects->GetRequirementSystem();
    auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_HARBOR", MakeHash("REQUIREMENT_DISTRICT_TYPE_MATCHES"));
    leaf->arguments.emplace_back("DistrictType", "DISTRICT_HARBOR");
    system.AddRequirementDefinition(leaf);
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"REQUIRES_HARBOR"}, "DISTRICT_IS_HARBOR", MakeHash("REQUIREMENTSET_TEST_ALL")));
    Fixture f;
    MinorCityCenter city(f);
    auto& map = city.map;
    rules.defs.catalog.game.map_instance = &map;
    const auto* site = f.map.GetPlot(13, 8);
    DistrictConstruction::Placed harbor{f.rules, *site, 0};
    harbor.work.SetLocation(f.map, 13, 8);
    harbor.work.SetType(1);
    harbor.state.complete = true;
    harbor.yields.ChangeYieldChange(2, 3);
    harbor.yields.ChangeBaseYieldChange(2, 2);
    f.zoning.districts.push_back(&harbor.work);
    f.defs.districts.push_back({});
    GameCore::District::Instance centerInstance(city.cityCenter, nullptr);
    city.cityCenter.native = &centerInstance;

    ValueManager::ModList base, percent;
    ModifierAnalyzer change;
    check(rules.initialize(base.emplace_back(), "MBANZA_GOLD", baseType, "4", "YIELD_GOLD") &&
          rules.initialize(percent.emplace_back(), "HARBORMASTER_BONUS_HARBOR_ADJACENCY", percentType,
                           "100", "YIELD_GOLD", "DISTRICT_IS_HARBOR") &&
          rules.initialize(change, "CITY_DISTRICT_GOLD", changeType, "4", "YIELD_GOLD"),
          "district base, percentage and flat effects resolve through the registry");
    GameModifierAnalysis analysis;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    analysis.Player = &f.game.players[0];
    AiMapChanges changes;
    const auto& collection = *percent[0].CollectionAnalyzer;
    analysis.CollectionIndex.FoundItem = true;
    analysis.CollectionIndex.IteratorIndex = 9;
    analysis.CollectionIndex.IteratorIndex2 = 5;
    collection.Reset(analysis);
    check(!analysis.CollectionIndex.FoundItem && !analysis.CollectionIndex.IteratorIndex &&
          analysis.CollectionIndex.IteratorIndex2 == 5 && !collection.GetNext(analysis),
          "district cursor reset preserves unrelated indices and rejects a missing city");
    analysis.City = &f.record;
    check(collection.GetNext(analysis) && analysis.DistrictInstance == &centerInstance &&
          analysis.Plot == map.BorrowPlot(f.local.center) && collection.GetNext(analysis) &&
          analysis.DistrictInstance == &harbor.instance && analysis.Plot == map.BorrowPlot(site->index) &&
          !collection.GetNext(analysis) && analysis.CollectionIndex.IteratorIndex == 2,
          "city districts publish live instances and stable plot views in city order");
    analysis.TimeHorizon = 2;
    check(ValueManager::ModifierValue(analysis, base, changes).raw == 2 * 256 &&
          change.EffectAnalyzer->Analyze(analysis, change.EffectAnalyzerData, changes) && !analysis.ExpectedBonusValue,
          "district base uses timed income, ordinary change subtracts equal endpoints");
    collection.ClearCollection(analysis);
    check(!analysis.DistrictInstance && !analysis.Plot && analysis.City == &f.record &&
          !ValueManager::ModifierValue(analysis, base, changes).raw, "district base needs a subject or placement");
    analysis.Plot = map.BorrowPlot(site->index);
    analysis.TimeHorizon = 12;
    check(ValueManager::ModifierValue(analysis, base, changes).raw == 2 * 256 &&
          base[0].EffectAnalyzer->Analyze(analysis, base[0].EffectAnalyzerData, changes) &&
          analysis.Yield == GameCore::YieldTypes{2} && analysis.ExpectedBonusValue == 4,
          "plot-only base yields defer normalization to the modifier consumer");
    analysis.Yield = GameCore::YieldTypes{-1};
    check(ValueManager::ModifierValue(analysis, percent, changes).raw == 25 * 256 &&
          GameEffectAnalyzer::AnalyzeModifier(analysis, change, changes) && analysis.ExpectedBonusValue == 40 &&
          !analysis.Plot && !analysis.DistrictInstance,
          "Harbormaster uses full district yield, flat changes visit both districts");
    harbor.state.pillaged = true;
    check(!ValueManager::ModifierValue(analysis, percent, changes).raw && !changes.size() && !f.gameplay.calls,
          "district percentage reads live pillage state without gameplay rolls");
    city.cityCenter.native = nullptr;
    collection.Reset(analysis);
    check(collection.GetNext(analysis) && analysis.DistrictInstance == &harbor.instance &&
          analysis.CollectionIndex.IteratorIndex == 2, "skip missing instance and advance to next live slot");
    collection.ClearCollection(analysis);
    rules.defs.catalog.game.map_instance = nullptr;
}

void defensiveImprovementBids() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    using GameCore::ImprovementTypes;
    UnitDefinitions defs;
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 1);
    struct Fort : GameCore::Definition::Improvement {
        void set(unsigned key, int value) {
            if (!m_pkProperties) m_pkProperties = std::make_unique<GameCore::Definition::PropertyMap>(nullptr);
            m_pkProperties->SetVariant(key, value);
        }
    };
    auto row = std::make_unique<Fort>();
    auto& fort = *row;
    fort.SetCollectionIndex(0);
    fort.SetImprovementType("IMPROVEMENT_FORT");
    fort.SetDefenseModifier(4);
    fort.SetGrantFortification(2);
    const_cast<GameCore::Definition::ImprovementCollection&>(GetImprovementDefinitions()).push_back(std::move(row));
    defs.catalog.global_ai.m_improvementModifiers.emplace_back();
    Fixture f;
    MinorCityCenter center(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    owner.roster = &f.roster;
    Wonders::World land{center.builder};
    Harvest::World harvest{center.builder, center.visibility};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    const GameCore::Map::Plot::Instance plot{terrain, *f.map.GetPlot(13, 8)};
    auto& tile = f.rules.plots.at(plot.plot.index);
    tile.owner = 0;
    tile.city_id = first;
    GameCore::Game::DiplomaticRelations live{4};
    GameCore::Player::Diplomacy participant;
    participant.player = 0;
    live.players[0] = &participant;
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, live, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    participant.alive_majors = {1, 2, 3};
    f.game.lists.majors = {1, 2, 3};
    AiMapChanges changes;
    changes.emplace_back().PlotIndex = plot.plot.index;
    const auto bid = [&] { return ValueManager::Value(ImprovementTypes{0}, {}, 2, 12, &plot, f.record, changes); };
    check(bid() == FixedPoint{20}, "peace grants one defense and no fortification");
    for (int id : {1, 2, 3}) live.war_types[live.index(0, id)] = 0;
    check(bid() == FixedPoint{60}, "three major wars add three defense and cap fortification at two");
    // The two properties are absent from stock XP2. Exercise their nested gates separately.
    fort.set(0x8634aa0f, 3);
    check(bid() == FixedPoint{60}, "second property alone cannot require a war score");
    Targets targets;
    owner.external_targets = &targets;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.m_warKnowledge.resize(64);
    auto& score = knowledge.EditWarKnowledge(GameCore::PlayerTypes{63});
    fort.set(0x7d27db83, 2);
    score.CaptureUnit(GameCore::UnitTypes{0}, FixedPoint{-0.5f});
    check(bid() == FixedPoint{85}, "negative barbarian war score scales both positive properties");
    score.CaptureUnit(GameCore::UnitTypes{0}, FixedPoint{1});
    check(bid() == FixedPoint{45}, "positive barbarian war score scales only the second property");
    fort.SetYieldFromAppealReference(GetYieldDefinitions().At(2));
    fort.SetYieldFromAppealPercent(33);
    tile.appeal = -3;
    check(bid().raw == 45 * 256 - 10 * 126, "appeal percentage truncates to Q8 before signed multiplication");
    fort.SetYieldFromAppealReference(nullptr);
    f.map.IterateRing(&plot.plot, 1, [&](const auto* p) { f.rules.plots.at(p->index).owner = 0; });
    auto& neighbor = f.rules.plots.at(f.map.GetPlotIndex(14, 8));
    neighbor.owner = 1;
    f.roster.grants.culture.AddImprovementCultureBombTrigger(0, false);
    check(bid().raw == 45 * 256 - 128 && neighbor.owner == 1 && changes.size() == 1 && !f.gameplay.calls,
          "culture bomb applies a single pair of signed foreign quotes after the stream");
    owner.external_targets = nullptr;
    f.game.player_lifecycle.diplomacy = nullptr;
}

void adjacentImprovementBids() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    using GameCore::ImprovementTypes;
    using GameCore::Utilities::MakeHash;
    constexpr auto single = "MODIFIER_SINGLE_PLOT_ADJUST_PLOT_YIELDS";
    constexpr auto museum = "MODIFIER_SINGLE_CITY_ADJUST_YIELD_FOR_TERRAIN_CLASS_CITIES_IMPROVEMENT";
    YieldModifierRules rules({
        {"COLLECTION_SINGLE_PLOT_YIELDS", "EFFECT_ADJUST_PLOT_YIELD", single},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT", museum},
    });
    auto& defs = rules.defs;
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 1);
    defs.addWeight("PSEUDOYIELD_TOURISM", 2);
    for (auto name : {"DISTRICT_HOLY_SITE", "DISTRICT_AQUEDUCT"})
        defs.append(GetDistrictDefinitions(), [&](auto& row) { row.SetDistrictType(name); });
    GameCore::Definition::Improvement_ValidBuildUnit valid;
    valid.SetUnitReference(&defs.append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_BUILDER"); }));
    valid.SetIsConsumesCharge(true);
    GameCore::Definition::Improvement_YieldChange food, production;
    food.SetYieldReference(GetYieldDefinitions().At(0));
    food.SetYieldChange(1);
    production.SetYieldReference(GetYieldDefinitions().At(1));
    production.SetYieldChange(1);
    GameCore::Definition::Improvement_Tourism tourism;
    tourism.SetTourismSource("TOURISMSOURCE_CULTURE");
    tourism.SetScalingFactor(100);
    auto& global = defs.catalog.global_ai;
    auto& improvements = global.m_improvementModifiers;
    improvements.reserve(6);
    Fixture f;
    MinorCityCenter city(f);
    for (auto name : {"IMPROVEMENT_FARM", "IMPROVEMENT_PASTURE", "IMPROVEMENT_STEPWELL",
                      "IMPROVEMENT_TERRACE_FARM", "IMPROVEMENT_SPHINX", "IMPROVEMENT_OPEN_AIR_MUSEUM"}) {
        auto& row = defs.append(GetImprovementDefinitions(), [&](auto& def) { def.SetImprovementType(name); });
        const auto index = row.GetCollectionIndex();
        if (index < 4) {
            row.SetHousing(index < 2 ? 1 : 2);
            row.SetTilesRequired(2);
            row.m_YieldChanges.push_back(index == 1 ? &production : &food);
            if (index < 2) row.m_ValidBuildUnits.push_back(&valid);
        } else {
            row.m_TourismCollection.push_back(&tourism);
        }
        improvements.emplace_back();
        f.defs.improvements.push_back({MakeHash(name)});
    }
    auto& system = rules.effects->GetRequirementSystem();
    const auto bind = [&](int index, const char* id, const char* subject, const char* requirement,
                          const char* key, const char* arg, bool inverse, const char* amount, const char* yield) {
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(requirement));
        if (key) leaf->arguments.emplace_back(key, arg);
        leaf->inverse = inverse;
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{id}, subject, MakeHash("REQUIREMENTSET_TEST_ALL")));
        check(rules.initialize(improvements[index].emplace_back(), id, single, amount, yield, subject),
              "stock single-plot adjacency registration");
    };
    improvements[2].reserve(2);
    bind(2, "STEPWELL_FARMADJACENCY_FOOD", "PLOT_ADJACENT_TO_FARM_REQUIREMENTS",
         "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES", "ImprovementType", "IMPROVEMENT_FARM", false, "1", "YIELD_FOOD");
    bind(2, "STEPWELL_HOLYSITEADJACENCY_FAITH", "PLOT_ADJACENT_TO_HOLYSITE_REQUIREMENTS",
         "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES", "DistrictType", "DISTRICT_HOLY_SITE", false, "1", "YIELD_FAITH");
    bind(3, "TERRACE_FARM_PRODUCTION_FRESH_WATER_NO_AQUEDUCT", "PLOT_IS_ADJACENT_TO_FRESH_WATER_NOT_AQUEDUCT",
         "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES", "DistrictType", "DISTRICT_AQUEDUCT", true, "1", "YIELD_PRODUCTION");
    bind(4, "SPHINX_WONDERADJACENCY_FAITH", "PLOT_ADJACENT_TO_WONDER_REQUIREMENTS",
         "REQUIREMENT_PLOT_ADJACENT_TO_WONDER", nullptr, nullptr, false, "2", "YIELD_FAITH");

    auto& owner = f.game.players[0];
    owner.roster = &f.roster;
    PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    init::UnitManager manager{f.roster.grants, f.training, promotions};
    f.roster.grants.unit_manager = &manager;
    f.cities.players[0].Reserve(1);
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    auto& map = city.map;
    auto& terrain = map.GetTerrainBuilder();
    defs.catalog.game.map_instance = f.game.map_instance = &map;
    f.cities.terrain_builder = &terrain;
    const auto* site = map.BorrowPlot(f.map.GetPlotIndex(13, 8));
    auto& tile = f.rules.plots.at(site->plot.index);
    tile.owner = 0;
    tile.city_id = first;
    const int neighbor = f.map.GetAdjacentPlot(site->plot.location, 0)->index;
    auto& live = f.rules.plots.at(neighbor);
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    PlotAdjacentToDistrictRequirement district;
    PlotAdjacentToImprovementRequirement improvement;
    PlotAdjacentToWonderRequirement wonder;
    using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
    const Data holy(district.InitializeData({{"DistrictType", "DISTRICT_HOLY_SITE"}, {"MinRange", "0"}}, {}));
    const Data farm(improvement.InitializeData({{"ImprovementType", "IMPROVEMENT_FARM"}}, {}));
    const Data unknown(district.InitializeData({{"DistrictType", "UNKNOWN"}}, {}));
    check(holy && farm && unknown && !district.InitializeData({}, {}) && !improvement.InitializeData({}, {}) &&
          !improvement.InitializeData({{"ImprovementType", "UNKNOWN"}}, {}) && !wonder.InitializeData({}, {}) &&
          !district.MeetsRequirement(analysis, holy.get(), changes) &&
          !improvement.MeetsRequirement(analysis, farm.get(), changes) &&
          !wonder.MeetsRequirement(analysis, nullptr, changes), "adjacency argument and missing plot gates");
    const Data holyCopy(district.clone(holy.get())), farmCopy(improvement.clone(farm.get()));
    analysis.Plot = site;
    auto matches = [&] {
        return district.MeetsRequirement(analysis, holyCopy.get(), changes) &&
               improvement.MeetsRequirement(analysis, farmCopy.get(), changes) &&
               wonder.MeetsRequirement(analysis, nullptr, changes);
    };
    check(holyCopy != holy && farmCopy != farm && !district.MeetsRequirement(analysis, unknown.get(), changes) &&
          !district.MeetsRequirement(analysis, nullptr, changes) &&
          !improvement.MeetsRequirement(analysis, nullptr, changes), "independent copies and unknown district");
    changes.emplace_back().PlotIndex = neighbor;
    auto& proposal = changes.emplace_back();
    proposal.PlotIndex = neighbor;
    proposal.AddedWonder = GameCore::BuildingTypes{0};
    proposal.AddedImprovement = ImprovementTypes{0};
    proposal.AddedDistrict = GameCore::DistrictTypes{1};
    const auto gross = [&](int type) {
        return ValueManager::Value(ImprovementTypes{type}, {}, 2, 12, site, f.record, changes);
    };
    const auto housing = [&](int amount) {
        return ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, amount, 2, 12) / FixedPoint{2};
    };
    const auto basic = FixedPoint{20} + housing(1);
    const auto unique = FixedPoint{20} + housing(2);
    check(housing(1).raw > 0 && gross(0) == basic && gross(1) == basic &&
          gross(2) == unique && gross(3) == unique + FixedPoint{5} && gross(4) == FixedPoint{10},
          "Farm and Pasture use half the housing benefit, duplicate proposals ignored");
    changes[0].PlotIndex = site->plot.index;
    check(matches() && gross(2) == unique + FixedPoint{10} && gross(4) == FixedPoint{20},
          "first neighbor proposal activates both Stepwell yields and Sphinx faith");
    proposal.AddedDistrict = GameCore::DistrictTypes{2};
    proposal.AddedImprovement = ImprovementTypes{1};
    proposal.AddedWonder = GameCore::BuildingTypes{-1};
    py::DistrictState existing{1, false, true};
    live.district = &existing;
    live.improvement = 0;
    live.pillaged = true;
    live.wonder = 0;
    check(matches() && gross(3) == unique && gross(2) == unique + FixedPoint{10},
          "live types remain visible alongside differing proposals, including pillaged and unfinished rows");
    live.district = nullptr;
    live.improvement = -1;
    live.pillaged = false;
    live.wonder = -1;
    changes.clear();

    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->type = MakeHash(museum);
    definition->id = "OPEN_AIR_MUSEUM_CULTURE_FOR_TERRAIN_CLASS_CITIES";
    definition->arguments = {{"Amount", "2"}, {"YieldType", "YIELD_CULTURE"}, {"ImprovementType", "IMPROVEMENT_OPEN_AIR_MUSEUM"}};
    auto& mod = improvements[5].emplace_back();
    check(global.GetEffectAnalyzer().InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(definition), mod),
          "museum terrain class effect initialization");
    const auto& effect = *mod.EffectAnalyzer;
    check(!effect.InitializeData({{"Amount", "2"}, {"YieldType", "YIELD_CULTURE"}}) &&
          !effect.Analyze(analysis, nullptr, changes) && effect.Analyze(analysis, mod.EffectAnalyzerData, changes) &&
          !analysis.ExpectedBonusValue, "museum needs data and tolerates a missing player");
    f.rules.cities.push_back(f.local);
    f.defs.terrain_class_count = 3;
    f.defs.terrains[0].classes = {0, 1, 1};
    analysis.Player = &owner;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    analysis.DiscountRate = 2;
    const auto discounted = ValueManager::DiscountIncomeStream(FixedPoint{4}, FixedPoint{2}, 12) -
                            ValueManager::DiscountIncomeStream(FixedPoint{4}, FixedPoint{2}, 2);
    check(effect.Analyze(analysis, mod.EffectAnalyzerData, changes) &&
          analysis.ExpectedBonusValue == discounted.AsInt(), "terrain classes counted once before discounting");
    tile.improvement = 5;
    f.defs.improvements[5].changes = {{4, 2}};
    f.record.EditCulture().ChangeImprovementTourismModifier(50);
    check(gross(5) == FixedPoint{42}, "zero rate adds raw terrain count, ancient tourism receives half weight");
    owner.era = 6;
    check(gross(5) == FixedPoint{72}, "tourism era weight caps at one");

    tile.improvement = 2;
    const auto net = [&] { return ValueManager::NetValue(ImprovementTypes{0}, {}, 2, 12, site, f.record); };
    const auto replacement = net();
    check(replacement.raw != invalid_value && replacement == basic - unique -
          ValueManager::DiscountFixedAmount(FixedPoint{10}, {}, 2), "city-state replacement subtracts acquired Stepwell");
    tile.improvement = -1;
    live.improvement = 2;
    const auto neighborBid = net();
    live.improvement = -1;
    check(neighborBid == net() + FixedPoint{5} && !f.gameplay.calls,
          "new Farm adds adjacent Stepwell food without mutating the map or drawing RNG");
    defs.catalog.game.map_instance = f.game.map_instance = nullptr;
    f.cities.terrain_builder = nullptr;
}

void powerPlotValuation() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    constexpr auto power = "MODIFIER_SINGLE_CITY_ADJUST_FREE_POWER";
    constexpr auto yield = "MODIFIER_CITY_PLOT_YIELDS_ADJUST_PLOT_YIELD";
    constexpr auto amenity = "MODIFIER_PLAYER_DISTRICT_ADJUST_DISTRICT_AMENITY";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_FREE_POWER", power},
        {"COLLECTION_CITY_PLOT_YIELDS", "EFFECT_ADJUST_PLOT_YIELD", yield},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_AMENITY", amenity},
    });
    auto& defs = rules.defs;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 1);
    defs.addWeight("PSEUDOYIELD_DISTRICT", 2);
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 1.5f);
    defs.append(GetEraDefinitions()).SetChronologyIndex(0);
    defs.append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_COAST"); });
    defs.append(GetFeatureDefinitions(), [](auto& row) { row.SetFeatureType("FEATURE_GEOTHERMAL_FISSURE"); });
    auto& aqueductRow = defs.append(GetDistrictDefinitions(), [](auto& row) {
        row.SetDistrictType("DISTRICT_AQUEDUCT");
        row.SetIsAqueduct(true);
        row.SetMilitaryDomain("NO_DOMAIN");
    });
    for (const auto* name : {"BUILDING_HYDROELECTRIC_DAM", "BUILDING_SHIPYARD", "BUILDING_AQUARIUM"})
        defs.append(GetBuildingDefinitions(), [&](auto& row) { row.SetBuildingType(name); });
    auto& system = rules.effects->GetRequirementSystem();
    const auto leaf = [&](const char* id, const char* type, const char* key = nullptr, const char* value = nullptr,
                          bool inverse = false) {
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(type));
        if (key) row->arguments.emplace_back(key, value);
        row->inverse = inverse;
        system.AddRequirementDefinition(row);
    };
    const auto all = [&](const char* name, std::vector<std::string> ids) {
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::move(ids), name, MakeHash("REQUIREMENTSET_TEST_ALL")));
    };
    constexpr auto governor = "CITY_HAS_GOVERNOR_PROMOTION_MERCHANT_RENEWABLE_ENERGY";
    leaf("MERCHANT", "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE",
         "GovernorPromotionType", "GOVERNOR_PROMOTION_MERCHANT_RENEWABLE_ENERGY");
    all(governor, {"MERCHANT"});
    leaf("COAST", "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES", "TerrainType", "TERRAIN_COAST");
    leaf("EMPTY", "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT", nullptr, nullptr, true);
    leaf("VISIBLE", "REQUIREMENT_PLOT_RESOURCE_VISIBLE");
    all("PLOT_HAS_UNIMPROVED_COAST_REQUIREMENTS", {"COAST", "EMPTY"});
    all("STAVE_CHURCH_SEA_RESOURCE_REQUIREMENTS", {"COAST", "VISIBLE"});
    leaf("FISSURE", "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES", "FeatureType", "FEATURE_GEOTHERMAL_FISSURE");
    leaf("AQUEDUCT", "REQUIREMENT_DISTRICT_TYPE_MATCHES", "DistrictType", "DISTRICT_AQUEDUCT");
    all("DISTRICT_IS_AQUEDUCT_ADJACENT_TO_GEOTHERMAL", {"FISSURE", "AQUEDUCT"});

    Fixture f;
    for (const auto& row : GetBuildingDefinitions())
        f.building_defs[row->GetCollectionIndex()].rules.type_hash = row->GetBuildingTypeHash();
    MinorCityCenter city(f);
    f.defs.districts.push_back({301});
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    auto& owner = f.game.players[0];
    auto& map = city.map;
    auto& terrain = map.GetTerrainBuilder();
    defs.catalog.game.map_instance = f.game.map_instance = &map;
    f.cities.terrain_builder = &terrain;
    const auto* site = map.BorrowPlot(f.map.GetPlotIndex(13, 8));
    auto& tile = f.rules.plots.at(site->plot.index);
    tile.owner = 0;
    tile.city_id = first;
    tile.terrain = 0;
    f.rules.plots.at(f.local.center).terrain = 1;

    auto& global = defs.catalog.global_ai;
    auto& improvements = global.m_improvementModifiers;
    auto& buildings = global.m_buildingModifiers;
    auto& districts = global.m_districtModifiers;
    AiMapChanges changes;
    changes.emplace_back().PlotIndex = f.local.center;
    const auto building = [&](int i) {
        return ValueManager::Value(GameCore::BuildingTypes(i), {}, 2, 12, owner, f.record, PlotCoord::Default(), changes).raw;
    };
    buildings.reserve(3);
    auto& dam = buildings.emplace_back();
    dam.reserve(2);
    check(rules.initialize(dam.emplace_back(), "HYDROELECTRIC_DAM_FREE_POWER", power, "6",
                           "FREE_POWER_SOURCE_WATER", "", "SourceType") &&
          rules.initialize(dam.emplace_back(), "MERCHANT_RENEWABLE_ENERGY_HYDROELECTRIC_DAM_FREE_POWER",
                           power, "2", "FREE_POWER_SOURCE_WATER", governor, "SourceType") &&
          building(0) == invalid_value, "missing scientist weight invalidates power bids");
    defs.addWeight("PSEUDOYIELD_GPP_SCIENTIST", 1.5f);
    check(building(0) == 120 * 256, "XP2 AI skips the unregistered governor promotion leaf on the dam bonus");
    ModifierAnalyzer zero;
    GameModifierAnalysis analysis;
    analysis.ExpectedBonusValue = 7;
    const auto* effect = dam[0].EffectAnalyzer;
    check(!rules.initialize(zero, "ZERO", power, "0.5", "", "", nullptr) &&
          !effect->Analyze(analysis, nullptr, changes) && !effect->Analyze(analysis, dam[0].EffectAnalyzerData, changes),
          "free power needs a whole amount and a player");
    analysis.Player = &owner;
    check(effect->Analyze(analysis, dam[0].EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 7,
          "player without city leaves power score unchanged");
    analysis.City = &f.record;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    check(effect->Analyze(analysis, dam[0].EffectAnalyzerData, changes) && analysis.ExpectedBonusValue == 97,
          "free power accumulates the discounted value");
    struct Renewable { const char* type; const char* modifier; const char* source; int power; };
    const Renewable rows[]{
        {"IMPROVEMENT_SOLAR_FARM", "SOLAR_FARM_GENERATE_POWER", "FREE_POWER_SOURCE_SOLAR", 2},
        {"IMPROVEMENT_WIND_FARM", "WIND_FARM_GENERATE_POWER", "FREE_POWER_SOURCE_WIND", 2},
        {"IMPROVEMENT_GEOTHERMAL_PLANT", "GEOTHERMAL_GENERATE_POWER", "FREE_POWER_SOURCE_GEOTHERMAL", 4},
        {"IMPROVEMENT_OFFSHORE_WIND_FARM", "OFFSHORE_WIND_FARM_GENERATE_POWER", "FREE_POWER_SOURCE_WIND", 2},
    };
    improvements.reserve(4);
    for (const auto& row : rows) {
        const auto type = GameCore::ImprovementTypes(defs.append(GetImprovementDefinitions(),
            [&](auto& def) { def.SetImprovementType(row.type); }).GetCollectionIndex());
        auto& list = improvements.emplace_back();
        list.reserve(2);
        const auto bonus = std::string("MERCHANT_RENEWABLE_ENERGY_") + row.modifier;
        check(rules.initialize(list.emplace_back(), row.modifier, power, std::to_string(row.power).c_str(),
                               row.source, "", "SourceType") &&
              rules.initialize(list.emplace_back(), bonus.c_str(), power, "2", row.source, governor, "SourceType") &&
              ValueManager::Value(type, {}, 2, 12, site, f.record, changes).raw == (10 + (row.power + 2) * 15) * 256,
              "both renewable modifier links reach the live improvement bid");
    }

    check(rules.initialize(buildings.emplace_back().emplace_back(), "SHIPYARD_UNIMPROVED_COAST_PRODUCTION",
                           yield, "1", "YIELD_PRODUCTION", "PLOT_HAS_UNIMPROVED_COAST_REQUIREMENTS") &&
          rules.initialize(buildings.emplace_back().emplace_back(), "AQUARIUM_SEARESOURCE_SCIENCE",
                           yield, "1", "YIELD_SCIENCE", "STAVE_CHURCH_SEA_RESOURCE_REQUIREMENTS"),
          "stock coast yield analyzers");
    PlotHasImprovement improved;
    PlotResourceVisibleRequirement visible;
    check(!improved.InitializeData({}, {}) && !visible.InitializeData({}, {}) &&
          !improved.MeetsRequirement(analysis, nullptr, changes) && !visible.MeetsRequirement(analysis, nullptr, changes),
          "stateless requirements need a plot");
    analysis.Plot = site;
    check(building(1) == 5 * 256 && building(2) == 5 * 256, "empty coast and nonzero revealed sentinel");
    city.visibility.SetRevealedResourceType(0, site->plot.index, 0);
    changes.emplace_back().PlotIndex = site->plot.index;
    auto& planned = changes.emplace_back();
    planned.PlotIndex = site->plot.index;
    planned.AddedImprovement = GameCore::ImprovementTypes{0};
    check(!building(2) && building(1) == 5 * 256, "resource zero fails, first matching proposal wins");
    changes[1].AddedImprovement = GameCore::ImprovementTypes{1};
    city.visibility.SetRevealedResourceType(0, site->plot.index, 1);
    check(!building(1) && building(2) == 5 * 256, "planned improvement and positive revealed resource");
    changes[1].AddedImprovement = GameCore::ImprovementTypes{-1};
    tile.improvement = 0;
    tile.pillaged = true;
    check(!building(1), "first proposal falls back to the live pillaged improvement");
    tile.improvement = -1;
    tile.pillaged = false;

    districts.emplace_back();
    auto& aqueduct = districts.emplace_back();
    check(rules.initialize(aqueduct.emplace_back(), "AQUEDUCT_ADDAMENITIES", amenity,
                           "1", "", "DISTRICT_IS_AQUEDUCT_ADJACENT_TO_GEOTHERMAL", nullptr),
          "aqueduct combines district and feature conditions");
    PlotAdjacentToFeatureRequirement adjacent;
    using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
    Data data(adjacent.InitializeData({{"FeatureType", "FEATURE_GEOTHERMAL_FISSURE"}}, {}));
    check(data && !adjacent.InitializeData({}, {}) && !adjacent.InitializeData({{"FeatureType", "MISSING"}}, {}),
          "adjacent feature requires an exact catalog name");
    const Data copy(adjacent.clone(data.get()));
    data.reset();
    analysis.District = GameCore::DistrictTypes{1};
    tile.feature = 0;
    check(!adjacent.MeetsRequirement(analysis, copy.get(), changes) &&
          !ValueManager::ModifierValue(analysis, aqueduct, changes).raw, "center feature is outside the first ring");
    tile.feature = -1;
    f.rules.plots.at(f.local.center).feature = 0;
    check(adjacent.MeetsRequirement(analysis, copy.get(), changes) &&
          ValueManager::ModifierValue(analysis, aqueduct, changes).raw == 15 * 256,
          "adjacent fissure grants a local amenity to an explicit aqueduct subject");
    const auto housing = ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, 2, 2, 12);
    check(housing.raw && ValueManager::Value(analysis.District, {}, 2, 12, site, f.record, changes).raw ==
          20 * 256 + housing.raw && changes.size() == 3 && !f.gameplay.calls && f.queue.IsEmpty(),
          "XP2 district bid includes aqueduct housing but passes no plot to the owner requirement");
    GameCore::Definition::AppealHousingChange band;
    band.SetMinimumValue(3);
    band.SetAppealChange(-2);
    aqueductRow.m_AppealHousingChangeReference.push_back(&band);
    tile.appeal = 3;
    // The positive-housing gate precedes the appeal adjustment. Even a zero
    // adjustment result runs the food boundary forecast, including its final loss.
    const auto adjusted = ValueManager::HousingModifierValue(ai, f.record.GetGrowth(), {}, 1, 0, 2, 12);
    check(adjusted.raw == -9 * 256 &&
          ValueManager::Value(analysis.District, {}, 2, 12, site, f.record, changes).raw == 20 * 256 + adjusted.raw,
          "inclusive appeal threshold adjusts housing before the food forecast");
    PlotAdjacentToCoastRequirement byCoast;
    PlotAdjacentToLakeRequirement byLake;
    PlotAdjacentToRiverRequirement byRiver;
    PlotIsHillsRequirement hills;
    PlotIsCoastRequirement coast;
    GameModifierAnalysis subject;
    for (const GameRequirementAnalysis* test : std::array<const GameRequirementAnalysis*, 5>{
             &byCoast, &byLake, &byRiver, &hills, &coast})
        check(!test->InitializeData({}, {}) && !test->MeetsRequirement(subject, nullptr, changes),
              "stateless plot tests reject missing subjects");
    subject.Plot = site;
    f.defs.terrains[0].hills = true;
    f.defs.terrains[1].water = true;
    f.defs.terrains[1].shallow_water = true;
    f.cities.plots.at(f.local.center).landmass = 27;
    f.cities.landmass_sizes[27] = 1;
    const auto meets = [&](const GameRequirementAnalysis& test) {
        return test.MeetsRequirement(subject, nullptr, changes);
    };
    check(meets(hills) && !meets(coast) && meets(byCoast) && meets(byLake),
          "adjacent shallow lake satisfies both water requirements");
    f.cities.landmass_sizes[27] = 20;
    check(!meets(byLake) && meets(byCoast), "large water body is coast only");
    subject.Plot = map.BorrowPlot(f.local.center);
    check(meets(coast) && !meets(hills) && !meets(byCoast), "center excluded from coast ring");
    terrain.edges[f.local.center].river_count = 1;
    subject.City = &f.record;
    subject.Plot = site;
    check(!meets(byRiver), "explicit plot precedes city river");
    subject.Plot = nullptr;
    check(meets(byRiver), "city river fallback");
    DistrictConstruction::Placed district{f.rules, site->plot, 0};
    district.work.SetLocation(f.map, 13, 8);
    subject.DistrictInstance = &district.instance;
    check(!meets(byRiver), "district precedes city");
    terrain.edges[site->plot.index].river_count = 1;
    check(meets(byRiver), "live district river");
    defs.catalog.game.map_instance = f.game.map_instance = nullptr;
    f.cities.terrain_builder = nullptr;
}

void resourceAndBorderRequirements() {
    using namespace GameCore::AI;
    using GameCore::Utilities::MakeHash;
    using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
    using Tags = GameCore::Tag::Repository;
    constexpr auto type = "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE";
    YieldModifierRules rules({{"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", type}});
    auto& resource = rules.defs.append(GameCore::Definitions::GetResourceDefinitions());
    resource.SetResourceType("RESOURCE_RICE");
    resource.SetResourceClassType("RESOURCECLASS_BONUS");
    rules.defs.catalog.context.m_pkTags = std::make_unique<Tags>(Tags{
        {"RESOURCE_RICE"}, {"CLASS_FOOD"}, {{resource.GetTypeHash(), 0}}, {{0, 0}}});
    Fixture f;
    MinorCityCenter city(f);
    rules.defs.catalog.game.map_instance = f.game.map_instance = &city.map;
    f.defs.resources = {{resource.GetTypeHash(), 500, "RESOURCECLASS_BONUS"}};
    f.defs.conditions.push_back(py::Condition{resource.GetTypeHash(), true});
    f.plot_player.unlocked = {true};
    const auto* site = city.map.BorrowPlot(f.map.GetPlotIndex(13, 8));
    auto& tile = f.rules.plots.at(site->plot.index);
    tile.owner = 0;
    tile.resource = 0;
    auto& player = f.game.players[0];
    GameModifierAnalysis analysis;
    analysis.Player = &player;
    analysis.Plot = site;
    AiMapChanges changes;
    auto& system = rules.effects->GetRequirementSystem();
    const auto exercise = [&](GameRequirementAnalysis& test, const char* name,
                              GameEffects::ArgumentList args, auto toggle) {
        GameEffects::Arguments values;
        for (const auto& arg : args) values[arg.name] = arg.value;
        Data data(test.InitializeData(values, args));
        check(data && !test.MeetsRequirement(analysis, nullptr, changes), "typed data required");
        Data copy(test.clone(data.get()));
        check(copy && copy != data, "independent requirement clone");
        data.reset();
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(name, MakeHash(name));
        leaf->arguments = args;
        system.AddRequirementDefinition(leaf);
        const auto set = std::string(name) + "_SET";
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{name}, set, MakeHash("REQUIREMENTSET_TEST_ALL")));
        ValueManager::ModList rows;
        check(rules.initialize(rows.emplace_back(), name, type, "4", "YIELD_GOLD", set.c_str()), name);
        for (bool match : {true, false, true}) {
            toggle(match);
            check(test.MeetsRequirement(analysis, copy.get(), changes) == match, name);
            check(ValueManager::ModifierValue(analysis, rows, changes).raw == (match ? 512 : 0), name);
        }
    };

    PlotHasDistrict district;
    AiMapChanges proposals;
    proposals.emplace_back().PlotIndex = site->plot.index + 1;
    proposals.emplace_back().PlotIndex = site->plot.index;
    auto& later = proposals.emplace_back();
    later.PlotIndex = site->plot.index;
    later.AddedDistrict = GameCore::DistrictTypes{1};
    check(!district.MeetsRequirement(analysis, nullptr, proposals), "only first matching proposal counts");
    proposals[1].AddedDistrict = GameCore::DistrictTypes{1};
    check(district.MeetsRequirement(analysis, nullptr, proposals), "proposal for the selected plot");

    PlotResourceClassRequirement byClass;
    PlotImprovedResourceClassRequirement improved;
    PlotAdjacentToResourceRequirement adjacent;
    PlotResourceTagRequirement byTag;
    const GameEffects::ArgumentList bonus{{"ResourceClassType", "RESOURCECLASS_BONUS"}};
    check(!byClass.InitializeData({}, bonus) && !improved.InitializeData({}, bonus) &&
          !adjacent.InitializeData({}, bonus) && !byTag.InitializeData({}, {}), "legacy keys are required");
    exercise(byClass, "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES", bonus,
             [&](bool match) { tile.resource = match ? 0 : -1; });
    exercise(byTag, "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES", {{"Tag", "CLASS_FOOD"}},
             [&](bool match) { tile.resource = match ? 0 : -1; });
    Data wrongTag(byTag.InitializeData({{"Tag", "CLASS_OTHER"}}, {}));
    Data wrongClass(byClass.InitializeData({{"ResourceClassType", "resourceclass_bonus"}}, {}));
    check(!byTag.MeetsRequirement(analysis, wrongTag.get(), changes) &&
          !byClass.MeetsRequirement(analysis, wrongClass.get(), changes), "tag and exact class mismatch");
    tile.improvement = -1;
    exercise(improved, "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES", bonus,
             [&](bool match) { f.plot_player.unlocked[0] = match; });
    f.plot_player.unlocked[0] = false;
    Data raw(byClass.InitializeData({{"ResourceClassType", "RESOURCECLASS_BONUS"}}, {}));
    Data visible(improved.InitializeData({{"ResourceClassType", "RESOURCECLASS_BONUS"}}, {}));
    analysis.Player = nullptr;
    check(byClass.MeetsRequirement(analysis, raw.get(), changes) &&
          !improved.MeetsRequirement(analysis, visible.get(), changes), "only improved class needs a player");
    analysis.Player = &player;
    exercise(adjacent, "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES", bonus,
             [&](bool match) { tile.resource = match ? 0 : -1; });
    Data neighbors(adjacent.InitializeData({{"ResourceClassType", "RESOURCECLASS_BONUS"}}, {}));
    tile.resource = -1;
    f.rules.plots.at(f.map.GetPlotIndex(14, 8)).resource = 0;
    check(adjacent.MeetsRequirement(analysis, neighbors.get(), changes), "hidden neighbor matches");
    f.rules.plots.at(f.map.GetPlotIndex(14, 8)).resource = -1;
    f.rules.plots.at(f.map.GetPlotIndex(15, 8)).resource = 0;
    check(!adjacent.MeetsRequirement(analysis, neighbors.get(), changes), "second ring excluded");
    f.rules.plots.at(f.map.GetPlotIndex(15, 8)).resource = -1;
    // Odd-row offset neighbors differ from raw HEXVec_i translations.
    analysis.Plot = city.map.BorrowPlot(f.map.GetPlotIndex(13, 9));
    f.rules.plots.at(f.map.GetPlotIndex(12, 10)).resource = 0;
    check(adjacent.MeetsRequirement(analysis, neighbors.get(), changes), "raw translated X,Y on odd rows");
    analysis.Plot = site;

    PlotAppealBetween appeal;
    exercise(appeal, "REQUIREMENT_PLOT_IS_APPEAL_BETWEEN", {{"MinimumAppeal", "2"}, {"MaximumAppeal", "4"}},
             [&](bool match) { tile.SetAppeal(match ? 2 : 5); });
    Data bounds(appeal.InitializeData({}, {{"MinimumAppeal", "2"}, {"MaximumAppeal", "4"}}));
    tile.SetAppeal(4);
    check(appeal.MeetsRequirement(analysis, bounds.get(), changes), "inclusive upper appeal limit");
    tile.SetAppeal(1);
    check(!appeal.MeetsRequirement(analysis, bounds.get(), changes), "ordered minimum overrides default");
    Data defaults(appeal.InitializeData({{"MinimumAppeal", "1000"}}, {}));
    for (int value : {-11, -10, 100, 101}) {
        tile.SetAppeal(value);
        check(appeal.MeetsRequirement(analysis, defaults.get(), changes) == (value == -10 || value == 100),
              "inclusive default appeal bounds from ordered arguments");
    }
    analysis.Plot = nullptr;
    check(!appeal.MeetsRequirement(analysis, defaults.get(), changes) &&
          !adjacent.MeetsRequirement(analysis, neighbors.get(), changes), "missing plot");

    NearCultureBorderRequirement border;
    Targets targets;
    player.external_targets = &targets;
    auto& army = targets.EditKnowledgeBase().m_playerArmies.at(1).m_armySize;
    army.resize(2);
    auto& firstUnit = army[0].emplace_back();
    firstUnit.Location = site->plot.GetLocation();
    firstUnit.TurnsSinceObservation = 0;
    auto& secondUnit = army[1].emplace_back();
    secondUnit.Location = GameCore::PlotCoord::FromXY(15, 8);
    Data center(border.InitializeData({{"AllowedDistance", "0"}, {"NumUnits", "1"}}, {}));
    check(!border.InitializeData({{"AllowedDistance", "1"}}, {}) &&
          !border.InitializeData({{"NumUnits", "1"}}, {}) &&
          !border.MeetsRequirement(analysis, center.get(), changes), "both arguments and opponent required");
    analysis.Opponent = GameCore::PlayerTypes{1};
    secondUnit.TurnsSinceObservation = 3;
    check(border.MeetsRequirement(analysis, center.get(), changes), "radius zero includes observed plot");
    analysis.Plot = site; // The subject effect scores a placement, even though the border check needs no plot.
    exercise(border, "REQUIREMENT_NEAR_CULTURE_BORDER", {{"AllowedDistance", "2"}, {"NumUnits", "2"}},
             [&](bool match) { secondUnit.TurnsSinceObservation = match ? 2 : 3; });
    secondUnit.Location = GameCore::PlotCoord::FromXY(16, 8);
    Data range(border.InitializeData({{"AllowedDistance", "2"}, {"NumUnits", "2"}}, {}));
    check(!border.MeetsRequirement(analysis, range.get(), changes), "count units once even near multiple owned tiles");
    analysis.Player = nullptr;
    check(!border.MeetsRequirement(analysis, center.get(), changes) && changes.empty() && !f.gameplay.calls,
          "missing player and no proposal or gameplay RNG mutation");
    player.external_targets = nullptr;
    rules.defs.catalog.game.map_instance = f.game.map_instance = nullptr;
}

void settledRequirements() {
    using namespace GameCore::AI;
    using GameCore::PlayerTypes;
    using GameCore::ReligionTypes;
    using GameCore::Utilities::MakeHash;
    constexpr auto type = "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE";
    YieldModifierRules rules({{"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", type}});
    Fixture f;
    MinorCityCenter city(f);
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    owner.roster = &f.roster;
    f.game.turn_state(0).valid = true;
    auto& global = rules.defs.catalog.game;
    global.map_instance = &city.map;
    for (int id : {0, 1}) {
        global.turn_state(id).valid = true;
        global.players[id].game = &global;
        global.players[id].id = id;
    }
    global.players[0].roster = &f.roster;
    global.players[0].city_order = owner.city_order;

    GameModifierAnalysis analysis;
    analysis.Plot = city.map.BorrowPlot(f.map.GetPlotIndex(13, 8));
    AiMapChanges changes;
    auto& system = rules.effects->GetRequirementSystem();
    const auto exercise = [&](const GameRequirementAnalysis& test, const char* name, auto cases) {
        check(!test.InitializeData({}, {}) && !test.clone(nullptr), name);
        system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(name, MakeHash(name)));
        const auto set = std::string(name) + "_SET";
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{name}, set, MakeHash("REQUIREMENTSET_TEST_ALL")));
        ModifierAnalyzer row;
        check(!rules.initialize(row, name, type, "0", "YIELD_GOLD", set.c_str()) && !row.EffectAnalyzerData,
              "zero effect rejected independently of stateless requirement");
        check(rules.initialize(row, name, type, "4", "YIELD_GOLD", set.c_str()) &&
              row.SubjectRequirementHash == MakeHash(set.c_str()), name);
        cases([&](bool expected) {
            analysis.ExpectedBonusValue = 17;
            analysis.ExpectedTurnsToMeet = 3;
            check(test.MeetsRequirement(analysis, nullptr, changes) == expected &&
                  analysis.ExpectedBonusValue == 17 && analysis.ExpectedTurnsToMeet == 3, name);
            check(GameEffectAnalyzer::AnalyzeModifier(analysis, row, changes) &&
                  analysis.ExpectedBonusValue == (expected ? 4 : 0) && !analysis.ExpectedTurnsToMeet, name);
        });
    };
    exercise(AlwaysMetRequirement{}, "REQUIREMENT_ALWAYS_MET", [](auto expect) { expect(true); });
    exercise(NeverMetRequirement{}, "REQUIREMENT_NEVER_MET", [](auto expect) { expect(false); });
    exercise(CityHasReligionRequirement{}, "REQUIREMENT_CITY_FOLLOWS_RELIGION", [&](auto expect) {
        expect(false);
        analysis.City = &f.record;
        expect(true);
        analysis.Religion = ReligionTypes{2};
        expect(false);
        f.record.faith.SetMajorityReligion(2);
        expect(true);
    });
    exercise(CityHasPantheonRequirement{}, "REQUIREMENT_CITY_FOLLOWS_PANTHEON", [&](auto expect) {
        expect(false);
        analysis.Player = &global.players[1];
        expect(false);
        analysis.Player = &owner;
        expect(true);
    });
    analysis.Player = nullptr;
    exercise(CityIsOwnerCapitalContinentRequirement{}, "REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT", [&](auto expect) {
        f.cities.players[0].SetHomeContinent(4);
        auto& tile = f.rules.plots.at(f.local.center);
        tile.continent = 3;
        expect(true);
        f.record.identity.capital = true;
        expect(false);
        tile.continent = 4;
        expect(true);
        analysis.City = nullptr;
        expect(false);
    });
    exercise(OpponentIsBarbarianRequirement{}, "REQUIREMENT_OPPONENT_IS_BARBARIAN", [&](auto expect) {
        expect(true);
        analysis.Opponent = PlayerTypes{1};
        rules.defs.catalog.config.slots[1].level = init::major;
        expect(false);
        rules.defs.catalog.config.slots[1].level = init::barbarian;
        expect(true);
    });
    exercise(PlayerHasPantheonRequirement{}, "REQUIREMENT_PLAYER_HAS_PANTHEON", [&](auto expect) {
        expect(false);
        analysis.Player = &owner;
        expect(false);
        analysis.Opponent = PlayerTypes{0};
        expect(true);
    });
    exercise(PlayerIsMinorCivRequirement{}, "REQUIREMENT_PLAYER_IS_MINOR", [&](auto expect) {
        expect(true);
        for (auto level : {init::major, init::barbarian, init::free_cities}) {
            f.config.slots[0].level = level;
            expect(level == init::free_cities);
        }
        f.config.slots[0].level = Religion::minor_level;
    });

    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    Components::Context context;
    Components::Game registry{context, {}};
    registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    registry.eras_index = 0;
    registry.AddComponent(std::make_unique<GameCore::Game::Religion>(f.map, f), "GameReligion");
    registry.religion_index = 1;
    rules.defs.active.components = f.game.components = &registry;
    exercise(PlayerInGoldenAgeRequirement{}, "REQUIREMENT_PLAYER_HAS_GOLDEN_AGE", [&](auto expect) {
        auto& eras = *GameCore::Game::Eras::Edit(registry);
        eras.golden.assign(1, false);
        expect(false);
        eras.golden.at(0) = true;
        expect(true);
    });
    exercise(PlayerIsReligionFounderRequirement{}, "REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER", [&](auto expect) {
        analysis.Player = nullptr;
        analysis.Religion = ReligionTypes{-1};
        expect(true);
        analysis.Religion = ReligionTypes{2};
        expect(false);
        analysis.Player = &owner;
        auto& rows = GameCore::Game::Religion::Edit(registry)->religions.Edit();
        rows.push_back({.type = 2, .founder = 1});
        expect(false);
        rows.push_back({.type = 3, .founder = 0});
        expect(false);
        analysis.Religion = ReligionTypes{3};
        expect(true);
    });

    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy participants[2];
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Context deals;
    Diplomacy::WarContext wars{deals};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    const auto bilateral = [&](const GameRequirementAnalysis& test, const char* name, auto change) {
        exercise(test, name, [&](auto expect) {
            analysis.Opponent = PlayerTypes{-1};
            expect(false);
            analysis.Opponent = PlayerTypes{1};
            expect(false);
            change(true);
            expect(true);
            analysis.Player = nullptr;
            expect(false);
            analysis.Player = &owner;
            change(false);
            expect(false);
        });
    };
    bilateral(DeclaredFriendRequirement{}, "REQUIREMENT_DECLARED_FRIEND",
              [&](bool value) { relations.SetHasDeclaredFriendship(0, 1, value, 1); });
    bilateral(HadFriendlyMeetingRequirement{}, "REQUIREMENT_HAD_FRIENDLY_MEETING",
              [&](bool value) { participants[0].SetHadFriendlyMeeting(1, value); });
    bilateral(HasDelegationRequirement{}, "REQUIREMENT_DELEGATION",
              [&](bool value) { participants[0].delegation[1] = value; });
    bilateral(HasDenouncedRequirement{}, "REQUIREMENT_DENOUNCED",
              [&](bool value) { participants[0].denounced_turn[1] = value ? 0 : -1; });
    check(changes.empty() && !f.gameplay.calls, "requirements preserve map proposals and gameplay RNG");
    f.game.player_lifecycle.diplomacy = nullptr;
    rules.defs.active.components = f.game.components = nullptr;
    global.map_instance = nullptr;
    global.players[0].roster = nullptr;
}

void plotYieldRequirements() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    constexpr auto type = "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE";
    YieldModifierRules rules({{"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", type}});
    rules.defs.append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_COAST"); });
    rules.defs.append(GetFeatureDefinitions(), [](auto& row) { row.SetFeatureType("FEATURE_FOREST"); });
    rules.defs.append(GetImprovementDefinitions(), [](auto& row) { row.SetImprovementType("IMPROVEMENT_FARM"); });
    rules.defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_HARBOR"); });
    rules.defs.append(GetResourceDefinitions(), [](auto& row) { row.SetResourceType("RESOURCE_RICE"); });
    Fixture f;
    MinorCityCenter city(f);
    auto& map = city.map;
    const auto* site = map.BorrowPlot(f.map.GetPlotIndex(13, 8));
    auto& tile = f.rules.plots.at(site->plot.index);
    py::DistrictState harbor{1, true};
    PlotTerrainMatchRequirement ground;
    PlotFeatureRequirement feature;
    PlotImprovementTypeRequirement improvement;
    PlotDistrictTypeRequirement district;
    PlotResourceTypeRequirement resource;
    auto& system = rules.effects->GetRequirementSystem();
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    auto& proposed = changes.emplace_back();
    proposed.PlotIndex = site->plot.index;
    proposed.AddedDistrict = GameCore::DistrictTypes{1};
    proposed.AddedImprovement = GameCore::ImprovementTypes{0};
    const auto exercise = [&](GameRequirementAnalysis& test, const char* requirement, const char* key,
                              const char* value, bool retainUnknown, auto setMatch) {
        using Data = std::unique_ptr<const GameRequirementAnalysis::AnalysisData>;
        analysis.Plot = nullptr;
        const Data data(test.InitializeData({{key, value}}, {}));
        const Data unknown(test.InitializeData({{key, "UNKNOWN"}}, {}));
        const Data absent(test.InitializeData({}, {}));
        check(data && bool(unknown) == retainUnknown && !absent &&
              !test.MeetsRequirement(analysis, data.get(), changes), "plot argument and missing plot handling");
        const Data copy(test.clone(data.get()));
        check(copy && copy != data, "plot requirement clone owns separate typed data");
        const auto hash = MakeHash(requirement);
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(key, hash);
        leaf->arguments.emplace_back(key, value);
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::vector<std::string>{key}, requirement, MakeHash("REQUIREMENTSET_TEST_ALL")));
        ValueManager::ModList rows;
        check(rules.initialize(rows.emplace_back(), "PLOT_GOLD", type, "4", "YIELD_GOLD", requirement),
              "register plot requirement on a placement modifier");
        analysis.Plot = site;
        setMatch(true);
        check(test.MeetsRequirement(analysis, copy.get(), changes) &&
              !test.MeetsRequirement(analysis, unknown.get(), changes) &&
              !test.MeetsRequirement(analysis, nullptr, changes) &&
              ValueManager::ModifierValue(analysis, rows, changes).raw == 2 * 256,
              "matching plot unlocks the normalized placement bonus");
        setMatch(false);
        check(!test.MeetsRequirement(analysis, data.get(), changes) &&
              !ValueManager::ModifierValue(analysis, rows, changes).raw,
              "live plot mismatch rejects the bonus despite a proposed map change");
    };
    exercise(ground, "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES", "TerrainType", "TERRAIN_COAST", true,
             [&](bool match) { tile.terrain = match ? 0 : 1; });
    const std::unique_ptr<const GameRequirementAnalysis::AnalysisData> unresolved(
        ground.InitializeData({{"TerrainType", "TERRAIN_UNKNOWN"}}, {}));
    tile.terrain = -1;
    check(ground.MeetsRequirement(analysis, unresolved.get(), changes), "terrain compares even the absent index");
    tile.terrain = 1;
    exercise(feature, "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES", "FeatureType", "FEATURE_FOREST", false,
             [&](bool match) { tile.feature = match ? 0 : -1; });
    exercise(improvement, "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES", "ImprovementType", "IMPROVEMENT_FARM", false,
             [&](bool match) { tile.improvement = match ? 0 : -1; });
    exercise(district, "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES", "DistrictType", "DISTRICT_HARBOR", true,
             [&](bool match) { tile.district = match ? &harbor : nullptr; });
    struct ResourceLog final : GameCore::Context::Globals, GameCore::Interfaces::ILoggingManager1 {
        GameCore::Interfaces::ILoggingManager1* previous = GetLogging();
        unsigned calls = 0;
        ResourceLog() { ms_pkLoggingManager = this; }
        ~ResourceLog() { ms_pkLoggingManager = previous; }
        void SetLogFileName(unsigned, const wchar_t*, unsigned, const char*) override {}
        GameCore::Interfaces::ILogFile1* GetLogFile(unsigned id) override {
            check(id == 0xfb86ecbfu, "unknown resource diagnostic channel");
            ++calls;
            return nullptr;
        }
    } logging;
    exercise(resource, "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES", "ResourceType", "RESOURCE_RICE", true,
             [&](bool match) { tile.resource = match ? 0 : -1; });
    check(logging.calls == 1 && changes.size() == 1 && !f.gameplay.calls, "plot checks preserve proposals and gameplay RNG");
}

// Optional check against native-npc-full-game-10/native/rules/gameplay.sqlite.
void stockModifierCatalog(const char* path) {
    using namespace GameCore::Definitions;
    using namespace GameCore::AI;
    sqlite3* raw{};
    const auto result = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!result, "open stock gameplay catalog read-only");
    UnitDefinitions::Restore restore;
    auto fixture = std::make_unique<Test::DefinitionContext>();
    auto& context = fixture->context;
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.LoadCatalogs();
    GameCore::Game::Instance active;
    auto& global = fixture->global_ai;
    active.global_ai = &global;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    {
        Modifiers::Collections::Roster roster;
        Modifiers::EffectBindings bindings;
        std::unique_ptr<Database::IDatabaseQuery1> collections(
            context.m_pGameplayDatabase->Query("SELECT DISTINCT CollectionType FROM DynamicModifiers", -1));
        check(bool(collections), "stock dynamic modifier collections");
        while (collections->Step()) {
            const auto* name = collections->GetText(0);
            if (auto factory = roster.Factory(GameCore::Utilities::MakeHash(name), name))
                bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(*factory));
        }
        GameEffects::ObjectPool objects;
        GameEffects::Instance effects(objects, std::move(bindings));
        active.effects = &effects;
        global.InitializeAnalyzers();
        const auto& system = effects.GetModifierSystem();
        for (const char* id : {
            "MINOR_CIV_PRODUCTION_WALLS", "COTHON_SETTLER_PRODUCTION", "GOVT_ADD_WILDCARD_SLOT",
            "AGOGE_ANCIENT_MELEE_PRODUCTION", "PASHA_BONUS_UNIT_PRODUCTION", "COTHON_NAVAL_UNIT_PRODUCTION",
            "MILITARY_ACADEMY_TRAINED_CORPS_ARMY_DISCOUNT", "COMMEMORATION_INDUSTRIAL_GA_INDUSTRIALINFORMATION",
            "DECREASE_PROJECT_PRODUCTION", "MINOR_CIV_CULTURAL_THEATER_PRODUCTION",
            "AUTOMATED_WORKFORCE_PROJECT_PRODUCTION", "ZONING_COMMISSIONER_FASTER_DISTRICT_CONSTRUCTION",
            "TRAIT_LESS_BUILDING_PRODUCTION", "EDUCATOR_FASTER_SPACE_RACE_PRODUCTION",
            "TRAIT_RIVER_FASTER_BUILDTIME_DISTRICT", "INCREASE_DISTRICT_BUILDING_PRODUCTION",
            "IKKIL_PRODUCTION_DISTRICT", "IKKIL_PRODUCTION_WONDER"}) {
            const auto row = system.GetModifierDefinition(id);
            unsigned collection{}, effect{};
            check(row && system.GetDynamicModifierDetails(row->GetTypeId(), collection, effect), id);
        }
        for (const char* id : {
            "ALLOW_CATHEDRAL", "TRAIT_RELIGIOUS_BUILDING_MULTIPLIER_FAITH", "ALLOW_WARRIOR_MONKS",
            "INITIATION_RITES_FAITH_DISPERSAL_MODIFIER", "ORACLE_PATRONAGE_FAITH_DISCOUNT",
            "DIVINE_SPARK_SCIENTIST_MODIFIER", "TRAIT_DOUBLE_ARTIST_POINTS", "CRISTOREDENTOR_FULLRELIGIOUSTOURISM",
            "NO_FOREIGN_SPREAD", "GOV_FAITH_PURCHASE_ANTI_CAVALRY", "GODDESS_OF_THE_HARVEST_REMOVE_FEATURE_MODIFIER",
            "GODDESS_OF_THE_HARVEST_HARVEST_MODIFIER"}) {
            const auto definition = system.GetModifierDefinition(id);
            ModifierAnalyzer row;
            check(definition && global.GetEffectAnalyzer().InitializeModifierAnalysis(
                      std::make_shared<Modifiers::DefinitionRef>(definition), row) &&
                  row.EffectAnalyzer && row.CollectionAnalyzer && row.EffectAnalyzerData, id);
        }
        const auto denial = system.GetModifierDefinition("NO_GREAT_PERSON_POINTS");
        ModifierAnalyzer noPoints;
        check(denial && !global.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(denial), noPoints) &&
              noPoints.EffectAnalyzer && noPoints.CollectionAnalyzer && !noPoints.EffectAnalyzerData,
              "stateless major player denial binds without allocating data");
        TreeModifierLists grants;
        grants.reserve(4);
        for (const auto* civic : {"CIVIC_MILITARY_TRADITION", "CIVIC_DIPLOMATIC_SERVICE", "CIVIC_ENVIRONMENTALISM"})
            Simulation::AICities::AppendTreeModifiers(grants, GameEffects::DatabaseUtility::GetCivicModifiersSql(), civic);
        Simulation::AICities::AppendTreeModifiers(grants, GameEffects::DatabaseUtility::GetTechModifiersSql(), "TECH_COMPUTERS");
        check(grants.size() == 4 && grants[0].size() == 1 && grants[1].size() == 1 &&
              grants[2].size() == 1 && grants[3].size() == 2, "stock civic and technology modifier counts");
        for (const auto& list : grants)
            for (const auto& grant : list)
                check(grant.CollectionAnalyzer && grant.EffectAnalyzer && grant.EffectAnalyzerData,
                      "stock technology and civic grants own their parsed arguments");
        for (const char* id : {"PRINTING_BOOST_WRITING_TOURISM", "CIVIC_GRANT_FAVOR"}) {
            auto definition = system.GetModifierDefinition(id);
            ModifierAnalyzer row;
            check(definition && global.GetEffectAnalyzer().InitializeModifierAnalysis(
                      std::make_shared<Modifiers::DefinitionRef>(definition), row), id);
        }
        const auto count = [&](const TreeModifierLists& lists, unsigned size, unsigned expected) {
            unsigned links = 0, paired = 0, missing = 0, pending = 0;
            for (const auto& list : lists) {
                for (const auto& row : list) {
                    ++links;
                    if (row.ModifierId.empty()) {
                        ++missing;
                        continue;
                    }
                    const auto definition = effects.GetModifierSystem().GetModifierDefinition(row.ModifierId);
                    check(bool(definition), "registered stock link");
                    unsigned collection{}, effect{};
                    if (!effects.GetModifierSystem().GetDynamicModifierDetails(definition->GetTypeId(), collection, effect))
                        ++missing;
                    if (row.CollectionAnalyzer && row.EffectAnalyzer) ++paired;
                    else if (global.GetEffectAnalyzer().HasPendingRegistration(*definition)) ++pending;
                }
            }
            check(lists.size() == size && links == expected, "stock definitions and modifier links");
            std::cout << size << " definitions, " << links << " links, " << paired << " AI pairs, "
                      << missing << " missing dynamic factories, " << pending << " pending registrations\n";
        };
        for (const auto level : {Religion::minor_level, init::free_cities}) {
            auto f = std::make_unique<Fixture>();
            f->config.slots[0].level = level;
            f->game.grants = &f->grants;
            auto& player = f->game.players[0];
            player.game = &f->game;
            player.id = 0;
            GameCore::AI::Research research;
            player.research_ai = &research;
            check(research.Initialize(&player) && player.GetSignals().off_turn_processing.GetSubscriptionCount() == 1,
                  "stock NPC research registers its off-turn listener");
            const auto& technologies = research.GetTechModifierAnalyzers();
            count(technologies, 77, 17);
            const auto& seasteads = technologies.at(GetTechnologyDefinitions().FindIndex("TECH_SEASTEADS"));
            check(seasteads.size() == 1 && seasteads[0].ModifierId == "TECH_SEASTEADS_DIPLOVP" &&
                  seasteads[0].EffectAnalyzerData && !f->gameplay.calls && !f->map_random.calls,
                  "Seasteads grant is parsed without consuming RNG");
            research.Uninitialize();
            player.research_ai = nullptr;
        }

        // The government and policy loops precede this loop in CultureAi.
        TreeModifierLists civics;
        civics.reserve(GetCivicDefinitions().GetCount());
        for (const auto& civic : GetCivicDefinitions())
            Simulation::AICities::AppendTreeModifiers(civics, GameEffects::DatabaseUtility::GetCivicModifiersSql(),
                                                       civic->GetCivicType());
        count(civics, 61, 45);
        const auto& future = civics.at(GetCivicDefinitions().FindIndex("CIVIC_FUTURE_CIVIC"));
        check(future.size() == 2 && future[0].ModifierId == "CIVIC_GRANT_FAVOR" && future[0].EffectAnalyzerData &&
              future[1].ModifierId == "CIVIC_GRANT_PLAYER_GOVERNOR_POINTS" && future[1].EffectAnalyzerData,
              "Future Civic grants favor then a governor title");
        unsigned titles = 0, points = 0;
        for (const auto& list : civics) {
            for (const auto& row : list) {
                if (!row.EffectAnalyzerData) continue;
                titles += row.ModifierId == "CIVIC_GRANT_PLAYER_GOVERNOR_POINTS";
                points += row.ModifierId == "CIVIC_MITIGATION_GRANT_DIPLOVP";
            }
        }
        check(titles == 14 && points == 1, "stock civic governor and diplomatic point grants");
        const auto& buildings = global.GetBuildingModifierAnalyzers();
        const auto& districts = global.GetDistrictModifierAnalyzers();
        const auto& improvements = global.GetImprovementModifierAnalyzers();
        count(buildings, 109, 163);
        count(districts, 28, 15);
        count(improvements, 42, 38);
        count(global.GetProjectModifierAnalyzers(), 34, 15);
        TreeModifierLists governments;
        governments.reserve(GetGovernmentDefinitions().GetCount());
        const auto* query = GameEffects::DatabaseUtility::GetGovernmentModifiersSql();
        for (const auto& government : GetGovernmentDefinitions())
            Simulation::AICities::AppendTreeModifiers(governments, query, government->GetGovernmentType());
        count(governments, 13, 45);
        unsigned governmentPairs = 0, governmentBonuses = 0;
        for (const auto& list : governments) {
            for (const auto& row : list) {
                const auto definition = system.GetModifierDefinition(row.ModifierId);
                check(definition && !global.GetEffectAnalyzer().HasPendingRegistration(*definition),
                      "stock government has no pending handler");
                if (row.CollectionAnalyzer && row.EffectAnalyzer) ++governmentPairs;
                if (dynamic_cast<const AdjustGreatPersonBonusEffect::GpBonusData*>(row.EffectAnalyzerData))
                    ++governmentBonuses;
            }
        }
        check(governmentPairs == 35 && governmentBonuses == 8, "stock government pairs and flat bonus payloads");
        const auto index = [](const auto& definitions, const char* type) {
            const auto* row = definitions.Find(type);
            check(row != nullptr, type);
            return row->GetCollectionIndex();
        };
        const auto campus = index(GetDistrictDefinitions(), "DISTRICT_CAMPUS");
        const auto research = index(GetProjectDefinitions(), "PROJECT_ENHANCE_DISTRICT_CAMPUS");
        const auto& links = GetDistrictDefinitions().At(campus)->GetProjectCollection();
        check(links.GetCount() == 1 && *links.begin() == GetProjectDefinitions().At(research) &&
              global.GetProjectModifierAnalyzers()[research].empty(), "stock Campus research link");
        {
            Fixture f;
            MinorCityCenter center(f);
            const auto& owner = f.game.players.at(0);
            const auto project = static_cast<GameCore::ProjectTypes>(research);
            check(ValueManager::Value(project, 2, 2, 20, owner, f.record, nullptr).raw == 160 * 248,
                  "stock research grants 80 scientist points at full progress, weighted by half then four");

            // Project the loaded Campus adjacency selectors onto a synthetic
            // all-grass ring with a single neighboring grass mountain.
            const auto& district = *GetDistrictDefinitions().At(campus);
            f.defs.districts.resize(GetDistrictDefinitions().GetCount());
            auto& projected = f.defs.districts[campus];
            projected.hash = district.GetTypeHash();
            const auto selector = [](const auto* ref) { return ref ? int(ref->GetCollectionIndex()) : -1; };
            for (const auto* link : district.GetAdjacencyYieldChanges()) {
                const auto& row = *link->GetYieldChangeReference();
                projected.adjacency.push_back(f.defs.adjacency.size());
                auto& adjacency = f.defs.adjacency.emplace_back();
                adjacency.id = row.GetID();
                adjacency.change = {selector(row.GetYieldTypeReference()), row.GetYieldChange()};
                adjacency.tiles_required = row.GetTilesRequired();
                adjacency.other_district = row.IsOtherDistrictAdjacent();
                adjacency.district = selector(row.GetDistrictReference());
                adjacency.terrain = selector(row.GetTerrainReference());
                adjacency.feature = selector(row.GetFeatureReference());
            }
            check(projected.adjacency.size() == 12, "loaded Campus adjacencies");
            auto& terrain = center.map.GetTerrainBuilder();
            f.cities.terrain_builder = &terrain;
            std::vector<ZoningDefinition> zones(GetDistrictDefinitions().GetCount());
            std::vector<int> available(zones.size(), -1);
            for (const auto& row : GetDistrictDefinitions()) {
                auto& zone = zones[row->GetCollectionIndex()];
                zone.hash = row->GetTypeHash();
                zone.internal = row->IsInternalOnly();
                zone.requires_population = row->IsRequiresPopulation();
                zone.military_domain = row->GetMilitaryDomain();
            }
            available[0] = 0;
            available[campus] = campus;
            f.zone_player.definitions = zones;
            f.zone_player.build_districts = available;
            DistrictConstruction::World placement{center.land, zones};
            DistrictConstruction::Construction sites{placement, f.record};
            f.zoning.sites = &sites;
            const auto* site = f.map.GetPlot(13, 8);
            const GameCore::Map::Plot::Instance plot{terrain, *site};
            auto& tile = f.rules.plots.at(site->index);
            tile.owner = 0;
            tile.city_id = first;
            const auto type = static_cast<GameCore::DistrictTypes>(campus);
            check(ValueManager::NetValue(type, {}, 2, 12, &plot, f.record).raw == 60 * 256,
                  "stock Campus at era one offsets gold maintenance with scientist points");
            f.rules.plots.at(f.map.GetPlotIndex(14, 8)).terrain = index(GetTerrainDefinitions(), "TERRAIN_GRASS_MOUNTAIN");
            check(ValueManager::NetValue(type, {}, 2, 12, &plot, f.record).raw == 80 * 256 &&
                  !f.gameplay.calls && !tile.district, "stock Campus adds direct and linked mountain science");
        }
        {
            Fixture f;
            MinorCityCenter center(f);
            auto& owner = f.game.players[0];
            owner.roster = &f.roster;
            Wonders::World land{center.builder};
            Harvest::World harvest{center.builder, center.visibility};
            GameCore::Map::Terrain::Builder terrain{harvest, land};
            f.cities.terrain_builder = &terrain;
            const GameCore::Map::Plot::Instance site{terrain, *f.map.GetPlot(13, 8)};
            auto& tile = f.rules.plots.at(site.plot.index);
            tile.owner = 0;
            tile.city_id = first;
            tile.appeal = 4;
            const auto bid = [&](const char* name) {
                const auto type = static_cast<GameCore::ImprovementTypes>(index(GetImprovementDefinitions(), name));
                AiMapChanges changes;
                return ValueManager::Value(type, {}, 2, 12, &site, f.record, changes);
            };
            check(bid("IMPROVEMENT_BEACH_RESORT").raw == 70 * 256,
                  "stock resort adds two gold value and two ancient tourism value to three base income");
            check(bid("IMPROVEMENT_FORT").raw == 40 * 256 && !f.gameplay.calls,
                  "stock Fort grants one defense in peacetime on a minor plot");
            const auto resort = static_cast<GameCore::ImprovementTypes>(index(GetImprovementDefinitions(), "IMPROVEMENT_BEACH_RESORT"));
            const auto farm = static_cast<GameCore::ImprovementTypes>(index(GetImprovementDefinitions(), "IMPROVEMENT_FARM"));
            tile.improvement = static_cast<int>(index(GetImprovementDefinitions(), "IMPROVEMENT_FORT"));
            f.defs.improvements.resize(GetImprovementDefinitions().GetCount());
            PlayerPromotions promotions{f.gameplay, 1, {}, {}};
            init::UnitManager manager{f.roster.grants, f.training, promotions};
            f.roster.grants.unit_manager = &manager;
            const auto builder = index(GetUnitDefinitions(), "UNIT_BUILDER");
            f.costs.entries.at(builder).cost = GetUnitDefinitions().At(builder)->GetCost();
            check(ValueManager::NetValue(resort, {}, 2, 12, &site, f.record).raw == 14 * 256,
                  "minor replacement discounts stock Fort and pays one third of Builder production");
            Components::Context parent;
            ResourceClimate fuel;
            Components::Game registry{parent, {}};
            GameCore::Game::Climate::Manager::RegisterComponent(registry, "GameClimate", [&] {
                return GameCore::Game::Climate::Manager::CreateComponent(fuel).release();
            });
            registry.AddComponent(registry.m_kComponentRegistry.front().m_kCreator(), "GameClimate");
            auto& climate = *GameCore::Game::Climate::Manager::Edit(registry);
            climate.map = &f.rules;
            f.game.components = &registry;
            Simulation::RandomEvents::Manager events{climate};
            Simulation::Weather::Context weather{events};
            climate.Initialize(&weather);
            const auto major = static_cast<int>(index(GetRandomEventDefinitions(), "RANDOM_EVENT_DROUGHT_MAJOR"));
            const auto extreme = static_cast<GameCore::RandomEventTypes>(
                GameCore::Utilities::MakeHash("RANDOM_EVENT_DROUGHT_EXTREME"));
            weather.droughts = {{major, 0, site.plot.index, 5, site.plot.index, 1, {site.plot.index}}};
            climate.InitializeLists(0);
            check(climate.GetValues().IsDroughtRelatedImprovement(GameCore::RandomEventTypes{major}, farm) &&
                  climate.GetDroughtModel().IsDroughtRelatedImprovement(extreme, farm) &&
                  !climate.GetDroughtModel().IsDroughtRelatedImprovement(extreme, resort) &&
                  !climate.GetValues().IsDroughtRelatedImprovement(GameCore::RandomEventTypes{-1}, farm),
                  "major and extreme drought resolve stock named improvement links by index and event hash");
            check(!bid("IMPROVEMENT_FARM").raw && !ValueManager::NetValue(farm, {}, 2, 12, &site, f.record).raw &&
                  ValueManager::NetValue(resort, {}, 2, 12, &site, f.record).raw == 14 * 256 && !f.gameplay.calls,
                  "live drought blocks Farm but preserves the unrelated replacement bid");
            const auto mine = static_cast<GameCore::ImprovementTypes>(index(GetImprovementDefinitions(), "IMPROVEMENT_MINE"));
            tile.improvement = static_cast<int>(farm);
            check(ValueManager::NetValue(mine, {}, 2, 12, &site, f.record).raw == 24 * 256 &&
                  tile.improvement == static_cast<int>(farm) && !f.gameplay.calls,
                  "an unaffected stock Mine displaces a drought-blocked Farm without subtracting its yields");
            f.game.components = nullptr;
            check(center.builder.IsDroughtRelatedImprovement(major, static_cast<int>(farm)) &&
                  !center.builder.IsDroughtRelatedImprovement(major, static_cast<int>(resort)),
                  "projected drought resolves the same stock links");
            f.roster.grants.unit_manager = nullptr;
            f.cities.terrain_builder = nullptr;
        }
        const auto& monument = buildings.at(index(GetBuildingDefinitions(), "BUILDING_MONUMENT"));
        const auto& ruhr = buildings.at(index(GetBuildingDefinitions(), "BUILDING_RUHR_VALLEY"));
        const auto& mbanza = districts.at(index(GetDistrictDefinitions(), "DISTRICT_MBANZA"));
        const auto& rink = improvements.at(index(GetImprovementDefinitions(), "IMPROVEMENT_ICE_HOCKEY_RINK"));
        check(monument.size() == 2 && monument[0].ModifierId == "MONUMENT_CULTURE_AT_FULL_LOYALTY" &&
              monument[0].EffectAnalyzerData && ruhr.at(0).EffectAnalyzerData &&
              mbanza.at(0).EffectAnalyzerData && mbanza.at(1).EffectAnalyzerData &&
              rink.at(0).EffectAnalyzer && rink.at(0).CollectionAnalyzer && !rink.at(0).EffectAnalyzerData,
              "stock city yield, percentage, district yields and stateless amenity");
        GameCore::Player::Religion owner{0};
        GameCore::City::Instance city{{0, 9}, owner};
        GameModifierAnalysis analysis;
        analysis.City = &city;
        analysis.StartTurn = 2;
        analysis.TimeHorizon = 12;
        AiMapChanges changes;
        check(ValueManager::ModifierValue(analysis, monument, changes).raw == 10 * 256 && changes.empty(),
              "stock Monument adds one culture for ten periods");
        active.effects = nullptr;
    }
    context.ShutdownGame();
    context.Uninitialize();
}

void districtIncome() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions defs;
    auto& global = defs.catalog.global_ai;
    global.m_defaultAiDiscount = 0;
    auto& district = defs.append(GetDistrictDefinitions(), [](auto& row) {
        row.SetDistrictType("DISTRICT_CAMPUS");
        row.SetHitPoints(0);
        row.SetMilitaryDomain("NO_DOMAIN");
    });
    auto& extra = defs.append(GetDistrict_XP2Definitions(), [](auto& row) { row.SetDistrictType("DISTRICT_CAMPUS"); });
    defs.append(GetEraDefinitions()).SetChronologyIndex(0);
    defs.addWeight("PSEUDOYIELD_DISTRICT", 2);
    defs.addWeight("PSEUDOYIELD_CITY_DEFENSES", 200);
    defs.addWeight("PSEUDOYIELD_UNIT_AIR_COMBAT", 3);
    defs.addWeight("PSEUDOYIELD_SPACE_RACE", 20);
    auto& weight = defs.addWeight("PSEUDOYIELD_GPP_SCIENTIST", 0.5f);
    auto& scientist = defs.append(GetGreatPersonClassDefinitions());
    scientist.SetPseudoYieldReference(&weight);
    GameCore::Definition::Project_GreatPersonPoint points;
    points.SetGreatPersonClassReference(&scientist);
    points.SetPoints(10);
    points.SetPointProgressionParam1(800);
    auto& research = defs.append(GetProjectDefinitions(), [&](auto& row) {
        row.SetProjectType("PROJECT_ENHANCE_DISTRICT_CAMPUS");
        row.SetCost(25);
        row.SetPrereqDistrictReference(&district);
        row.great_person_points.push_back(&points);
    });
    district.m_ProjectCollection.push_back(&research);
    auto& launch = defs.append(GetProjectDefinitions(), [](auto& row) {
        row.SetProjectType("PROJECT_LAUNCH_EARTH_SATELLITE");
        row.SetIsSpaceRace(true);
    });
    auto& building = defs.append(GetBuildingDefinitions());
    district.m_BuildingCollectionReference.push_back(&building);
    defs.append(GetUnitDefinitions()).SetDomain("DOMAIN_AIR");
    defs.append(GetUnitDefinitions()).SetDomain("DOMAIN_AIR");
    defs.append(GetUnitDefinitions()).SetDomain("DOMAIN_SEA");
    global.InitializeAnalyzers();
    Fixture f;
    MinorCityCenter center(f);
    auto& owner = f.game.players.at(0);
    f.defs.districts.push_back({301});
    f.project_defs[0] = research;
    f.queue.project_multipliers_q8 = {256, 256};
    f.rates.locked = true;
    f.rates.cache.at(1) = 5 * 256;
    f.queue.districts_q8 = {0, 0};
    f.queue.district_multipliers_q8 = {256, 256};
    f.queue.zoning_plots = {-1, -1};
    PlayerBuildingProduction replacements;
    replacements.build_buildings = {0};
    f.buildings.player = &replacements;
    Wonders::World land{center.builder};
    Harvest::World harvest{center.builder, center.visibility};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    f.cities.terrain_builder = &terrain;
    DistrictConstruction::World placement{land, f.zones};
    placement.players[0] = &f.zone_player;
    DistrictConstruction::Construction sites{placement, f.record};
    f.zoning.sites = &sites;
    const auto* site = f.map.GetPlot(13, 8);
    const GameCore::Map::Plot::Instance plot{terrain, *site};
    auto& tile = f.rules.plots.at(site->index);
    tile.owner = 0;
    tile.city_id = first;
    center.visibility.EditVisibility(0).SetGroupRevealed(Visibility::combined, site->index, true);
    center.strategy.GetCityPlanner().EditDistrictPreferences().resize(2);
    center.strategy.EditFavoredProjects().assign(1, 1);
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    const auto bid = [&] { return ValueManager::NetValue(GameCore::DistrictTypes{1}, {}, 2, 12, &plot, f.record).raw; };
    check(bid() == 20 * 256 && ValueManager::Value(GameCore::ProjectTypes{0}, 2, 2, 12, owner, f.record, nullptr).raw == 160 * 248,
          "non-space project is valued but does not boost its prerequisite district");
    auto& evaluator = ai.evaluators.front();
    evaluator.Execute(0);
    check(ai.ProjectValue(0) == invalid_value, "research requires a completed campus");
    DistrictConstruction::Placed campus{f.rules, *site, 0};
    campus.work.SetLocation(f.map, 13, 8);
    campus.work.SetType(1);
    campus.state.complete = true;
    f.zoning.districts.push_back(&campus.work);
    evaluator.Execute(0);
    int score{};
    check(ai.GetBestProject(score) == 0 && score == 240 * 256 && ai.ProjectValue(0) == score,
          "completed district unlocks the favored project in the production evaluation");
    f.zoning.districts.pop_back();

    district.m_ProjectCollection.push_back(&launch);
    f.stats.counts[1] = 1;
    check(bid() == 20 * 256 + (3 * 160 + 40) * 25,
          "one positive space project enables the aggregate, including the tripled research contribution");
    f.stats.counts[1] = 0;
    GameCore::Definition::ProjectPrereq prerequisite;
    prerequisite.SetPrereqProjectReference(&research);
    prerequisite.SetProjectReference(&launch);
    launch.prereq_projects.push_back(&prerequisite);
    research.antecedant_project_collection_reference.push_back(&prerequisite);
    f.project_defs[1] = launch;
    f.project_defs[1].SetCost(50);
    check(ValueManager::Value(GameCore::ProjectTypes{1}, {}, 2, 12, owner, f.record, nullptr).raw == 80 * 256 &&
          ValueManager::Value(GameCore::ProjectTypes{0}, {}, 2, 12, owner, f.record, nullptr).raw == 360 * 256,
          "space project scores squared prerequisite depth and an expired dependent still contributes 200");
    launch.prereq_projects.m_Items.clear();
    research.antecedant_project_collection_reference.m_Items.clear();
    district.m_ProjectCollection.m_Items.pop_back();
    district.SetHitPoints(100);
    center.strategy.pseudoYieldAdjustments().resize(GetPseudoYieldDefinitions().GetCount());
    center.strategy.pseudoYieldAdjustments()[1] = 0.25f;
    check(bid() == 35 * 256, "defense income scales by the signed difference from the unweighted pseudo yield");
    building.SetRegionalRange(6);
    check(bid() == 35 * 128, "regional building halves income for an isolated city");
    replacements.build_buildings[0] = -1;
    check(bid() == 35 * 256, "unavailable regional building does not scale district income");
    replacements.build_buildings[0] = 0;
    f.add(first + 1, {18, 8});
    f.add(first + 2, {6, 8});
    check(bid() == 35 * 384, "regional range uses city centers even when the proposed site is seven tiles away");
    f.zone_player.districts.emplace(first, &campus.work);
    check(bid() == 35 * 256, "existing district removes coverage of just the nearer city");
    f.zone_player.districts.clear();
    building.SetRegionalRange(0);
    district.SetHitPoints(0);
    district.SetAppeal(-1);
    check(bid() == 20 * 256, "appeal requires housing on an existing district");
    auto& attributes = f.cities.plots.at(f.local.center);
    attributes.attributes = f.cities.next_attribute++;
    attributes.district = 0;
    const_cast<GameCore::Definition::District*>(GetDistrictDefinitions().At(0))->SetHousing(1);
    check(bid() == 15 * 256, "negative appeal costs half food per turn beside housing");
    district.SetAppeal(1);
    check(bid() == 25 * 256, "positive appeal earns half food per turn beside housing");
    district.SetAppeal(0);

    district.SetMilitaryDomain("DOMAIN_AIR");
    ai.unitValues()[0].raw = 513;
    ai.unitValues()[1].raw = -9;
    ai.unitValues()[2].raw = 5000;
    check(bid() == 320 * 256 + 513, "first air domain doubles normalized income and adds positive air unit PV once");
    center.cityCenter.military_domain = 1;
    check(bid() == 20 * 256, "a completed district already permits air units");
    GameCore::Game::GlobalParameters parameters;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    auto& resource = defs.append(GetResourceDefinitions());
    resource.strategic_unit_collection.push_back(GetUnitDefinitions().At(2));
    auto& units = f.roster.grants;
    GameCore::Player::Influence source;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt}};
    PlayerUpkeep upkeep{f.techs, units.techs, units.treasury, f.culture, units.culture, source, stock};
    f.roster.manager.upkeep = &upkeep;
    stock.ChangeFreeResources(0, 1);
    check(bid() == 20 * 256 + 5000, "scarce strategic resource applies the linked unit bid without a domain filter");
    stock.ChangeFreeResources(0, 1);
    check(bid() == 20 * 256, "stock at the production threshold adds no extra bid");
    center.cityCenter.military_domain = -1;
    district.SetMilitaryDomain("NO_DOMAIN");

    const auto protectedPlot = f.map.GetPlotIndex(16, 8);
    GameCore::Map::River::Instance river{7, {site->index, protectedPlot}};
    river.id = 3;
    river.periods_q8 = {1, 8};
    GameCore::Map::River::Manager rivers{f.rules, {&river}};
    rivers.plot_river_ids.resize(f.map.GetPlotCount());
    rivers.floodplain_river_ids.resize(f.map.GetPlotCount());
    rivers.plot_river_ids[site->index] = rivers.floodplain_river_ids[site->index] = {3};
    placement.rivers = &rivers;
    check(bid() == 12 * 256, "flood period excludes severity zero and shortens the income horizon");
    World::Volcanoes volcanoes;
    auto& volcano = volcanoes.normal.emplace_back();
    volcano.type = GameCore::NamedVolcanoTypes{2};
    volcano.affected_plots = {site->index};
    volcano.periods_q8 = {5.5f};
    terrain.volcanoes = &volcanoes;
    check(bid() == 6 * 256, "affected site uses truncated volcanic period after flood timing");
    volcano.periods_q8 = {2};
    AiMapChanges changes;
    check(ValueManager::Value(GameCore::DistrictTypes{1}, {}, 2, 12, &plot, f.record, changes).raw == 0 &&
          changes.empty(), "hazard at completion returns zero before proposing the district");
    terrain.volcanoes = nullptr;
    extra.SetIsPreventsFloods(true);
    auto& protectedTile = f.rules.plots.at(protectedPlot);
    protectedTile.owner = 0;
    protectedTile.improvement = 0;
    check(bid() == 120 * 256, "dam ignores flood clipping and values owned floodplain improvements");
    protectedTile.improvement = -1;
    protectedTile.district = &campus.state;
    check(bid() == 320 * 256, "dam protects a non-internal district on the same river");
    protectedTile.district = nullptr;
    extra.SetIsPreventsFloods(false);
    placement.rivers = nullptr;
    GameCore::Trade::Manager routes{f.map};
    routes.players[0].Initialize(0, true, {3, 2, 1});
    routes.players[0].capacity = 3;
    upkeep.trade.emplace(routes, 0);
    extra.SetIsCanal(true);
    check(bid() == 320 * 256, "canal adds a single hundred for each outgoing route slot");
    extra.SetIsCanal(false);
    f.roster.manager.upkeep = nullptr;

    GrandStrategic recipient;
    auto& minor = f.game.players[1];
    minor.id = 1;
    minor.grand_strategic_ai = &recipient;
    auto& preferences = recipient.GetCityPlanner().EditDistrictPreferences();
    preferences.resize(2);
    preferences[1] = 1;
    GameCore::Game::DiplomaticRelations relations{2};
    Influence::EnvoyOrders orders{relations};
    DismissalCommands::Player levy;
    levy.level = Influence::CivilizationLevel{false, true};
    GameCore::Player::Influence influence;
    orders.players.emplace(1, Influence::EnvoyPlayer{influence, levy, Influence::Kind::minor});
    f.game.GetSignals().envoys = &orders;
    f.game.lists.minors = {1};
    f.defs.adjacency.push_back({"test", {0, 1}});
    f.defs.adjacency.back().self = true;
    f.defs.districts[1].adjacency = {0};
    orders.players.at(1).received[0] = 5;
    check(bid() == 30 * 256, "five envoys do not add district income");
    orders.players.at(1).received[0] = 6;
    check(bid() == 50 * 256, "six envoys earn two units of the positive yield");
    levy.suzerain = 0;
    check(bid() == 90 * 256 && !f.gameplay.calls && !tile.district, "suzerain income stacks without gameplay draws");
    f.game.GetSignals().envoys = nullptr;
}

void districtScoreModifiers() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Utilities::MakeHash;
    constexpr auto amenityType = "MODIFIER_PLAYER_DISTRICT_ADJUST_DISTRICT_AMENITY";
    constexpr auto housingType = "MODIFIER_CITY_DISTRICTS_ADJUST_DISTRICT_HOUSING";
    constexpr auto pointsType = "MODIFIER_SINGLE_CITY_DISTRICTS_ADJUST_GREAT_PERSON_POINTS";
    constexpr auto productionType = "MODIFIER_PLAYER_CITIES_ADJUST_DISTRICT_PRODUCTION";
    YieldModifierRules rules({
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_AMENITY", amenityType},
        {"COLLECTION_CITY_DISTRICTS", "EFFECT_ADJUST_DISTRICT_HOUSING", housingType},
        {"COLLECTION_CITY_DISTRICTS", "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS", pointsType},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_DISTRICT_PRODUCTION", productionType},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN", "MODIFIER_SINGLE_CITY_ADJUST_IDENTITY_PER_TURN"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE", "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE"},
        {"COLLECTION_PLAYER_CITIES", "EFFECT_TERRAIN_ADJACENCY", "MODIFIER_PLAYER_CITIES_TERRAIN_ADJACENCY"},
        {"COLLECTION_OWNER", "EFFECT_ADJUST_IMPROVEMENT_AMENITY", "MODIFIER_SINGLE_CITY_ADJUST_IMPROVEMENT_AMENITY"},
        {"COLLECTION_OWNER_CITY", "EFFECT_ADJUST_IMPROVEMENT_AMENITY", "MODIFIER_CITY_OWNER_ADJUST_IMPROVEMENT_AMENITY"},
    });
    auto& defs = rules.defs;
    defs.append(GetEraDefinitions()).SetChronologyIndex(0);
    defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_HARBOR"); });
    defs.addWeight("PSEUDOYIELD_DISTRICT", 2);
    defs.addWeight("PSEUDOYIELD_HAPPINESS", 1.5f);
    auto& weight = defs.addWeight("PSEUDOYIELD_GPP_ADMIRAL", 1.5f);
    defs.append(GetGreatPersonClassDefinitions(), [&](auto& row) {
        row.SetGreatPersonClassType("GREAT_PERSON_CLASS_ADMIRAL");
        row.SetPseudoYieldReference(&weight);
    });
    auto& system = rules.effects->GetRequirementSystem();
    auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_HARBOR", MakeHash("REQUIREMENT_DISTRICT_TYPE_MATCHES"));
    leaf->arguments.emplace_back("DistrictType", "DISTRICT_HARBOR");
    system.AddRequirementDefinition(leaf);
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"REQUIRES_HARBOR"}, "DISTRICT_IS_HARBOR", MakeHash("REQUIREMENTSET_TEST_ALL")));

    Fixture f;
    MinorCityCenter city(f);
    f.defs.districts.push_back({301});
    f.record.growth.amenities.civics = 1;
    f.record.growth.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    auto& ai = f.ai();
    ai.InitializePlotAnalyzers();
    ai.CalculateFoodCurve();
    auto& terrain = city.map.GetTerrainBuilder();
    f.cities.terrain_builder = &terrain;
    const auto* site = f.map.GetPlot(13, 8);
    const GameCore::Map::Plot::Instance plot{terrain, *site};
    auto& tile = f.rules.plots.at(site->index);
    tile.owner = 0;
    tile.city_id = first;

    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open city modifier links");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(raw, sqlite3_close);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE DistrictModifiers(DistrictType, ModifierId);
        CREATE TABLE ImprovementModifiers(ImprovementType, ModifierId);
        CREATE TABLE BuildingModifiers(BuildingType, ModifierId);
        INSERT INTO BuildingModifiers VALUES ('BUILDING_MACHU_PICCHU','MACHUPICCHU_THEATER_PLAINSMOUNTAIN_CULTURE');
        INSERT INTO DistrictModifiers VALUES ('DISTRICT_HARBOR','HARBOR_AMENITY'),
            ('DISTRICT_HARBOR','MISSING_DEFINITION'),
            ('DISTRICT_GOVERNMENT','GOVERNMENT_IDENTITY_PER_TURN_MODIFIER'),
            ('DISTRICT_ROYAL_NAVY_DOCKYARD','ROYAL_NAVY_DOCKYARD_GOLD_FROM_FOREIGN_CONTINENT');
        INSERT INTO ImprovementModifiers VALUES ('IMPROVEMENT_ICE_HOCKEY_RINK','ICEHOCKEYRINK_AMENITY'),
            ('IMPROVEMENT_SKI_RESORT','SKI_RESORT_AMENITY');
    )", nullptr, nullptr, nullptr), "load district and improvement links");
    defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    defs.append(GetDistrictDefinitions()).SetDistrictType("DISTRICT_ROYAL_NAVY_DOCKYARD");
    defs.append(GetDistrictDefinitions()).SetDistrictType("DISTRICT_GOVERNMENT");
    defs.append(GetDistrictDefinitions(), [](auto& row) { row.SetDistrictType("DISTRICT_THEATER"); });
    defs.append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_GRASS"); });
    defs.append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_PLAINS_MOUNTAIN"); });
    defs.append(GetImprovementDefinitions()).SetImprovementType("IMPROVEMENT_ICE_HOCKEY_RINK");
    defs.append(GetImprovementDefinitions()).SetImprovementType("IMPROVEMENT_SKI_RESORT");
    defs.addWeight("PSEUDOYIELD_IMPROVEMENT", 1);
    const auto add = [&](const char* id, const char* type, const char* subject = "") {
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = id;
        row->type = MakeHash(type);
        row->subject_set = subject;
        if (std::string_view(id) == "MACHUPICCHU_THEATER_PLAINSMOUNTAIN_CULTURE") {
            row->arguments.emplace_back("Amount", "1");
            row->arguments.emplace_back("YieldType", "YIELD_CULTURE");
            row->arguments.emplace_back("TerrainType", "TERRAIN_PLAINS_MOUNTAIN");
            row->arguments.emplace_back("DistrictType", "DISTRICT_THEATER");
        } else if (std::string_view(id) == "ROYAL_NAVY_DOCKYARD_GOLD_FROM_FOREIGN_CONTINENT") {
            row->arguments.emplace_back("Amount", "2");
            row->arguments.emplace_back("YieldType", "YIELD_GOLD");
        } else {
            row->arguments.emplace_back("Amount", "1");
        }
        rules.effects->GetModifierSystem().AddModifierDefinition(row);
    };
    add("HARBOR_AMENITY", amenityType, "DISTRICT_IS_HARBOR");
    add("GOVERNMENT_IDENTITY_PER_TURN_MODIFIER", "MODIFIER_SINGLE_CITY_ADJUST_IDENTITY_PER_TURN");
    defs.append(GetBuildingDefinitions()).SetBuildingType("BUILDING_MACHU_PICCHU");
    add("MACHUPICCHU_THEATER_PLAINSMOUNTAIN_CULTURE", "MODIFIER_PLAYER_CITIES_TERRAIN_ADJACENCY");
    auto foreign = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_CITY_IS_NOT_OWNER_CAPITAL_CONTINENT", MakeHash("REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"));
    foreign->inverse = true;
    system.AddRequirementDefinition(foreign);
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"REQUIRES_CITY_IS_NOT_OWNER_CAPITAL_CONTINENT"},
        "DOCKYARD_FOREIGN_CONTINENT_REQUIREMENTS", MakeHash("REQUIREMENTSET_TEST_ALL")));
    add("ROYAL_NAVY_DOCKYARD_GOLD_FROM_FOREIGN_CONTINENT", "MODIFIER_PLAYER_DISTRICT_ADJUST_BASE_YIELD_CHANGE",
        "DOCKYARD_FOREIGN_CONTINENT_REQUIREMENTS");
    add("ICEHOCKEYRINK_AMENITY", "MODIFIER_SINGLE_CITY_ADJUST_IMPROVEMENT_AMENITY");
    add("SKI_RESORT_AMENITY", "MODIFIER_CITY_OWNER_ADJUST_IMPROVEMENT_AMENITY");
    auto& global = defs.catalog.global_ai;
    global.InitializeAnalyzers();
    const auto& districts = global.GetDistrictModifierAnalyzers();
    const auto& improvements = global.GetImprovementModifierAnalyzers();
    check(districts.size() == 5 && districts[4].empty() && districts[0].empty() && districts[1].size() == 1 &&
          districts[1][0].SubjectRequirementHash == MakeHash("DISTRICT_IS_HARBOR") &&
          districts[2].size() == 1 && districts[2][0].ModifierId == "ROYAL_NAVY_DOCKYARD_GOLD_FROM_FOREIGN_CONTINENT" &&
          districts[3].size() == 1 && districts[3][0].CollectionAnalyzer && !districts[3][0].EffectAnalyzer,
          "definition order survives empty links, unresolved IDs, pending registrations and absent AI effects");
    check(improvements.size() == 2 && improvements[0].size() == 1 && improvements[1].size() == 1 &&
          improvements[0][0].EffectAnalyzer && improvements[0][0].CollectionAnalyzer &&
          !improvements[0][0].EffectAnalyzerData && improvements[1][0].EffectAnalyzer &&
          !improvements[1][0].CollectionAnalyzer, "stateless effects and missing collections retain their slots");
    const auto& list = districts[1];
    ValueManager::ModList housing, points, production;
    check(rules.initialize(housing.emplace_back(), "HARBOR_HOUSING", housingType,
                           "2", "", "DISTRICT_IS_HARBOR", nullptr) &&
          rules.initialize(points.emplace_back(), "ORACLE_GREATADMIRALPOINTS", pointsType,
                           "2", "GREAT_PERSON_CLASS_ADMIRAL", "DISTRICT_IS_HARBOR", "GreatPersonClassType") &&
          rules.initialize(production.emplace_back(), "MINOR_CIV_PRODUCTION_HARBORS", productionType,
                           "500", "DISTRICT_HARBOR", "", "DistrictType"), "district score modifier definitions");
    ModifierAnalyzer missing, zero, unbound;
    check(!rules.initialize(missing, "NO_CLASS", pointsType, "1", "", "", nullptr) &&
          !rules.initialize(zero, "ZERO", housingType, "0", "", "", nullptr),
          "district score data rejects missing classes and zero amounts");
    check(!GameEffectAnalyzer::SupportsDistrictModifier(unbound) &&
          GameEffectAnalyzer::SupportsDistrictModifier(list[0]) &&
          GameEffectAnalyzer::SupportsDistrictModifier(production[0]) &&
          GameEffectAnalyzer::SupportsBuildingModifier(points[0]), "only bound district analyzers reach bid evaluation");
    AiMapChanges changes;
    const auto& wonder = global.GetBuildingModifierAnalyzers().at(0);
    check(wonder.size() == 1 && wonder[0].ModifierId == "MACHUPICCHU_THEATER_PLAINSMOUNTAIN_CULTURE" &&
          wonder[0].EffectAnalyzerData && GameEffectAnalyzer::SupportsBuildingModifier(wonder[0]),
          "Machu Picchu resolves player city terrain adjacency through its building link");
    const int noAlternatives[]{0, -1};
    f.zone_player.build_districts = noAlternatives;
    auto& game = defs.catalog.game;
    game.map_instance = &city.map;
    game.turn_state(0).valid = true;
    game.players[0].roster = &f.roster;
    game.players[0].city_order = f.game.players[0].city_order;
    f.cities.players[0].Reserve(1);
    GameModifierAnalysis mountain;
    mountain.Player = &f.game.players[0];
    mountain.TimeHorizon = 4;
    tile.terrain = 0;
    auto& mountainTile = f.rules.plots.at(f.map.GetPlotAtHex(center.x, center.y)->index);
    mountainTile.terrain = 1;
    check(ValueManager::ModifierValue(mountain, wonder, changes).raw == 3 * 256,
          "Machu Picchu culture counts the converted city center");
    mountainTile.terrain = 0;
    check(!ValueManager::ModifierValue(mountain, wonder, changes).raw, "removed mountain loses its culture");
    f.record.identity.capital = true;
    f.cities.players[0].SetHomeContinent(1);
    auto& centerTile = f.rules.plots.at(f.local.center);
    centerTile.continent = 1;
    const auto dockyard = [&] {
        changes.clear();
        return ValueManager::Value(GameCore::DistrictTypes{2}, {}, 2, 12, &plot, f.record, changes).raw;
    };
    GameModifierAnalysis placement;
    placement.City = &f.record;
    placement.Plot = &plot;
    check(dockyard() == 20 * 256 && changes.size() == 1 &&
          !ValueManager::ModifierValue(placement, districts[2], changes).raw, "home Dockyard earns no foreign gold");
    centerTile.continent = 2;
    check(dockyard() == 20 * 256 && changes.size() == 1 &&
          ValueManager::ModifierValue(placement, districts[2], changes).raw == 256,
          "foreign Dockyard earns two gold only with a plot, district bids supply just the type");
    changes.clear();
    f.record.identity.capital = false;
    game.players[0].roster = nullptr;
    game.map_instance = nullptr;
    check(ValueManager::Value(GameCore::DistrictTypes{3}, {}, 2, 12, &plot, f.record, changes).raw == 20 * 256 &&
          changes.size() == 1, "absent Government Plaza identity analyzer contributes nothing");
    check(ValueManager::Value(GameCore::ImprovementTypes{0}, {}, 2, 12, &plot, f.record, changes).raw == 25 * 256 &&
          ValueManager::Value(GameCore::ImprovementTypes{1}, {}, 2, 12, &plot, f.record, changes).raw == 10 * 256 &&
          changes.size() == 1, "Rink scores a stateless amenity while the Ski Resort lacks an AI collection");
    changes.clear();
    f.zone_player.build_districts = {};
    const GameCore::DistrictTypes harborType{1};
    check(ValueManager::Value(harborType, {}, 2, 12, &plot, f.record, changes).raw == 35 * 256 &&
          changes.size() == 1 && changes[0].AddedDistrict == harborType && !tile.district,
          "district bid adds a type-gated 15 amenity value to the 20 district stream before placement");
    GameModifierAnalysis analysis;
    analysis.City = &f.record;
    analysis.StartTurn = 2;
    analysis.TimeHorizon = 12;
    const auto apply = [&](const ModifierAnalyzer& row) {
        return row.EffectAnalyzer->Analyze(analysis, row.EffectAnalyzerData, changes);
    };
    check(!apply(list[0]) && !apply(housing[0]) && !apply(zero) && !apply(missing),
          "amenity and housing require a player and valid data");
    analysis.Player = &f.game.players[0];
    check(ValueManager::ModifierValue(analysis, points, changes).raw == 15 * 256 &&
          !ValueManager::ModifierValue(analysis, production, changes).raw,
          "unbuilt Harbor receives half Oracle income and no production");
    DistrictConstruction::Placed harbor{f.rules, *site, 0};
    harbor.work.SetLocation(f.map, 13, 8);
    harbor.work.SetType(1);
    harbor.state.complete = true;
    harbor.yields.ChangeYieldChange(1, 3);
    f.zoning.districts.push_back(&harbor.work);
    auto& priorities = city.strategy.GetYieldPriorityBoosts();
    priorities.resize(6);
    priorities[1].raw = 128;
    check(ValueManager::ModifierValue(analysis, points, changes).raw == 30 * 256 &&
          ValueManager::ModifierValue(analysis, production, changes).raw == 225 * 256 &&
          ValueManager::ModifierValue(analysis, housing, changes).raw == 64 * 256,
          "built Harbor earns full Oracle income, player-weighted production, and whole forecast housing");
    harbor.state.pillaged = true;
    check(!ValueManager::ModifierValue(analysis, production, changes).raw &&
          changes.size() == 1 && !f.gameplay.calls, "district production follows live yield without map or RNG edits");
    defs.active.effects = nullptr;
    global.InitializeAnalyzers();
    check(districts.size() == 5 && districts[1].empty() && improvements.size() == 2 && improvements[0].empty(),
          "rebuilding without an effects catalog releases owned analysis and preserves definition indices");
    defs.catalog.context.m_pGameplayDatabase.reset();
    f.cities.terrain_builder = nullptr;
}

// stock-city-state-opening-inputs.QaFTXk/events.jsonl, see docs/npc.md.
// Only these five owners have planner_delay_call records for all four bids.
void archivedOpeningProduction() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::FixedPoint;
    using GameCore::Utilities::MakeHash;
    struct Opening {
        const char* city;
        int turn, baseProduction, production, slingerAmount;
        int slingerIncome, slingerFull;
        // Observed modifier_factor.amount, modifiers subtotal, delay, delayed stream and final score.
        int cultureBonus, monumentModifier;
        int delays[4], delayed[4], values[4];
        int bestUnit, bestScore;
        ProductionItem order;
        int orderScore;
    };
    // Compact slots 0..2 represent stock units 20..22. Building 0 is Monument.
    constexpr ProductionItem slinger{Kind::unit, 2};
    constexpr Opening openings[] = {
        {"Preslav", 1, 1, 231, 256, 256, 10834, 6, 1536, {34, 45, 39, 67}, {0, 7889, 6860, 9261},
         {0, 2945, 3974, 3109}, 22, 3974, slinger, 3974},
        {"Geneva", 1, 3, 692, 256, 256, 10834, 22, 5632, {12, 15, 13, 23}, {0, 3541, 3072, 5083},
         {0, 7293, 7762, 11383}, 22, 7762, building, 11383},
        {"Brussels", 1, 4, 922, 256, 256, 10834, 28, 7168, {9, 12, 10, 17}, {0, 2816, 2346, 3474},
         {0, 8018, 8488, 14528}, 22, 8488, building, 14528},
        {"Nazca", 1, 2, 461, 256, 256, 10834, 16, 4096, {17, 23, 20, 34}, {0, 5083, 4425, 6485},
         {0, 5751, 6409, 8445}, 22, 6409, building, 8445},
        {"Kumasi", 2, 2, 461, 199, 199, 8414, 16, 4096, {17, 23, 20, 34}, {0, 5083, 3437, 6485},
         {0, 5751, 4977, 8445}, 21, 5751, building, 8445},
    };

    // Stock gameplay.sqlite definition projection. The AI registry has neither
    // a full-loyalty requirement analyzer nor a city identity effect analyzer.
    sqlite3* rawDatabase{};
    check(!sqlite3_open(":memory:", &rawDatabase), "open unit preferences");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(rawDatabase, sqlite3_close);
    check(!sqlite3_exec(rawDatabase, R"(
        CREATE TABLE Leaders(LeaderType, InheritFrom);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
        CREATE TABLE Difficulties(DifficultyType);
        CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
        CREATE TABLE AiFavoredItems(ListType, Item, Favored BOOLEAN, Value, StringVal, TooltipString);
        CREATE TABLE UnitPromotionClasses(PromotionClassType);
        CREATE TABLE BuildingModifiers(BuildingType, ModifierId);
        INSERT INTO BuildingModifiers VALUES ('BUILDING_MONUMENT','MONUMENT_LOYALTY'),
                                             ('BUILDING_MONUMENT','MONUMENT_CULTURE_AT_FULL_LOYALTY');
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_DEFAULT',NULL);
        INSERT INTO LeaderTraits VALUES ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT');
        INSERT INTO AiLists VALUES ('MinorCivUnitBuilds','MINOR_CIV_DEFAULT_TRAIT','UnitPromotionClasses',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems VALUES ('MinorCivUnitBuilds','PROMOTION_CLASS_RECON',1,-100,NULL,NULL);
        INSERT INTO UnitPromotionClasses VALUES ('PROMOTION_CLASS_RECON'),('PROMOTION_CLASS_MELEE'),('PROMOTION_CLASS_RANGED');
    )", nullptr, nullptr, nullptr), "stock minor recon preference");
    GameCore::Game::GlobalParameters parameters;
    UnitDefinitions defs;
    GameCore::Context::Globals::ms_pkParameters = &parameters;
    defs.addWeight("PSEUDOYIELD_UNIT_COMBAT", 1);
    auto& explorer = defs.addWeight("PSEUDOYIELD_UNIT_EXPLORER", 1);
    defs.addWeight("PSEUDOYIELD_GOLDENAGE_POINT", 1);
    const auto addUnit = [&](const char* name, const char* promotion, int cost, int moves,
                             int strength, int ranged, int range, bool zone) -> GameCore::Definition::Unit& {
        auto& category = defs.append(GetUnitPromotionClassDefinitions(), [&](auto& entry) {
            entry.SetPromotionClassType(promotion);
            entry.SetDatabaseRowId(entry.GetCollectionIndex() + 1);
        });
        return defs.append(GetUnitDefinitions(), [&](auto& entry) {
            entry.SetUnitType(name);
            entry.SetIsCanTrain(true);
            entry.SetDomain("DOMAIN_LAND");
            entry.SetPromotionClassReference(&category);
            entry.SetCost(cost);
            entry.SetBaseMoves(moves);
            entry.SetCombat(strength);
            entry.SetRangedCombat(ranged);
            entry.SetRange(range);
            entry.SetIsZoneOfControl(zone);
        });
    };
    addUnit("UNIT_SCOUT", "PROMOTION_CLASS_RECON", 30, 3, 10, 0, 0, true).SetPseudoYieldReference(&explorer);
    addUnit("UNIT_WARRIOR", "PROMOTION_CLASS_MELEE", 40, 2, 20, 0, 0, true);
    addUnit("UNIT_SLINGER", "PROMOTION_CLASS_RANGED", 35, 2, 5, 15, 1, false);
    defs.modifiers.resize(3);
    auto& global = defs.catalog.global_ai;
    global.m_defaultAiDiscount = 2;
    global.m_valueHorizons[unsigned(ValueHorizon::STANDARD)] = 100;
    global.m_unitEfficiencies.Initialize();
    const auto& matchups = global.GetUnitEfficiencyManager();
    constexpr GameCore::UnitTypes warrior{1}, ranged{2};
    check(matchups.GetEfficiency(warrior, warrior).raw == 256 && matchups.GetEfficiency(warrior, ranged).raw == 328 &&
          !defs.active.gameplay.calls, "stock Warrior previews without gameplay rolls");
    for (const char* name : {"YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"}) {
        defs.append(GetYieldDefinitions(), [&](auto& yield) {
            yield.SetYieldType(name);
            yield.SetDefaultValue(1);
        });
    }
    GameCore::Definition::Building_YieldChange culture;
    culture.SetYieldReference(GetYieldDefinitions().At(4));
    culture.SetYieldChange(1);
    auto& monument = defs.append(GetBuildingDefinitions());
    monument.SetBuildingType("BUILDING_MONUMENT");
    monument.SetPrereqDistrictReference(GetDistrictDefinitions().At(0));
    monument.m_YieldChanges.push_back(&culture);
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    const auto registerEffect = [&](const char* modifierType, const char* effectType) {
        auto factory = std::make_shared<Modifiers::EffectFactory>();
        factory->type = MakeHash(effectType);
        bindings.modifiers.effects.push_back(factory);
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), factory->type, MakeHash(modifierType)});
    };
    registerEffect("MODIFIER_SINGLE_CITY_ADJUST_YIELD_CHANGE", "EFFECT_ADJUST_CITY_YIELD_CHANGE");
    registerEffect("MODIFIER_SINGLE_CITY_ADJUST_IDENTITY_PER_TURN", "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN");
    GameEffects::Instance effects(objects, std::move(bindings));
    // The preference database lacks DynamicModifiers. Bind it after effects
    // initialization so it cannot replace the projected Monument registry.
    defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(rawDatabase);
    global.GetUnitPreferenceHandler().Initialize("UnitPromotionClasses", "PromotionClassType", FixedPoint{1},
                                                GetUnitPromotionClassDefinitions(), {});
    defs.active.effects = &effects;
    auto& system = effects.GetRequirementSystem();
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_FULL_LOYALTY", MakeHash("REQUIREMENT_CITY_HAS_FULL_LOYALTY")));
    system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{"REQUIRES_FULL_LOYALTY"}, "MONUMENT_FULL_LOYALTY_REQUIREMENTS",
        MakeHash("REQUIREMENTSET_TEST_ALL")));
    const auto add = [&](const char* id, const char* type, bool hasYield) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = id;
        definition->type = MakeHash(type);
        definition->arguments.emplace_back("Amount", "1", "ARGTYPE_IDENTITY", "", "");
        if (hasYield) {
            definition->subject_set = "MONUMENT_FULL_LOYALTY_REQUIREMENTS";
            definition->arguments.emplace_back("YieldType", "YIELD_CULTURE", "ARGTYPE_IDENTITY", "", "");
        }
        effects.GetModifierSystem().AddModifierDefinition(definition);
    };
    add("MONUMENT_CULTURE_AT_FULL_LOYALTY", "MODIFIER_SINGLE_CITY_ADJUST_YIELD_CHANGE", true);
    add("MONUMENT_LOYALTY", "MODIFIER_SINGLE_CITY_ADJUST_IDENTITY_PER_TURN", false);
    global.InitializeAnalyzers();
    const auto& list = global.GetBuildingModifierAnalyzers().at(0);
    check(list.size() == 2 && list[0].ModifierId == "MONUMENT_CULTURE_AT_FULL_LOYALTY" &&
          list[1].ModifierId == "MONUMENT_LOYALTY" && list[1].CollectionAnalyzer,
          "stock Monument links resolve in modifier ID order, including the unscored identity effect");
    const auto* data = dynamic_cast<const AdjustCityYieldEffect::YieldChangeData*>(list[0].EffectAnalyzerData);
    check(data && data->m_multiplier == 1 && data->m_yield == GameCore::YieldTypes{4} &&
          list[0].SubjectRequirementHash == MakeHash("MONUMENT_FULL_LOYALTY_REQUIREMENTS") &&
          !list[1].EffectAnalyzer, "stock Monument arguments and subject");

    auto& repairProject = defs.append(GetProjectDefinitions(), [](auto& row) {
        row.SetProjectType("PROJECT_REPAIR_OUTER_DEFENSES");
        row.SetIsOuterDefenseRepair(true);
    });
    global.m_projectModifiers.emplace_back();
    RepairEffects repairEffects;
    for (const auto& row : openings) {
        GameCore::Definition::Building_XP2 growthRows[2]{};
        growthRows[1].entertainment = 2; // Buildings.Entertainment for BUILDING_PALACE
        Fixture f;
        f.record.founded = row.turn;
        f.manager.units.resize(3);
        MinorCityCenter center(f);
        auto& owner = f.game.players[0];
        f.building_defs[0].rules.type_hash = monument.GetBuildingTypeHash();
        f.building_defs[0].rules.cost = 60;
        f.building_defs[0].rules.prerequisite_district = 0;
        const auto expect = [&](bool matches, const char* stage) {
            if (!matches) throw std::runtime_error(std::string(row.city) + " XP2 opening " + stage);
        };
        f.turns.players[0].valid = true;
        f.game.lists.alive = {0};
        owner.difficulty = 3;
        Military military;
        owner.military_ai = &military;
        auto& units = f.roster.grants;
        GameCore::Player::Congress congress;
        GameCore::Player::Stats stats{units.treasury, congress};
        stats.player = &units;
        units.statistics = &stats;
        PlayerPromotions promotions{f.gameplay, 1, {}, {}};
        init::UnitManager manager{units, f.training, promotions};
        units.unit_manager = &manager;
        f.training.major = false;
        f.costs.build_units = {0, 1, 2};
        for (const auto& entry : GetUnitDefinitions()) {
            const unsigned i = entry->GetCollectionIndex();
            f.costs.entries[i].cost = entry->GetCost();
            f.unit_defs[i].hash = entry->GetUnitTypeHash();
            f.unit_defs[i].domain = 2;
            f.unit_defs[i].combat = entry->GetCombat();
        }
        // Prince BonusMinorStartingUnits and StartEras.StartingMeleeStrengthMinor.
        f.config.start_era = MakeHash("ERA_ANCIENT");
        auto& start = f.config.start_eras.emplace_back(f.config.start_era, -4000);
        start.starting_melee_strength_minor = 25;
        start.starting_population_capital = 1;
        start.starting_amenities_capital = 0;
        units.max_melee = start.GetStartingMeleeStrengthMinor();
        f.config.participants = f.game.lists.ever_alive = {0};
        f.turns.players[0].alive = owner.ever_alive = true;
        owner.game = &f.game;
        if (!owner.player_signals) owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        auto& signals = owner.GetSignals();
        auto& map = center.map;
        auto& land = center.land;
        f.game.map_instance = &map;
        struct RestoreMap {
            GameCore::Map::Instance*& slot;
            GameCore::Map::Instance* previous;
            ~RestoreMap() { slot = previous; }
        } restoreMap{defs.catalog.game.map_instance, std::exchange(defs.catalog.game.map_instance, &map)};
        center.builder.definitions.resize(1);
        center.builder.definitions[0].camp = true;
        center.builder.areas.try_emplace(3);
        for (auto& tile : center.builder.tiles) tile.area = 3;
        GameCore::Unit::Sight::Manager sight{f.grants, f.rules, center.visibility};
        f.grants.unit_sight = &sight;
        f.grants.plot = [&](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot& plot) {
            return init::PlacementPlot{.area = 3, .terrain = f.rules.plots.at(plot.index).terrain};
        };
        f.grants.types.resize(GetUnitDefinitions().GetCount());
        f.grants.types[int(warrior)] = {.hash = f.unit_defs[int(warrior)].hash,
            .formation_class = MakeHash("FORMATION_CLASS_LAND_COMBAT"), .base_moves = 2, .combat = 20, .sight = 2,
            .zoc = true, .capture = true, .attack = true, .promotion_class = "PROMOTION_CLASS_MELEE"};
        // The count is stock. The two neighboring land plots are synthetic.
        for (const auto location : {f.workers[1].location, f.workers[2].location}) {
            const auto* soldier = f.grants.InitUnitByName(0, "UNIT_WARRIOR", location);
            expect(soldier && soldier->GetLocation() == location && soldier->GetType() == int(warrior) &&
                   center.visibility.GetVisibility(0).IsVisible(location), "placed Warrior sight");
        }
        DistrictConstruction::World sites{land, f.zones};
        GameCore::Formation::Instance formation;
        GameCore::Rules::Players::Shared::Instance placement{f.map, formation, units.movement.units, 0, 0};
        CityRangeAttack::DistrictStrength strength{f.grants, placement};
        Movement::Relations relations{1};
        GameCore::Definition::TargetTypeCollection types;
        Targets targets;
        targets.targetTypes = &types;
        targets.relations = &relations;
        owner.external_targets = &targets;
        expect(targets.Initialize(&owner, sites, strength), "target listeners");
        const auto& knowledge = owner.GetTargets().GetKnowledgeBase();
        const auto& own = knowledge.GetArmyKnowledge(GameCore::PlayerTypes{0});
        const auto checkWarriors = [&] {
            ArmyKnowledge::UnitInfoList observations;
            expect(own.Units(unsigned(warrior), observations) == 2 && observations[0].UnitId != observations[1].UnitId,
                   "two distinct Warrior observations");
            for (const auto& observation : observations) {
                const auto* soldier = units.FindByID(observation.UnitId);
                expect(soldier && soldier->GetID() == observation.UnitId && soldier->GetLocation() == observation.Location &&
                       soldier->health.damage == observation.KnownDamage && !observation.TurnsSinceObservation &&
                       observation.AreaId == 3 && observation.RegionId == UINT32_MAX &&
                       observation.MilitaryFormation == GameCore::MilitaryFormationTypes{0}, "fresh live Warrior");
            }
        };
        GameCore::Game::GreatPeople people;
        Score::Eras eraScores;
        eraScores.current.resize(1);
        Components::Context context;
        Components::Game registry{context, {}};
        registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, eraScores), "GameEras");
        registry.eras_index = 0;
        auto& eras = *GameCore::Game::Eras::Edit(registry);
        f.game.components = &registry;
        PlayerBuildingProduction buildings;
        buildings.build_buildings = {0};
        f.buildings.player = &buildings;
        f.buildings.game = &f.cities;
        f.buildings.city = &f.record;
        // Use the city's own rates instead of the detached fixture bonuses.
        f.manager.configure = {};
        f.record.plot_state.center = f.local.center;
        auto& rates = f.record.yields.emplace(f.record.city, f.record.citizens, f.queue, f.rules, f.record.plot_state);
        f.record.growth.buildings = growthRows;
        f.building_defs[1].capital = true;
        f.building_defs[1].rules.prerequisite_district = 0;
        rates.buildings.resize(2);
        rates.buildings[1].changes = {{1, 2}};
        int garrison = 0, damage = 0;
        TurnDistrict combat{0, garrison, damage};
        center.cityCenter.combat = &combat;
        OuterDefenseRepair repair{f.zoning.districts, repairEffects, 10, 0, row.turn, 3};
        f.projects.repair = &repair;
        f.project_defs[0] = repairProject;
        f.queue.project_multipliers_q8 = {256};
        auto& city = f.ai();
        expect(city.yields == &rates, "city-owned rates");
        MilitaryOffTurnTest::MinorPreferences(military, global, owner.difficulty);
        expect(!military.GetUnitPreference(GameCore::UnitPromotionClassTypes{0}).raw, "minor recon preference");
        auto& production = center.strategy.GetUnitProduction();
        f.control.check_time = [] { return Status::stop; };
        for (int turn = 1; turn <= row.turn; ++turn) {
            f.turns.turn = turn;
            f.control.BeginTurn();
            expect(f.control.DispatchOffTurn() && production.IsReady(), "off-turn production estimates");
            const auto* trained = std::ranges::find(production, warrior, &UnitEfficiencyInfo::UnitType);
            expect(trained != production.end() && trained->NumInUse == 2, "Warriors in the live roster");
            const int count = knowledge.GetNumKnownUnits(GameCore::PlayerTypes{0}, warrior);
            expect(count == (turn == 1 ? 0 : 2) && production.GetUnitEfficiency(warrior).raw == 256 &&
                   production.GetUnitEfficiency(ranged).raw == (turn == 1 ? 256 : 199), "combat estimates");
            if (turn == 2) {
                expect(count * matchups.GetEfficiency(warrior, warrior).raw == 512 &&
                       count * matchups.GetEfficiency(warrior, ranged).raw == 656, "observed efficiency totals");
                for (const auto& entry : production)
                    expect(!entry.EfficiencyAgainstAllEnemies.raw, "own observations at peace");
                checkWarriors();
            }
            // 0x212303a precedes the first activation scan at 0x21aaef1.
            signals.turn_activate.Emit(4, true);
            checkWarriors();
            for (int priority = 3; priority >= 0; --priority) signals.turn_activate.Emit(priority, true);
            if (turn < row.turn) {
                signals.turn_deactivate.Emit(-1);
                checkWarriors();
            }
        }
        expect(production.GetUnitEfficiency(ranged).raw == row.slingerAmount, "Slinger raw efficiency");

        // Placement sets starting amenities and population before the AI
        // analyzes the center. Only aggregate worked Production was captured.
        f.record.ChangeAmenitiesFromStartingEra(f.cities.GetStartingCapitalAmenities());
        f.record.city.population = f.cities.GetStartingCapitalPopulation();
        f.defs.terrain_changes = {{f.defs.terrains[0].GetTerrainTypeHash(), {py::production, row.baseProduction}}};
        f.record.citizens.AssignCitizenToWorkPlot(0, 0, false);
        const auto& growth = f.record.GetGrowth();
        const auto& economic = f.grants.economic;
        expect(growth.GetAmenitiesNeeded(f.record.city, economic) == 1 &&
               growth.GetAmenities(growth.sources, economic) == 0, "founding amenities");
        const auto projected = rates.CalculateYield(1, 0x15d11e18u);
        expect(rates.GetYieldFromTiles(1) == row.baseProduction * 256 &&
               projected.base.Value() == row.baseProduction * 256 &&
               projected.modifier.Value() == -2560, "tiles and happiness");
        const int output = rates.GetProductionYield(0x15d11e18u);
        expect(output == row.production && rates.GetProductionYield(0xd8a30267u) == output, "production");
        const auto rate = center.strategy.GetPlayerDiscount();
        const int horizon = global.GetHorizon(ValueHorizon::STANDARD);
        expect(rate.raw == 512 && horizon == 100, "discount and horizon");
        expect(!city.evaluators.empty(), "city plot evaluators");
        city.evaluators.front().Execute(0);
        // With zero discount, turns one to two isolate one turn of income.
        const int normalized[] = {0, 256, row.slingerIncome, 256};
        const int full[] = {0, 10834, row.slingerFull, 10834};
        int bids[4];
        for (int i = 0; i < 4; ++i) {
            const int delay = i == 3
                ? f.queue.GetTurnsLeft(building, f.building_defs[0].rules, output)
                : f.queue.GetTurnsLeft({Kind::unit, i}, {.cost = f.queue.GetUnitProductionCost(i, 0)}, output);
            expect(delay == row.delays[i], "completion estimate");
            const auto income = i == 3
                ? ValueManager::NormalizeYields(FixedPoint{culture.GetYieldChange()}, GameCore::YieldTypes{4}, &owner)
                : ValueManager::Value(GameCore::UnitTypes{i}, {}, 1, 2, owner, f.record);
            expect(income.raw == normalized[i], "normalized income");
            expect(ValueManager::DiscountIncomeStream(income, rate, horizon).raw == full[i] &&
                   ValueManager::DiscountIncomeStream(income, rate, delay).raw == row.delayed[i], "discount streams");
            if (i != 3) {
                bids[i] = city.UnitValue(i);
            } else {
                GameModifierAnalysis analysis;
                analysis.City = &f.record;
                analysis.CityId = f.record.GetComponentID();
                analysis.Building = GameCore::BuildingTypes{0};
                analysis.Player = &owner;
                analysis.DiscountRate = rate.raw / 256.0f;
                analysis.StartTurn = delay;
                analysis.TimeHorizon = horizon;
                AiMapChanges changes;
                auto factor = analysis;
                expect(GameEffectAnalyzer::AnalyzeModifier(factor, list[0], changes) &&
                       factor.Yield == GameCore::YieldTypes{-1} && factor.ExpectedBonusValue == row.cultureBonus,
                       "Culture modifier");
                factor = analysis;
                expect(!GameEffectAnalyzer::AnalyzeModifier(factor, list[1], changes) &&
                       factor.Yield == GameCore::YieldTypes{-1} && !factor.ExpectedBonusValue, "identity modifier");
                expect(ValueManager::ModifierValue(analysis, list, changes).raw == row.monumentModifier,
                       "Monument modifier subtotal");
                bids[i] = ValueManager::Value(analysis.Building, rate, delay, horizon, owner, f.record,
                                              PlotCoord::Default(), changes).raw;
            }
            expect(bids[i] == row.values[i], "discounted bid");
        }
        expect(city.BuildingValue(0, nullptr) == bids[3], "center Monument bid");
        expect(!repair.GetHighestOuterDefenseDamage() && !city.ProjectValue(0), "undamaged defenses");
        // Placement::Create adds the Palace after the evaluation, before
        // CheckProduction. The higher live rate must not reprice these bids.
        f.cities.SetAsCapital(f.record, true);
        f.cities.AddPalace(f.record);
        expect(f.record.buildings.HasBuilding(1) && growth.GetAmenities(growth.sources, economic) == 2 &&
               rates.GetYieldFromBuildings(1) == 2 * 256 &&
               rates.GetProductionYield(0xd8a30267u) == (row.baseProduction + 2) * 256,
               "Palace amenities and production");
        f.queue.CheckProduction();
        expect(f.queue.IsEmpty() && city.priority() == 2, "empty queue after founding check");
        int score = 0;
        expect(city.GetBestBuilding(score, true, false) == 0 && score == row.values[3], "best building");
        expect(city.GetBestProject(score) == 0 && !score, "best project");
        expect(city.GetBestUnit(score, true, false) == row.bestUnit - 20 && score == row.bestScore,
               "best ordinary unit");

        // stock-city-state-opening-production.qldSl5 first sees this city
        // at 0x1fcfaf2 with priority 2, then priority 1 and 0.
        const auto seed = f.gameplay.GetSeed();
        f.control.priority = 2;
        f.control.DoTurn(true, f.gameplay);
        expect(f.control.IsDoneTurn() && f.queue.GetSize() == 1 && f.queue.Front()->item == row.order &&
               city.defaultBuildValue().raw == row.orderScore, "queue order and score");
        expect(!f.queue.GetCurrentBuildProgress() && f.steps.empty(), "no production credit or city activation");
        expect(!f.gameplay.calls && f.gameplay.GetSeed() == seed, "unexpected gameplay draw");
        f.game.components = nullptr;
        owner.external_targets = nullptr;
    }
    global.m_projectModifiers.clear();
    defs.active.effects = nullptr;
}

void decisions() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    auto& m = f.manager;
    scores(a.unitValues(), {500, 0, 0, 0, 0});
    scores(a.buildingValues(), {500, 0, 0});
    scores(a.projectValues(), {500, 0});
    f.turns.players[0].human = true;
    a.QueueNextBuild();
    check(!q.Front(), "human skips production");
    f.turns.players[0].human = false;
    a.QueueNextBuild();
    a.QueueNextBuild();
    check(q.GetSize() == 1 && q.Front()->item == building, "building beats both ties and no append");
    q.Clear();
    a.buildingValues()[0].raw = 499;
    a.QueueNextBuild();
    check(q.Front()->item == unit, "unit beats tied project");
    q.Clear();
    a.projectValues()[0].raw = 800;
    a.QueueNextBuild();
    check(q.Front()->item == project && a.defaultBuildValue().raw == 800, "higher project");
    q.Clear();
    f.projects.banned = [](ProductionItem) { return true; };
    setEfficiencies(a, {{1, true, 1, 1}});
    f.turns.players[0].major = false;
    a.QueueNextBuild();
    check(!q.Front(), "minor receives no fallback");
    f.turns.players[0].major = true;
    a.QueueNextBuild();
    check(q.Front()->item == ProductionItem{Kind::unit, 1} && a.defaultBuildValue().raw == 800,
          "failed project goes directly to major fallback without changing the recorded value");
    q.Clear();
    check(!a.IsUnderThreat() && !a.DefensiveBuildsOnly(), "peace");
    a.setThreatState(GameCore::AI::Control::ControlPriority{0}, false);
    check(a.IsUnderThreat() && !a.DefensiveBuildsOnly(), "undamaged threat alone");
    f.world.state(f.record).garrison_damage = 3;
    m.buildings[1].defense = 1;
    a.buildingValues()[1].raw = 502;
    a.QueueNextBuild();
    check(a.DefensiveBuildsOnly() && q.Front()->GetBuildingType() == 1, "damaged garrison");
    a.setThreatState(GameCore::AI::Control::ControlPriority{-1}, false);
    m.war_footing = true;
    check(a.DefensiveBuildsOnly(), "war footing bypasses local threat");
}

void trees() {
    Fixture f;
    auto& a = f.ai();
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    Wonders::World land{builder};
    GameCore::Map::Instance map{f.map, land};
    f.game.map_instance = &map;
    GameCore::Definition::BehaviorTreeCollection rows;
    auto row = std::make_unique<GameCore::Definition::BehaviorTree>();
    row->SetTreeName("build");
    row->SetCollectionIndex(0);
    rows.push_back(std::move(row));
    Simulation::Test::BehaviorTreeGame treeGame;
    auto& factory = GameCore::AI::BehaviorTree::Factory::Edit();
    factory.configure(rows)[0].Initialize(1, factory.prototypeManager(), true);
    GameCore::AI::BehaviorTree::Manager manager;
    auto& player = f.game.players[0];
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.id = 0;
    player.game = &f.game;
    player.ai_control = &f.control;
    f.control.initialized = true;
    player.behavior_trees = &manager;
    manager.Initialize(&player);
    f.record.name = "Geneva";
    setCityEvent(a, 1, "build");
    scores(a.unitValues(), {7, 0, 0, 0, 0});
    scores(a.buildingValues(), {7, 0, 0});
    f.building_defs[0].technology = 3;
    a.CheckForUnitOrBuilding();
    check(a.eventTrees()[1] == none, "major decisions remain external");
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    a.CheckForUnitOrBuilding();
    a.CheckForUnitOrBuilding();
    auto* firstTree = manager.FindById(a.eventTrees()[1]);
    check(firstTree && firstTree->temporary() && firstTree->ownerName() == "City Geneva" &&
          firstTree->GetRequestPriority() == GameCore::AI::Control::ControlPriority{2} &&
          firstTree->GetTrigger().City == &f.record && firstTree->GetTrigger().Building == GameCore::BuildingTypes{0} &&
          firstTree->GetTrigger().Technology == GameCore::TechTypes{3} &&
          firstTree->GetTrigger().Unit1 == GameCore::UnitTypes{-1} && f.control.controllers.size() == 1,
          "speculative building wins tie and event deduplicates");
    manager.DestroyTree(a.eventTrees()[1], none);
    a.eventTrees()[1] = none;
    a.unitValues()[0].raw = 8;
    f.unit_defs[0].civic = 9;
    a.CheckForUnitOrBuilding();
    auto* next = manager.FindById(a.eventTrees()[1]);
    check(next && next->GetTrigger().Unit1 == GameCore::UnitTypes{0} &&
          next->GetTrigger().Building == GameCore::BuildingTypes{-1} &&
          next->GetTrigger().Civic == GameCore::CivicTypes{9} && !f.gameplay.calls, "missing unit civic");
    manager.DestroyTree(a.eventTrees()[1], none);
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(5)->Initialize(5, &callbacks);
    check(a.IsValidReservation({5, 80}) && !a.IsValidReservation({6, 80}) &&
          !a.IsValidReservation({}), "only live control IDs hold reservations");
    a.plots = {{{13, 8}, true, true, false, {70, 70}, {5, 70}},
               {{11, 8}, true, false, false, {100, 100}},
               {{10, 8}, false, true, true, {90, 90}}};
    auto where = center;
    check(a.GetBestDistrict(where, f.gameplay) == -1 && where == center && !f.gameplay.calls,
          "reject reserved ties and inaccessible plots without a draw");
    f.control.DestroyController(5);
    a.plots.push_back({{14, 8}, true, false, true, {69, 70}});
    check(a.GetBestDistrict(where, f.gameplay) == 1 && where == PlotCoord{14, 8} &&
          f.gameplay.calls == 2 && f.gameplay.seed == 3554416254u, "draw 0 retains then draw 1 replaces");
    f.zones[1].technology = 12;
    setCityEvent(a, 2, "build");
    a.CheckForDistrict(f.gameplay);
    a.CheckForDistrict(f.gameplay);
    const auto* district = manager.FindById(a.eventTrees()[2]);
    check(district && district->temporary() && district->GetTrigger().City == &f.record &&
          district->GetRequestPriority() == GameCore::AI::Control::ControlPriority{2} &&
          district->GetTrigger().District == GameCore::DistrictTypes{1} && district->GetTrigger().Plot &&
          &district->GetTrigger().Plot->plot == f.map.GetPlot(14, 8) &&
          district->GetTrigger().Technology == GameCore::TechTypes{12} &&
          f.gameplay.calls == 4 && f.gameplay.seed == 3596950572u, "district trigger draws once per tie");
    manager.DestroyTree(a.eventTrees()[2], none);
}

void economicContracts() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    Fixture f;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.ai_control = &f.control;
    f.game.player_to_index[0] = 0;
    f.game.grants = &f.grants;
    f.control.initialized = true;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    auto& city = f.ai();
    UnitDefinitions definitions;
    auto& buildingRow = definitions.append(GetBuildingDefinitions());
    buildingRow.SetPurchaseYield("YIELD_GOLD");
    buildingRow.SetCost(30);
    f.completion.definition_cost = f.building_defs[0].rules.cost = 30;
    auto& economy = f.manager.economy;
    GameCore::Game::GreatPeople people;
    economy.bindSavings({3, 4, 1, 1}, GameCore::YieldTypes{2}, people);
    check(economy.Initialize(&player), "economic receiver initialized");
    auto& signal = player.GetSignals().turn_activate;
    const auto subscribers = player.GetSignals().received_new_contract.GetSubscriptionCount();
    Control::Factory factory;
    auto raw = factory.CreateContract(Control::ContractType::CreateUnit);
    auto buildingRequest = raw.As<Control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{0}, center, player, 17, Control::ControlPriority{1}, 0, first);
    buildingRow.SetIsRequiresPlacement(true);
    check(!economy.ReceiveContract(buildingRequest) && !buildingRequest->Execute(economy),
          "placement requirement blocks both validation and direct purchase");
    buildingRow.SetIsRequiresPlacement(false);
    buildingRow.SetPurchaseYield("YIELD_FAITH");
    check(!buildingRequest->Validate(economy), "faith production is not a gold contract");
    buildingRow.SetPurchaseYield("YIELD_GOLD");
    f.control.SubmitContract(buildingRequest);
    check(buildingRequest->GetProgress() == Progress::CP_ACCEPTED && economy.contracts().size() == 1 &&
          !economy.TryPurchaseBuilding(nullptr, GameCore::BuildingTypes{0}),
          "the economic listener takes a gold building request that needs a city");
    // The gold yield has weight 0.5. A 120-gold building needs a bid of at least 15.
    scores(city.buildingValues(), {15 * gold - 1});
    economy.balance() = 600;
    economy.setSavings({241, 0, 0, 359});
    check(!buildingRequest->Execute(economy), "below a quarter of normalized cost");
    ++city.buildingValues()[0].raw;
    economy.setSavings({240, 60, 0, 300});
    check(!buildingRequest->Execute(economy), "both secondary limits are strict");
    economy.setSavings({0, 120, 0, 480});
    check(!buildingRequest->Execute(economy), "combined savings must exceed the quote");
    economy.setSavings({241, 0, 0, 359});
    f.turns.players[0].active = false;
    check(!buildingRequest->Execute(economy) && economy.balance() == 600, "inactive command preserves the budget");
    f.turns.players[0].active = true;
    check(buildingRequest->Execute(economy) && buildingRequest->GetProgress() == Progress::CP_COMPLETED &&
          f.record.buildings.HasBuilding(0) && economy.balance() == 480 && economy.savings()[0] == 121 &&
          f.purchase.treasury.GetGoldBalance() == 480 * gold, "normalized equality buys out of excess slush");

    Military military;
    GrandStrategic strategy;
    player.military_ai = &military;
    strategy.bind(player);
    strategy.unitPriorityBoosts().assign(3, 0);
    auto submit = [&](int type, int priority, unsigned required) {
        auto& row = definitions.append(GetUnitDefinitions());
        row.SetPurchaseYield("YIELD_GOLD");
        row.SetIsStackable(true);
        row.SetCost(30);
        auto unit = factory.CreateContract(Control::ContractType::CreateUnit);
        auto handle = unit.As<Control::UnitRequestContract>()->Initialize(GameCore::UnitTypes{type}, player, 19,
            Control::ControlPriority{priority}, 0, required, false);
        f.control.SubmitContract(handle);
        check(handle->GetProgress() == Progress::CP_ACCEPTED, "unit admitted through the shared control signal");
        return handle;
    };
    auto low = submit(0, 1, first);
    auto early = submit(1, 3, first + 1);
    auto late = submit(2, 3, first);
    f.purchase.treasury.SetGoldBalance(240 * gold);
    economy.balance() = 240;
    economy.setSavings({0, 240, 0, 0});
    signal.Emit(2, true);
    signal.Emit(3, false);
    check(f.purchased.empty() && economy.contracts().size() == 4,
          "priority mismatch and repeat activation leave the queue alone");
    signal.Emit(3, true);
    check(f.purchased == std::vector<int>{1} && early->GetProgress() == Progress::CP_COMPLETED &&
          late->GetProgress() == Progress::CP_ACCEPTED && low->GetProgress() == Progress::CP_ACCEPTED &&
          economy.contracts().size() == 3 && economy.balance() == 120 &&
          f.purchase.treasury.GetGoldBalance() == 120 * gold,
          "stable priority order buys the first tied unit from any city when its required city is gone");
    low->CancelContract();
    signal.Emit(3, true);
    check(economy.contracts().size() == 1 && economy.contracts()[0] == late.get() &&
          f.purchased.size() == 1 && !f.gameplay.calls && !f.map_random.calls,
          "next pass drops completed and cancelled requests and retries only affordable orders");
    economy.Uninitialize();
    check(economy.contracts().empty() && player.GetSignals().received_new_contract.GetSubscriptionCount() + 1 == subscribers,
          "uninitialization releases the pending handle and receipt signal");
    player.grand_strategic_ai = nullptr;
    player.military_ai = nullptr;
}

void economicTribes() {
    namespace ops = Simulation::PlayerOperations;
    namespace control = GameCore::AI::Control;
    Fixture f;
    UnitDefinitions definitions;
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.id = 0;
    player.ai_control = &f.control;
    f.game.player_to_index[0] = 0;
    f.game.grants = &f.grants;
    f.control.initialized = true;
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    auto& city = f.ai();
    auto& economy = f.manager.economy;
    auto& units = f.roster.grants;
    auto& treasury = units.treasury;
    GameCore::Game::GreatPeople people;
    people.classes.resize(1);
    people.individuals.push_back({0, 0});
    people.present.push_back({0, -1, 0, 0, 0});
    GreatPeople::Player minor{0, true, false, false};
    int spawns = 0;
    minor.has_spawn_location = [&](int type) { ++spawns; return type == 0; };
    GameCore::Player::GreatPeoplePoints points{people, &minor};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, units.techs, treasury, f.culture, units.culture, influence, resources};
    upkeep.great_people.emplace(points, f.defs.types);
    f.roster.manager.upkeep = &upkeep;
    economy.bindSavings({3, 4, 1, 1}, GameCore::YieldTypes{2}, people);
    check(economy.Initialize(&player), "minor economic receiver");
    economy.PurchaseGreatPeople();
    check(spawns == 2 && !points.CanEarnPoints() && people.present.front().player == -1 &&
          treasury.GetGoldBalance() == 600 * gold, "both eligibility checks reject even a free Great Person");

    auto& actor = f.game.players[63];
    actor.id = 63;
    actor.game = &f.game;
    f.config.slots[63].level = init::barbarian;
    control::Manager ai;
    ai.initialized = true;
    actor.ai_control = &ai;
    actor.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::BehaviorTree::Manager trees;
    actor.behavior_trees = &trees;
    trees.Initialize(&actor);
    const control::ControlPriority priority{3};
    auto& raid = trees.install(0x10001, "Raid", 0, priority);
    auto& attack = trees.install(0x20002, "Attack", 0, priority);
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.CityId.SetOwner(GameCore::PlayerTypes(0));
    raid.AssignTrigger(trigger);
    trigger.CityId.SetOwner(GameCore::PlayerTypes(1));
    trigger.City = &f.record;
    attack.AssignTrigger(trigger);

    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    f.game.GetSignals().build = &builder;
    std::vector<NpcUnitDefinition> unitTypes;
    NpcPlayer npc{63, f.rules, unitTypes};
    GameCore::Barbarian::ClansManager clans{100, 1, 0};
    GameCore::Barbarian::Manager manager;
    manager.player = &npc;
    manager.clans = &clans;
    manager.BindCamps(builder);
    f.grants.barbarians = &manager;
    manager.names = {{0}, {1}};
    manager.types = {{.bribe_cost = 1, .bribe_interval = 2},
                     {.bribe_cost = 480, .bribe_interval = 5, .bribe_points = -2}};
    manager.tribes.resize(2);
    for (int i = 0; i < 2; ++i) {
        auto& tribe = manager.tribes[i];
        tribe.index = tribe.name = i;
        tribe.camp = f.map.GetPlot(2 + i, 2)->location;
        tribe.alive = true;
        tribe.stats.resize(64);
        tribe.bribes.resize(64);
    }
    auto& raider = manager.tribes[0];
    auto& attacker = manager.tribes[1];
    attacker.conversion = 7;
    raider.raiding_tree = raid.GetTreeId();
    attacker.attack_tree = attack.GetTreeId();
    check(manager.GetAttackingTribe(0) == &attacker && manager.GetRaidingTribe(0) == &raider,
          "city pointer overrides component owner, raid falls back to component owner");

    ClanOperations rules{manager, builder};
    GameCore::Unit::Manager lifetime{f.cities};
    TribeLifecycle lifecycle{rules, lifetime};
    lifecycle.Bind();
    GameCore::Player::Operations::Manager registry;
    registry.Initialize({.bribe = [&] { return GameCore::Player::Operations::BribeClan::Create(rules); }});
    struct Effects : ops::Effects {
        std::string events;
        void ReportOperation(int owner, unsigned hash) override {
            check(owner == 0 && hash == ClanOperations::bribe, "minor paid the clan");
            events += 'R';
        }
        void UpdateEndTurnBlockingState(int owner) override {
            check(owner == 0, "minor command tail");
            events += 'B';
        }
    } effects;
    ops::Manager orders{registry, effects, 0, false, false, false, false};
    Messages::Manager messages;
    messages.Initialize();
    int attempts = 0;
    messages.BindPlayerOperations([&](int owner) {
        ++attempts;
        orders.turn_active = f.turns.players.at(owner).IsTurnActive();
        orders.strategic_commands = f.turns.IsAllowStrategicCommands(owner);
        return &orders;
    });
    f.game.messages = &messages;
    GameCore::Game::Capabilities::Manager capabilities;
    f.game.capability_manager = &capabilities;
    auto activate = [&] { player.GetSignals().turn_activate.Emit(3, true); };
    activate();
    check(!attempts && spawns == 4, "unthreatened city skips both targets");
    city.setThreatState(control::ControlPriority{0}, false);
    f.turns.players[0].active = false;
    economy.PayOffTribes();
    check(attempts == 2 && effects.events.empty(), "inactive request falls through to raid");
    f.turns.players[0].active = true;
    activate();
    check(attempts == 3 && effects.events.empty() && treasury.GetGoldBalance() == 600 * gold,
          "disabled clans reject after dispatch without a second attempt");
    capabilities.Initialize(Capabilities::Rules{{0x6e293fcc}});
    treasury.SetGoldBalance(480 * gold - 1);
    economy.PayOffTribes();
    check(attempts == 4 && !raider.bribes[0] && effects.events.empty() &&
          treasury.GetGoldBalance() == 480 * gold - 1, "unaffordable attack does not buy the cheaper raid");

    auto& row = definitions.append(GameCore::Definitions::GetBuildingDefinitions());
    row.SetPurchaseYield("YIELD_GOLD");
    row.SetCost(30);
    f.completion.definition_cost = f.building_defs[0].rules.cost = 30;
    scores(city.buildingValues(), {15 * gold});
    control::Factory factory;
    auto raw = factory.CreateContract(control::ContractType::CreateUnit);
    auto contract = raw.As<control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{0}, center, player, 17, control::ControlPriority{1}, 0, first);
    f.control.SubmitContract(contract);
    treasury.SetGoldBalance(600 * gold);
    economy.balance() = 600;
    economy.setSavings({241, 0, 0, 359});
    spawns = 0;
    clans.bribed = [&](auto& tribe, int owner) {
        check(&tribe == &attacker && !owner && spawns == 2 && f.record.buildings.HasBuilding(0) &&
              !treasury.GetGoldBalance() && economy.balance() == 480, "contract and eligibility before bribe");
        effects.events += 'A';
    };
    activate();
    check(effects.events == "ARB" && attempts == 5 && attacker.bribes[0] == 5 && attacker.conversion == 5 &&
          attacker.GetStats(0).counts[2] == 1 && !raider.bribes[0] && attacker.attack_tree == UINT32_MAX &&
          economy.savings()[0] == 121 && economy.savings()[3] == 359 && economy.balance() == 480,
          "attack wins over earlier raid, only the contract debits savings");
    check(attack.CheckForDestroy(priority) && !raid.CheckForDestroy(priority), "only attacker tree marked");
    clans.bribed = {};
    treasury.SetGoldBalance(gold);
    economy.PayOffTribes();
    check(!treasury.GetGoldBalance() && raider.bribes[0] == 2 && raid.CheckForDestroy(priority) &&
          effects.events == "ARBRB", "no attacker, pay the raid");
    activate();
    check(economy.balance() == 0 && economy.savings()[3] == 0 && !f.gameplay.calls && !f.map_random.calls,
          "next activation reconciles clan debits without RNG");
    economy.Uninitialize();
    f.roster.manager.upkeep = nullptr;
    messages.Uninitialize();
    check(!messages.FindPlayerOperations(0), "uninitialization detaches the operation receiver");
}

void purchases() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    auto& e = m.economy;
    auto& treasury = f.purchase.treasury;
    e.balance() = 600;
    e.setSavings({60, 60, 180});
    check(!e.TryPurchaseUnit(nullptr, GameCore::UnitTypes{0}, GameCore::MilitaryFormationTypes{0}), "strict savings threshold");
    e.savings()[0].raw = 240 * gold;
    check(!e.TryPurchaseUnit(&f.record, GameCore::UnitTypes{0}, GameCore::MilitaryFormationTypes{0}) && treasury.GetGoldBalance() == 600 * gold,
          "both strict secondary thresholds equal");
    ++e.savings()[1].raw;
    check(e.TryPurchaseUnit(nullptr, GameCore::UnitTypes{0}, GameCore::MilitaryFormationTypes{0}) && e.savings()[0].raw == 180 * gold + 1 &&
          e.savings()[1].raw == 0 && e.balance().raw == 480 * gold && treasury.GetGoldBalance() == 480 * gold,
          "normal purchase spends military first");
    a.setThreatState(GameCore::AI::Control::ControlPriority{1}, false);
    e.setSavings({40, 20, 100});
    e.balance() = 120;
    f.turns.players[0].active = false;
    check(!e.TryPurchaseUnit(&f.record, GameCore::UnitTypes{0}, GameCore::MilitaryFormationTypes{0}) && e.savings()[0].raw == 40 * gold, "paused by command gate");
    f.turns.players[0].active = true;
    check(e.TryPurchaseUnit(&f.record, GameCore::UnitTypes{0}, GameCore::MilitaryFormationTypes{0}) && e.balance().raw == 0 &&
          std::ranges::equal(e.savings(), std::array<GameCore::FixedPoint, 4>{0, 0, 40, 0}), "threat uses balance equality and savings in order");
    e.balance() = 240;
    f.purchased.clear();
    setEfficiencies(a, {{0, true, 1, 1}, {1, true, 0, 0}});
    f.queue.entries.push_back({project});
    f.training.requirements = [&](Int i, Int, bool) { return i || f.purchased.empty(); };
    check(a.DoTurn(1) && f.purchased.empty(), "wrong priority does nothing");
    check(a.DoTurn(2) && f.purchased == std::vector<Int>{0, 1} && e.balance().raw == 0 &&
          e.savings()[2].raw == 0 && treasury.GetGoldBalance() == 120 * gold && f.gameplay.calls == 0,
          "reselect after each purchase, uncovered cost deducted once");
    Int reads = 0;
    f.training.requirements = [&](Int, Int, bool) { ++reads; return true; };
    f.turns.players[0].human = true;
    e.balance() = 120;
    check(a.DoTurn(2) && reads == 2 && f.purchased.size() == 2, "selection precedes human gate");
    a.DoTurnDeactivate(2);
    check(e.balance().raw == 120 * gold && f.queue.Front()->item == project, "city deactivation has no effects");
}

void freeCityTargets() {
    using namespace GameCore::AI;
    using namespace GameCore::Definitions;
    UnitDefinitions definitions;
    GameCore::Game::GlobalParameters rules;
    GameCore::Context::Globals::ms_pkParameters = &rules;
    definitions.append(GetUnitDefinitions(), [](auto& row) {
        row.SetUnitType("UNIT_WARRIOR");
        row.SetCombat(20);
    });
    for (const auto* name : {"TARGET_FRIENDLY_CITY", "TARGET_LOW_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT"})
        definitions.append(GetTargetTypeDefinitions(), [name](auto& row) { row.SetTargetType(name); });

    Fixture f;
    MinorCityCenter city(f);
    f.config.slots[0].level = init::free_cities;
    f.config.slots[0].SetAsAI();
    f.config.slots[1].level = init::major;
    f.config.participants = f.game.allocation = f.game.lists.alive = {0, 1};
    f.game.lists.majors = {1};
    for (int id : f.config.participants) {
        f.game.player_to_index[id] = id;
        f.game.turn_state(id).valid = true;
        check(f.game.InitializePlayerInstance(id, 0), "live Free Cities and opposing player startup");
    }
    auto& owner = f.game.players[0];
    owner.grand_strategic_ai = nullptr;
    owner.ai_control = &f.control;
    owner.districts = &f.zone_player;
    f.record.identity.original_owner = 1;
    f.world.RefreshViews();
    f.record.yields.emplace(f.record.city, f.record.citizens, f.queue, f.rules, f.local);
    f.record.resources.Initialize(f.record, f.cities.plots);
    f.queue.entries.push_back({project});
    auto& build = f.ai();

    auto& map = city.map;
    auto& land = city.land;
    definitions.catalog.game.map_instance = f.game.map_instance = &map;
    const auto area = map.EditAreas().Add()->GetID();
    city.builder.areas.try_emplace(area);
    for (auto& tile : city.builder.tiles) tile.area = area;
    city.builder.definitions.resize(1);
    city.builder.definitions[0].camp = true;
    DistrictConstruction::World sites{land, f.zones};
    f.zone_player.sites = &sites;
    sites.players[0] = &f.zone_player;
    GameCore::District::Combat combat{200};
    combat.damage = 1;
    city.cityCenter.defenses = &combat;
    city.cityCenter.id = 0x10007;
    city.cityCenter.SetCity(f.record);
    f.zone_player.districts.emplace(city.cityCenter.id, &city.cityCenter);
    auto& plot = f.cities.plots.at(f.local.center);
    plot.owner = 0;
    plot.SetDistrict(city.cityCenter.id);
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, f.roster.grants.movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Movement::Occupants{}; };
    const int bonuses[]{0, 0};
    CityRangeAttack::DistrictStrength strength{f.grants, placement, {}, bonuses};
    f.manager.district_strength = &strength;
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy participants[2];
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    relations.war_types[0] = 0;
    InfluenceMap influence;
    influence.Initialize(&owner);
    influence.bindGeneration(sites, relations, &strength);
    owner.influence_map = &influence;
    Targets targets;
    targets.relations = &relations;
    owner.external_targets = &targets;
    owner.InitializeAiSystems();
    check(!targets.IsInitialized(), "Free Cities waits for global AI");
    definitions.catalog.global_ai.m_eState = InitializationState::INITIALIZED;
    owner.InitializeAiSystems();
    owner.InitializeAiSystems();
    Military military;
    owner.military_ai = &military;
    military.bind(owner);
    const auto& knowledge = owner.GetTargets().GetKnowledgeBase();
    const auto& army = knowledge.GetArmyKnowledge(GameCore::PlayerTypes{1});
    check(targets.boundTo(owner) && !targets.GetReleaseTurn() && army.size() == 1 && !army[0] &&
          f.control.IsInitialized() && !owner.GetSignals().turn_activate.Empty() &&
          !owner.GetSignals().turn_deactivate.Empty(),
          "one priority-four observer, no barbarian release delay and an empty participant army");

    auto& enemy = f.grants.State(1);
    enemy.max_melee = 20;
    f.grants.types = {{.combat = 20}};
    constexpr unsigned id = 0x10001;
    const auto at = f.workers[1].location;
    auto& unit = enemy.units.try_emplace(id, 1, 0, id).first->second;
    unit.operations.location = at;
    auto& moving = enemy.movement.units[id];
    moving.owner = 1;
    moving.type = 0;
    moving.base_moves = 2;
    moving.domain = 2;
    moving.combat = unit.health.combat = 20;
    f.grants.occupants.AddUnit({PlayerTypes(1), id, ComponentID::UNIT}, at, 0, f.map);
    auto& view = city.visibility.EditVisibility(0);
    view.SetGroupVisibilityCount(Visibility::combined, f.map.GetPlotIndex(at), 1);
    const int repair = f.map.GetPlotIndex(f.workers[2].location);
    f.rules.plots.at(repair).improvement = 0;
    f.rules.plots.at(repair).pillaged = true;
    const std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{0, f.rules, units};
    npc.live = &owner;
    Components::Context registryContext;
    Components::Game registry{registryContext, {}};
    registry.free_cities_index = 0;
    registry.AddComponent(GameCore::FreeCities::Manager::CreateComponent(), "FreeCitiesManager");
    f.game.components = &registry;
    auto& free = *GameCore::FreeCities::Manager::Edit(registry);
    free.player = &npc;
    FreeCitySite site{f.queue, f.record.buildings, {repair}};
    free.city_at = [&](PlotCoord location) { return location == center ? &site : nullptr; };
    auto& rebel = free.cities.emplace_back();
    rebel.location = center;
    rebel.alive = true;
    rebel.turns_since_unit = 4;
    f.control.InitializePostLoad();
    f.control.InitializePostLoad();
    check(f.control.update.size() == 2 && f.control.finish.empty(), "Targets and City poll without an extra end slot");
    f.control.DoTurnActivate(false, f.gameplay);
    check(!army[0] && !knowledge.NumKnownCities() && rebel.turns_since_unit == 4,
          "reactivation skips both the free unit timer and observations");
    f.control.DoTurnActivate(true, f.gameplay);
    check(!f.gameplay.calls && !rebel.turns_since_unit && army[0] == 1 && army.GetUnit(0, 0) == id &&
          knowledge.NumKnownCities() == 1 && knowledge.GetKnownCity(0u).GetId() == f.record.GetComponentID() &&
          std::ranges::equal(targets.GetOperationStartPoints(), std::vector{center}) && build.GetCityThreat() == 2 &&
          !build.underAttack() && f.queue.Front()->item == project && f.steps.empty(),
          "repair sees the old list, priority four observes a Warrior and priority two stores city threat only");
    // The camp scenario supplies its relation table to both the city and target scan.
    f.manager.district_relations = &relations;
    f.game.player_lifecycle.diplomacy = nullptr;
    auto& operation = military.install(0x10001, owner);
    operation.editTarget().Enemy = GameCore::PlayerTypes{1};
    operation.editTarget().Location = at;
    operation.editTreeControlId() = 0x10002;
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(operation.GetTreeControlId())->Initialize(operation.GetTreeControlId(), &callbacks);
    combat.damage = 0;
    build.DoTurnActivate(2, false, f.gameplay);
    check(build.GetCityThreat() == -1, "undamaged Free Cities garrison defers to its nearby operation");
    f.control.DestroyController(operation.GetTreeControlId());
    build.DoTurnActivate(2, false, f.gameplay);
    check(build.GetCityThreat() == 2 && !f.gameplay.calls,
          "Free Cities rechecks the observed army after losing its operation controller");
    f.game.player_lifecycle.diplomacy = &diplomacy;
    f.manager.district_relations = nullptr;
    const auto high = std::ranges::find(targets.GetTargetList(), AiTargetType{2}, &AiTarget::TargetType);
    check(high != targets.end() && high->TargetId.GetID() == id && rebel.NearbyTarget(owner, *high) &&
          !rebel.NearbyTarget(owner, *targets.begin()), "own city promotes the nearby enemy to high priority");
    unit.health.damage = 17;
    f.control.DoTurnDeactivate(false);
    ArmyKnowledge::UnitInfoList observed;
    check(army.Units(0, observed) == 1 && observed[0].KnownDamage == 17 && !observed[0].TurnsSinceObservation,
          "deactivation refreshes the army without advancing observation age");
    rebel.turns_since_unit = 4;
    f.control.DoTurnActivate(true, f.gameplay);
    check(f.gameplay.calls == 1 && !rebel.turns_since_unit, "live threat suppresses repair and draws a military class");
    f.game.components = nullptr;
    const auto threat = std::ranges::find(targets.GetTargetList(), AiTargetType{2}, &AiTarget::TargetType);
    check(threat != targets.end(), "second activation recollects the high-priority target");
    unit.operations.location = {17, 8};
    check(rebel.NearbyTarget(owner, *threat), "live unit at five is inside the repair exclusion");
    unit.operations.location = {18, 8};
    check(!rebel.NearbyTarget(owner, *threat), "distance six uses the current position instead of the target snapshot");
    f.grants.occupants.RemoveUnit({PlayerTypes(1), id, ComponentID::UNIT}, at, 0);
    enemy.units.erase(id);
    check(!rebel.NearbyTarget(owner, *threat), "a removed unit no longer blocks repairs");
    auto& replacement = enemy.units.try_emplace(0x20001, 1, 0, 0x20001).first->second;
    replacement.operations.location = at;
    check(rebel.NearbyTarget(owner, *threat), "a recycled slot resolves the current unit");
    enemy.units.erase(0x20001);
    rebel.turns_since_unit = 4;
    rebel.OnTurnActivate(free, f.gameplay);
    check(f.gameplay.calls == 1 && !rebel.turns_since_unit, "stale target permits repair without another draw");
    f.game.player_lifecycle.diplomacy = nullptr;
    military.Uninitialize();
    owner.military_ai = nullptr;
    const auto buildId = build.GetComponentID().GetID();
    f.game.UninitializePlayerInstance(0);
    check(!f.manager.IsInitialized() && !f.manager.Find(buildId) && !f.record.HasCityBuildAI(),
          "player shutdown disconnects the city manager and releases the city's AI");
    check(!owner.player_signals && !targets.IsInitialized() && !army.size() && !knowledge.NumKnownCities() &&
          targets.GetOperationStartPoints().empty() && !targets.GetTargetList().size() &&
          f.game.GetSignals().plot_revealed.Empty(), "shutdown detaches observations before signal destruction");
    owner.external_targets = nullptr;
    owner.influence_map = nullptr;
    definitions.catalog.game.map_instance = f.game.map_instance = nullptr;
}

void observe(Fixture& f, GameCore::AI::Targets& targets) {
    auto& player = f.game.players[0];
    auto& city = f.record;
    const auto index = f.local.center;
    f.game.allocation = {0};
    f.game.grants = &f.grants;
    f.game.turn_state(0).valid = f.game.turn_state(0).alive = true;
    GameCore::Map::Improvement::Builder builder(f.cities, f.rules);
    Simulation::Wonders::World terrain{builder};
    GameCore::Map::Instance map{f.map, terrain};
    auto& visibility = map.EditPlayerVisibility();
    visibility.Initialize(44, 26, true, false);
    visibility.InitializePlayer(0);
    f.game.visibility = &visibility;
    auto& view = visibility.EditVisibility(0);
    f.world.loyalty.resize(1);
    auto& owner = f.world.loyalty.front();
    owner.id = 0;
    owner.major = false;
    owner.minor = true;
    f.world.pressure.map = &f.map;
    f.world.pressure.alive = f.world.loyalty;
    f.cities.identities = &f.world.pressure;

    Simulation::DistrictConstruction::World sites{terrain, f.zones};
    sites.players[0] = &f.zone_player;
    sites.city_defenses = [](const GameCore::City::Instance&) { return CityDefenses{false, {}, 100, 17}; };
    GameCore::Formation::Instance formation{};
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, f.grants.State(0).movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Simulation::Movement::Occupants{}; };
    f.grants.State(0).max_melee = 32;
    Simulation::CityRangeAttack::DistrictStrength strength{f.grants, placement};
    f.defs.districts = {{py::city_center}, {301}};
    f.defs.resources = {{400, 500, "bonus"}, {401, 501, "strategic"}};
    f.defs.conditions.push_back(py::Condition{401, true});
    f.plot_player.unlocked = {true, false};
    f.rules.cities.push_back(f.local);
    city.yields.emplace(city.city, city.citizens, city.queue, f.rules, f.local);
    city.yields->locked = true;
    city.yields->cache = {0, 3 * 256 + 255, 0, 256, -1, 0};
    city.resources.Initialize(city, f.cities.plots);
    city.city.population = 10;
    city.identity.loyalty_q8 = 89 * 256 + 1;
    city.identity.last_change_q8 = -99;
    city.identity.occupied = true;
    f.building_defs[1].rules.wonder = true;
    Simulation::Relics::Buildings works{city.identity, city.buildings};
    works.works.emplace_back(1, std::vector<Simulation::Relics::Slot>{{0, 8}, {0, -1}, {1, 4}});
    f.buildings.great_works = &works;
    py::DistrictState state{0, true};
    GameCore::District::Combat combat{200};
    DistrictWork district{state, index};
    district.defenses = &combat;
    district.id = 0x10007;
    district.SetCity(city);
    f.zone_player.districts.emplace(district.id, &district);
    auto& attributes = f.cities.plots.at(index);
    attributes.owner = 0;
    attributes.SetDistrict(district.id);
    f.rules.plots.at(index).owner = 0;
    f.rules.plots.at(index).district = &state;
    auto local = [&](int direction, int resource, int improvement, bool pillaged = false) {
        auto i = f.map.GetAdjacentPlot(center, direction)->index;
        auto& plot = f.rules.plots.at(i);
        plot.resource = resource;
        plot.improvement = improvement;
        plot.pillaged = pillaged;
        f.cities.plots.at(i).owner = 0;
        f.cities.plots.at(i).working = city.key;
        return i;
    };
    const auto improved = local(0, 0, 1);
    local(1, 0, -1);
    local(2, 0, 1, true);
    local(3, 1, 2);
    f.cities.plots.at(local(4, 0, 1)).working.reset();
    std::vector<int> counts{9};
    city.resources.GetLocalResourceTypes(counts, true);
    check(counts == std::vector<int>{9}, "mismatched counts remain untouched");
    counts.resize(2);
    city.resources.GetLocalResourceTypes(counts, false);
    check(counts == std::vector<int>({3, 0}), "visible resources at working plots include pillaged and bare tiles");

    GameCore::AI::CityKnowledge fresh(GameCore::Player::CityID{GameCore::PlayerTypes{0}, first}, city);
    check(fresh.m_turnsSinceObservation == -1 && fresh.GetPopulation() == 0 &&
          fresh.GetOwnedResources().get() == std::vector<int>({0, 0}) && !fresh.GetNumDefenses() &&
          !fresh.GetNumWonders(f.building_defs), "unseen city starts with empty observations");
    const GameCore::BuildingTypes wonder{1};
    f.defs.buildings.resize(city.buildings.entries.size());
    auto& site = f.rules.plots.at(improved);
    site.owner = 0;
    site.city_id = city.key.id;
    f.cities.plots.at(improved).SetOwningCity(city.key);
    const auto location = f.map.GetPlot(improved)->GetLocation();
    Wonders::SetWonderType(site, 1);
    city.buildings.entries[1].location = -1;
    fresh.Update(wonder, PlotCoord::Default(), builder);
    check(fresh.TimeSinceSeen() == -1 && !fresh.GetNumWonders(f.building_defs), "missing wonder plot ignored");

    {
        f.game.map_instance = &map;
        GameCore::AI::Targets live;
        auto& signal = f.game.GetSignals().plot_revealed;
        f.config.slots[0].level = init::major;
        check(!live.Initialize(&player, sites, strength) && signal.Empty(), "major target decisions stay external");
        f.config.slots[0].level = Simulation::Religion::minor_level;
        check(live.Initialize(&player, sites, strength) && live.IsInitialized() && !signal.Empty(),
              "minor subscribes before its first activation");
        GameCore::Unit::Instance foreign{1, 0, 18};
        signal.Emit(&foreign, f.map.GetPlot(index));
        GameCore::Unit::Instance scout{0, 0, 19};
        f.grants.State(0).movement.units[scout.id].domain = 2;
        GameCore::Unit::Sight::Manager vision{f.grants, f.rules, visibility};
        const std::vector<GameCore::Unit::Sight::PlotEntry> disk{{static_cast<unsigned>(index), 1}};
        const auto& observed = live.GetKnowledgeBase();
        f.rules.plots.at(index).district = nullptr;
        vision.DoUpdateMap(scout, location, disk, true);
        check(view.IsVisible(index) && !observed.NumKnownCities(),
              "foreign unit and valid district ID without a district type are ignored");
        f.rules.plots.at(index).district = &state;
        vision.DoUpdateMap(scout, location, disk, true);
        vision.DoUpdateMap(scout, location, disk, false);
        check(!observed.NumKnownCities(), "overlapping sight does not redispatch a visible district");
        vision.DoUpdateMap(scout, location, disk, false);
        check(!view.IsVisible(index) && view.IsRevealed(index), "withdrawal keeps the district revealed");
        vision.DoUpdateMap(scout, location, disk, true);
        check(observed.NumKnownCities() == 1 && observed.GetKnownCity(0u).GetPopulation() == 10 &&
              observed.GetKnownCity(0u).m_cityDistricts.at(0) && live.GetOperationStartPoints().empty(),
              "return from fog refreshes district knowledge immediately without the map scan");
        vision.DoUpdateMap(scout, location, disk, false);
        player.GetSignals().turn_deactivate.Emit(-1);
        check(observed.NumKnownCities() == 1 && std::ranges::equal(live.GetOperationStartPoints(), std::vector{center}),
              "deactivation observes the revealed district without duplicating it");
        auto& captures = player.GetSignals().unit_event;
        check(!captures.Empty() && player.GetUnits() && player.GetCities() && city.m_pCityBuildAI,
              "NPC capture listener has the live unit roster and city evaluations");
        const auto captured = GameCore::AI::GlobalAi::Get().indices.AI_EVENT_UNIT_CAPTURED;
        GameCore::AI::GameModifierAnalysis analysis;
        captures.Emit(captured, nullptr);
        captures.Emit(captured, &analysis);
        analysis.UnitList = {0x10009, 0x10008};
        captures.Emit(captured, &analysis);
        auto& entries = f.roster.grants.units;
        entries.try_emplace(0x10009, 0, 1, 0x10009);
        captures.Emit(GameCore::AI::AiEvent{2}, &analysis);
        captures.Emit(captured, &analysis);
        check(analysis.UnitList.front() == 0x10009 &&
              !observed.GetWarKnowledge(GameCore::PlayerTypes{1}).CurrentWarScore().raw,
              "capture valuation leaves the transient trigger and war score unchanged");
        entries.erase(0x10009);
        using Simulation::RangedOperations::Slot;
        Simulation::Test::DistrictEffects effects;
        Simulation::RangedOperations::Site enemy{1}, ours{0};
        int hp = 199, walls = 0;
        Simulation::TurnDistrict damage{district.id, hp, walls};
        damage.garrison_max = 200;
        Simulation::RangedOperations::District attacker{enemy, damage, effects}, defender{ours, damage, effects};
        GameCore::Combat::Results result;
        result.SetDistrict(Slot::attacker, &attacker);
        result.SetDistrict(Slot::defender, &defender);
        auto& wars = live.EditKnowledgeBase();
        auto& score = wars.EditWarKnowledge(GameCore::PlayerTypes{1});
        const int value = f.defs.CityValue(observed.GetKnownCity(0u), nullptr, f.building_defs, f.world.pressure).raw;
        check(value > 0, "observed district has positive city value");
        f.game.GetSignals().combat_occurred.Emit(result);
        const int attacked = int((-std::int64_t(value) * 5) >> 8);
        check(score.CurrentWarScore().raw == attacked, "surviving district counts as an attack");
        hp = damage.garrison_max;
        f.game.GetSignals().combat_occurred.Emit(result);
        const int lost = attacked - int((std::int64_t(value) * 76) >> 8);
        check(score.CurrentWarScore().raw == lost, "maximum garrison damage counts as a lost city");
        result.defense.SetID({PlayerTypes(2), district.id, ComponentID::DISTRICT});
        f.game.GetSignals().combat_occurred.Emit(result);
        check(score.CurrentWarScore().raw == lost, "ignore foreign combat without an observer");
        live.Uninitialize();
        check(signal.Empty() && !observed.NumKnownCities(), "explicit disconnect clears observations");
        // Destroy temporary signal banks before their subscriber, as on game reset.
        auto previousGame = std::exchange(f.game.signals, init::make_signals());
        auto previousPlayer = std::exchange(player.player_signals, std::make_unique<GameCore::Player::Signals>());
        check(live.Initialize(&player, sites, strength) && !f.game.GetSignals().plot_revealed.Empty() &&
              !player.GetSignals().turn_activate.Empty() && !player.GetSignals().turn_deactivate.Empty(),
              "observer binds to the replacement game and player");
        f.game.signals = std::move(previousGame);
        player.player_signals = std::move(previousPlayer);
        live.Uninitialize();
        check(live.Initialize(&player, sites, strength), "reattach observer");
        vision.DoUpdateMap(scout, location, disk, true);
        check(observed.NumKnownCities() == 1, "reattached observer sees the live district once");
        vision.DoUpdateMap(scout, location, disk, false);
        f.grants.State(0).movement.units.erase(scout.id);
        view.SetGroupRevealed(Simulation::Visibility::combined, index, false);
    }
    check(f.game.GetSignals().plot_revealed.Empty(), "destruction detaches the plot observer");

    auto scan = [&] { targets.UpdateKnowledgeBase({}, player, sites, strength); };
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.m_owner = GameCore::PlayerTypes{0};
    scan();
    knowledge.UpdateCity({GameCore::PlayerTypes(0), 0x10008, GameCore::Player::ComponentID::DISTRICT}, sites, strength);
    check(!knowledge.NumKnownCities() && std::ranges::equal(targets.GetOperationStartPoints(), std::vector{center}),
          "unrevealed or missing districts create no observation, own city remains an operation origin");
    view.SetGroupRevealed(Simulation::Visibility::combined, improved, true);
    scan();
    check(!knowledge.NumKnownCities() && !knowledge.IsAnyoneBuilding(wonder, false),
          "revelation alone does not expose a wonder");
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, improved, 1);
    scan();
    check(knowledge.NumKnownCities() == 1 && knowledge.IsAnyoneBuilding(wonder, false) &&
          !knowledge.IsAnyoneBuilding(wonder, true) && !knowledge.IsAnyoneBuilding(GameCore::BuildingTypes{0}, false),
          "visible construction reveals the owning city and respects the observer filter");
    auto& sighting = knowledge.m_knownCities.front();
    check(sighting.GetId() == city.GetComponentID() && sighting.GetPopulation() == 10 &&
          sighting.m_buildingsInProgress.at(1) && !sighting.m_hasBuildings.at(1) &&
          !sighting.m_cityDistricts.at(0) && sighting.GetNumWonders(f.building_defs) == 1,
          "wonder discovery refreshes city totals without revealing district details");
    city.city.population = 12;
    city.buildings.entries[1].location = improved;
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, improved, 0);
    scan();
    check(sighting.m_buildingsInProgress.at(1), "hidden completion keeps the last observation");
    knowledge.UpdateWonder(wonder, location, builder);
    check(knowledge.NumKnownCities() == 1 && !sighting.m_buildingsInProgress.at(1) &&
          sighting.m_hasBuildings.at(1) && sighting.GetPopulation() == 10 && knowledge.IsAnyoneBuilding(wonder, false),
          "completion replaces progress without refreshing city totals twice");
    city.buildings.entries[1].location = -1;
    sighting.IncrementTurn();
    sighting.Update(wonder, location, builder);
    check(sighting.GetPopulation() == 12 && sighting.m_buildingsInProgress.at(1) &&
          sighting.m_hasBuildings.at(1) && sighting.GetNumWonders(f.building_defs) == 1,
          "new progress retains prior completion, counts once and refreshes next turn");
    site.city_id = first + 1;
    GameCore::AI::CivKnowledge detached;
    detached.UpdateWonder(wonder, location, builder);
    check(detached.NumKnownCities() == 1 && detached.GetKnownCity(0u).TimeSinceSeen() == -1 &&
          !detached.IsAnyoneBuilding(wonder, false), "missing city leaves only the owning ID");
    site.city_id = first;
    Wonders::SetWonderType(site, -1);
    city.city.population = 10;
    city.buildings.entries[1].location = index;
    knowledge.m_knownCities.clear();
    view.SetGroupRevealed(Simulation::Visibility::combined, index, true);
    scan();
    check(knowledge.NumKnownCities() == 1, "revealed district resolves its city");
    auto& known = knowledge.m_knownCities.front();
    check(known.GetId() == city.GetComponentID() && known.GetLocation() == center && int(known.GetOwner()) == 0 &&
          known.GetPopulation() == 10 && known.IsOccupied() && known.m_currentLoyalty.raw == 89 * 256 + 1 &&
          known.m_loyaltyChangePerTurn.raw == -99 && known.m_turnsSinceObservation == 0 &&
          known.GetExpectedYield(GameCore::YieldTypes(1)) == 3 && known.GetExpectedYield(GameCore::YieldTypes(4)) == -1,
          "city identity, age, loyalty and arithmetic Q8 shift");
    check(known.GetNumWonders(f.building_defs) == 1 && known.m_cityDistricts.at(0) == 1 &&
          known.GetCityGreatWorks() == std::vector{GameCore::GreatWorkListIndex(8), GameCore::GreatWorkListIndex(4)} &&
          known.GetOwnedResources().get() == std::vector<int>({1, 0}), "district buildings, ordered works and improved resources");
    GameCore::AI::CivKnowledge::ArmyInfo units;
    check(known.GetNumDefenses() == 2 && known.GetNumDefensiveDistricts() == 1 && known.GetDefense(false) == 22 &&
          knowledge.GetArmyAt(GameCore::PlayerTypes(0), center, 0, units, 0, 0, true) == 17,
          "observed city contributes ranged attacks and walled defense");
    city.city.population = 11;
    city.buildings.entries[1].location = -1;
    works.works.clear();
    combat.outer_damage = 100;
    f.rules.plots.at(improved).pillaged = true;
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, index, 1);
    auto& districtTile = f.rules.plots.at(index);
    districtTile.city_id = first;
    Wonders::SetWonderType(districtTile, 2);
    scan();
    check(!known.m_buildingsInProgress.at(2), "a visible district takes precedence over a wonder");
    Wonders::SetWonderType(districtTile, -1);
    check(known.GetPopulation() == 10 && known.GetNumDefenses() == 1 && known.GetDefense(false) == 12 &&
          known.m_cityDefenses.front().AttackStrength.raw == 0 && known.GetCityGreatWorks().empty() &&
          known.GetOwnedResources()[0] == 0 && known.m_hasBuildings.at(1), "same turn refreshes details and retains building memory");
    known.IncrementTurn();
    scan();
    check(known.GetPopulation() == 11 && knowledge.NumKnownCities() == 1 && known.m_turnsSinceObservation == 0,
          "next observation refreshes city totals once");
    GameCore::AI::CityKnowledge copy(known);
    GameCore::AI::CityKnowledge moved(std::move(copy));
    GameCore::AI::DistrictDefenses defense(std::move(moved.m_cityDefenses.front()));
    check(moved.GetId() == city.GetComponentID() && moved.GetOwnedResources().get().size() == 2 &&
          defense.DistrictId == attributes.GetDistrict() && defense.GarrisonDefense.AsInt() == 22, "observation moves");
    f.zone_player.districts.erase(district.id);
    f.rules.plots.at(index).district = nullptr;
    attributes.SetDistrict(UINT32_MAX);
    f.buildings.great_works = nullptr;
    f.game.visibility = nullptr;
}

void captureValues() {
    using GameCore::AI::ValueManager;
    using GameCore::PlayerTypes;
    using GameCore::Player::CityID;
    Fixture f;
    auto& build = f.ai();
    auto& owner = f.game.players[0];
    auto& enemy = f.game.players[1];
    f.config.slots[0].level = init::free_cities;
    f.turns.players[0].major = false;
    f.game.grants = &f.grants;
    f.game.allocation = {0, 1};
    for (int id : {0, 1}) {
        f.game.players[id].id = f.game.player_to_index[id] = id;
        f.game.players[id].game = &f.game;
        f.game.turn_state(id).valid = true;
    }
    CityTransfer::Player opponent{f.world, 1};
    CityTransfer::Roster otherRoster{opponent};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats ours{f.roster.grants.treasury, congress};
    GameCore::Player::Stats theirs{otherRoster.grants.treasury, congress};
    ours.player = &f.roster.grants;
    theirs.player = &otherRoster.grants;
    ours.player->statistics = &ours;
    theirs.player->statistics = &theirs;
    ours.player->max_melee = 20;
    theirs.player->max_melee = 10;
    ours.history.strength[2] = 25;
    theirs.history.strength[2] = 30;
    f.world.loyalty.resize(1);
    f.world.loyalty[0].id = 0;
    f.world.loyalty[0].major = false;
    f.world.loyalty[0].free_cities = true;
    f.world.pressure.alive = f.world.loyalty;
    f.world.pressure.map = &f.map;
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    Wonders::World land{builder};
    GameCore::Map::Instance map{f.map, land};
    auto& sight = map.EditPlayerVisibility();
    sight.Initialize(44, 26, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    f.game.map_instance = &map;
    GameCore::AI::GlobalAi global;
    global.m_defaultAiDiscount = 2;
    Simulation::Test::BehaviorTreeGame active{&global};
    struct RestoreContext {
        GameCore::Context::Instance* saved = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = saved; }
    } restore;
    Simulation::Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& pseudo = const_cast<GameCore::Definition::PseudoYieldCollection&>(
        context.context.m_pkDefinitions->GetPseudoYieldDefinitions());
    auto weight = [&](const char* name, float value) {
        auto row = std::make_unique<GameCore::Definition::PseudoYield>();
        row->SetCollectionIndex(pseudo.GetCount());
        row->SetPseudoYieldType(name);
        row->SetDefaultValue(value);
        pseudo.push_back(std::move(row));
    };
    weight("PSEUDOYIELD_CITY_BASE", 50);
    weight("PSEUDOYIELD_CITY_POPULATION", 2);
    weight("PSEUDOYIELD_CITY_DEFENSES", 4);
    weight("PSEUDOYIELD_CITY_DEFENDING_UNITS", 8);
    GameCore::AI::GrandStrategic strategy;
    strategy.bind(owner);
    GameCore::AI::Military military;
    owner.military_ai = &military;
    military.bind(owner);
    GameCore::AI::Targets targets;
    owner.external_targets = &targets;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.game = &f.game;
    knowledge.m_warKnowledge.resize(64);
    const PlayerTypes opponentId{enemy.GetID()};
    knowledge.EditWarKnowledge(opponentId).CaptureUnit(GameCore::UnitTypes{0}, FixedPointT<8>{1.5f});
    const CityID key{opponentId, first};
    const PlotCoord destination{16, 8};
    auto score = [&](bool ignore = false, bool origin = true) {
        return ValueManager::CityCaptureValue(key, strategy.GetPlayerDiscount(), owner, ignore, origin).raw;
    };
    auto& cities = knowledge.m_knownCities;
    cities.emplace_back(CityID{PlayerTypes{0}, first}, f.defs, 3);
    const auto war = [&] { return ValueManager::WarValue(strategy.GetPlayerDiscount(), 0, owner, opponentId); };
    check(!score() && war() == GameCore::FixedPoint{-9999},
          "war score alone cannot substitute for a matching target");
    cities.clear();
    GameCore::AI::CityKnowledge target{key, f.defs, 3};
    target.m_location = destination;
    target.m_population = 14;
    auto& defense = target.m_cityDefenses.emplace_back();
    defense.Location = destination;
    defense.GarrisonDefense = 30;
    defense.AttackStrength = 5;
    cities.push_back(target);
    cities.emplace_back(key, f.defs, 3).m_population = 50;
    // 50 base, two full population fifths, 50 loyalty. Ignore defenses also skips war score.
    check(score(true) == 104 * 256, "first cached city wins and keeps its observed population");
    cities.clear();
    cities.push_back(target);
    constexpr int normal = (104 - 6 - 6) * 256 + 384;
    check(score() == normal && ValueManager::CityCaptureValue(key, 99, owner, false, true).raw == normal,
          "garrison and district attack are separate, discount unused, fractional war score last");
    check(war().raw == normal / 2, "one known city contributes half its discounted capture value");
    ours.history.observations.known_wmd[1] = 1;
    check(war().raw == normal / 2 - 10000 * 256, "observed opposing stockpile penalizes an unarmed player");
    ours.history.observations.known_wmd[1] = 0;
    ours.history.military = 20;
    theirs.history.military = 30;
    check(ValueManager::WarCost(0, 0, owner, opponentId) == GameCore::FixedPoint{-20},
          "zero regional exposure keeps the doubled strength deficit");
    ours.history.military = theirs.history.military = 0;
    auto& blocking = cities.emplace_back(CityID{opponentId, first + 1}, f.defs, 3);
    blocking.m_location = {14, 8};
    blocking.m_cityDefenses.emplace_back().GarrisonDefense = 30;
    check(score() == normal - 16 * 256 && score(false, false) == normal,
          "near approach city charges twice the doubled partial defense");
    blocking.m_location = {18, 8};
    check(score() == normal, "a city behind the target fails the direction check");
    cities.clear();
    cities.push_back(target);
    theirs.history.strength[2] = 75;
    // Truncate 8 / 25 to 81 raw before multiplying by 75 and dividing by 20.
    check(score() == 98 * 256 - 495 * 8 + 384, "reinforcement Q8 truncation at the threefold boundary");
    theirs.history.strength[2] = 76;
    check(score() == 98 * 64 - 499 * 8 + 384, "quarter the city before subtracting defending units");
    theirs.history.strength[2] = 300;
    check(score() == 0, "clamp negative capture value after the war adjustment");
    theirs.history.strength[2] = 30;
    ours.player->max_melee = 0;
    check(score() == 104 * 256 + 384, "no trained melee skips all strength ratios");
    ours.player->max_melee = 20;

    // Publish the real city only now. The valuation above depended on observations alone.
    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_ENEMY_COMBAT_DISTRICT");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    targets.targetTypes = &types;
    GameCore::AI::TargetsTest::SetOrigin(targets, center);
    auto* area = map.EditAreas().Add();
    builder.areas.try_emplace(area->GetID());
    for (auto location : {center, destination})
        builder.tiles.at(f.map.GetPlotIndex(location)).area = area->GetID();
    GameCore::AI::Operation::OperationDef def;
    def.TargetType = GameCore::AI::AiTargetType{0};
    def.MaxDistInArea = def.MaxDistInRegion = def.MaxDistInWorld = def.MaxTargetDefense = -1;
    GameCore::AI::Operation::OperationEvaluator evaluator(&owner);
    evaluator.Initialize(def, opponentId);
    evaluator.Execute(0);
    check(!evaluator.IsValid(), "a valuable observation alone cannot start a raid without a trade path");

    auto& state = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, stock};
    GameCore::Trade::Manager routes{f.map};
    routes.yield_count = 6;
    routes.base_range = 6;
    for (int id : {0, 1}) routes.players[id].Initialize(id, true, {3, 2, 1});
    routes.players[0].major = false;
    const WorkerCityID foreign{1, first};
    auto& live = f.cities.players.at(1).cities.try_emplace(first, foreign, otherRoster.grants.religion).first->second;
    live.identity.location = destination;
    routes.Bind(f.cities);
    routes.Bind(f.rates);
    f.record.EditTrade().plot = f.map.GetPlotIndex(center);
    live.EditTrade().plot = f.map.GetPlotIndex(destination);
    sight.EditVisibility(0).SetGroupRevealed(Visibility::combined, f.map.GetPlotIndex(destination), true);
    upkeep.trade.emplace(routes, 0);
    const auto previous = std::exchange(f.roster.manager.upkeep, &upkeep);
    f.manager.tech_ready = f.manager.policy_ready = f.manager.diplomacy_ready = true;
    build.DoOffTurn(f.manager.check_time);
    f.roster.manager.upkeep = previous;
    check(build.GetTrade().HasTradePathTo(key), "off-turn update publishes the revealed enemy trade path");
    GameCore::AI::AllianceTradeRouteRequirement requirement;
    GameCore::AI::GameModifierAnalysis analysis;
    GameCore::AI::AiMapChanges changes;
    analysis.Player = &owner;
    analysis.Opponent = PlayerTypes{1};
    check(!requirement.InitializeData({}, {}) && requirement.MeetsRequirement(analysis, nullptr, changes),
          "alliance requirement reads cached city connections without an active route");
    analysis.Opponent = PlayerTypes{2};
    check(!requirement.MeetsRequirement(analysis, nullptr, changes), "connection owner must match");
    evaluator.Execute(0);
    check(evaluator.IsValid() && evaluator.GetTarget() == destination && evaluator.GetRally() == center &&
          evaluator.Value().raw == normal && !f.gameplay.calls, "Free Cities raid selects the cached capture value");
}

void threats() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    auto& q = f.queue;
    check(a.UnitValue(0) == invalid_value && a.ProjectValue(0) == invalid_value, "missing evaluations");
    scores(a.unitValues(), {100, 355, 0, 0, 0});
    scores(a.projectValues(), {123, 0});
    scores(a.buildingValues(), {200, 0, 0});
    a.plots = {{center, true, true, false, {70, -1}, {}, {75, 150, 0}},
               {{11, 8}, true, false, false, {90, -10}}};
    auto* site = f.map.GetPlot(center);
    f.building_defs[1].rules.wonder = true;
    check(a.UnitValue(0) == 100 && a.UnitValue(-1) == 0 && a.ProjectValue(0) == 123 &&
          a.ProjectValue(-1) == 0, "present values from first plot");
    check(a.BuildingValue(0, nullptr) == 200 && !a.BuildingValue(0, site) &&
          !a.BuildingValue(1, nullptr) && a.BuildingValue(1, site) == 150, "wonders require explicit location");
    check(a.DistrictValue(0, nullptr) == 90 && a.DistrictValue(0, site) == 70 &&
          !a.DistrictValue(1, nullptr) && a.DistrictValue(1, site) == -1, "best district versus explicit site");
    a.setThreatState(GameCore::AI::Control::ControlPriority{3}, true);
    q.entries = {{unit}, {project}};
    a.UpdateBuildQueueForThreat();
    check(q.GetSize() == 2, "combat pseudo-yield shortcut");
    m.units[0].noncombat_pseudo_yield = true;
    m.task_bias = 1;
    a.unitValues()[1].raw = 356;
    a.UpdateBuildQueueForThreat();
    check(q.GetSize() == 2, "unit replacement needs strictly more than biased current value");
    a.buildingValues()[0].raw = 356;
    a.UpdateBuildQueueForThreat();
    check(!q.Front(), "building tie at bias threshold clears entire queue");
    q.entries.push_back({project});
    m.war_footing = true;
    a.setThreatState(GameCore::AI::Control::ControlPriority{-1}, false);
    GameCore::AI::Control::Factory requests;
    auto raw = requests.CreateContract(GameCore::AI::Control::ContractType{0});
    a.workingContract() = raw.As<GameCore::AI::Control::UnitRequestContract>()->Initialize(
        GameCore::BuildingTypes{building.index}, center, f.game.players[0], none,
        GameCore::AI::Control::ControlPriority{0}, 0, first);
    a.workingContract()->SetPresentValue(FixedPointT<8>::FromRaw(8));
    a.UpdateBuildQueueForThreat();
    check(a.workingContract()->GetProgress() == Progress::CP_CANCELLED && q.Front(), "war footing cancels but retains queue");
    a.setThreatState(GameCore::AI::Control::ControlPriority{3}, true);
    setCityEvent(a, 5, "City Defense");
    namespace bt = GameCore::AI::BehaviorTree;
    Simulation::Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Simulation::Test::BehaviorTreeGame treeGame(&definitions.global_ai);
    definitions.global_ai.Initialize();
    Simulation::Test::CampAttackRules sql(false, false, Simulation::Test::simpleCityDefense);
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& factory = bt::Factory::Edit();
    factory.Initialize();
    bt::Manager trees;
    GameCore::AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    for (auto name : {"TARGET_FRIENDLY_CITY", "TARGET_ENEMY_COMBAT_DISTRICT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    targets.targetTypes = &types;
    GameCore::AI::Operation::OperationDef def{"City Defense", int(GameCore::Utilities::MakeHash("City Defense")),
                                             GameCore::AI::AiTargetType{0}, "Simple City Defense"};
    def.EnemyType = "NONE";
    def.Priority = GameCore::AI::Control::ControlPriority{4};
    def.OpType = 1;
    GameCore::AI::Military military;
    auto& player = f.game.players[0];
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.id = 0;
    player.game = &f.game;
    player.ai_control = &f.control;
    f.control.initialized = true;
    player.behavior_trees = &trees;
    player.military_ai = &military;
    player.external_targets = &targets;
    trees.Initialize(&player);
    military.bind(player);
    military.addEvaluator(def);
    military.GetAllowedOperationTypes()[1] = 1;
    f.record.name = "Geneva";
    a.CheckForThreat();
    check(!q.Front() && a.workingContract()->GetProgress() == Progress::CP_FAILED && a.eventTrees()[5] == none,
          "threat clears the queue, major orders stay external");
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    a.CheckForThreat();
    auto* tree = trees.FindById(a.eventTrees()[5]);
    auto* operation = military.GetOperation(0x10000);
    check(tree && operation && tree->GetOperation() == operation && operation->GetTargetPoint() == center &&
          operation->rallyPoint() == center && tree->ownerName() == "Defense Geneva" &&
          !tree->GetPresentValue().GetRaw() && tree->GetRecruitPriority() == GameCore::AI::Control::ControlPriority{3},
          "unknown city uses zero value and sets defense target, rally and recruit priority");
    using enum bt::NODE_TYPE;
    check(tree->definitions().size() == 11 && tree->definitions()[6].NodeType == NT_CITY_CAN_ALPHA &&
          tree->definitions()[7].NodeType == NT_OPERATION_GARRISON_CITY &&
          !tree->definitions()[6].NumSharedData && !tree->definitions()[7].NumSharedData,
          "stock priority branch has no assigned data slots");
    using enum bt::ACTION_STATE;
    check(tree->UpdateNode(6, player, tree->editDefinitions()[6], tree->editDecisions()[6]) == BT_FAILURE &&
          tree->UpdateNode(7, player, tree->editDefinitions()[7], tree->editDecisions()[7]) == BT_FAILURE,
          "no observed city center or controlled defenders");
    a.CheckForThreat();
    check(military.GetAllOperations().size() == 1 &&
          !military.StartMilitaryOperation(def.NameHash, center, true), "reuse tree and enforce type quota");
    const unsigned originalTree = a.eventTrees()[5];
    trees.DestroyTree(originalTree, operation->GetControlId());
    check(!trees.FindById(originalTree) && !military.GetOperation(0x10000) && f.control.controllers.empty(),
          "tree destruction retires the attached operation");
    a.eventTrees()[5] = none;
    Simulation::Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& pseudo = const_cast<GameCore::Definition::PseudoYieldCollection&>(
        context.context.m_pkDefinitions->GetPseudoYieldDefinitions());
    auto weight = [&](const char* name, float value) {
        auto row = std::make_unique<GameCore::Definition::PseudoYield>();
        row->SetCollectionIndex(pseudo.GetCount());
        row->SetPseudoYieldType(name);
        row->SetDefaultValue(value);
        pseudo.push_back(std::move(row));
    };
    weight("PSEUDOYIELD_CITY_POPULATION", 3);
    weight("PSEUDOYIELD_CITY_BASE", 5);
    weight("PSEUDOYIELD_WONDER", 0.5f);
    weight("PSEUDOYIELD_CITY_ORIGINAL_CAPITAL", 9);
    GameCore::AI::GlobalAi global;
    treeGame.game.global_ai = &global;
    global.indices.AI_EVENT_UNIT_CAPTURED = GameCore::AI::AiEvent{7};
    observe(f, targets);
    auto known = targets.GetKnowledgeBase().GetKnownCity(0);
    known.m_isOriginalCapital = false;
    known.m_isCapital = true;
    check(f.defs.CityValue(known, nullptr, f.building_defs, f.world.pressure).raw == 56 * 256 + 128,
          "current capital gets half the original-capital bonus");
    {
        GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
        Wonders::World land{builder};
        GameCore::Map::Instance map{f.map, land};
        f.game.map_instance = &map;
        GameCore::AI::WarKnowledge war;
        war.Initialize(GameCore::PlayerTypes{1}, GameCore::WarTypes{0}, 100);
        const GameCore::Player::CityID former{GameCore::PlayerTypes{1}, 0x10007};
        war.CityAttacked(former, known, false);
        check(war.CurrentWarScore().raw == 282, "attack adds two percent of observed capital value in Q8");
        war.CityAttacked(former, known, true);
        check(war.CurrentWarScore().raw == -1, "attack applies sign before rounding negative fractions");
        war.LoseCity(former, known, true);
        check(war.CurrentWarScore().raw == -4295, "loss uses the observation after the old city ID disappears");
        war.LoseCity(former, known, false);
        check(war.CurrentWarScore().raw == -1 && war.Goal().raw == 100 * 256, "city transfer reverses the loss");
        f.game.map_instance = nullptr;
    }
    known.m_isOriginalCapital = true;
    check(f.defs.CityValue(known, nullptr, f.building_defs, f.world.pressure).raw == 61 * 256,
          "original capital takes precedence");
    GameCore::AI::GrandStrategic strategic;
    strategic.bind(player);
    strategic.unitPriorityBoosts().assign(2, 4);
    strategic.unitPriorityBoosts()[1] = -3;
    const auto production = GameCore::YieldTypes(1);
    const auto base = GameCore::PseudoYieldTypes(1);
    auto& victory = strategic.victoryStrategy();
    auto& economy = player.GetEconomicAI();
    f.turns.players[0].valid = true;
    global.GetReligiousManager().OnPlayerIntroduced(GameCore::PlayerTypes{0});
    auto& religion = player.GetReligiousAI();
    check(&economy == &m.economy && &religion == &global.GetReligiousManager().GetReligiousAi(GameCore::PlayerTypes{0}) &&
          player.GetGrandStrategicAI().GetUnitPriorityBoost(GameCore::UnitTypes(1)) == -3 &&
          !strategic.YieldBonus(production).raw, "production and valuation share the player AI bindings");
    auto& priority = strategic.GetYieldPriorityBoosts();
    priority.resize(6);
    victory.yieldPriorities().resize(6);
    victory.pseudoYieldPriorities().resize(4);
    strategic.yieldSensitivityBoosts().resize(6);
    economy.yieldPriorityBoosts().resize(6);
    religion.yieldPriorityBoosts().resize(6);
    priority[1].raw = 32;
    victory.yieldPriorities()[1].raw = 48;
    strategic.yieldSensitivityBoosts()[1].raw = 16;
    economy.yieldPriorityBoosts()[1].raw = 64;
    religion.yieldPriorityBoosts()[1].raw = -32;
    priority[3].raw = -256;
    priority[4].raw = 64;
    victory.pseudoYieldPriorities()[1].raw = 128;
    check(victory.YieldBonus(production).raw == 48 && economy.YieldBonus(production).raw == 64 &&
          religion.YieldBonus(production).raw == -32 && strategic.YieldBonus(production).raw == 128 &&
          victory.PseudoYieldBonus(base).raw == 128 && strategic.PseudoYieldBonus(base).raw == 128,
          "five Q8 yield terms and a separate victory pseudo-yield");
    priority[2].raw = INT32_MAX;
    economy.yieldPriorityBoosts()[2].raw = 1;
    check(strategic.YieldBonus(GameCore::YieldTypes(2)).raw == INT32_MIN,
          "strategic bonuses wrap without clamping");
    const auto loyalty = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(f.world.pressure, 0, center, true);
    // Base 5 x 1.5, production 21 x 1.5, science 7 x 0 and culture -7 x 1.25.
    const int defense = (6 + 20 + 10 * std::min(5, FixedPointT<8>::AsInt(loyalty))) * 256
                      + 5 * 384 + 21 * 384 - 7 * 320;
    check(f.defs.CityValue(known, &player, f.building_defs, f.world.pressure).raw == defense + 9 * 256,
          "the strategic city value includes the original capital premium");
    a.CheckForThreat();
    check(trees.FindById(a.eventTrees()[5])->GetPresentValue().raw == defense,
          "defense values observed production, science, culture and loyalty with the production AI bound");
    auto* replacement = military.GetOperation(0x20000);
    check(replacement && !military.GetOperation(0x10000) && a.eventTrees()[5] != originalTree &&
          replacement->GetTreeManagerId() == a.eventTrees()[5], "retirement frees quota and recycles slots");
    military.EndOperation(0x10000);
    check(military.GetOperation(0x20000) == replacement, "stale end preserves replacement");
    trees.DestroyTree(a.eventTrees()[5], replacement->GetControlId());
    check(military.GetAllOperations().size() == 0 && !f.gameplay.calls, "no gameplay draws for defense setup");
    factory.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void sites() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    std::vector<Trigger> triggers;
    m.create_tree = [](GameCore::AI::CityBuild&, const std::string&, Int) { return 16u; };
    m.assign_trigger = [&](Id, const Trigger& trigger) { triggers.push_back(trigger); };
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(8)->Initialize(8, &callbacks);
    a.plots = {{{13, 8}, false, true, false, {}, {8, 1}, {0, 3000, 3000}, {200}, true, true, 1},
               {{11, 8}, false, true, false, {}, {}, {0, 900, 900}, {-2}, true, true, 2},
               {{12, 9}, false, true, false, {}, {}, {0, 900, 800}, {50}, true, true, 3}};
    auto* second = f.map.GetPlot(11, 8);
    auto* third = f.map.GetPlot(12, 9);
    a.setBestImprovement(GameCore::ImprovementTypes{0});
    check(a.GetBestImprovementToMake() == 0 && a.GetBestLocationFor(0, 2, false) == second &&
          a.GetBestLocationFor(0, -1, false) == third, "first legal negative and highest unreserved value");
    GameCore::Map::Improvement::Builder rules{f.cities, f.rules};
    f.game.GetSignals().build = &rules;
    rules.definitions.resize(1);
    rules.definitions[0].terrains = {{2}};
    rules.players[0].allowed.insert(0);
    f.rules.plots.at(second->index).owner = 0;
    f.rules.plots.at(third->index).owner = 0;
    check(a.GetBestLocationFor(0, -1, true) == second && !a.GetBestLocationFor(-1, -1, true) &&
          a.ImprovementValue(0, nullptr) == 50 && a.ImprovementValue(0, second) == -2 &&
          a.ImprovementValue(0, f.map.GetPlot(13, 8)) == 200, "resource gate and explicit reserved value");
    setCityEvent(a, 4, "wonder");
    f.building_defs[1].rules.wonder = f.building_defs[2].rules.wonder = true;
    GameCore::AI::CityPlanner planner;
    a.m_cityPlanner = &planner;
    planner.wonderPreferences().resize(3);
    planner.wonderPreferences()[2] = 6;
    f.building_defs[2].technology = 6;
    m.anyone_building = [](Int kind, bool check) {
        if (kind != 1 || !check) throw std::runtime_error("preferred wonder queried rivals");
        return false;
    };
    a.CheckForWonder();
    a.CheckForWonder();
    check(triggers.size() == 1 && triggers.back().plot == second && triggers.back().technology == 6 &&
          triggers.back().item == ProductionItem{Kind::building, 2} && triggers.back().wonder_value == 3,
          "preferred wonder wins tie, skips reservations and reports whole value");
}

void cityManagerStartup() {
    UnitDefinitions definitions;
    Fixture f;
    auto& owner = f.game.players[1];
    auto& slot = f.config.slots[1];
    owner.Construct(f.game, 1);
    auto* manager = owner.GetCityManager();
    check(manager && manager->m_pkPlayer == &owner && !owner.roster && !manager->IsInitialized(),
          "player construction precedes city AI activation");
    CityTransfer::Player player{f.world, 1};
    CityTransfer::Roster roster{player};
    GameCore::AI::Control::Manager control;
    owner.ai_control = &control;
    GameCore::AI::GrandStrategic strategic;
    owner.grand_strategic_ai = &strategic;
    slot.level = init::barbarian;
    slot.SetAsAI();
    owner.InitializeAiSystems();
    check(!manager->IsInitialized() && !control.IsInitialized(), "city AI waits for global startup");
    definitions.catalog.global_ai.m_eState = GameCore::AI::InitializationState::INITIALIZED;
    slot.level = init::major;
    owner.InitializeAiSystems();
    slot.level = init::free_cities;
    slot.SetAsHuman();
    owner.InitializeAiSystems();
    check(!manager->IsInitialized() && !control.IsInitialized() && !strategic.boundTo(owner), "major and human decisions stay external");
    slot.SetAsAI();
    owner.InitializeAiSystems();
    auto* build = manager->Create();
    owner.InitializeAiSystems();
    check(build && strategic.boundTo(owner) && manager->IsInitialized() && control.IsInitialized() && roster.city_manager == manager &&
          manager->Find(0) == build && control.update.size() == 1 && control.finish.size() == 1,
          "repeated NPC startup keeps the active city pool and subscriptions");
    owner.initialized = true;
    f.game.UninitializePlayerInstance(1);
    check(!control.IsInitialized() && control.update.empty() && control.finish.empty() && !manager->IsInitialized() &&
          !owner.player_signals && !strategic.boundTo(owner) && manager->Find(0) == build, "shutdown detaches control and retains the pool");
    owner.Destroy();
    check(!owner.GetCityManager() && !roster.city_manager && !f.gameplay.calls,
          "player disposal removes the surviving AI borrower without gameplay draws");
}

void cityManagerPool() {
    Fixture f;
    auto& owner = f.game.players[0];
    GameCore::AI::Control::Manager control;
    owner.ai_control = &control;
    std::vector<unsigned> released;
    struct Release final : GameCore::AI::Control::Contract {
        std::vector<unsigned>& released;
        unsigned slot;
        Release(std::vector<unsigned>& order, unsigned slot) : released(order), slot(slot) {}
        ~Release() override { released.push_back(slot); }
    };
    {
        GameCore::AI::CityManager manager{&owner};
        auto& pool = manager.m_cityAis;
        const auto handles = [&](bool subscribed) {
            for (auto* handle : {&manager.m_startTurnSignal, &manager.m_offTurnSignal, &manager.m_turnActivatedSignal,
                                 &manager.m_turnSignal, &manager.m_turnDeactivatedSignal})
                if (bool(handle->get()) != subscribed) return false;
            return true;
        };
        check(manager.m_pkPlayer == &owner && owner.GetCityManager() == &f.manager && handles(false) &&
              !manager.IsInitialized() && !manager.Create() && !pool.Capacity() && pool.FirstFree() == UINT32_MAX,
              "construction borrows the player without registering or allocating city slots");
        manager.Initialize(&owner);
        check(owner.GetCityManager() == &manager && manager.IsInitialized() && handles(true) &&
              control.owner == &owner && &manager.roster() == &f.roster, "activation publishes the pool and five listeners");
        for (unsigned i = 0; i < 10; ++i) {
            auto* build = manager.Create();
            check(build && build->GetComponentID().GetID() == ((i + 1) << 16 | i) &&
                  manager.Find(i) == build && &build->manager() == &manager, "city AI generation across blocks");
        }
        auto* first = manager.Find(0);
        auto* ninth = manager.Find(8);
        f.manager.Destroy(first);
        manager.Destroy(nullptr);
        manager.Destroy(manager.Find(3));
        manager.Destroy(ninth);
        check(pool.Capacity() == 16 && pool.size() == 8 && pool.FirstFree() == 8 && !manager.Find(3) &&
              !manager.Find(8) && !manager.Find(UINT32_MAX) && manager.Find(0) == first,
              "only the owning pool removes slots and the last vacancy is next");
        check(manager.Create() == ninth && manager.Find(0x90008)->GetComponentID().GetID() == 0xb0008 &&
              manager.Create()->GetComponentID().GetID() == 0xc0003 && pool.FirstFree() == 10,
              "recycled storage keeps addresses and accepts stale generation lookups");
        unsigned slot = 0;
        for (auto& build : pool) {
            check(&build == manager.Find(slot), "reinserted builds iterate in slot order");
            build.workingContract().Subscribe(new Release(released, slot++));
        }
        manager.Uninitialize();
        check(handles(false) && !manager.Create() && manager.Find(0) == first && released.empty(),
              "uninitialization detaches all handles without clearing the pool");
        manager.Initialize(&owner);
        check(released == std::vector<unsigned>{0,1,2,3,4,5,6,7,8,9} && pool.empty() && pool.Capacity() == 16 &&
              pool.FirstFree() == 0 && manager.Create() == first && first->GetComponentID().GetID() == 0x10000,
              "reset destroys builds by slot, retains both blocks and restarts generation");
    }
    check(!owner.GetCityManager() && control.begin.empty() && control.off_turn.empty() && control.update.empty() &&
          control.listeners.empty() && control.finish.empty() && !f.gameplay.calls,
          "destruction retires the active pool and turn listeners without consuming gameplay RNG");
    owner.ai_control = nullptr;
}

void registration() {
    Fixture f;
    auto& m = f.manager;
    auto& control = f.control;
    auto count = [](const GameCore::AI::Control::Manager& ai, std::size_t n) {
        return ai.listeners.size() == n && ai.update.size() == n && ai.finish.size() == n &&
               ai.begin.size() == n && ai.off_turn.size() == n;
    };
    check(GameCore::Context::Globals::IsShuttingDown(), "no game is shutdown");
    auto* firstBuild = &f.ai();
    m.Uninitialize();
    m.Uninitialize();
    check(!m.IsInitialized() && !m.Create() && count(control, 0) &&
          m.Find(f.record.city_build_ai_id) == firstBuild && f.record.HasCityBuildAI(),
          "uninitialization removes manager subscriptions while retaining the city pool");
    m.Initialize(control);
    check(!f.record.HasCityBuildAI() && m.m_cityAis.empty() && count(control, 1),
          "reinitialization clears the retained pool before resubscribing");
    bool initializing = false;
    struct ObserveRelease final : GameCore::AI::Control::Contract {
        GameCore::AI::CityManager& manager;
        bool& released;
        ObserveRelease(GameCore::AI::CityManager& manager, bool& released) : manager(manager), released(released) {}
        ~ObserveRelease() override {
            released = manager.m_eState == GameCore::AI::InitializationState::INITIALIZING;
        }
    };
    f.ai().workingContract().Subscribe(new ObserveRelease(m, initializing));
    m.m_cityYieldsCalculated = true;
    f.turns.players[0].human = true;
    m.Initialize(control);
    check(initializing && m.m_eState == GameCore::AI::InitializationState::INITIALIZED && m.m_cityAis.empty() &&
          !m.m_cityYieldsCalculated && control.player == 0 && control.human && count(control, 2),
          "initialization clears the pool and overwrites handles without unsubscribing");

    {
        GameCore::AI::Control::Manager other;
        std::string order;
        other.begin_signal = [&](Int p) { check(p == -1, "start priority"); order += 'b'; return true; };
        other.off_turn.emplace_back([&](CheckTime) { order += 'a'; return Status::more; });
        m.Initialize(other);
        check(count(control, 2) && f.roster.manager.ai_control == &other, "previous control keeps its listeners");
        other.off_turn.emplace_back([&](CheckTime) { order += 'z'; return Status::idle; });
        other.check_time = [&] { order += 't'; return Status::stop; };
        m.tech_ready = m.policy_ready = m.diplomacy_ready = true;
        m.m_cityYieldsCalculated = true;
        other.BeginTurn();
        check(order == "b" && !m.m_cityYieldsCalculated && other.HasOutOfTurnProcessing(),
              "start dispatch runs every listener even after true");
        other.DoTurn(false, f.gameplay);
        check(order == "bat" && other.HasOutOfTurnProcessing() && m.IsDoneOffTurn(),
              "forward the dispatch timer and stop before the last listener");
        check(other.DispatchOffTurn() && order == "bataz", "idle permits later listeners and preserves earlier work");
    }
    m.Initialize(control);
    {
        GameCore::AI::CityManager second{f.roster};
        second.Initialize(control);
        check(count(control, 4), "distinct managers coexist");
        second.Initialize(control);
        check(count(control, 5), "move assignment leaves the prior slots in place");
    }
    check(count(control, 4) && control.update.back()(0) && !control.begin.back()(-1) &&
          control.off_turn.back()({}) == Status::idle && !f.gameplay.calls,
          "destruction unsubscribes current handles and stale slots are inert");
}

void foodCurve() {
    Fixture f;
    auto& ai = f.ai();
    auto& sources = f.record.growth;
    sources.amenities.civics = 1;
    sources.housing.coastal_land = true;
    f.rates.effects[0].change = 9;
    int turn = 81, population = 82;
    auto loss = FixedPointT<8>::FromRaw(83);
    check(!ai.GetNextFoodBoundary(-1, turn, population, loss) && turn == 81 && population == 82 && loss.raw == 83,
          "empty curve preserves every output");

    f.turns.players[0].human = true;
    ai.DoTurnActivate(ai.priority(), true, f.gameplay);
    check(ai.GetNextFoodBoundary(-1, turn, population, loss) && turn == 3 && population == 2 && loss.raw == 896,
          "first activation projects the first population increase using the city growth ceiling");
    check(ai.GetNextFoodBoundary(turn, turn, population, loss) && turn == 9 && population == 3 && loss.raw == 960,
          "later increases truncate the interval and deduct two food per new citizen");
    check(!ai.GetNextFoodBoundary(turn, turn, population, loss) && turn == 9 && population == 3 && loss.raw == 960,
          "unchanged housing penalty adds no boundary and failed lookup preserves outputs");

    ai.setFoodProjectionHorizon(9);
    ai.CalculateFoodCurve();
    check(ai.GetNextFoodBoundary(0, turn, population, loss) && turn == 3 &&
          !ai.GetNextFoodBoundary(3, turn, population, loss), "projection horizon excludes an exact boundary");
    ai.yields = nullptr;
    sources.housing.coastal_land = false;
    sources.food.other_base_q8 = 3 * 256 + 1;
    ai.DoTurnActivate(ai.priority(), false, f.gameplay);
    check(ai.GetNextFoodBoundary(-1, turn, population, loss) && turn == 3, "reactivation keeps the prior projection");
    ai.CalculateFoodCurve();
    check(ai.GetNextFoodBoundary(-1, turn, population, loss) && turn == 0 && population == 1 && loss.raw == 128 &&
          !ai.GetNextFoodBoundary(0, turn, population, loss), "current housing penalty truncates fractional Q8 loss");

    sources.housing.coastal_land = true;
    sources.food.other_base_q8 = 2 * 256 - 1;
    ai.CalculateFoodCurve();
    check(ai.GetNextFoodBoundary(-2, turn, population, loss) && turn == -1 && population == 2 && loss.raw == -1 &&
          !ai.GetNextFoodBoundary(-1, turn, population, loss), "negative forecast publishes before the nonpositive rate stops projection");
    sources.housing.fresh_water = true;
    ai.CalculateFoodCurve();
    check(!ai.GetNextFoodBoundary(-2, turn, population, loss) && !f.gameplay.calls &&
          f.record.city.GetPopulation() == 1 && f.record.GetGrowth().GetFood() == 0,
          "empty recomputation clears boundaries without growing the city or drawing RNG");
}

void assaultThreat(Fixture& f) {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    Test::AssaultRules rules;
    Test::BehaviorTreeGame active(&GameCore::Context::Globals::GetGame()->GetGlobalAi());
    auto& factory = bt::Factory::Edit();
    factory.Initialize();
    bt::BehaviorTree::InitializeUpdateFunctions();

    GameCore::Definition::TargetTypeCollection types;
    for (const char* name : {"TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_FRIENDLY_CITY"}) {
        auto type = std::make_unique<GameCore::Definition::TargetType>();
        type->SetTargetType(name);
        type->SetCollectionIndex(types.size());
        types.push_back(std::move(type));
    }
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    f.game.GetSignals().build = &builder;
    GameCore::AI::Targets targets;
    targets.targetTypes = &types;
    GameCore::AI::Control::Manager control;
    GameCore::AI::Military military;
    GameCore::Player::Instance attacker;
    attacker.id = 2;
    attacker.game = &f.game;
    f.config.slots[attacker.id].level = init::free_cities;
    attacker.external_targets = &targets;
    attacker.ai_control = &control;
    attacker.military_ai = &military;
    attacker.player_signals = std::make_unique<GameCore::Player::Signals>();
    bt::Manager manager;
    manager.Initialize(&attacker);
    bt::BehaviorTree tree;
    factory.CopyBehaviorTree(tree, "Free Cities Assault", "raid", manager);
    check(tree.nodeCount() == 16, "SQL assault prototype copied");
    auto& node = tree.editDefinitions()[4];
    check(node.NodeType == bt::NODE_TYPE::NT_CITY_THREATENED && node.NodeShape == bt::NODE_SHAPE::NS_DECISION &&
          !node.NumSharedData && std::holds_alternative<std::monostate>(node.Data.value), "stateless threat decision");
    node.Data.SyncNodeData(node.NodeType, tree.EditBlackboard());
    auto decide = [&] { return bt::IsCityThreatenedNode::Update(node.Data, BT_DEFERRED, true, attacker, tree); };
    check(decide() == BT_FAILURE, "no assigned operation");
    auto& operation = military.install(0x10001, attacker);
    tree.AssignOperation(&operation);
    operation.editTarget().TargetType = GameCore::AI::AiTargetType{1};
    check(!operation.IsFinished() && decide() == BT_SUCCESS, "unfinished operation with invalid coordinates");
    operation.editTarget().TargetType = GameCore::AI::AiTargetType{0};
    operation.SetTargetAndRallyPoints(center, {8, 8});
    check(operation.IsFinished() && decide() == BT_SUCCESS, "forgotten enemy city ends the operation");
    targets.EditKnowledgeBase().m_knownCities.emplace_back().m_location = center;
    auto& tile = f.rules.plots.at(f.local.center);
    tile.owner = f.record.GetOwner();
    tile.city_id = first + 1;
    check(!operation.IsFinished() && decide() == BT_FAILURE, "known location with missing owning city");
    tile.city_id = first;

    auto branch = [&] {
        tree.Reset(tree.GetRequestPriority(), true);
        unsigned i = 2;
        do {
            tree.editActions()[i] = tree.UpdateNode(i, attacker, tree.editDefinitions()[i], tree.editDecisions()[i]);
            i = tree.Next(i);
        } while (i < 5);
        return i;
    };
    check(branch() == 5 && tree.actions()[4] == BT_SUCCESS && tree.actions()[3] == BT_FAILURE,
          "stored threat survives stale observations and selects attack units");
    f.manager.DoTurnActivate(2, true, f.gameplay);
    check(!f.ai().IsUnderThreat() && branch() == 6 && tree.actions()[4] == BT_FAILURE &&
          tree.actions()[3] == BT_SUCCESS && tree.actions()[5] == BT_READY,
          "new target-city analysis clears the threat and skips attack units");
    tree.Uninitialize();
    check(tree.definitions().empty() && !attacker.GetSignals().request_units.GetSubscriptionCount(),
          "copied assault tree releases its data and subscription");
    f.game.GetSignals().build = nullptr;
}

void cityDefense() {
    using namespace GameCore::Definition;
    using Priority = GameCore::AI::Control::ControlPriority;
    struct RestoreContext {
        decltype(GameCore::Context::Globals::ms_pkCurrentContext) saved = GameCore::Context::Globals::ms_pkCurrentContext;
        GameCore::Game::Instance* game = GameCore::Context::Globals::GetGame();
        ~RestoreContext() {
            GameCore::Context::Globals::ms_pkCurrentContext = saved;
            GameCore::Context::Globals::ms_pkCurrentGame = game;
        }
    } restore;
    Fixture f;
    Test::DefinitionContext definitions(f.game);
    definitions.context.m_pkDefinitions = std::make_unique<Repository>();
    auto& repository = *definitions.context.m_pkDefinitions;
    auto& weights = const_cast<PseudoYieldCollection&>(repository.GetPseudoYieldDefinitions());
    auto weight = std::make_unique<PseudoYield>();
    weight->SetPseudoYieldType("PSEUDOYIELD_STANDING_ARMY_NUMBER");
    weight->SetCollectionIndex(0);
    weight->SetDefaultValue(0.75f);
    weights.push_back(std::move(weight));
    auto explorer = std::make_unique<PseudoYield>();
    explorer->SetPseudoYieldType("PSEUDOYIELD_UNIT_EXPLORER");
    explorer->SetCollectionIndex(1);
    weights.push_back(std::move(explorer));
    auto& types = const_cast<UnitCollection&>(repository.GetUnitDefinitions());
    UnitAiType role;
    role.SetCollectionIndex(3);
    auto& infos = const_cast<UnitAiInfoCollection&>(repository.GetUnitAiInfoDefinitions());
    auto info = std::make_unique<UnitAiInfo>();
    info->SetUnitAiTypeReference(&role);
    infos.push_back(std::move(info));
    for (int combat : {25, 5}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetCollectionIndex(types.size());
        row->SetUnitType(combat == 25 ? "UNIT_STRONG" : "UNIT_WEAK");
        row->SetCombat(combat);
        row->SetRangedCombat(0);
        row->SetBombard(0);
        if (combat == 25) {
            UnitAiInfoReferenceCollection roles;
            roles.push_back(infos.At(0));
            row->SetAiInfoCollection(std::move(roles));
        }
        types.push_back(std::move(row));
        f.grants.types.push_back({.combat = combat});
    }
    GameCore::Game::Instance active;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    active.global_ai = &definitions.global_ai;
    definitions.global_ai.Initialize();
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    f.game.grants = &f.grants;
    f.game.lists.alive = {0, 1};
    f.game.turn_state(1).valid = f.game.turn_state(1).alive = true;
    player.ai_control = &f.control;
    GameCore::AI::Military military;
    player.military_ai = &military;
    GameCore::Barbarian::Manager barbarians;
    f.grants.barbarians = &barbarians;
    f.config.slots[1].level = init::major;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    f.turns.players[0].major = false;
    GameCore::Formation::Instance formation{};
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, f.roster.grants.movement.units, 0, 0};
    placement.occupants = [](PlotCoord, int) { return Simulation::Movement::Occupants{}; };
    f.roster.grants.max_melee = 30;
    Simulation::CityRangeAttack::DistrictStrength strength{f.grants, placement};
    GameCore::Map::Improvement::Builder builder{f.cities, f.rules};
    Wonders::World land{builder};
    GameCore::Map::Instance map{f.map, land};
    auto& visibility = map.EditPlayerVisibility();
    f.game.allocation = {0, 1};
    visibility.Initialize(44, 26, true, false);
    visibility.InitializePlayer(0);
    f.game.visibility = &visibility;
    f.game.map_instance = &map;
    DistrictConstruction::World sites{land, f.zones};
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    f.game.turn_state(0).valid = f.game.turn_state(0).alive = player.ever_alive = true;
    f.config.participants = {0, 1};
    GameCore::AI::Targets targets;
    check(targets.Initialize(&player, sites, strength), "bind district strength through live target analysis");
    GameCore::Game::GlobalParameters rules;
    player.external_targets = &targets;
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy participants[2];
    for (int id : {0, 1}) {
        participants[id].player = id;
        relations.players[id] = &participants[id];
    }
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &diplomacy;
    relations.war_types[0] = 0;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.parameters = &rules;
    auto& army = knowledge.m_playerArmies[1];
    auto sighting = [&](unsigned type, PlotCoord location, unsigned age) {
        GameCore::AI::UnitInfo seen{};
        seen.UnitId = army[type] + 1;
        seen.MilitaryFormation = GameCore::MilitaryFormationTypes{0};
        seen.KnownDamage = 0;
        seen.Location = location;
        seen.AreaId = seen.RegionId = 0;
        seen.TurnsSinceObservation = age;
        army.m_armySize[type].push_back(seen);
    };

    py::DistrictState state{0, true};
    GameCore::District::Combat combat{200};
    DistrictWork district{state, f.local.center};
    district.defenses = &combat;
    f.zoning.districts.push_back(&district);
    auto& a = f.ai();
    f.record.city.population = 10;
    f.record.identity.capital = true;
    f.building_defs[0].rules.wonder = true;
    f.record.buildings.entries[0].location = f.local.center;
    sighting(0, {17, 8}, 3);
    check(a.CalculateIsUnderThreat() == Priority{-1} && !a.underAttack(), "stale army is safe");
    army.m_armySize[0][0].TurnsSinceObservation = 2;
    check(a.CalculateIsUnderThreat() == Priority{7} && !a.underAttack(),
          "five-hex major at defense plus five includes capital, wonder and population");
    f.game.turn_state(1).alive = false;
    check(a.CalculateIsUnderThreat() == Priority{-1}, "stale alive list cannot restore wartime margin");
    f.game.turn_state(1).alive = true;
    auto& operation = military.install(0x10001, player);
    operation.editTarget().Enemy = GameCore::PlayerTypes{1};
    operation.editTarget().Location = {17, 8};
    operation.editTreeControlId() = 0x10002;
    GameCore::AI::Control::Callbacks callbacks;
    f.control.controllers.AddAt(operation.GetTreeControlId())->Initialize(operation.GetTreeControlId(), &callbacks);
    combat.outer_damage = 1;
    check(a.CalculateIsUnderThreat() == Priority{-1}, "friendly operation at five suppresses threat despite wall damage");
    combat.damage = 1;
    check(a.CalculateIsUnderThreat() == Priority{7}, "garrison damage bypasses operation exclusion");
    combat.damage = combat.outer_damage = 0;
    f.control.DestroyController(operation.GetTreeControlId());
    check(a.CalculateIsUnderThreat() == Priority{7}, "operation missing its controller is inactive");
    relations.war_types[0] = -1;
    check(a.CalculateIsUnderThreat() == Priority{-1}, "peace needs the larger defense margin");
    participants[1].denounced_turn[0] = 0;
    check(a.CalculateIsUnderThreat() == Priority{7}, "reverse denouncement uses hostile margin and priority");
    participants[1].ResetDenouncement(0);
    participants[0].denounced_turn[1] = 0;
    check(a.CalculateIsUnderThreat() == Priority{7}, "outgoing denouncement uses hostile margin");
    participants[0].ResetDenouncement(1);
    sighting(0, {16, 8}, 1);
    check(a.CalculateIsUnderThreat() == Priority{1}, "peaceful threat caps priority at one");
    relations.SetHasDeclaredFriendship(0, 1, true, 1);
    check(a.CalculateIsUnderThreat() == Priority{-1}, "declared friends excluded before strength comparison");
    relations.SetHasDeclaredFriendship(0, 1, false, 2);
    army.Reset();
    relations.war_types[0] = 0;
    f.config.slots[1].level = init::barbarian;
    sighting(0, {15, 8}, 0);
    check(a.CalculateIsUnderThreat() == Priority{7}, "barbarian within three hexes uses hostile margin");
    barbarians.defender_types.push_back(0);
    check(a.CalculateIsUnderThreat() == Priority{-1}, "camp defender contributes no attack strength");
    barbarians.defender_types.clear();
    f.config.slots[1].level = Simulation::Religion::minor_level;
    check(a.CalculateIsUnderThreat() == Priority{7}, "enemy minor within three hexes");
    relations.war_types[0] = -1;
    participants[0].denounced_turn[1] = 0;
    check(a.CalculateIsUnderThreat() == Priority{-1}, "denouncement alone cannot admit a peaceful minor");
    participants[0].ResetDenouncement(1);
    relations.war_types[0] = 0;
    f.config.slots[1].level = init::major;
    auto& observed = *const_cast<GameCore::Definition::Unit*>(types.At(0));
    observed.SetPseudoYieldReference(weights.At(1));
    check(a.CalculateIsUnderThreat() == Priority{-1}, "explorers contribute no attack strength");
    observed.SetPseudoYieldReference(nullptr);
    army.Reset();
    auto& siege = *const_cast<GameCore::Definition::Unit*>(types.At(1));
    siege.SetBombard(5);
    sighting(1, {15, 8}, 0);
    check(a.CalculateIsUnderThreat() == Priority{7}, "bombard gets twenty power and bypasses the melee cutoff");
    siege.SetBombard(0);
    army.Reset();
    sighting(1, {13, 8}, 0);
    sighting(1, {11, 8}, 1);
    check(a.CalculateIsUnderThreat() == Priority{-1} && !a.underAttack(), "two weak units do not trigger attack");
    sighting(1, {12, 9}, 2);
    f.config.slots[1].level = init::barbarian;
    check(a.CalculateIsUnderThreat() == Priority{-1} && a.underAttack(),
          "nearby barbarians set attack but cannot use the wartime override");
    f.config.slots[1].level = init::major;
    auto& fields = a.GetAutoArchive().variables;
    for (unsigned index : {2, 3, 4, 5}) fields[index].dirty = false;
    f.manager.DoTurnActivate(2, true, f.gameplay);
    check(fields[2].dirty && fields[3].dirty && fields[4].dirty && fields[5].dirty &&
          *static_cast<const int*>(fields[4].value) == 2, "activation archives threat, attack, desired and needed counts");
    check(a.GetCityThreat() == 7 && a.underAttack() && a.DefendersNeeded() == 2,
          "first activation counts three nearby units independently of strength and truncates weighted square root");
    army.IncrementTurn();
    f.manager.DoTurnActivate(2, false, f.gameplay);
    check(a.GetCityThreat() == 7 && a.underAttack(), "reactivation preserves city analysis");
    check(a.CalculateIsUnderThreat() == Priority{-1} && !a.underAttack(), "expired third sighting clears attack");
    assaultThreat(f);

    auto recruit = [&](unsigned id, int power, int ai) -> GameCore::Unit::Instance& {
        auto& unit = f.roster.grants.units.try_emplace(id, 0, 0, id).first->second;
        unit.health.combat = power;
        unit.ai_type = ai;
        return unit;
    };
    auto& weak = recruit(first, 8, 3);
    weak.SetAiController(999);
    NpcUnit view{999, -1, 0, 3, center, &weak};
    f.control.units.push_back(&view);
    auto& edits = weak.BindArchiveFields().variables;
    for (auto& field : edits) field.dirty = false;
    a.AssignDefender(&weak);
    check(edits[0].dirty && edits[1].dirty && edits[2].dirty, "explicit assignment marks all three unit fields");
    for (auto& field : edits) field.dirty = false;
    check(weak.GetAiController() == none && weak.ai_type == 4 && weak.barbarian_tribe == int(first) &&
          view.controller == none && view.GetAIType() == 4 && view.tribe == int(first),
          "explicit assignment clears controller and records city");
    auto& locked = recruit(first + 1, 80, 3);
    locked.SetAiController(111);
    a.CalculateDefendersNeeded();
    check(a.DefendersNeeded() == 1 && locked.ai_type == 3, "controlled unit cannot fill shortage");
    auto& tied = recruit(first + 2, 8, 3);
    auto& strong = recruit(first + 3, 20, 2);
    check(GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes{0}) == GameCore::UnitAITypes{3} &&
          GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes{1}) == GameCore::UnitAITypes{-1},
          "default roles use resolved AI tags");
    GameCore::AI::CultureAi culture;
    player.culture_ai = &culture;
    culture.Initialize(&player);
    GameCore::Game::NationalParks parks{builder};
    tied.park_charges = 1;
    check(culture.GetBestParkSpot() == -1 && !culture.GetBestParkTourism() && !culture.HasNaturalist(), "no reserved national park");
    strong.SetAiController(123);
    a.CalculateDefendersNeeded();
    check(!a.DefendersNeeded() && tied.ai_type == 4 && weak.ai_type == 4 &&
          strong.ai_type == 2 && strong.GetAiController() == 123,
          "surplus scout with a controller cannot replace a weaker defender");
    strong.SetAiController(none);
    a.CalculateDefendersNeeded();
    check(a.DefendersNeeded() == 0 && tied.ai_type == 4 && strong.ai_type == 4 &&
          weak.ai_type == 3 && weak.barbarian_tribe == -1 && strong.barbarian_tribe == int(first) &&
          view.GetAIType() == 3 && view.tribe == -1,
          "surplus scout replaces the first weakest defender in slot order");
    check(edits[0].dirty && !edits[1].dirty && edits[2].dirty,
          "replacement edits the old role and affiliation without writing a controller");
    for (int x : {4, 8}) {
        for (PlotCoord tile : {PlotCoord{x, 2}, {x - 1, 3}, {x, 3}, {x, 4}}) {
            auto& plot = f.rules.plots.at(f.map.GetPlotIndex(tile));
            plot.owner = 0;
            plot.city_id = first;
            plot.appeal = x == 4 ? 2 : 3;
        }
    }
    culture.RefreshParkSpots(parks);
    check(culture.GetBestParkSpot() == f.map.GetPlotIndex(4, 2),
          "ascending tourism order reverses the two park candidates returned in descending appeal order");
    std::stringstream parkRecord;
    Serialization::OStream parkOutput{parkRecord, f.defs, {}};
    parkOutput << culture;
    culture.Uninitialize();
    check(culture.GetBestParkSpot() == -1, "teardown cleared the prior park plan");
    Serialization::IStream parkInput{parkRecord, f.defs, {}};
    parkInput >> culture;
    {
        Components::Context context;
        Components::Game registry{context, {}};
        registry.national_parks_index = 0;
        registry.AddComponent(GameCore::Game::NationalParks::CreateComponent(builder), "GameNationalParks");
        f.game.components = &registry;
        check(culture.GetBestParkSpot() == f.map.GetPlotIndex(4, 2) && culture.GetBestParkTourism() == 8,
              "NPC defense reads the restored park plan and live tourism");
        f.game.components = nullptr;
    }
    tied.SetAiController(111);
    weak.park_charges = 1;
    a.CalculateDefendersNeeded();
    check(a.DefendersNeeded() == 1 && tied.ai_type == 3 && tied.barbarian_tribe == -1 &&
          tied.GetAiController() == 111 && weak.ai_type == 3 && strong.ai_type == 4,
          "park releases assigned defender without clearing control and reserves free candidate");
    auto& ship = recruit(first + 4, 30, 3);
    auto& mover = f.roster.grants.movement.units.try_emplace(ship.GetID()).first->second;
    mover.domain = 0;
    auto& coast = f.cities.plots.at(f.map.GetPlotIndex(13, 8));
    coast.water = true;
    coast.landmass = 1;
    f.cities.landmass_sizes[1] = 9;
    a.CalculateDefendersNeeded();
    check(a.DefendersNeeded() == 1 && ship.ai_type == 3, "small lake excludes a live sea unit");
    f.cities.landmass_sizes[1] = 10;
    a.CalculateDefendersNeeded();
    check(!a.DefendersNeeded() && ship.ai_type == 4 && ship.barbarian_tribe == int(first),
          "ocean-size neighbor admits a sea defender");
    f.record.city.population = 1;
    a.CalculateDefendersNeeded();
    check(a.DefendersNeeded() == -2 && !f.gameplay.calls, "surplus remains signed without dismissals or RNG");
    f.control.units.clear();
    targets.Uninitialize();
    f.game.map_instance = nullptr;
    f.game.visibility = nullptr;
    culture.Uninitialize();
    player.culture_ai = nullptr;
    player.external_targets = nullptr;
    player.ai_control = nullptr;
    player.military_ai = nullptr;
    f.grants.barbarians = nullptr;
    f.game.player_lifecycle.diplomacy = nullptr;
    f.zoning.districts.pop_back();
}

void activation() {
    Fixture f;
    auto& m = f.manager;
    check(f.game.players[0].GetCityManager() == &m && !f.game.players[1].GetCityManager() &&
          f.game.players[0].GetCities() == &f.cities.players.at(0), "listener and city roster bindings");
    auto& a = f.ai();
    auto& ai = f.control;
    check(f.roster.manager.ai_control == &ai && ai.listeners.size() == 1 &&
          ai.update.size() == 1 && ai.finish.size() == 1 && ai.begin.size() == 1 && ai.off_turn.size() == 1,
          "five control registrations on the live roster");
    a.eventTrees()[0] = 12;
    a.eventTrees()[3] = 13;
    m.tree_exists = [](Id tree) { return tree == 13; };
    f.record.turn.power.m_xFreePower.raw = 255;
    f.record.turn.power.m_xRequiredPowerTotal.raw = 512;
    scores(a.unitValues(), {100, 0, 0, 0, 0});
    m.DoTurnActivate(2, false, f.gameplay);
    m.DoTurnActivate(3, true, f.gameplay);
    check(f.steps.empty() && !f.queue.Front(), "manager suppresses reactivation and city gates priority");
    f.turns.players[0].human = true;
    a.DoTurnActivate(2, true, f.gameplay);
    check(a.powerSurplus().raw == -257 && a.eventTrees()[0] == none && a.eventTrees()[3] == 13 &&
          f.steps == std::vector{Step::terrain, Step::best_units} && !f.queue.Front(), "human analysis prefix");
    f.turns.players[0].human = false;
    f.steps.clear();
    f.config.slots[0].level = init::free_cities;
    a.setThreatState(GameCore::AI::Control::ControlPriority{3}, true);
    a.DoTurnActivate(2, true, f.gameplay);
    check(a.GetCityThreat() == -1 && !a.underAttack() && f.steps.empty() && !f.queue.Front(), "free cities only update threat");
    f.config.slots[0].level = init::major;
    m.tech_ready = m.policy_ready = m.diplomacy_ready = true;
    ai.BeginTurn();
    check(ai.HasOutOfTurnProcessing() && !m.m_cityYieldsCalculated, "begin listener");
    ai.DoTurn(false, f.gameplay);
    check(m.IsDoneOffTurn() && a.doneOffTurn() && f.steps.empty(), "off-turn job");
    ai.DoTurnActivate(true, f.gameplay);
    check(f.queue.Front() && f.queue.Front()->item == unit && f.steps.back() == Step::best_units,
          "registered activation applies ordered checks and production");
    f.queue.Clear();
    check(m.DoTurn(2) && f.queue.Front()->item == unit, "turn retry fills empty queue");
    m.DoTurnDeactivate(-1);
    f.queue.Clear();
    ai.DoTurnDeactivate(true);
    check(ai.IsDoneTurn() && f.queue.Front()->item == unit && f.gameplay.calls == 0, "forced priority drain");
    f.game.players[0].city_order.clear();
    f.cities.players[0].cities.erase(first);
    check(m.DoTurn(2) && m.m_cityAis.empty() && m.IsDoneOffTurn(), "removed cities leave no stale AI entry");
}

} // namespace

namespace Platform {

struct JobLifetimeTest {
    static bool submitted(const Job& job, std::string_view name) {
        return !job.task && !job.jobSet && job.id.m_nChannel == 31 && job.id.m_szName == name;
    }

    static void run(const Job& job) {
        static_assert(sizeof(Job) == 0x28 && std::is_abstract_v<Job> && std::has_virtual_destructor_v<Job>);
        static_assert(sizeof(JobID) == 0x10 && offsetof(JobID, m_szName) == 0 &&
                      offsetof(JobID, m_nHash) == 8 && offsetof(JobID, m_nChannel) == 12);
        check(!job.task && !job.jobSet && job.id.m_szName &&
              std::string_view(job.id.m_szName) == "<Null Job Name>" &&
              job.id.m_nHash == 0 && job.id.m_nChannel == 0, "unsubmitted job defaults");

        const char name[] = "VictoryStrategy";
        const JobID named(name, 0x80000001u);
        check(named.m_szName == name && named.m_nHash == 0 && named.m_nChannel == 0x80000001u,
              "job ID borrows the name and preserves all channel bits");
    }
};

} // namespace Platform

namespace GameCore::AI {

struct StrategicLifetimeTest {
    static void foundingTree(UnitDefinitions& defs, Fixture& f, MinorCityCenter& center, CityBuild& build) {
        namespace bt = BehaviorTree;
        auto& map = center.map;
        defs.catalog.game.map_instance = f.game.map_instance = &map;
        auto* region = map.EditRegions().Add();
        map.GetRegionBuilder().owners.at(f.local.center) = region;
        region->ChangePlotCount(1);

        Definition::BehaviorTreeCollection rows;
        auto row = std::make_unique<Definition::BehaviorTree>();
        row->SetTreeName("base");
        row->SetCollectionIndex(0);
        rows.push_back(std::move(row));
        Simulation::Test::BehaviorTreeGame active(&defs.catalog.global_ai);
        auto& factory = bt::Factory::Edit();
        auto& prototype = factory.configure(rows)[0];
        prototype.Initialize(1, factory.prototypeManager(), true);
        prototype.editDefinitions()[0] = {bt::NODE_SHAPE::NS_LEAF, bt::NODE_TYPE::NT_NOTIFY_OWNER, {bt::NotifyOwnerData{}}};
        bt::BehaviorTree::InitializeUpdateFunctions();
        bt::Manager trees;
        auto& player = f.game.players[0];
        if (!player.player_signals) player.player_signals = std::make_unique<Player::Signals>();
        player.ai_control = &f.control;
        f.control.initialized = true;
        player.behavior_trees = &trees;
        trees.grants = &f.grants;
        trees.Initialize(&player);

        auto& global = defs.catalog.global_ai;
        constexpr YieldTypes food{0}, production{1}, gold{2};
        global.InitializeFromStartPositions();
        check(!global.GetNumStartingCities() && !global.GetAverageYield(food).raw &&
              !global.GetAverageYieldError(food).raw, "empty roster leaves initialized yield arrays at zero");
        // The first pass includes the food tile at (21,8). The second uses
        // the axial center (20,8), which maps to (24,8) in plot coordinates.
        player.location = {20, 8};
        f.rules.plots.at(f.map.GetPlotIndex({21, 8})).terrain = 1;
        f.game.lists.alive = {1, 0};
        f.config.slots[1].level = init::barbarian;
        f.turns.players[1].valid = f.turns.players[1].alive = true;
        f.turns.players[0].alive = true;
        f.game.players[1].id = 1;
        f.game.players[1].location = {10, 6};
        player.era = -1;
        check(f.game.InitializePlayersFromStartPositions(false) && global.GetNumStartingCities() == 1 &&
              global.GetAverageYield(food).raw == 73 && global.GetAverageYieldError(food).raw == 77 &&
              global.GetAverageYield(production).raw == 438 && global.GetAverageYieldError(production).raw == 79 &&
              !global.GetAverageYield(gold).raw && !global.GetAverageYieldError(gold).raw,
              "live starts exclude barbarians, divide the Q8 sum once and square truncated deviations");
        player.era = 0;
        Targets targets;
        player.external_targets = &targets;
        auto& knowledge = targets.EditKnowledgeBase();
        knowledge.Initialize(&player);
        f.rates.effects[0].extra_per_population_q8 = 1;
        f.record.name = "Geneva";
        build.DoFoundCity();
        const auto& prefs = build.yieldPreferences();
        check(build.GetCityYield(food).raw == 1025 && build.m_yields[1][1] == 74 &&
              build.YieldAdvantage(food, true).raw == -916 && build.YieldAdvantage(food, false).raw == 799 &&
              build.YieldAdvantage(production, true).raw == 1460 &&
              build.YieldAdvantage(production, false).raw == -1788 &&
              prefs.size() == 3 && prefs[0].raw == -26 && prefs[1].raw == 25 && !prefs[2].raw,
              "founding ranks full potential, retaining the higher fractional live rate and signed Q8 ratios");
        auto observe = [&](int amount) {
            auto& known = knowledge.m_knownCities.emplace_back();
            known.m_location = {amount, 2};
            known.m_expectedYield = {amount, 6, 0};
            knowledge.IncrementTurn();
        };
        observe(5);
        check(knowledge.NumKnownCities() == global.GetNumStartingCities() &&
              build.YieldAdvantage(food, true).raw == 1025 && build.YieldAdvantage(production, false).raw == 1280,
              "equality switches to the owner's statistics and zero error returns the unscaled difference");
        observe(7);
        check(knowledge.GetAverageYield(food).raw == 1536 && knowledge.GetYieldError(food).raw == 362 &&
              build.YieldAdvantage(food, false).raw == -361 && build.YieldAdvantage(production, true).raw == 68 * 256,
              "known city sample deviation replaces the scaled plot error and a constant yield skips division");
        player.external_targets = nullptr;
        const auto id = build.eventTrees()[0];
        auto* tree = trees.FindById(id);
        check(tree && !tree->temporary() && tree->GetTreeName() == "base" && tree->ownerName() == "City Geneva" &&
              tree->GetRequestPriority() == Control::ControlPriority{2} && f.control.Find(tree->GetControlId()) &&
              f.record.GetAiController() == tree->GetControlId() && center.strategy.GetPrimaryRegions() == IdList{region->GetID()},
              "SQL founding event creates a persistent controller for the new city");
        std::vector<unsigned> notices;
        auto disconnect = player.GetSignals().behavior_tree_notification.Subscribe(
            [&](unsigned treeId, int) { notices.push_back(treeId); });
        f.control.DoTurnActivate(true, f.gameplay);
        f.control.DoTurn(true, f.gameplay);
        check(build.eventTrees()[0] == id && trees.FindById(id) == tree && tree->GetActionState() == bt::ACTION_STATE::BT_SUCCESS &&
              notices == std::vector{id} && !f.gameplay.calls, "control keeps and runs the founding tree once without RNG");
        disconnect();
        trees.Uninitialize();
        player.behavior_trees = nullptr;
        defs.catalog.game.map_instance = nullptr;
    }

    static void agendaReplay(Player::Instance& player, GlobalAi& global, Random& gameplay) {
        Game::GreatPeople people;
        auto& budget = player.GetEconomicAI();
        budget.bindSavings({10, 2, 3, 4}, YieldTypes{2}, people);
        check(budget.Initialize(&player), "agenda savings fixture");
        Research research;
        CultureAi culture;
        player.research_ai = &research;
        player.culture_ai = &culture;
        research.Initialize(&player);
        culture.Initialize(&player);
        const ResolutionTypes res{0};
        const DiscussionTypes disc{0};
        check(!culture.favoredCivics()[0] && culture.favoredPolicies()[0] &&
              !culture.IsResolutionFavored(res) && !culture.IsResolutionDisfavored(res) &&
              !culture.IsDiscussionFavored(disc) && !culture.IsDiscussionDisfavored(disc),
              "leader policy and neutral congress before replay");
        player.difficulty = 1;
        research.AddPlayerAgenda(AgendaTypes{0});
        budget.AddPlayerAgenda(AgendaTypes{0});
        culture.AddPlayerAgenda(AgendaTypes{0});
        check(!research.IsFavoredTech(TechTypes{1}) && culture.favoredCivics()[0] &&
              !culture.favoredPolicies()[0] && budget.savingWeights()[0] == 7 && budget.totalSavingWeight() == 16,
              "direct replay applies both Boolean overrides and signed savings below the tech threshold");
        player.difficulty = 2;
        player.InitializeAgenda(0);
        check(research.IsFavoredTech(TechTypes{1}) && !research.IsFavoredTech(TechTypes{0}) &&
              budget.savingWeights()[0] == 4 && budget.savingWeights()[1] == 2 && budget.totalSavingWeight() == 13 &&
              culture.IsResolutionFavored(res) && !culture.IsResolutionDisfavored(res) &&
              !culture.IsDiscussionFavored(disc) && culture.IsDiscussionDisfavored(disc) &&
              culture.EditFavoredResolutions()[0] == 2 && culture.EditFavoredDiscussions()[0] == -2,
              "player replay applies the tech threshold, recomputes the full sum and accumulates congress signs");
        global.GetResolutionHandler().AddListDirectly("RA", player, HandicapTypes{2}, true);
        global.GetDiscussionHandler().AddListDirectly("DA", player, HandicapTypes{2}, true);
        check(culture.EditFavoredResolutions()[0] == 1 && culture.EditFavoredDiscussions()[0] == -1 &&
              !gameplay.calls, "direct list removal uses the same congress vectors without RNG");
        culture.Uninitialize();
        research.Uninitialize();
        budget.Uninitialize();
        player.culture_ai = nullptr;
        player.research_ai = nullptr;
    }

    static void boostLists(UnitDefinitions& defs, Fixture& f) {
        namespace bt = BehaviorTree;
        using namespace Definitions;
        auto& player = f.game.players[0];
        auto& global = defs.catalog.global_ai;
        global.m_defaultAiDiscount = 0;
        global.m_valueHorizons[1] = 21;
        for (int i = 0; i < 13; ++i) {
            auto& name = defs.append(GetBoostNameDefinitions());
            name.SetBoostValue(i);
        }
        for (int i = 0; i < 3; ++i) {
            auto handler = std::make_unique<Definition::BoostHandler>();
            handler->SetDatabaseRowId(i + 1);
            handler->SetCollectionIndex(i);
            handler->SetBoostTypeReference(GetBoostNameDefinitions().At(i == 0 ? 12 : i));
            handler->SetBehaviorTree("seek");
            handler->SetOperationName(nullptr);
            handler->SetUniquenessTag(i == 0 ? "BUILD" : "OTHER");
            handler->SetWinnowFunction(i == 0 ? nullptr : i == 1 ? "NoTechFor" : "NoCampKnowledge");
            const_cast<Definition::BoostHandlerCollection&>(GetBoostHandlerDefinitions()).push_back(std::move(handler));
        }
        for (int i = 0; i < 5; ++i) {
            auto boost = std::make_unique<Definition::Boost>();
            boost->SetCollectionIndex(i);
            boost->SetBoostReference(GetBoostNameDefinitions().At(i == 2 ? 1 : i == 3 ? 2 : 12));
            boost->technology = i == 4 ? -1 : i;
            boost->civic = i == 4 ? 0 : -1;
            if (i == 1) {
                boost->improvement = 7;
                boost->boosting_tech = 0;
                boost->unit1 = 0;
            }
            const_cast<Definition::BoostCollection&>(GetBoostDefinitions()).push_back(std::move(boost));
        }
        for (int i = 0; i < 5; ++i) {
            auto& tech = defs.append(GetTechnologyDefinitions());
            tech.SetDatabaseRowId(i == 1 ? 1 : i + 2);
            tech.SetTechnologyType(i == 1 ? "TECH_FAST" : "TECH_OTHER");
            tech.SetCost(i == 1 ? 1 : 5);
            tech.SetEraReference(0);
            tech.SetIsEmbarkAll(true);
            Definition::BoostReferenceCollection refs;
            if (i != 4) refs.push_back(GetBoostDefinitions().At(i));
            if (i == 1) refs.push_back(GetBoostDefinitions().At(0));
            tech.SetBoostCollectionReference(std::move(refs));
            f.techs.definitions.push_back(tech);
            f.techs.iteration.push_back(static_cast<GameCore::TechTypes>(i));
            f.techs.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        }
        auto& civic = defs.append(GetCivicDefinitions());
        civic.SetDatabaseRowId(1);
        civic.SetCivicType("CIVIC_TEST");
        civic.SetBoostCollectionRef({4, 0});
        defs.append(GetCivicDefinitions()).SetBoostCollectionRef({});
        Player::Techs techs{f.techs};
        techs.queue = {1};
        techs.boost_triggered[3] = true;
        Player::Culture civics{f.culture};
        Player::Influence influence;
        Player::Resources stock{Simulation::Economic{100}, {}};
        Simulation::PlayerUpkeep upkeep{f.techs, techs, f.roster.grants.treasury, f.culture, civics, influence, stock};
        upkeep.science.beliefs_q8 = 256;
        f.roster.manager.upkeep = &upkeep;
        f.roster.grants.build_units = {1};
        player.game_era = 1;
        Game::GlobalParameters parameters;
        Context::Globals::ms_pkParameters = &parameters;
        Definition::BehaviorTreeCollection prototypes;
        auto row = std::make_unique<Definition::BehaviorTree>();
        row->SetTreeName("seek");
        row->SetCollectionIndex(0);
        prototypes.push_back(std::move(row));
        Simulation::Test::BehaviorTreeGame active(&global);
        auto& factory = bt::Factory::Edit();
        auto& prototype = factory.configure(prototypes)[0];
        prototype.Initialize(1, factory.prototypeManager(), true);
        prototype.editDefinitions()[0] = {bt::NODE_SHAPE::NS_LEAF, bt::NODE_TYPE::NT_NOTIFY_OWNER, {bt::NotifyOwnerData{}}};
        bt::BehaviorTree::InitializeUpdateFunctions();
        bt::Manager trees;
        player.behavior_trees = &trees;
        trees.grants = &f.grants;
        trees.Initialize(&player);
        auto leader = std::make_unique<Definition::Leader>();
        leader->SetCollectionIndex(GetLeaderDefinitions().GetCount());
        leader->SetLeaderType("TEST_BOOST_LEADER");
        const auto syntheticLeader = leader->GetTypeHash();
        const_cast<Definition::LeaderCollection&>(GetLeaderDefinitions()).push_back(std::move(leader));
        defs.append(GetSavingTypeDefinitions()).SetDatabaseRowId(1);
        auto& policy = defs.append(GetPolicyDefinitions());
        policy.SetDatabaseRowId(1);
        policy.SetSlotReference(&defs.append(GetGovernmentSlotDefinitions()));
        defs.append(GetResolutionDefinitions()).SetDatabaseRowId(1);
        defs.append(GetDiscussionDefinitions()).SetDatabaseRowId(1);
        agendaReplay(player, global, f.gameplay);
        ImprovementTimingTest::boostTurns(player, trees, f.gameplay, syntheticLeader);
        trees.Uninitialize();
        player.behavior_trees = nullptr;
        Context::Globals::ms_pkParameters = defs.restore.parameters;
        f.roster.manager.upkeep = nullptr;
    }

    static void strategicArchive() {
        constexpr std::string_view names[] = {
            "m_priority", "m_settleCities", "m_cityPlanner", "m_primaryRegions", "m_expansionRegions",
            "m_tertiaryRegions", "m_doneIslandCheck", "m_isOnIsland", "m_commemorateEra",
            "m_victoryManager", "m_yieldSensitivityBoost"
        };
        struct Releases final : Simulation::ArchiveSync {
            std::array<std::string_view, 11> fields{};
            unsigned count{};
            bool detached{};
            void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
                if (count < fields.size()) fields[count] = field.name;
                ++count;
            }
            void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
        } released;
        {
            GrandStrategic ai;
            auto& archive = ai.m_syncArchive;
            const auto& fields = archive.variables;
            check(!ai.m_pPlayer && archive.owner == &ai && archive.header.m_typeName == "AI::GrandStrategic" &&
                  fields.size() == std::size(names), "fresh strategic archive");
            for (unsigned i = 0; i < std::size(names); ++i)
                check(fields[i].name == names[i] && fields[i].value && !fields[i].dirty,
                      "strategic fields register clean in native order");
            check(*static_cast<const Control::ControlPriority*>(fields[0].value) == Control::ControlPriority{4} &&
                  fields[1].value == &ai.settleEvaluators() && fields[9].value == &ai.victoryStrategy() &&
                  fields[2].value == &std::as_const(ai).GetCityPlanner() && !fields[2].dirty,
                  "strategic archive borrows the live jobs and planner");
            check(fields[2].value == &ai.GetCityPlanner() && fields[2].dirty,
                  "only the mutable planner accessor records an edit");
            archive.sync = &released;
        }
        check(released.detached && released.count == std::size(names) &&
              std::equal(std::begin(names), std::end(names), released.fields.rbegin()),
              "strategic fields release in reverse order before archive detach");
    }

    static void capturedEconomicAI(const char* path) {
        sqlite3* raw{};
        check(!sqlite3_open_v2(path, &raw, 1, nullptr), "open archived gameplay database read-only");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        UnitDefinitions::Restore restore;
        auto fixture = std::make_unique<Fixture>();
        auto& f = *fixture;
        Simulation::Test::DefinitionContext catalog{f.game};
        catalog.context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
        catalog.context.LoadCatalogs();
        Game::Instance active;
        active.global_ai = &catalog.global_ai;
        Context::Globals::ms_pkCurrentGame = &active;
        catalog.global_ai.Initialize();
        auto& game = f.game;
        game.grants = &f.grants;
        game.config.slots[63].civilization = Utilities::MakeHash("CIVILIZATION_BARBARIAN");
        game.config.slots[63].level = init::barbarian;
        game.turn_state(63).valid = true;
        auto& player = game.players[63];
        player.game = &game;
        player.id = 63;
        player.ever_alive = true;
        Control::Manager control;
        control.player = 63;
        player.ai_control = &control;
        CityManager cities{&player};
        player.m_pkCityAIManager = &cities;
        Governors::Attach(player);
        auto& governors = *Governors::Find(player);
        Research research;
        player.research_ai = &research;
        auto& economy = player.GetEconomicAI();
        const auto gameplay = f.gameplay.calls, map = f.map_random.calls;
        Serialization::IStream input{std::cin, f.defs, {}};
        Serialization::OStream output{std::cout, f.defs, {}};
        for (int i = 0; i < 4; ++i) {
            input >> economy >> governors >> research;
            check(economy.IsInitialized() && economy.GetOwner() == PlayerTypes{63} &&
                  economy.savings().empty() && economy.yieldPriorityBoosts().size() == 6 &&
                  economy.tradeManager().bestRoad() == RouteTypes{-1} && governors.boundTo(player) &&
                  research.GetOwner() == PlayerTypes{63} && research.EditFavoredTechs().size() == 77 &&
                  research.GetTechModifierAnalyzers().size() == 77 &&
                  player.GetSignals().start_new_turn.count == 2 && player.GetSignals().off_turn_processing.count == 2,
                  "restored one governor and one barbarian research listener with the original catalog");
            output << economy << governors << research;
            check(!research.HasAnalyzedTechTree() && control.DispatchOffTurn() && research.HasAnalyzedTechTree() &&
                  !control.DispatchOffTurn() && f.gameplay.calls == gameplay && f.map_random.calls == map,
                  "loaded barbarian consumes one research pass without new RNG draws");
        }
        check(std::cin.peek() == EOF, "economic, governor and research records consumed exactly");
        research.Uninitialize();
        governors.Uninitialize();
        economy.Uninitialize();
        player.research_ai = nullptr;
        player.m_pkCityAIManager = nullptr;
        player.ai_control = nullptr;
    }

    static void capturedStrategy(const char* path) {
        sqlite3* raw{};
        check(!sqlite3_open_v2(path, &raw, 1, nullptr), "open the archived gameplay database read-only");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        UnitDefinitions::Restore restore;
        auto fixture = std::make_unique<Simulation::Test::DefinitionContext>();
        fixture->context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
        fixture->context.LoadCatalogs();
        Game::Instance active;
        active.global_ai = &fixture->global_ai;
        Context::Globals::ms_pkCurrentGame = &active;
        fixture->global_ai.Initialize();
        auto& game = fixture->game;
        game.config.slots[63].civilization = Utilities::MakeHash("CIVILIZATION_BARBARIAN");
        game.config.slots[63].level = init::barbarian;
        game.turn_state(63).valid = true;
        auto& player = game.players[63];
        player.game = &game;
        player.id = 63;
        player.ever_alive = true;
        Control::Manager control;
        player.ai_control = &control;
        game.config.slots[63].SetAsAI();
        player.player_signals = std::make_unique<Player::Signals>();
        control.Initialize(&player);
        GrandStrategic ai;
        player.grand_strategic_ai = &ai;
        const auto unit = Definitions::GetUnitDefinitions().FindIndex(1983448017u);
        check(unit >= 0, "match first archived unit to its original definition");
        ValueManager definitions{};
        Serialization::IStream input{std::cin, definitions, {}};
        Serialization::OStream output{std::cout, definitions, {}};
        for (int i = 0; i < 4; ++i) {
            input >> ai;
            control.InitializePostLoad();
            control.InitializePostLoad();
            check(control.listeners.size() == 1 && control.update.empty() && control.finish.empty(),
                  "each strategic reload has exactly one activation slot");
            const auto& jobs = ai.settleEvaluators();
            const auto& units = ai.GetUnitProduction();
            check(ai.boundTo(player) && ai.GetPrimaryRegions().empty() && ai.GetSecondaryRegions().empty() &&
                  !units.IsReady() && !fixture->gameplay.calls && !fixture->map.calls &&
                  player.GetSignals().start_new_turn.count == 1 && player.GetSignals().off_turn_processing.count == 1 &&
                  player.GetSignals().YieldBonus.GetSubscriptionCount() == 1 &&
                  ai.m_cityConverted.get() && ai.m_eraChanged.get() && ai.m_populationChangedHandle.get(),
                  "one listener per signal after reload without RNG");
            if (i % 2 == 0) {
                check(ai.GetTertiaryRegions().empty() && jobs.empty() && units.m_offenseUnits.empty(),
                      "initial barbarian archive clears later settlement jobs and unit estimates");
            } else {
                check(ai.GetTertiaryRegions().size() == 4 && ai.GetTertiaryRegions()[0] == 131073 &&
                      jobs.size() == 12 && jobs[0].GetRegion() == 65536 && jobs[0].sites.size() == 5 &&
                      jobs[0].scratch.CulturalPressure == 20 && jobs[0].scratch.IsCoastal && jobs[0].scratch.IsValid &&
                      jobs[0].evaluator && !jobs[0].IsReady() && units.m_offenseUnits.size() == 16 &&
                      units.m_offenseUnits[0].EfficiencyAgainstPlayer.size() == 64 &&
                      units.GetUnitEfficiency(UnitTypes{unit}).raw == 976, "restored barbarian settlement and unit state");
            }
            output << ai;
            control.DoTurnActivate(false, fixture->gameplay);
            check(!fixture->gameplay.calls && !fixture->map.calls, "resuming strategy preserves both RNG streams");
        }
        check(std::cin.peek() == std::char_traits<char>::eof(), "strategic component stops before Homeland");
        ai.Uninitialize();
        check(!player.GetSignals().start_new_turn.count && !player.GetSignals().off_turn_processing.count &&
              player.GetSignals().turn_activate.Empty() && !player.GetSignals().YieldBonus.GetSubscriptionCount() &&
              !ai.m_cityConverted.get() && !ai.m_eraChanged.get() && !ai.m_populationChangedHandle.get(),
              "strategic teardown disconnects loaded listeners");
    }

    static void strategicSignals(Fixture& f, GrandStrategic& ai, GlobalAi& global) {
        auto& player = f.game.players[0];
        auto& signals = player.GetSignals();
        const auto gameplaySeed = f.gameplay.seed, mapSeed = f.map_random.seed;
        auto& fields = ai.m_syncArchive.variables;
        const auto& pendingEra = *static_cast<const bool*>(fields[8].value);
        auto& planner = ai.GetCityPlanner();
        check(signals.YieldBonus.GetSubscriptionCount() == 1 && !signals.YieldBonus.Dispatch(YieldTypes{1}).raw &&
              !ai.DesiredYieldBonus(YieldTypes{-1}).raw, "one zero yield contribution after repeated loads");
        {
            auto bonus = signals.YieldBonus.Subscribe([](YieldTypes yield) {
                return FixedPoint::FromRaw(int(yield) * -73);
            });
            check(signals.YieldBonus.Dispatch(YieldTypes{2}).raw == -146, "preserve fractional yield contributions");
        }
        check(global.indices.SETTLEMENT_DECAY_AMOUNT == CitySettlementPreferences{1},
              "the decay index follows the catalog");
        ai.EditSettlementValues()[1] = 7;
        planner.m_expansionScore = INT32_MIN + 10;
        planner.ChangeExpansionScore(-11);
        check(planner.GetExpansionScore() == INT32_MAX, "planner addition wraps at 32 bits");
        const auto turns = planner.GetTurnsSinceLastCityFounding();
        f.record.districts.Initialize(f.record, f.cities);
        f.record.city.population = 1;
        Player::Religion owner{1};
        City::Instance other{{1, 0x30007}, owner};
        other.districts.Initialize(other, f.cities);
        other.city.population = 1;
        fields[2].dirty = false;
        other.city.ChangePopulation(1);
        f.record.city.ChangePopulation(-1);
        check(!fields[2].dirty && planner.GetExpansionScore() == INT32_MAX,
              "foreign growth and rejected population loss skip planner edits");
        f.record.city.ChangePopulation(3);
        check(fields[2].dirty && planner.GetExpansionScore() == INT32_MAX - 14,
              "a multi-citizen gain takes a single double decay");
        f.record.city.ChangePopulation(-3);
        check(planner.GetExpansionScore() == INT32_MAX - 28 && planner.GetTurnsSinceLastCityFounding() == turns,
              "loss also decays without resetting the settlement clock");

        ai.victoryStrategy().Initialize(&player);
        Game::GreatPeople people;
        Simulation::Score::Eras scores;
        Simulation::Components::Context context;
        Simulation::Components::Game registry{context, {}};
        registry.AddComponent(std::make_unique<Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
        registry.eras_index = 0;
        auto* previous = std::exchange(f.game.components, &registry);
        auto& eras = *Game::Eras::Edit(registry);
        fields[8].dirty = false;
        f.config.slots[0].status = 3;
        eras.SetCurrentEra(1, 50);
        check(!fields[8].dirty && !pendingEra, "human era changes leave the flag untouched");
        f.config.slots[0].status = 2;
        eras.SetCurrentEra(2, 60);
        ai.DoTurnActivate(Control::ControlPriority{3}, true);
        ai.DoTurnActivate(Control::ControlPriority{4}, false);
        check(fields[8].dirty && pendingEra, "commemoration waits for first strategic activation");
        ai.DoTurnActivate(Control::ControlPriority{4}, true);
        check(!pendingEra && !eras.GetPlayerNumAllowedCommemorations(0),
              "minor activation consumes the flag without a commemoration order");
        f.game.components = previous;

        namespace bt = BehaviorTree;
        Definition::BehaviorTreeCollection rows;
        auto row = std::make_unique<Definition::BehaviorTree>();
        row->SetTreeName("conversion");
        row->SetCollectionIndex(0);
        rows.push_back(std::move(row));
        Simulation::Test::BehaviorTreeGame active(&global);
        auto& factory = bt::Factory::Edit();
        auto& prototype = factory.configure(rows)[0];
        prototype.Initialize(1, factory.prototypeManager(), true);
        prototype.editDefinitions()[0] = {bt::NODE_SHAPE::NS_LEAF, bt::NODE_TYPE::NT_NOTIFY_OWNER, {bt::NotifyOwnerData{}}};
        bt::BehaviorTree::InitializeUpdateFunctions();
        bt::Manager trees;
        player.behavior_trees = &trees;
        trees.grants = &f.grants;
        trees.Initialize(&player);
        global.GetReligiousManager().OnPlayerIntroduced(PlayerTypes{0});
        auto& religion = player.GetReligiousAI();
        f.turns.players[1].valid = true;
        f.config.slots[1].level = init::major;
        auto& changes = f.game.GetSignals().city_changes_religion;
        changes.Emit(&other, -1, 2);
        religion.SetFavoredReligion(ReligionTypes{1});
        changes.Emit(&other, 1, 1);
        changes.Emit(&other, 2, 1);
        changes.Emit(&f.record, 1, 2);
        f.config.world_builder = true;
        changes.Emit(&other, 1, 2);
        f.config.world_builder = false;
        check(!trees.FindById(0x10000), "no event for missing preference, retained or gained faith, minor or editor");
        bool beforeInitiation = false;
        auto observe = signals.unit_event.SubscribeHandle([&](AiEvent event, GameModifierAnalysis* trigger) {
            beforeInitiation = event == AiEvent{0} && trigger && trigger->CityId == other.GetComponentID() &&
                !other.faith.HasBeenInitiated(2);
        });
        other.faith.SetMajorityReligion(1);
        other.faith.entries.push_back(City::ReligionInCity{ReligionTypes{2}, 0, FixedPoint{100}, false});
        other.faith.RecomputeFollowers(1, -1, f.religions);
        const auto* tree = trees.FindById(0x10000);
        check(beforeInitiation && other.faith.HasBeenInitiated(2) && tree && !trees.FindById(0x20001) &&
              tree->temporary() && tree->ownerName() == "AI_EVENT_RELIGIOUS_CITY_CONVERTED" &&
              tree->GetRequestPriority() == Control::ControlPriority{3} &&
              tree->GetTrigger().CityId == other.GetComponentID() && !tree->GetTrigger().City &&
              tree->GetTrigger().UnitList.empty(), "one live conversion delivers a city ID before initiation");
        ai.Uninitialize();
        changes.Emit(&other, 1, 2);
        f.record.city.ChangePopulation(1);
        eras.SetCurrentEra(3, 70);
        check(!signals.YieldBonus.GetSubscriptionCount() && !trees.FindById(0x20001) &&
              planner.GetExpansionScore() == INT32_MAX - 28 && !pendingEra &&
              f.gameplay.seed == gameplaySeed && f.map_random.seed == mapSeed &&
              !f.gameplay.calls && !f.map_random.calls, "teardown stops all four channels without RNG");
        trees.Uninitialize();
        player.behavior_trees = nullptr;
    }

    static void settlementRegions() {
        using namespace Definitions;
        sqlite3* raw{};
        check(!sqlite3_open(":memory:", &raw), "open settlement list database");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        check(!sqlite3_exec(raw, R"(
            CREATE TABLE Leaders(LeaderType, InheritFrom);
            CREATE TABLE LeaderTraits(LeaderType, TraitType);
            CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
            CREATE TABLE AgendaTraits(AgendaType, TraitType);
            CREATE TABLE Difficulties(DifficultyType);
            CREATE TABLE AllowedMoves(AllowedMoveType, Value, IsHomeland, IsTactical);
            INSERT INTO AllowedMoves VALUES ('First Turn Settler',0,1,0);
            CREATE TABLE Buildings(BuildingType);
            CREATE TABLE Districts(DistrictType);
            CREATE TABLE AiBuildSpecializations(SpecializationType);
            CREATE TABLE PlotEvalConditions(ConditionType);
            CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
            CREATE TABLE AiFavoredItems(ListType, Item, Favored BOOLEAN, Value, StringVal, TooltipString);
            INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_GENEVA','LEADER_MINOR_CIV_SCIENTIFIC'),
                ('LEADER_MINOR_CIV_SCIENTIFIC','LEADER_MINOR_CIV_DEFAULT'), ('LEADER_MINOR_CIV_DEFAULT',NULL);
            INSERT INTO LeaderTraits VALUES ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT'),
                ('LEADER_MINOR_CIV_SCIENTIFIC','MINOR_CIV_SCIENTIFIC_TRAIT'),
                ('LEADER_MINOR_CIV_GENEVA','MINOR_CIV_GENEVA_TRAIT');
            INSERT INTO PlotEvalConditions VALUES ('Nearest Enemy City'),('Nearest Friendly City'),('New Resources'),
                ('Inner Ring Yield'),('Total Yield'),('Coastal'),('Fresh Water'),('Specific Resource'),
                ('Specific Feature'),('Resource Class'),('Foreign Continent'),('Cultural Pressure');
            CREATE TABLE Agendas(AgendaType);
            CREATE TABLE CommemorationTypes(CommemorationType);
            CREATE TABLE Projects(ProjectType);
            INSERT INTO Agendas VALUES ('AGENDA_TEST');
            INSERT INTO AgendaTraits VALUES ('AGENDA_TEST','TEST_TRAIT');
            INSERT INTO CommemorationTypes VALUES ('COMMEMORATION_TEST');
            INSERT INTO Projects VALUES ('PROJECT_TEST');
            CREATE TABLE Units(UnitType);
            CREATE TABLE Yields(YieldType);
            INSERT INTO Yields VALUES ('YIELD_FOOD'), ('YIELD_PRODUCTION'), ('YIELD_GOLD');
            CREATE TABLE ScenarioSpecificCommand(CommandName, TargetHeuristic, TraitName);
            INSERT INTO ScenarioSpecificCommand VALUES ('TEST','SCORE','TRAIT_TEST');
            INSERT INTO CivilizationTraits VALUES ('CIVILIZATION_GENEVA','TRAIT_TEST');
            INSERT INTO AiLists VALUES
                ('AgendaTest',NULL,'Agendas',NULL,NULL,'TEST_TRAIT'),
                ('CommemorationTest',NULL,'Commemorations',NULL,NULL,'TEST_TRAIT'),
                ('ProjectTest',NULL,'Projects',NULL,NULL,'TEST_TRAIT'),
                ('StrategyTest',NULL,'Strategies',NULL,NULL,'TEST_TRAIT'),
                ('UnitsTest','MINOR_CIV_DEFAULT_TRAIT','Units',NULL,NULL,NULL),
                ('YieldsTest','MINOR_CIV_DEFAULT_TRAIT','Yields',NULL,NULL,NULL),
                ('SensitivityTest','MINOR_CIV_DEFAULT_TRAIT','YieldSensitivities',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems VALUES
                ('AgendaTest','AGENDA_TEST',1,5,NULL,NULL),
                ('CommemorationTest','COMMEMORATION_TEST',0,3,NULL,NULL),
                ('ProjectTest','PROJECT_TEST',1,-2,NULL,NULL),
                ('StrategyTest','STRATEGY_NAVAL',1,3,NULL,NULL),
                ('UnitsTest','UNIT_SETTLER',1,-2,NULL,NULL),
                ('YieldsTest','YIELD_PRODUCTION',1,50,NULL,NULL),
                ('SensitivityTest','YIELD_PRODUCTION',1,25,NULL,NULL);
            CREATE TABLE SettlementPreferences(PreferenceType);
            CREATE TABLE Strategies(StrategyType);
            CREATE TABLE PseudoYields(PseudoYieldType);
            CREATE TABLE Technologies(TechnologyType);
            INSERT INTO SettlementPreferences VALUES ('SETTLEMENT_CITY_MINIMUM_VALUE'), ('SETTLEMENT_DECAY_AMOUNT');
            CREATE TABLE TriggeredBehaviorTrees(TriggerType);
            INSERT INTO TriggeredBehaviorTrees VALUES ('TEST_CONVERSION');
            INSERT INTO AiLists VALUES ('Conversion','MINOR_CIV_DEFAULT_TRAIT','TriggeredTrees',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems VALUES ('Conversion','TEST_CONVERSION',1,0,NULL,NULL);
            INSERT INTO PseudoYields VALUES ('PSEUDOYIELD_UNIT_NAVAL_COMBAT');
            INSERT INTO Technologies VALUES ('TECH_SAILING');
            INSERT INTO AiLists VALUES ('StandardSettlePlot','TRAIT_LEADER_MAJOR_CIV','PlotEvaluations',NULL,NULL,NULL),
                ('Minor Civ Homeland','MINOR_CIV_DEFAULT_TRAIT','Homeland',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems VALUES ('Minor Civ Homeland','First Turn Settler',1,0,NULL,NULL);
            INSERT INTO AiFavoredItems VALUES
                ('StandardSettlePlot','Inner Ring Yield',0,2,'YIELD_PRODUCTION',NULL),
                ('StandardSettlePlot','Total Yield',0,2,'YIELD_PRODUCTION',NULL),
                ('StandardSettlePlot','Fresh Water',0,20,NULL,NULL),
                ('StandardSettlePlot','Cultural Pressure',1,-6,NULL,NULL);
        )", nullptr, nullptr, nullptr), "seed settlement preferences");
        Fixture f(Fixture::Startup::withControl);
        UnitDefinitions defs(f.game);
        for (unsigned i = 0; i < GetYieldDefinitions().GetCount(); ++i)
            const_cast<Definition::Yield*>(GetYieldDefinitions().At(i))->SetDatabaseRowId(i + 1);

        defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        auto& leader = defs.append(GetLeaderDefinitions(), [](auto& row) {
            row.SetLeaderType("LEADER_MINOR_CIV_GENEVA");
        });
        defs.append(GetCivilizationDefinitions(), [](auto& row) { row.SetCivilizationType("CIVILIZATION_GENEVA"); });
        defs.append(GetTerrainDefinitions());
        auto& move = defs.append(GetAllowedMoveDefinitions(), [](auto& row) {
            row.SetAllowedMoveType("First Turn Settler");
        });
        move.SetDatabaseRowId(1);
        move.SetValue(0);
        move.SetIsIsHomeland(true);
        for (auto name : {"Nearest Enemy City", "Nearest Friendly City", "New Resources", "Inner Ring Yield",
                          "Total Yield", "Coastal", "Fresh Water", "Specific Resource", "Specific Feature",
                          "Resource Class", "Foreign Continent", "Cultural Pressure"}) {
            defs.append(GetPlotEvalConditionDefinitions(), [&](auto& condition) {
                condition.SetDatabaseRowId(condition.GetCollectionIndex() + 1);
                condition.SetConditionType(name);
            });
        }
        const auto named = []<class T>(const Definition::DefinitionCollectionWithTypeIndex<T>& rows,
                                       void (T::*setter)(const char*), const char* name) -> T& {
            return UnitDefinitions::append(rows, [&](T& row) {
                row.SetDatabaseRowId(rows.GetCount() + 1);
                (row.*setter)(name);
            });
        };
        named(GetAgendaDefinitions(), &Definition::Agenda::SetAgendaType, "AGENDA_TEST");
        named(GetCommemorationTypeDefinitions(), &Definition::CommemorationType::SetCommemorationType,
              "COMMEMORATION_TEST");
        named(GetProjectDefinitions(), &Definition::Project::SetProjectType, "PROJECT_TEST");
        named(GetSettlementPreferenceDefinitions(), &Definition::SettlementPreference::SetPreferenceType,
              "SETTLEMENT_CITY_MINIMUM_VALUE");
        named(GetSettlementPreferenceDefinitions(), &Definition::SettlementPreference::SetPreferenceType,
              "SETTLEMENT_DECAY_AMOUNT");
        auto& event = named(GetAiEventDefinitions(), &Definition::AiEvent::SetEventType,
                            "AI_EVENT_RELIGIOUS_CITY_CONVERTED");
        auto& trigger = named(GetTriggeredBehaviorTreeDefinitions(), &Definition::TriggeredBehaviorTree::SetTriggerType,
                              "TEST_CONVERSION");
        trigger.SetEventReference(&event);
        trigger.SetTreeName("conversion");
        trigger.SetPriority(3);
        defs.addWeight("PSEUDOYIELD_UNIT_NAVAL_COMBAT", 1).SetDatabaseRowId(1);
        defs.addWeight("PSEUDOYIELD_TEST_A", 1).SetDatabaseRowId(2);
        defs.addWeight("PSEUDOYIELD_TEST_B", 1).SetDatabaseRowId(3);
        defs.addWeight("PSEUDOYIELD_TEST_C", 1).SetDatabaseRowId(4);
        named(GetTechnologyDefinitions(), &Definition::Technology::SetTechnologyType, "TECH_SAILING");
        auto& global = defs.catalog.global_ai;
        global.Initialize();
        Game::GlobalParameters parameters;
        Context::Globals::ms_pkParameters = &parameters;
        MinorCityCenter center(f);
        f.turns.players[0].valid = true;
        auto& player = f.game.players[0];
        player.game = &f.game;
        player.roster = &f.roster;
        player.ever_alive = true;
        player.difficulty = 0;
        auto& slot = f.config.slots[0];
        slot.leader = leader.GetTypeHash();
        slot.civilization = 0;
        slot.status = 2;
        InfluenceMap influence;
        player.influence_map = &influence;
        auto& danger = influence.bindMap(f.map);
        danger.resize(f.map.GetPlotCount());
        auto& map = center.map;
        defs.catalog.game.map_instance = f.game.map_instance = &map;
        const auto area = map.EditAreas().Add()->GetID();
        auto& regions = map.EditRegions();
        regions.Add()->SetArea(area);
        regions.Add()->ChangePlotCount(1);
        auto* firstRegion = regions.Add();
        auto* lastRegion = regions.Add();
        firstRegion->SetArea(area);
        lastRegion->SetArea(area);
        for (int x : {4, 18, 30}) {
            auto* region = x == 30 ? lastRegion : firstRegion;
            map.GetRegionBuilder().owners.at(f.map.GetPlotIndex(x, 18)) = region;
            region->ChangePlotCount(1);
            for (int dx : {0, 1, 3, 4})
                center.visibility.EditVisibility(0).SetGroupRevealed(
                    Simulation::Visibility::combined, f.map.GetPlotIndex(x + dx, 18), true);
        }
        const auto location = f.map.GetPlotIndex(18, 18);
        map.View(location).ChangeRiverCrossingCount(1);
        danger[location] = 3;
        f.cities.plots.at(f.map.GetPlotIndex(30, 18)).water = true;
        auto& ai = center.strategy;
        ai.bind(player);
        auto& jobs = ai.settleEvaluators();
        using Priority = Control::ControlPriority;
        ai.DoTurnActivate(Priority{3}, true);
        ai.DoTurnActivate(Priority{4}, false);
        slot.level = init::major;
        ai.DoTurnActivate(Priority{4}, true);
        slot.level = Simulation::Religion::minor_level;
        slot.status = 3;
        ai.DoTurnActivate(Priority{4}, true);
        check(jobs.empty(), "settlement activation checks priority, first pass and actor");
        slot.status = 2;
        ai.DoTurnActivate(Priority{4}, true);
        check(jobs.size() == 2 && jobs[0].GetRegion() == firstRegion->GetID() &&
              jobs[1].GetRegion() == lastRegion->GetID() && jobs[0].sites.size() == 2 &&
              jobs[0].IsReady() && jobs[1].IsReady() && !jobs[0].HasLocation() &&
              jobs[0].scratch.IsValid && !jobs[1].scratch.IsValid && !global.AreJobsRunning() &&
              Platform::JobLifetimeTest::submitted(jobs[0], "Settle City Evaluation") &&
              ai.GetSettleScoreFor({18, 18}) == FixedPoint{0} && ai.GetSettleScoreFor({19, 18}) == FixedPoint{-1},
              "activation joins occupied regions in slot order and stores zero even without major preferences");

        // Give the fixture an explicit list to exercise all scoring stages with a positive result.
        check(!sqlite3_exec(raw, "UPDATE AiLists SET LeaderType='MINOR_CIV_DEFAULT_TRAIT' WHERE ListType='StandardSettlePlot'",
                            nullptr, nullptr, nullptr), "assign test settlement weights");
        auto& planner = ai.GetCityPlanner();
        planner.Initialize(&player);
        auto& fields = ai.m_syncArchive.variables;
        fields[1].dirty = fields[9].dirty = false;
        ai.BeginTurn(Priority{-1});
        check(fields[1].dirty && fields[9].dirty, "turn reset edits victory and settlement jobs");
        fields[1].dirty = fields[9].dirty = false;
        check(!jobs[0].IsReady() && ai.GetSettleScoreFor({4, 18}) == FixedPoint{0},
              "begin turn retains the previous site list");
        int polls = 0;
        const auto stop = ai.DoOffTurn([&] {
            ++polls;
            return OffTurnProcessingStatus::PROCESSED_STOP;
        });
        global.WaitForJobs();
        check(stop == OffTurnProcessingStatus::PROCESSED_STOP && fields[1].dirty && fields[9].dirty &&
              !ai.IsDoneOffTurn(), "region completion alone cannot satisfy missing unit estimates");
        PlotCoord best{};
        check(ai.GetBestSettleLocationInArea(best, area) == 29 && best == PlotCoord{18, 18},
              "higher scoring site sorts ahead of the earlier plot");
        const auto& scratch = jobs[0].scratch;
        check(polls == 1 && ai.victoryStrategy().m_isDone &&
              Platform::JobLifetimeTest::submitted(ai.victoryStrategy(), "Victory Conditions") &&
              jobs[0].IsReady() && jobs[0].HasLocation() && jobs[1].IsReady() && !jobs[1].HasLocation() &&
              scratch.IsValid && scratch.Danger == 3 && scratch.HasFreshWater &&
              scratch.FullCityYield[1] == 4 && scratch.InnerRingYield[1] == 2 && scratch.NumTerrains[0] == 2 &&
              ai.GetSettleScoreFor({18, 18}) == FixedPoint{29} && ai.GetSettleScoreFor({4, 18}) == FixedPoint{12} &&
              ai.GetSettleScoreFor({30, 18}) == FixedPoint{0},
              "off-turn joins empty strategy and region jobs with revealed yields, fresh water and influence");
        PlotEvaluation copy(scratch);
        copy.CulturalPressure = -6;
        check(!planner.ScorePlot(copy, nullptr).Value().raw, "pressure at threshold rejects positive AI site");
        PlotEvaluation moved(std::move(copy));
        copy = std::move(moved);
        copy.PlotScore = FixedPoint{7};
        copy.Reset();
        check(!copy.IsValid && !copy.FullCityYield[1] && copy.PlotScore == FixedPoint{7} &&
              scratch.FullCityYield[1] == 4 && !f.gameplay.calls && !f.gameplay.seed && !f.map_random.calls,
              "scratch copies own their lists and scoring preserves gameplay and map RNG");

        // The ungated naval strategy changes the next pass, after the current sites are scored.
        check(!sqlite3_exec(raw, R"(
            INSERT INTO Strategies VALUES ('STRATEGY_NAVAL'), ('STRATEGY_EARLY_EXPLORATION'),
                ('STRATEGY_WONDER_OBSESSED'), ('TEST_EXTRA');
            INSERT INTO AiLists VALUES
                ('NavalSettlementPreferences',NULL,'PlotEvaluations',NULL,NULL,NULL),
                ('NavalSettlementBoost',NULL,'SettlementPreferences',NULL,NULL,NULL),
                ('NavalUnitPreferences',NULL,'PseudoYields',NULL,NULL,NULL),
                ('NavalPreferredTechs',NULL,'Technologies',NULL,NULL,NULL),
                ('TestExtra','MINOR_CIV_DEFAULT_TRAIT','Strategies',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems VALUES
                ('NavalSettlementPreferences','Coastal',0,10,NULL,NULL),
                ('NavalSettlementPreferences','Nearest Friendly City',0,4,NULL,NULL),
                ('NavalSettlementBoost','SETTLEMENT_CITY_MINIMUM_VALUE',1,100,NULL,NULL),
                ('NavalUnitPreferences','PSEUDOYIELD_UNIT_NAVAL_COMBAT',1,150,NULL,NULL),
                ('NavalPreferredTechs','TECH_SAILING',1,0,NULL,NULL),
                ('TestExtra','TEST_EXTRA',1,1,NULL,NULL);
        )", nullptr, nullptr, nullptr), "seed direct strategy and extra condition lists");
        Definition::StrategyCondition island, minor, industrial, agenda;
        const auto condition = [](auto& row, const char* name, bool disqualifier = false) {
            row.SetConditionFunction(name);
            row.SetThresholdValue(0);
            row.SetIsExclusive(false);
            row.SetIsDisqualifier(disqualifier);
            row.SetIsForbidden(false);
        };
        condition(island, "Is On Island");
        condition(minor, "Is Not Major", true);
        condition(industrial, "Is Industrial");
        condition(agenda, "Has Agenda");
        agenda.SetStringValue("AGENDA_WONDER_OBSESSED");
        const auto strategy = [&](const char* name, int needed,
                                  std::initializer_list<const Definition::StrategyCondition*> checks) -> auto& {
            auto row = std::make_unique<Definition::Strategy>();
            auto& ref = *row;
            ref.SetCollectionIndex(GetStrategyDefinitions().GetCount());
            ref.SetDatabaseRowId(ref.GetCollectionIndex() + 1);
            ref.SetStrategyType(name);
            ref.SetVictoryReference(nullptr);
            ref.SetNumConditionsNeeded(needed);
            Definition::StrategyConditionReferenceCollection conditions;
            for (auto* check : checks) conditions.push_back(check);
            ref.SetConditionCollection(std::move(conditions));
            const_cast<Definition::StrategyCollection&>(GetStrategyDefinitions()).push_back(std::move(row));
            return ref;
        };
        auto& naval = strategy("STRATEGY_NAVAL", 1, {&island});
        strategy("STRATEGY_EARLY_EXPLORATION", 1, {&minor, &island});
        strategy("STRATEGY_WONDER_OBSESSED", 2, {&agenda, &industrial});
        strategy("TEST_EXTRA", 1, {&island});
        Definition::Strategy_PriorityReferenceCollection priorities;
        const auto priority = [&](const char* list, const char* system) {
            auto type = std::make_unique<Definition::AiList>();
            type->SetListType(list);
            type->SetSystem(system);
            const_cast<Definition::AiListCollection&>(GetAiListDefinitions()).push_back(std::move(type));
            auto row = std::make_unique<Definition::Strategy_Priority>();
            row->SetListType(list);
            priorities.push_back(row.get());
            const_cast<Definition::Strategy_PriorityCollection&>(GetStrategy_PriorityDefinitions()).push_back(std::move(row));
        };
        priority("NavalUnitPreferences", "PseudoYields");
        priority("NavalSettlementPreferences", "PlotEvaluations");
        priority("NavalSettlementBoost", "SettlementPreferences");
        priority("NavalPreferredTechs", "Technologies");
        naval.SetPriorityCollection(std::move(priorities));
        auto& victory = ai.victoryStrategy();
        victory.Initialize(&player);
        auto& support = global.GetVictorySupport();
        check(!support.MeetsCondition(0, player, 0, nullptr) &&
              support.MeetsCondition(Utilities::MakeHash("Fewer Cities"), player, 1, nullptr) &&
              support.MeetsCondition(Utilities::MakeHash("Handicap at or below"), player, 0, nullptr) &&
              !support.MeetsCondition(Utilities::MakeHash("Finished Space Project"), player, 1, nullptr),
              "condition lookup passes player and signed thresholds");
        f.record.original_capital = true;
        f.record.identity.original_owner = 1;
        check(support.MeetsCondition(Utilities::MakeHash("Percentage Diplomatic Victory Points"), player, 1, nullptr),
              "XP2 binds the diplomatic threshold to the captured capital counter");
        f.record.original_capital = false;
        f.record.identity.original_owner = 0;
        for (const auto level : {init::major, init::barbarian, init::free_cities, Simulation::Religion::minor_level}) {
            slot.level = level;
            check(support.MeetsCondition(minor.GetConditionFunctionHash(), player, 0, nullptr) == (level != init::major),
                  "Is Not Major checks live slot level");
        }
        Research research;
        player.research_ai = &research;
        research.EditFavoredTechs().assign(1, false);
        std::vector<int> events;
        auto subscription = f.game.GetSignals().ai_strategy_change.SubscribeHandle(
            [&](const Player::Instance& owner, int index, bool started) {
                check(&owner == &player && ai.IsPursuingStrategy(index) != started,
                      "signal precedes the pursuit flag update");
                events.push_back(started ? index + 1 : -index - 1);
            });
        Targets targets;
        targets.EditKnowledgeBase().game = &f.game;
        player.external_targets = &targets;
        auto* home = map.EditAreas().Get(area);
        home->ChangePlotCount(10);
        home->ChangeCoastalPlotCount(2);
        center.builder.tiles.at(f.local.center).area = area;
        TargetsTest::SetAreaRevealed(targets, area, 10, 5);
        victory.BeginTurn();
        victory.Execute(3);
        check(victory.m_isDone && victory.m_forbiddenStrategies[1] && victory.m_mustChangeState[1] &&
              victory.m_extraStrategyConditions[3] == 1 && victory.m_forbiddenStrategies[3] &&
              !victory.m_mustChangeState[0] && !victory.m_mustChangeState[2],
              "disqualification and impossible thresholds are permanent");
        ai.DoTurnActivate(Priority{4}, true);
        check(!ai.IsOnIsland() && events.empty(), "half a revealed area does not classify the island");
        TargetsTest::SetAreaRevealed(targets, area, 10, 6);
        ai.DoTurnActivate(Priority{4}, true);
        check(ai.IsOnIsland() && events.empty(), "coast at the integer cutoff affects the next job");
        victory.BeginTurn();
        check(!victory.m_isDone, "turn reset clears job completion");
        f.turns.turn = 8;
        auto& settler = named(GetUnitDefinitions(), &Definition::Unit::SetUnitType, "UNIT_SETTLER");
        check(!sqlite3_exec(raw, "INSERT INTO Units VALUES ('UNIT_SETTLER')", nullptr, nullptr, nullptr),
              "attach unit priorities after the settler definition exists");
        f.unit_defs[0].hash = settler.GetUnitTypeHash();
        f.unit_defs[0].combat = 0;
        f.training.major = false;
        f.costs.build_units = {0};
        PlayerPromotions promotions{f.gameplay, 1, {}, {}};
        init::UnitManager manager{f.roster.grants, f.training, promotions};
        f.roster.grants.unit_manager = &manager;
        GameCore::Player::Cities::CityList heldCities;
        heldCities.Swap(f.cities.players[0].cities.Slots());
        Homeland homeland;
        check(homeland.Initialize(&player) && homeland.priorities().end() - homeland.priorities().begin() == 1 &&
              homeland.priorities().begin()->GetType() == global.indices.MOVE_FIRST_TURN_SETTLER &&
              global.indices.MOVE_FIRST_TURN_SETTLER != MoveType{-1} && f.control.update.size() == 2,
              "the city manager and inherited First Turn Settler share the live priority loop");
        danger[location] = 5;
        polls = 0;
        int passes = 0, activations = 0;
        f.control.check_time = [&] { ++polls; return Simulation::OffTurnStatus::more; };
        f.control.off_turn_signal = [&] { ++passes; return false; };
        f.control.listeners.emplace_back(Control::Manager::Listener{
            [&](int priority, bool firstActivation, Random&) {
                check(firstActivation && priority == 4 - activations && ai.IsDoneOffTurn() &&
                      ai.GetSettleScoreFor({18, 18}) == FixedPoint{27},
                      "priority listeners see joined region results");
                ++activations;
            }});
        f.control.BeginTurn();
        f.control.DoTurnActivate(true, f.gameplay);
        check(passes == 2 && polls == 1 && activations == 5 && !global.AreJobsRunning() &&
              victory.m_isDone && !victory.m_mustChangeState[1] && ai.IsPursuingStrategy(0) &&
              !ai.IsPursuingStrategy(-1) && !ai.IsPursuingStrategy(4) && events == std::vector{1} &&
              ai.EditSettlementValues()[0] == 100 && victory.m_nextTurnChangeAllowed[0] == 28 &&
              ai.GetPseudoyieldPriorityBoosts()[0].raw == 384 && research.EditFavoredTechs()[0] &&
              !f.gameplay.calls && !f.map_random.calls,
              "joined strategy activates before listeners, retaining the previous regional scores");
        f.control.DoTurn(true, f.gameplay);
        check(f.control.IsDoneTurn() && jobs[0].IsReady() && ai.GetSettleScoreFor({18, 18}) == FixedPoint{27} &&
              homeland.remainingUnits().empty() && !f.gameplay.calls && !f.map_random.calls,
              "Homeland polls with joined sites and no live units or random draws");
        homeland.Uninitialize();
        heldCities.Swap(f.cities.players[0].cities.Slots());
        auto coast = scratch;
        coast.IsCoastal = true;
        coast.HasFreshWater = false;
        coast.MyNearestCity = 3;
        const auto boosted = planner.ScorePlot(coast, nullptr).Value();
        home->ChangeCoastalPlotCount(-1);
        const auto turn = [&](int number) {
            f.turns.turn = number;
            ai.BeginTurn(Priority{-1});
            bool calculated = false;
            const auto status = ai.DoOffTurn([&] {
                calculated = global.AreJobsRunning() && ai.GetUnitProduction().IsReady();
                return OffTurnProcessingStatus::PROCESSED_CONTINUE;
            });
            global.WaitForJobs();
            check(calculated && status == OffTurnProcessingStatus::PROCESSED_CONTINUE &&
                  victory.m_isDone && ai.IsDoneOffTurn(), "unit estimates precede the poll and Control joins later");
            ai.DoTurnActivate(Priority{4}, true);
        };
        turn(26);
        check(!ai.IsOnIsland() && ai.IsPursuingStrategy(0) &&
              ai.GetSettleScoreFor({18, 18}) == FixedPoint{27 + 4 * scratch.MyNearestCity},
              "naval distance weights reach real plots before the mainland recheck");
        jobs.back().Reset();
        fields[1].dirty = fields[9].dirty = false;
        check(!ai.IsDoneOffTurn() && ai.DoOffTurn({}) == OffTurnProcessingStatus::NOT_PROCESSED &&
              !fields[1].dirty && !fields[9].dirty && !global.AreJobsRunning(),
              "ready units skip submission and polling even when the last region is pending");
        turn(27);
        check(ai.IsPursuingStrategy(0) && events.size() == 1, "ordinary loss waits for the minimum duration");
        turn(28);
        check(!ai.IsPursuingStrategy(0) && events == std::vector{1, -1} &&
              ai.EditSettlementValues()[0] == 0 && !ai.GetPseudoyieldPriorityBoosts()[0].raw &&
              research.EditFavoredTechs()[0] && boosted.raw - planner.ScorePlot(coast, nullptr).Value().raw == 22 * 256 &&
              !f.gameplay.calls && !f.map_random.calls,
              "end removes numerical preferences, retains the bool list assignment and consumes no RNG");
        slot.level = init::free_cities;
        turn(29);
        slot.level = init::barbarian;
        turn(30);
        slot.level = Simulation::Religion::minor_level;

        victory.m_pursuingStrategies[0] = true;
        const auto prior = victory.m_nextTurnChangeAllowed[0];
        auto& production = ai.GetUnitProduction();
        check(production.IsReady(), "strategic save starts with complete unit estimates");
        production.m_offenseUnits[0].RawEfficiency.raw = -937;
        auto& city = f.ai();
        city.BindCity(f.record);
        const auto region = jobs.front().GetRegion();
        const auto siteScore = ai.GetSettleScoreFor({18, 18});
        const auto pressure = jobs.front().scratch.CulturalPressure;
        victory.pseudoYieldPriorities()[0].raw = 134;
        victory.pseudoYieldPriorities()[3].raw = 97;
        ai.pseudoYieldAdjustments()[0].raw = -289;
        ai.yieldSensitivityBoosts()[2].raw = 987;
        ai.AddPrimaryRegion(region);
        Simulation::Regions::KnownRegions known;
        known.insert(0x80000001u);
        ai.CreateTertiaryRegions(known);
        const auto save = [&] {
            std::ostringstream bytes;
            Serialization::OStream out{bytes, f.defs, {}};
            out << ai;
            return bytes.str();
        };
        const auto load = [&](const std::string& saved) {
            std::istringstream bytes(saved + "!");
            Serialization::IStream in{bytes, f.defs, {}};
            in >> ai;
            check(bytes.get() == '!', "strategic stream stops at the next AI component");
        };
        const auto saved = save();
        const auto rejected = [&](std::string data) {
            std::istringstream bytes(data);
            Serialization::IStream in{bytes, f.defs, {}};
            try { in >> ai; }
            catch (const std::exception&) { return; }
            check(false, "rejected malformed strategic record");
        };
        ai.Uninitialize();
        check(ai.m_syncArchive.GetID() == UINT32_MAX && !ai.boundTo(player) && jobs.empty() &&
              ai.GetPrimaryRegions().empty() && ai.GetTertiaryRegions().empty() &&
              ai.GetScriptedUnitCommands().empty(), "explicit teardown clears strategic jobs and lists");
        for (unsigned offset : {0u, 4u, 8u, 12u, 44u, 48u, 52u, 64u}) {
            auto invalid = saved;
            invalid.at(offset) ^= 0x40;
            rejected(invalid);
        }
        load(saved);
        rejected(saved.substr(0, saved.size() - 1));
        check(!ai.boundTo(player) && jobs.empty() && ai.m_syncArchive.GetID() == UINT32_MAX &&
              !player.GetSignals().YieldBonus.GetSubscriptionCount() && !ai.m_cityConverted.get() &&
              !ai.m_eraChanged.get() && !ai.m_populationChangedHandle.get(),
              "interrupted strategic reload releases jobs and the active archive");
        for (int pass = 0; pass < 2; ++pass) {
            load(saved);
            check(ai.boundTo(player) && city.GetCityPlanner() == &planner &&
                  ai.m_syncArchive.GetID() == Player::ComponentID{PlayerTypes{0}, 0,
                      Player::ComponentID::AI_GRANDSTRATEGIC}.GetBits() &&
                  ai.GetPrimaryRegions() == IdList{region} && ai.GetSecondaryRegions().empty() &&
                  ai.GetTertiaryRegions() == IdList{0x80000001u} && jobs.size() == 2 && !jobs[0].IsReady() &&
                  jobs[0].scratch.CulturalPressure == pressure && ai.GetSettleScoreFor({18, 18}) == siteScore &&
                  !production.IsReady() && production.GetUnitEfficiency(UnitTypes{0}).raw == -937 &&
                  victory.pseudoYieldPriorities()[0].raw == 134 && !victory.pseudoYieldPriorities()[3].raw &&
                  ai.pseudoYieldAdjustments()[0].raw == -289 && ai.yieldSensitivityBoosts()[2].raw == 987 &&
                  ai.GetScriptedUnitCommands().size() == 1 && ai.GetScriptedUnitCommands()[0].first == "TEST" &&
                  ai.GetYieldSensitivities()[1].raw == 64 && ai.GetUnitPriorityBoost(UnitTypes{0}) == -2 &&
                  ai.GetYieldPriorityBoosts()[1].raw == 128 && ai.IsPursuingStrategy(0) &&
                  victory.m_nextTurnChangeAllowed[0] == prior && events == std::vector{1, -1},
                  "repeated load preserves the city planner, resets readiness and rebuilds leader priorities");
        }
        const auto normalized = save();
        load(normalized);
        check(save() == normalized, "post-registration strategic record is stable");
        ai.AddPlayerAgenda(AgendaTypes{0});
        check(ai.EditFavoredAgendas().at(0) == 5 && ai.EditFavoredCommemorations().at(0) == -1 &&
              ai.IsProjectFavored(ProjectTypes{0}) && victory.m_extraStrategyConditions.at(0) == 3,
              "agenda replay changes shared preferences and victory conditions before postload");
        global.GetAgendaHandler().AddListDirectly("AgendaTest", player, HandicapTypes{0}, true);
        global.GetCommemorationsHandler().AddListDirectly("CommemorationTest", player, HandicapTypes{0}, true);
        global.GetProjectsHandler().AddListDirectly("ProjectTest", player, HandicapTypes{0}, true);
        global.GetYieldBonusHandler().AddListDirectly("YieldsTest", player, HandicapTypes{0}, true);
        global.GetYieldSensitivityHandler().AddListDirectly("SensitivityTest", player, HandicapTypes{0}, true);
        check(!ai.EditFavoredAgendas()[0] && !ai.EditFavoredCommemorations()[0] &&
              !ai.IsProjectFavored(ProjectTypes{0}) && !ai.GetYieldPriorityBoosts()[1].raw &&
              !ai.GetYieldSensitivities()[1].raw, "direct list removal uses the restored player's storage");
        ai.InitializePostLoad();
        jobs[0].Execute(0);
        check(jobs[0].IsReady() && jobs[0].HasLocation() && !f.gameplay.calls && !f.map_random.calls,
              "loaded settlement callback scores the original map without random draws");

        check(ai.EditSettlementValues()[0] == 100 && ai.GetPseudoyieldPriorityBoosts()[0].raw == 384 &&
              victory.m_nextTurnChangeAllowed[0] == prior && events == std::vector{1, -1},
              "replay saved naval priorities without a start signal or cooldown change");
        victory.EndStrategy(naval, false);
        victory.m_pursuingStrategies[0] = false;

        Definition::Victory enabled, disabled;
        enabled.SetIsEnabledByDefault(true);
        disabled.SetIsEnabledByDefault(false);
        Definition::StrategyCondition exclusive, qualifies, temporary;
        condition(exclusive, "Is Not Major");
        exclusive.SetIsExclusive(true);
        condition(qualifies, "Is Not Major");
        condition(temporary, "Handicap at or below");
        temporary.SetIsForbidden(true);
        strategy("TEST_FIRST", 1, {nullptr, &exclusive, &qualifies, &temporary}).SetVictoryReference(&enabled);
        strategy("TEST_SECOND", 1, {&exclusive, &qualifies}).SetVictoryReference(&enabled);
        strategy("TEST_DISABLED", 1, {&qualifies}).SetVictoryReference(&disabled);
        strategy("TEST_EXCLUSIVE_ONLY", 1, {&exclusive}).SetVictoryReference(&enabled);
        victory.Initialize(&player);
        events.clear();
        player.difficulty = 1;
        victory.BeginTurn();
        victory.Execute(0);
        check(victory.m_mustChangeState[4] && victory.m_mustChangeState[5] &&
              victory.m_meetsExclusiveCondition[4] && victory.m_meetsExclusiveCondition[5] &&
              victory.m_forbiddenStrategies[6] && !victory.m_mustChangeState[7],
              "exclusive conditions do not count toward thresholds and disabled victories are ineligible");
        victory.DoTurnActivate();
        check(ai.IsPursuingStrategy(4) && !ai.IsPursuingStrategy(5) && events == std::vector{5},
              "the first eligible exclusive victory takes precedence");
        player.difficulty = 0;
        victory.BeginTurn();
        victory.Execute(0);
        victory.DoTurnActivate();
        check(!ai.IsPursuingStrategy(4) && !ai.IsPursuingStrategy(5) && !victory.m_forbiddenStrategies[4] &&
              events == std::vector{5, -5} && !f.gameplay.calls && !f.map_random.calls,
              "temporary exclusion ends pursuit during the lock while retaining exclusive precedence");

        named(GetEraDefinitions(), &Definition::Era::SetEraType, "ERA_INDUSTRIAL").SetChronologyIndex(4);
        const auto& wonder = named(GetAgendaDefinitions(), &Definition::Agenda::SetAgendaType, "AGENDA_WONDER_OBSESSED");
        player.era = 0;
        player.agendas = {static_cast<int>(wonder.GetCollectionIndex())};
        victory.BeginTurn();
        victory.Execute(0);
        check(victory.m_mustChangeState[2], "agenda and industrial era jointly enable the ungated wonder strategy");
        victory.Uninitialize();
        check(victory.m_pursuingStrategies.empty() && victory.m_forbiddenStrategies.empty() &&
              victory.m_nextTurnChangeAllowed.empty() && victory.m_pseudoYieldPriorities.empty() &&
              victory.m_yieldPriorities.empty() && !victory.m_mustChangeState.empty(),
              "teardown releases persistent strategy state and retains evaluation scratch");
        strategicSignals(f, ai, global);
        player.research_ai = nullptr;
        player.external_targets = nullptr;
        f.roster.grants.unit_manager = nullptr;
    }

    static void cityLists() {
        using namespace Definitions;
        sqlite3* raw{};
        check(!sqlite3_open(":memory:", &raw), "open city list database");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        check(!sqlite3_exec(raw, R"(
            CREATE TABLE Leaders(LeaderType, InheritFrom);
            CREATE TABLE LeaderTraits(LeaderType, TraitType);
            CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
            CREATE TABLE AgendaTraits(AgendaType, TraitType);
            CREATE TABLE Difficulties(DifficultyType);
            CREATE TABLE AllowedMoves(AllowedMoveType);
            CREATE TABLE SavingTypes(SavingType);
            CREATE TABLE Technologies(TechnologyType);
            CREATE TABLE Policies(PolicyType);
            CREATE TABLE Civics(CivicType);
            CREATE TABLE Resolutions(ResolutionType);
            CREATE TABLE Discussions(DiscussionType);
            INSERT INTO SavingTypes VALUES ('RESERVE');
            INSERT INTO Technologies VALUES ('TECH_FAST');
            INSERT INTO Policies VALUES ('CARD');
            INSERT INTO Civics VALUES ('CIVIC_TEST');
            INSERT INTO Resolutions VALUES ('RES');
            INSERT INTO Discussions VALUES ('DISC');
            CREATE TABLE BoostHandlers(HandlerId);
            INSERT INTO BoostHandlers VALUES ('BUILD'),('TECH'),('CAMP');
            CREATE TABLE CityEvents(EventType);
            CREATE TABLE Buildings(BuildingType);
            CREATE TABLE Districts(DistrictType);
            CREATE TABLE AiBuildSpecializations(SpecializationType);
            CREATE TABLE PlotEvalConditions(ConditionType);
            CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
            CREATE TABLE AiFavoredItems(ListType, Item, Favored BOOLEAN, Value, StringVal, TooltipString);
            INSERT INTO Leaders VALUES ('MINOR',NULL), ('TEST_BOOST_LEADER',NULL);
            INSERT INTO LeaderTraits VALUES ('TEST_BOOST_LEADER','BOOST_TRAIT');
            INSERT INTO LeaderTraits VALUES ('MINOR','LEADER_TRAIT');
            INSERT INTO CivilizationTraits VALUES ('CIV','CIV_TRAIT');
            INSERT INTO AgendaTraits VALUES ('AGENDA','AGENDA_TRAIT');
            INSERT INTO Difficulties VALUES ('FIRST'),('SECOND'),('DIFFICULTY_WARLORD');
            INSERT INTO CityEvents(rowid,EventType) VALUES (17,'FOUND'),(9,'BUILD'),(3,'ZONE');
            INSERT INTO Buildings VALUES ('WONDER');
            INSERT INTO Districts VALUES ('CENTER');
            INSERT INTO AiBuildSpecializations VALUES ('SPECIAL');
            INSERT INTO PlotEvalConditions VALUES ('Total Yield');
            INSERT INTO AiLists VALUES
                ('DefaultTechBoostSupportList','TRAIT_LEADER_MAJOR_CIV','TechBoosts','DIFFICULTY_WARLORD',NULL,NULL),
                ('B','BOOST_TRAIT','TechBoosts',NULL,NULL,NULL),
                ('BA',NULL,'TechBoosts','DIFFICULTY_WARLORD',NULL,'AGENDA_TRAIT'),
                ('SA',NULL,'SavingTypes',NULL,NULL,'AGENDA_TRAIT'),
                ('TA',NULL,'Technologies','DIFFICULTY_WARLORD',NULL,'AGENDA_TRAIT'),
                ('CA',NULL,'Civics',NULL,NULL,'AGENDA_TRAIT'),
                ('PO','LEADER_TRAIT','Policies',NULL,NULL,NULL),
                ('POA',NULL,'Policies',NULL,NULL,'AGENDA_TRAIT'),
                ('RA',NULL,'Resolutions',NULL,NULL,'AGENDA_TRAIT'),
                ('DA',NULL,'Discussions',NULL,NULL,'AGENDA_TRAIT'),
                ('L','LEADER_TRAIT','CityEvents',NULL,NULL,NULL),
                ('C','CIV_TRAIT','CityEvents',NULL,NULL,NULL),
                ('A',NULL,'CityEvents','SECOND','SECOND','AGENDA_TRAIT'),
                ('W',NULL,'Buildings',NULL,NULL,'AGENDA_TRAIT'),
                ('D',NULL,'Districts',NULL,NULL,'AGENDA_TRAIT'),
                ('S',NULL,'AiBuildSpecializations',NULL,NULL,'AGENDA_TRAIT'),
                ('PL','LEADER_TRAIT','PlotEvaluations',NULL,NULL,NULL),
                ('PA',NULL,'PlotEvaluations',NULL,NULL,'AGENDA_TRAIT');
            INSERT INTO AiFavoredItems VALUES
                ('DefaultTechBoostSupportList','BUILD',1,0,NULL,NULL),
                ('BA','BUILD',1,0,NULL,NULL), ('SA','RESERVE',0,-3,NULL,NULL),
                ('TA','TECH_FAST',1,0,NULL,NULL), ('CA','CIVIC_TEST',1,0,NULL,NULL),
                ('PO','CARD',1,0,NULL,NULL), ('POA','CARD',0,0,NULL,NULL),
                ('RA','RES',1,-8,NULL,NULL), ('DA','DISC',0,13,NULL,NULL),
                ('B','BUILD',1,0,NULL,NULL), ('B','TECH',1,0,NULL,NULL), ('B','CAMP',1,0,NULL,NULL),
                ('L','FOUND',1,1,'base',NULL), ('L','BUILD',1,1,'leader',NULL),
                ('C','BUILD',1,1,'civilization',NULL), ('A','BUILD',0,99,'agenda',NULL),
                ('W','WONDER',1,-3,NULL,NULL), ('D','CENTER',0,11,NULL,NULL),
                ('S','SPECIAL',0,13,NULL,NULL), ('PL','Total Yield',1,7,'YIELD_FOOD','tip'),
                ('PA','Total Yield',0,-3,'YIELD_FOOD',NULL);
        )", nullptr, nullptr, nullptr), "seed city lists");

        UnitDefinitions defs;
        defs.catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        auto& preferences = const_cast<Definition::SettlementPreferenceCollection&>(GetSettlementPreferenceDefinitions());
        for (auto name : {"SETTLEMENT_ADDITIONAL_VALUE_PER_CITY", "SETTLEMENT_MIN_VALUE_NEEDED"}) {
            auto row = std::make_unique<Definition::SettlementPreference>();
            row->SetPreferenceType(name);
            row->SetCollectionIndex(preferences.GetCount());
            preferences.push_back(std::move(row));
        }
        auto& leader = defs.append(GetLeaderDefinitions());
        leader.SetLeaderType("MINOR");
        defs.append(GetCivilizationDefinitions()).SetCivilizationType("CIV");
        defs.append(GetAgendaDefinitions()).SetAgendaType("AGENDA");
        defs.append(GetBuildingDefinitions()).SetDatabaseRowId(1);
        const_cast<Definition::District*>(GetDistrictDefinitions().At(0))->SetDatabaseRowId(1);
        auto special = std::make_unique<Definition::AiBuildSpecialization>();
        special->SetCollectionIndex(0);
        special->SetDatabaseRowId(1);
        const_cast<Definition::AiBuildSpecializationCollection&>(GetAiBuildSpecializationDefinitions()).push_back(
            std::move(special));
        auto& condition = defs.append(GetPlotEvalConditionDefinitions());
        condition.SetDatabaseRowId(1);
        condition.SetConditionType("Total Yield");
        for (int id : {17, 9, 3}) {
            auto event = std::make_unique<Definition::CityEvent>();
            event->SetDatabaseRowId(id);
            event->SetCollectionIndex(GetCityEventDefinitions().GetCount());
            event->SetEventType(id == 17 ? "FOUND" : id == 9 ? "BUILD" : "ZONE");
            const_cast<Definition::CityEventCollection&>(GetCityEventDefinitions()).push_back(std::move(event));
        }
        defs.catalog.global_ai.Initialize();
        Lists::Handler<FixedPointT<8>> offsets;
        offsets.Initialize("AiBuildSpecializations", "SpecializationType", "AiBuildSpecializations", FixedPointT<8>{},
            [] { return 1; }, [](int row) { return row - 1; }, [](auto&) {},
            [](Database::IDatabaseQuery1* query, FixedPointT<8>& value, bool remove) {
                check(!remove, "agenda addition mode");
                value = FixedPointT<8>::FromRaw(value.GetRaw() + query->GetInt(3));
            }, {});
        Lists::Handler<FixedPointT<8>>::LIST values;
        values.push_back(FixedPointT<8>::FromRaw(5));
        offsets.ExecuteAgendaQuery(values, AgendaTypes{0}, HandicapTypes{0});
        check(values[0].GetRaw() == 18, "fixed point agenda modifies existing storage");
        Fixture f;
        MinorCityCenter center(f);
        f.turns.players[0].valid = true;
        auto& player = f.game.players[0];
        player.game = &f.game;
        player.roster = &f.roster;
        player.ever_alive = true;
        player.difficulty = 0;
        auto& slot = f.config.slots[0];
        slot.leader = leader.GetTypeHash();
        slot.civilization = 0;
        center.strategy.bind(player);
        auto& planner = center.strategy.GetCityPlanner();
        auto& build = f.ai();
        auto& events = build.eventHandles();
        check(events.size() == 3 && events[0] == "base" && events[1] == "civilization" && events[2].IsEmpty() &&
              build.m_yields[0].size() == 3 && build.m_yields[1].size() == 3, "city leader, civilization and defaults");
        build.AddPlayerAgenda(AgendaTypes{0});
        check(events[1] == "civilization", "agenda below minimum leaves the list intact");
        player.difficulty = 1;
        f.manager.AddPlayerAgenda(AgendaTypes{0});
        build.AddPlayerAgenda(AgendaTypes{-1});
        check(events[0] == "base" && events[1] == "agenda", "manager updates live builds and ignores invalid agenda");
        build.m_yields[1][2] = 7;
        build.eventTrees()[0] = 8;
        build.Initialize(&f.record, true);
        check(events[1] == "agenda" && build.m_yields[1][2] == 7 && build.eventTrees()[0] == UINT32_MAX,
              "pre-unserialize resets tree IDs and defers list initialization");
        build.InitializeLists();
        player.difficulty = 2;
        build.AddPlayerAgenda(AgendaTypes{0});
        check(events[1] == "civilization" && !build.m_yields[1][2], "reinitialize and reject above maximum");
        check(center.strategy.boundTo(player) && planner.m_wonderPreferences.size() == 1 &&
              !planner.m_wonderPreferences[0] && planner.m_districtPreferences.size() == 1 &&
              !planner.m_districtPreferences[0] && planner.m_defaultCitySpecializationOffsets.size() == 1 &&
              !planner.m_defaultCitySpecializationOffsets[0] && planner.GetSettlePreferences().size() == 1,
              "planner leader pass sizes and zeros integer lists before agenda updates");
        planner.AddPlayerAgenda(AgendaTypes{0});
        center.strategy.AddPlayerAgenda(AgendaTypes{0});
        check(planner.m_wonderPreferences.size() == 1 && planner.m_wonderPreferences[0] == 2 &&
              planner.m_districtPreferences.size() == 1 && planner.m_districtPreferences[0] == -2 &&
              planner.m_defaultCitySpecializationOffsets.size() == 1 && planner.m_defaultCitySpecializationOffsets[0] == 26,
              "accumulate favored signs and specialization values independently");
        check(planner.GetSettlePreferences().size() == 1, "one settlement condition");
        const auto& site = planner.GetSettlePreferences()[0];
        check(site.Condition == CitySiteConditions{0} && site.ThresholdValue == 7 && site.Value == -6 &&
              site.YieldValues.at(0) == 1 && site.TooltipString == "tip", "condition subtype and retained tooltip");
        foundingTree(defs, f, center, build);
        boostLists(defs, f);
        check(planner.m_defaultCitySpecializationOffsets[0] == 39,
              "player replay also forwards the agenda through GrandStrategic to the planner");
        slot.leader = UINT32_MAX;
        planner.Initialize(&player);
        check(!planner.GetSettlePreferences().size() && !planner.m_wonderPreferences[0] &&
              !planner.m_districtPreferences[0] && planner.m_defaultCitySpecializationOffsets[0] == 39 &&
              !planner.GetExpansionScore() && !planner.GetTurnsSinceLastCityFounding(), "leaderless reinitialization");
        player.ever_alive = false;
        events[1] = "keep";
        build.m_yields[0][0] = 1;
        build.InitializeLists();
        check(events[1] == "keep" && !build.m_yields[0][0], "no personality skips only the event query");
        f.control.AssignCity(f.record.GetID(), 55);
        f.control.AssignCity(UINT32_MAX, 4);
        check(f.record.GetAiController() == 55, "assign city by live owner and complete ID");
    }

    static void run() {
        Simulation::Test::DefinitionContext fixture;
        fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        CityPlanner planner;
        check(!planner.m_player && !planner.m_settlePreferences.size() && !planner.m_wonderPreferences.size() &&
              !planner.m_districtPreferences.size() && !planner.m_defaultCitySpecializationOffsets.size(),
              "planner starts without a player or preferences");

        // Construct a site directly while its copy and move constructors are pending.
        struct OneSite : CityPlanner::CityEvaluation {
            OneSite() {
                m_kBlock.pBlock = std::allocator<CitySiteEvaluation>{}.allocate(1);
                m_kBlock.nElements = 1;
                std::construct_at(data());
                m_nCurrSize = 1;
            }
        };
        CityPlanner::YieldPreferences advantages, preferences;
        for (int raw : {2, 2, 1, -1}) advantages.push_back(FixedPointT<8>::FromRaw(raw));
        planner.InitializeCityPriorities(advantages, preferences);
        check(preferences.size() == 4 && preferences[0].GetRaw() == 25 && preferences[1].GetRaw() == 25 &&
              preferences[2].GetRaw() == 0 && preferences[3].GetRaw() == -26,
              "all maximum yields receive the positive offset and the unique minimum receives the negative offset");
        advantages[2] = advantages[3];
        planner.InitializeCityPriorities(advantages, advantages);
        check(advantages[2].GetRaw() == 0 && advantages[3].GetRaw() == 0 && advantages[0].GetRaw() == 25,
              "ranks are computed before mutating output and a tied minimum has no penalty");
        advantages.resize(1);
        planner.InitializeCityPriorities(advantages, preferences);
        check(preferences.size() == 1 && preferences[0].GetRaw() == 25, "a sole yield takes the maximum branch");
        advantages.clear();
        planner.InitializeCityPriorities(advantages, preferences);
        check(!preferences.size(), "empty advantages clear previous preferences");

        planner.GetSettlePreferences() = OneSite{};
        check(&planner.GetSettlePreferences() == &planner.m_settlePreferences && planner.GetSettlePreferences().size() == 1,
              "settlement preferences borrow the planner's vector");
        auto* storage = planner.m_settlePreferences.data();
        planner.m_wonderPreferences.push_back(4);
        planner.m_districtPreferences.push_back(-3);
        planner.m_defaultCitySpecializationOffsets.push_back(7);
        planner.Uninitialize();
        planner.Uninitialize();
        check(!planner.m_settlePreferences.size() && planner.m_settlePreferences.data() == storage &&
              planner.m_wonderPreferences.size() == 1 && planner.m_wonderPreferences[0] == 4 &&
              planner.m_districtPreferences.size() == 1 && planner.m_districtPreferences[0] == -3 &&
              planner.m_defaultCitySpecializationOffsets.size() == 1 && planner.m_defaultCitySpecializationOffsets[0] == 7,
              "planner clears only the settlement sites and retains their storage");
        planner.m_settlePreferences = OneSite{};

        static_assert(sizeof(VictoryStrategy) == 0xf8);
        auto strategy = std::make_unique<VictoryStrategy>();
        Platform::JobLifetimeTest::run(*strategy);
        check(!strategy->m_player.get() && !strategy->m_pursuingStrategies.size() &&
              !strategy->m_forbiddenStrategies.size() && !strategy->m_mustChangeState.size() &&
              !strategy->m_meetsExclusiveCondition.size() && !strategy->m_nextTurnChangeAllowed.size() &&
              !strategy->m_extraStrategyConditions.size() && !strategy->m_pseudoYieldPriorities.size() &&
              !strategy->m_yieldPriorities.size(), "victory strategy starts with a null parent and empty lists");
        strategy->m_pursuingStrategies.push_back(true);
        strategy->m_nextTurnChangeAllowed.push_back(11);
        strategy->m_yieldPriorities.push_back(FixedPointT<8>::FromRaw(128));
        std::unique_ptr<Platform::Job> job = std::move(strategy);
        job.reset();
    }
};

} // namespace GameCore::AI

namespace {
void aiHelperAccessors() {
    // GrandStrategic::GetAgendaPreference (0x29fbcc0)
    GameCore::AI::GrandStrategic strategic;
    auto& agendas = strategic.EditFavoredAgendas();
    agendas.clear();
    agendas.push_back(5);
    agendas.push_back(0);
    agendas.push_back(-3);
    check(strategic.GetAgendaPreference(GameCore::AgendaTypes{0}) == 5 &&
          strategic.GetAgendaPreference(GameCore::AgendaTypes{1}) == 0 &&
          strategic.GetAgendaPreference(GameCore::AgendaTypes{2}) == -3,
          "GrandStrategic::GetAgendaPreference reads indexed preference");
    bool threw = false;
    try { (void)strategic.GetAgendaPreference(GameCore::AgendaTypes{3}); }
    catch (const std::out_of_range&) { threw = true; }
    check(threw, "GrandStrategic::GetAgendaPreference rejects out-of-range agenda");

    // EspionageCityAnalysis::GetCity (0x20b3da0) & GetBaseScoreFor (0x20b42a0)
    std::stringstream wire;
    using Simulation::MessageStream::Write;
    Write(wire, 3);
    const GameCore::Player::CityID expectedCity{GameCore::PlayerTypes{4}, 77u};
    Write(wire, expectedCity);
    Write(wire, 11u);
    for (int i = 0; i < 11; ++i) Write(wire, GameCore::FixedPoint{i * 3 - 5}.raw);
    Write(wire, 2);
    GameCore::AI::ValueManager values;
    Serialization::IStream in{wire, values, {}};
    GameCore::AI::EspionageCityAnalysis espionage;
    in >> espionage;
    check(espionage.GetCity() == expectedCity, "EspionageCityAnalysis::GetCity returns cached target CityID");
    check(espionage.GetBaseScoreFor(GameCore::AI::EspionageAct{0}) == GameCore::FixedPoint{-5} &&
          espionage.GetBaseScoreFor(GameCore::AI::EspionageAct{5}) == GameCore::FixedPoint{10} &&
          espionage.GetBaseScoreFor(GameCore::AI::EspionageAct{10}) == GameCore::FixedPoint{25},
          "EspionageCityAnalysis::GetBaseScoreFor indexes action scores");

    // Control::SetStartTurnTime (0x1fc94a0)
    const auto before1 = std::chrono::steady_clock::now();
    GameCore::AI::Control::SetStartTurnTime();
    const auto after1 = std::chrono::steady_clock::now();
    const auto t1 = GameCore::AI::Control::GetStartTurnTime();
    check(t1 >= before1 && t1 <= after1, "SetStartTurnTime records steady clock timestamp");
    GameCore::AI::Control::SetStartTurnTime();
    const auto t2 = GameCore::AI::Control::GetStartTurnTime();
    check(t2 >= t1, "repeated SetStartTurnTime resets monotonically");
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 3 && std::string_view(argv[1]) == "--captured-economic-ai") {
        GameCore::AI::StrategicLifetimeTest::capturedEconomicAI(argv[2]);
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--captured-culture") {
        capturedCulture(argv[2]);
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--captured-strategy") {
        GameCore::AI::StrategicLifetimeTest::capturedStrategy(argv[2]);
        return 0;
    }
    if (argc == 2) {
        stockModifierCatalog(argv[1]);
        return 0;
    }
    GameCore::AI::StrategicLifetimeTest::cityLists();
    GameCore::AI::StrategicLifetimeTest::strategicArchive();
    GameCore::AI::StrategicLifetimeTest::settlementRegions();
    cityManagerStartup();
    cityManagerPool();
    registration();
    cityBuildArchive();
    jobs();
    plotContracts();
    plotReservations();
    cityTreeActions(false);
    cityTreeActions(true);
    plotEvaluations();
    traderValues();
    unitValues();
    minorCombatValues();
    treeJobs();
    faithModifiers();
    researchModifiers();
    collectionAnalyzers();
    militaryPolicies();
    strategicUnitPolicies();
    cultureRecords();
    cultureTurns();
    greatWorkPlanning();
    culturePoliciesAndGreatWorks();
    harvestValues();
    luxuryValues();
    plotYieldModifiers();
    productionModifiers();
    districtRequirements();
    growthModifiers();
    buildingValues();
    districtValues();
    decodeTrigger();
    focus();
    scoring();
    orders();
    contracts();
    contractStream();
    controlStream();
    contractDispatch();
    contractLifetime();
    cityBuildStream();
    cityBuildPlacement();
    reconsiderConstruction();
    structureRequests(false);
    structureRequests(true, true);
    structureRequests(true);
    buildRequests(false);
    buildRequests(true);
    requestPrototype(false);
    requestPrototype(true);
    policyGrowthValues();
    policyBuildingProduction();
    constructionEffects();
    policyBuildingYields();
    diplomacyAnalyzers();
    treeGrantValues();
    governmentModifiers();
    tradeRouteAnalyzers();
    tradeInfluenceValues();
    minorTraitEffects();
    minorMilitaryProduction();
    buildingResearchTurns();
    defensiveBuildingValues();
    palaceValues();
    placedBuildingValues();
    cityIncomeEffects();
    citySecurityEffects();
    cityOwnerEffects();
    cityYieldModifiers();
    districtYieldModifiers();
    defensiveImprovementBids();
    adjacentImprovementBids();
    powerPlotValuation();
    settledRequirements();
    plotYieldRequirements();
    resourceAndBorderRequirements();
    districtIncome();
    districtScoreModifiers();
    archivedOpeningProduction();
    decisions();
    trees();
    economicContracts();
    economicTribes();
    purchases();
    captureValues();
    threats();
    sites();
    foodCurve();
    cityDefense();
    freeCityTargets();
    activation();
    aiHelperAccessors();
    GameCore::AI::StrategicLifetimeTest::run();
    std::cout << "AI city checks passed\n";
}

// XP2 test 0x1fd9060 CityBuild::LogAnalyzedPlots
// XP2 test 0x1fdee30 CityBuild::CanBuildUnit
// XP2 test 0x1fdf060 CityBuild::EstimateTurnsToBuild
// XP2 test 0x1fdf0f0 CityBuild::EstimateTurnsToBuild
// XP2 test 0x1fe0830 CityBuild::DesiresGarrison
// XP2 test 0x1fe09a0 CityBuild::BestExpectedYieldFor
// XP2 test 0x1fe0a80 CityBuild::Init

// XP2 test 0x2018bd0 Contract::GetStatusString
