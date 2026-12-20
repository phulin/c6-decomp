#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "Simulation/Score/Player.hpp"
#include "Simulation/Stats/Units.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "TacticalRules.hpp"
#include "BehaviorTreeGame.hpp"
#include "Simulation/CampLocation.hpp"
#include "Simulation/CityWorkers.hpp"
#include "CampAttackRules.hpp"
#include "AssaultRules.hpp"
#include "CombatParticipants.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "Platform/CriticalSection.hpp"
#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include <sstream>
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"

#include "Database/Sqlite.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/AdjustUnitSpyOperationTimeEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallEffect.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "GameCore/AI/AdjustUnitBypassWallEffect.hpp"
#include "GameCore/AI/AdjustUnitCannotAttackEffect.hpp"
#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/AllUnitsAnalyzer.hpp"
#include "GameCore/AI/CityTrainedUnitsAnalyzer.hpp"
#include "GameCore/AI/GrantAbilityEffect.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "GameCore/AI/AdjustUnitProductionEffect.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "GameCore/AI/UnitTypeRequirement.hpp"
#include "GameCore/AI/UnitTagRequirement.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"
#include "GameCore/AI/CombatTypeMatchesRequirement.hpp"
#include "GameCore/AI/OpponentUnitDomainRequirement.hpp"
#include "GameCore/AI/OpponentPromotionClassRequirement.hpp"
#include "GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/AI/PlotHasDistrict.hpp"
#include "GameCore/AI/DistrictMatchesRequirement.hpp"
#include "GameCore/AI/OpponentIsDistrictRequirement.hpp"
#include "GameCore/AI/OpponentIsFortifiedRequirement.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

#include <array>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace GameCore::AI {
struct TacticalTurnTest {
    static void assign(Tactical& ai) { ai.AssignMoves(); }
    static const Map::Plot::Instance* horde(Tactical& ai) {
        ai.m_UnitsForMove.clear();
        ai.PlotZombieHordeMoves();
        return ai.m_UnitsForMove.empty() ? nullptr : ai.m_UnitsForMove.begin()->GetTarget();
    }
    static void wander(Tactical& ai) { ai.PlotWanderNearCityMoves(); }
    static void deactivate(Tactical& ai) { ai.OnTurnDeactivate(Control::ControlPriority{-1}); }
};
struct GrandStrategicTest {
    static auto& evaluators(GrandStrategic& ai) { return ai.settleEvaluators(); }
    static CitySettleSiteEvaluation site(PlotCoord location, int raw) {
        CitySettleSiteEvaluation value;
        value.Location = location;
        value.Score.raw = raw;
        return value;
    }
};
struct MilitaryTest {
    static void Update(Military& military) { military.UpdateOps(); }
};
struct InfluenceMapTest {
    static auto& archive(InfluenceMap& map) { return map.m_syncArchive; }
    static constexpr auto allocate = [](InfluenceMap& map) { map.Allocate(); };
    static constexpr auto player = [](const InfluenceMap& map, const auto& p) { return map.ShouldIgnorePlayer(p); };
    static constexpr auto unit = [](const InfluenceMap& map, const auto& u) { return map.ShouldIgnoreUnit(u); };
    static constexpr auto city = [](const InfluenceMap& map, const auto& c) { return map.ShouldIgnoreCity(c); };
    static constexpr auto district = [](const InfluenceMap& map, const auto& d) { return map.ShouldIgnoreDistrict(d); };
};
struct HomelandExplorerTest {
    static const auto& fields(const Homeland& ai) { return ai.m_syncArchive.variables; }
    static auto archive(const Homeland& ai) { return ai.m_syncArchive.GetID(); }
    static constexpr auto valid = Homeland::IsValidExplorerEndTurnPlot;
    static constexpr auto revealed = Homeland::ExpectedNumRevealedTiles;
    static constexpr auto unseen = Homeland::ExpectedNumUnseenTiles;
    static constexpr auto area = Homeland::GetClosestUnrevealedPlotInArea;
    static void explore(Homeland& ai, bool released) { ai.PlotExplorerMoves(released); }
};
} // namespace GameCore::AI

namespace {
using Q8 = FixedPointT<8>;
using namespace Simulation;
using namespace Simulation::FormationCommands;
namespace ops = SkipTurn;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects {
    GameCore::Unit::Manager lifetime{cities};
    Initialization::GrantPlayer& player = grants.State(0);
    Simulation::Movement::Player& roster = player.movement;
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 5> stats_types{};
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, stats_types};
    CityTraining live{grants, stats, 0, 42, p->location};
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, 5> training_types{};
    UnitTraining training{training_types, costs, nullptr};
    ResourceClimate climate;
    std::array<PromotionUnitType, 5> classes{};
    std::array<PromotionType, 5> promotions{};
    PlayerPromotions pool{gameplay, 5, classes, promotions};
    std::map<Hash, std::pair<bool, bool>> flags;
    std::map<Hash, GameCore::Unit::Experience> experience;
    std::map<Hash, GameCore::Unit::Operations::Manager> managers;
    std::map<Hash, ops::Context> contexts;
    std::map<Hash, ops::FormationState> views;
    GameCore::Unit::Upgrade::Manager military{lifetime, training, live, climate, *this, *this,
        [this](Unit& u) -> GameCore::Unit::Experience& { return xp(u); }};
    Int slots = 0;
    State state{lifetime,
        [this](Int owner) -> GameCore::Unit::Upgrade::Manager& { check(owner == 0, "owner"); return military; },
        [this](Unit& unit) -> GameCore::Unit::Operations::Manager& { return managers.at(unit.id); },
        [this](const Unit&) { return slots; },
        [this](Unit& u) { return view(u); }};
    GameCore::XP2::Unit::Commands::Manager commands;
    std::vector<Hash> order;
    std::vector<std::pair<Hash, ops::Event>> events;

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, Initialization::major};
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
        constexpr Hash formation_classes[]{0x9ad485f8, 0xf1c32241, 0xc2510aa7, 0xfeeb5b2f, 0x31b700cb};
        grants.types.resize(5);
        for (Hash i = 0; i < 5; ++i) {
            auto& row = grants.types[i];
            row.hash = 100 + i;
            row.base_moves = 2;
            row.combat = i == 0 ? 20 : 0;
            row.formation_class = formation_classes[i];
        }
        commands.worlds.formation = &state;
        commands.Initialize();
        gameplay.Initialize(123);
    }

    GameCore::Unit::Experience& xp(Unit& unit) {
        auto& [can, notify] = flags[unit.id];
        return experience.try_emplace(unit.id, unit, unit.health, pool, can, notify).first->second;
    }

    ops::FormationState* view(Unit& u) {
        const auto group = *roster.units.at(u.id).formation;
        return &views.try_emplace(group, roster.formations.at(group), u.operations.location,
            [this](Hash id) { return &managers.at(id); }).first->second;
    }

    Actor add(Int type, Int direction = -1) {
        auto& unit = *grants.InitUnit(0, type, direction == -1 ? p->location : neighbor(direction)->location);
        auto& context = contexts[unit.id];
        context = {0, unit.id, 0, -1, 1, 8, 10, true, true, true, false,
                   false, true, true, 1, 1};
        auto& moving = roster.units.at(unit.id);
        moving.activity = ops::sleep;
        auto& ops = managers.try_emplace(unit.id, moving, unit.operations, nullptr,
                                        context, *this, view(unit)).first->second;
        return {ops, unit};
    }

    void Send(Simulation::Movement::Event event) override {
        if (event.type == Simulation::Movement::EventType::unit_exhausted) order.push_back(5);
    }
    void Send(Int, Hash id, ops::Event event) override {
        events.emplace_back(id, event);
        if (event.type == UnitCommands::command_started) order.push_back(event.subtype);
    }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
    void Kill(Combat::MeleeUnit&, bool, Int) override { throw std::runtime_error("unexpected kill"); }
    void DamageChanged(const Combat::MeleeUnit&, Int, Int, Int) override { order.push_back(2); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Int, Int) override {}
};

struct MovementOrders {
    GameCore::Pathfinder::TwoLayer finder{{16, 12, true, false}, {false, true}};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::MoveServices movement;
    MovementOperations::World world;
    TurnUnit turn;
    UnitStart start;
    RestRepair::Rules rest{start};
    UnitOperations::Definitions rows{{{0x7fa205d1}, {ops::move_to_hash}, {Fortify::fortify_hash}, {ops::skip_hash},
                                      {GameCore::Unit::Operations::Pillage::GetOperationHash()},
                                      {TradeOperations::make_route, true},
                                      {GameCore::Unit::Operations::CoastalRaid::GetOperationHash()},
                                      {GameCore::Unit::Operations::FoundCity::GetOperationHash()}}};
    UnitOperations::Registry registry{rows};

    MovementOrders(Fixture& f, Actor& a, GameCore::Rules::Players::Shared::Instance& rules,
                   const GameCore::AI::InfluenceMap& influence, UnitPillage::World* pillage = nullptr,
                   TradeOperations::World* trade = nullptr, CoastalRaid::World* raid = nullptr)
        : movement{f.roster, f},
          world{[&a](Int owner, Hash id) { return owner == 0 && id == a.unit.GetID() ? &a.operations : nullptr; },
                [&rules](const auto&) -> const auto& { return rules; },
                [&a](const auto& actor) { return &actor == &a.operations.unit ? &a.operations : nullptr; }, 1},
          turn{a.operations.unit, a.unit.health, a.unit.operations} {
        auto& context = f.contexts.at(a.unit.GetID());
        context.map = &f.map;
        context.player_human = context.unit_human = false;
        context.visible_to_owner = [](const auto&) { return true; };
        context.visible_to_any_human = [](auto) { return false; };
        movement.finder = &finder;
        movement.BindPlacement(rules);
        movement.test_attack = [&rules](const auto& m, PlotCoord at) { return rules.IsEnemyAt(m.unit, at); };
        movement.ordinary.grants = &f.grants;
        movement.children = [](auto&) { return std::vector<ops::Child>{}; };
        movement.tutorial = [](auto&, auto) { return 0; };
        movement.edge = [&](auto from, auto to) {
            return GameCore::Rules::Movement::Instance{{1, 2, 2, 2}, {16, 12, true, false},
                rules.plot(from), rules.plot(to), {}, false, false, false, {}};
        };
        auto& query = finder.path.queries;
        query.is_automated = [](auto) { return false; };
        query.influence = [&influence](auto plot) { return influence.GetInfluence(plot); };
        query.revealed = [](auto) { return true; };
        query.canyon = query.hills = [](auto) { return false; };
        query.adjacent_nonrevealed = [](auto) { return 0; };
        query.feature = [](auto) { return std::nullopt; };
        query.edge = movement.edge;
        a.operations.cache = &cache;
        a.operations.moves = &movement;
        start.actors.emplace(a.unit.GetID(), UnitStartActor{turn, a.operations});
        registry.Initialize();
        registry.RegisterAvailable({.cities = &f.cities, .rest = &rest, .pillage = pillage,
                                    .movement = &world, .coastal_raid = raid});
        if (trade) check(trade->Register(registry, f.commands), "registered tactical plunder command");
        registry.Bind(context);
    }
};

struct Opening : Fixture {
    bool AIActive() const override { return true; }
    std::vector<WorkerPlot> workers;
    std::array<WorkerYield, 1> focus{{{0}}};
    std::vector<int> orderPriorities;

    using Fixture::Send;
    void Send(Int owner, Hash id, ops::Event event) override {
        if (event.type == ops::EventType::inserted)
            orderPriorities.push_back(game.players.at(owner).GetAiControlManager().priority);
        Fixture::Send(owner, id, event);
    }

    Opening() {
        game.allocation = {0};
        game.grants = &grants;
        game.commands = &commands;
        processor.players[0].valid = true;
        config.slots[0].status = 1;
        config.slots[0].level = Religion::minor_level;
        yields.cities.clear();
        plot.owner = plot.city_id = -1;
        cities.center_district = 0;
        cities.founders.insert(0);
        cities.starting_tiles[Religion::minor_level] = 6;
        defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                       {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
        for (auto& plot : yields.plots) plot.terrain = 0;
        cities.workers = [this](GameCore::City::Instance& city) {
            workers.clear();
            const auto at = city.GetLocation();
            map.IterateNeighbors(at.x, at.y, 1, [&](const auto* plot) {
                workers.push_back(WorkerPlot{plot->location});
                workers.back().working_city_matches = cities.plots.at(plot->index).working == city.key;
            });
            WorkerInputs inputs{city.key, workers, focus};
            inputs.yield_rules = &yields;
            inputs.food_surplus_q8 = [] { return 0; };
            return inputs;
        };
    }
};

void firstTurnSettler(Test::DefinitionContext& definitions) {
    namespace AI = GameCore::AI;
    using Priority = AI::Control::ControlPriority;
    Opening f;
    auto& cities = f.cities.players.at(0).cities;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    auto& preferences = const_cast<GameCore::Definition::SettlementPreferenceCollection&>(
        GameCore::Definitions::GetSettlementPreferenceDefinitions());
    for (auto name : {"SETTLEMENT_ADDITIONAL_VALUE_PER_CITY", "SETTLEMENT_MIN_VALUE_NEEDED"}) {
        auto entry = std::make_unique<GameCore::Definition::SettlementPreference>();
        entry->SetPreferenceType(name);
        entry->SetCollectionIndex(preferences.GetCount());
        preferences.push_back(std::move(entry));
    }
    AI::GrandStrategic strategy;
    strategy.bind(player);
    AI::InfluenceMap influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    player.influence_map = &influence;
    f.grants.types[0].combat = 0;
    f.grants.types[0].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    auto a = f.add(0);
    auto& unit = a.unit;
    unit.ai_type = 3;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    const auto destination = f.neighbor(0)->location;
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    MovementOrders orders{f, a, rules, influence};
    control.trackUpgrade(unit);
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 2);
    unit.SetAiPlanner(&planner);
    auto& moves = const_cast<GameCore::Definition::AllowedMoveCollection&>(
        GameCore::Definitions::GetAllowedMoveDefinitions());
    auto row = std::make_unique<GameCore::Definition::AllowedMove>();
    row->SetAllowedMoveType("First Turn Settler");
    row->SetCollectionIndex(0);
    moves.push_back(std::move(row));
    auto& units = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    auto definition = std::make_unique<GameCore::Definition::Unit>();
    definition->SetCollectionIndex(0);
    definition->SetUnitType("UNIT_SETTLER");
    definition->SetIsFoundCity(false);
    auto* type = definition.get();
    units.push_back(std::move(definition));
    AI::InitializeIndices();
    AI::Homeland homeland;
    homeland.bindTurn(player, 27, std::array{0});
    const auto run = [&] { return homeland.DoTurn(Priority{3}); };
    const auto inserted = [&] {
        std::vector<int> result;
        for (const auto& [key, event] : f.events)
            if (key == id && event.type == ops::EventType::inserted) result.push_back(*event.first);
        return result;
    };
    homeland.DoTurnActivate(Priority{0}, true);
    check(run() && unit.GetAiController() == UINT32_MAX, "a city removes the extra priority");
    check(homeland.DoTurn(Priority{0}) && inserted().empty(), "established player skips another unit role");
    control.findUnit(id)->SetAIType(0);
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{.revealed = true}; };
    unit.operations.timer = 1;
    check(homeland.DoTurn(Priority{0}) && !unit.HasProcessedTurn() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().flags == 0x1000 &&
          unit.operations.queue.front().parameters->target == f.city.GetLocation() && !f.gameplay.calls,
          "established player sends a role-zero unit toward its city without completing the assignment");
    a.operations.Clear();
    homeland.DoTurnEnd(Priority{0});
    f.events.clear();
    control.findUnit(id)->SetAIType(3);
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(cities.Slots());
    homeland.DoTurnActivate(Priority{0}, false);
    check(run() && unit.GetAiController() == UINT32_MAX, "repeat activation cannot enable the settler pass");
    homeland.DoTurnActivate(Priority{0}, true);
    check(run() && unit.GetAiController() == 27 && !unit.HasProcessedTurn() && inserted().empty(),
          "priority three recruits a minor with no cities but skips a non-founder");
    type->SetIsFoundCity(true);
    f.player.SetSettlingDisabled(true);
    check(run() && inserted() == std::vector<int>{7} && cities.empty() && unit.HasProcessedTurn() &&
          homeland.remainingUnits().empty() && unit.operations.queue.empty() && !f.gameplay.calls,
          "operation legality can reject a valid plot and still consume the assignment");
    homeland.DoTurnEnd(Priority{3});
    check(unit.GetAiController() == UINT32_MAX && control.findUnit(id)->controller == UINT32_MAX,
          "live founder released at deactivation");
    roster.manager.SetProcessedTurn(id, false);
    f.player.SetSettlingDisabled(false);
    f.cities.plots.at(f.p->index).owner = 1;
    f.events.clear();
    check(run() && !unit.HasProcessedTurn() && inserted().empty() && !f.gameplay.calls,
          "no valid site and empty planner retain the founder without rolling");
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    // The stock Kumasi trace has bound 350. Exercise that bound with seven
    // two-turn candidates on this synthetic map, in planner insertion order.
    std::vector<PlotCoord> ring;
    f.map.IterateRing(origin, 3, [&](const auto* cell) {
        if (ring.size() == 7) return;
        ring.push_back(cell->location);
        planner.AddReachablePosition(cell->location, destination, 2, Q8{1}, false);
    });
    check(planner.size() == 8, "the planner retains one near and seven distant sites");
    const auto distant = ring.at(4);
    unit.operations.timer = 1;
    check(run() && unit.HasProcessedTurn() && homeland.remainingUnits().empty() &&
          inserted() == std::vector<int>{1} && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters->target == distant &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u,
          "first legal two-turn site replaces earlier near choices and consumes one gameplay draw");
    std::weak_ptr<ops::Parameters> held = unit.operations.queue.front().parameters;
    homeland.DoTurnEnd(Priority{3});
    check(!held.expired() && unit.GetAiController() == UINT32_MAX, "movement survives controller release");
    a.operations.Clear();
    unit.operations.timer = 0;
    roster.manager.SetProcessedTurn(id, false);
    f.events.clear();
    f.cities.plots.at(f.p->index).owner = -1;
    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    auto* previousMap = std::exchange(definitions.game.map_instance, &map);
    f.game.map_instance = &map;
    {
        using GameCore::Unit::Placement;
        auto& viewer = sight.EditVisibility(0);
        const auto index = f.map.GetPlotIndex(destination);
        auto out = origin;
        auto& moving = f.roster.units.at(id);
        check(!Placement::IsValidLocation(&unit, origin, 0x20, &out, 1, {}) && out == origin &&
              !rules.IsValidLocation(moving, origin, 0x20, &out, 1),
              "owner has no revealed alternate despite supplied reveal and visibility flags");
        viewer.SetGroupRevealed(Visibility::own, index, true);
        auto supplied = std::exchange(f.grants.plot, {});
        std::vector<PlotCoord> visited;
        const auto* best = Placement::FindAlternateLocation(&unit, origin, 1, true,
            [&, n = 0](const auto* plot, const auto* member, const auto* def) mutable {
                check(++n == 1 && member == &unit && def == type && plot == map.BorrowPlot(plot->plot.index),
                      "native candidate borrows the map and repository and copies its filter");
                visited.push_back(plot->plot.location);
                return false;
            });
        std::vector<PlotCoord> movementVisits;
        check(best == map.BorrowPlot(index) && visited.size() == 6 &&
              rules.IsValidLocation(moving, origin, 0x20, &out, 1, [&](auto* p, auto* subject, auto* def) {
                  check(subject == &moving && def == &rules.definitions.at(0), "movement filter identity");
                  movementVisits.push_back(p->location);
                  return false;
              }) == 2 && out == destination && visited == movementVisits &&
              f.grants.IsValidLocation(unit, origin, 0x20, &out, 1) == 2 && out == destination,
              "movement and grant searches agree on traversal and the only revealed alternate");
        plots.at(index).impassable = true;
        check(!rules.IsValidLocation(moving, origin, 0x20, &out, 1) && f.gameplay.calls == 1,
              "movement candidate validation uses live terrain and no gameplay draw");
        plots.at(index).impassable = false;
        auto& liveTile = f.yields.plots.at(index);
        liveTile.impassable = true;
        check(!Placement::IsValidLocation(&unit, destination, 0, nullptr, 1, {}) &&
              !f.grants.IsValidLocation(unit, origin, 0x20, &out, 1),
              "map impassability rejects direct and alternate placements without a supplied rejection");
        liveTile.impassable = false;
        type->SetIsSpy(true);
        check(!Placement::IsValidLocation(&unit, destination, 0, nullptr, 1, {}) &&
              !rules.IsValidLocation(moving, destination, 0), "repository spy restriction is shared by both callers");
        type->SetIsSpy(false);
        f.grants.plot = std::move(supplied);
        viewer.SetGroupRevealed(Visibility::own, index, false);
    }
    auto& yieldRows = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    for (const char* name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"}) {
        auto yield = std::make_unique<GameCore::Definition::Yield>();
        yield->SetYieldType(name);
        yield->SetCollectionIndex(yieldRows.GetCount());
        yieldRows.push_back(std::move(yield));
    }
    f.cities.BindPlotYields(f.yields);
    f.defs.terrain_changes = {{101, {PlotYield::faith, 4}}};
    const auto* outer = f.map.GetPlotFromDelta(destination, 0, -3);
    f.yields.plots.at(outer->index).terrain = 1;
    player.location = origin;
    f.game.lists.alive = {0};
    f.processor.players[0].alive = true;
    definitions.global_ai.Initialize();
    definitions.global_ai.InitializeFromStartPositions();
    targets.EditKnowledgeBase().Initialize(&player);
    auto* region = map.EditRegions().Add();
    map.GetRegionBuilder().owners.at(f.map.GetPlotIndex(destination)) = region;
    region->ChangePlotCount(1);
    AI::CityManager cityManager{roster};
    cityManager.Initialize(control);
    auto& cache = AI::GrandStrategicTest::evaluators(strategy);
    cache.resize(1);
    cache[0].sites = {AI::GrandStrategicTest::site(distant, 1024),
                      AI::GrandStrategicTest::site(destination, 1)};
    check(held.expired() && run() && inserted() == std::vector<int>{1, 7} && cities.size() == 1,
          "positive fractional score selects a reachable site before submitting Found City");
    const auto& city = cities.begin()->second;
    check(city.GetLocation() == destination && city.identity.capital && city.city.population == 1 &&
          city.center_complete && city.turn.culture.plots_acquired == 6 && player.capital == destination &&
          f.cities.plots.at(f.neighbor(0)->index).working == city.key &&
          unit.operations.IsDelayedDeath() && !unit.GetLocation().IsValid() && unit.HasProcessedTurn() &&
          group.location == destination && !f.grants.occupants.GetUnitCount(destination, 0) &&
          homeland.remainingUnits().empty() && f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u,
          "movement and founding update the live capital, territory and roster without another draw");
    check(city.HasCityBuildAI() && cityManager.Find(city.city_build_ai_id) == &city.GetCityBuildAI() &&
          city.GetCityBuildAI().priority() == 2 && city.queue.IsEmpty() &&
          strategy.GetPrimaryRegions() == GameCore::IdList{region->GetID()},
          "active placement attaches the city AI and promotes the capital region before production");
    const auto& build = city.GetCityBuildAI();
    const auto& priorities = build.yieldPreferences();
    check(city.yields && build.yields == &*city.yields && priorities.size() == 6 &&
          build.YieldAdvantage(GameCore::YieldTypes{5}, true).raw == 4 * 256 && priorities[5].raw == 25 &&
          priorities[3].raw == 0 && f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u,
          "new capital ranks the outer faith tile above population science without consuming RNG");
    homeland.DoTurnEnd(Priority{3});
    check(unit.GetAiController() == 27 && control.findUnit(id)->controller == 27,
          "delayed death excludes the consumed founder from normal live release");
    // The minor has no production candidates in this fixture. The separate
    // archived opening checks resume here with actual candidate inputs.
    control.priority = 2;
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && city.queue.IsEmpty() && cityManager.m_cityAis.size() == 1 &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u,
          "priority two reuses the new city AI without a fallback order or a gameplay draw");
    definitions.global_ai.Uninitialize();
    yieldRows.clear();
    definitions.game.map_instance = previousMap;
    preferences.clear();
    unit.SetAiPlanner(nullptr);
    units.clear();
    moves.clear();
}

void influenceGeneration() {
    namespace AI = GameCore::AI;
    using Probe = AI::InfluenceMapTest;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.allocation = f.game.lists.alive = {1, 0};
    for (int id : f.game.allocation) {
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
        f.game.turn_state(id).valid = f.game.turn_state(id).alive = true;
    }
    f.config.slots[1].level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 1};
    CityTransfer::Roster roster{owner};
    auto& observer = f.game.players[1];
    auto& enemy = f.game.players[0];
    auto actor = f.add(0);
    auto& unit = actor.unit;
    auto& moving = actor.operations.unit;
    auto& group = actor.operations.formation->formation;
    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    sight.InitializePlayer(1);
    f.game.visibility = &sight;
    auto& view = sight.EditVisibility(1);
    f.game.map_instance = &map;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.relations.player_count = 2;
    rules.relations.war_types = {-1};
    auto& rows = const_cast<GameCore::Definition::District_XP2Collection&>(
        GameCore::Definitions::GetDistrict_XP2Definitions());
    auto row = std::make_unique<GameCore::Definition::District_XP2>();
    row->SetDistrictType("DISTRICT_ENCAMPMENT");
    row->SetAttackRange(1);
    std::array<ZoningDefinition, 1> defs{};
    defs[0].hash = row->GetDistrictTypeHash();
    rows.push_back(std::move(row));
    DistrictConstruction::World sites{f.world, defs};
    CityRangeAttack::DistrictStrength strength{f.grants, rules};
    AI::InfluenceMap influence;
    observer.influence_map = &influence;
    Probe::allocate(influence);
    check(!influence.NumCells(), "allocation without a map");
    influence.Initialize(&observer);
    auto& archive = Probe::archive(influence);
    auto& ordinary = archive.variables.at(0);
    auto& religious = archive.variables.at(1);
    check(archive.GetID() == GameCore::Player::ComponentID{GameCore::PlayerTypes{1}, 0,
              GameCore::Player::ComponentID::AI_INFLUENCEMAP}.GetBits() && ordinary.dirty && !religious.dirty,
          "initial detach edits only the ordinary layer before assigning the owner");
    ordinary.dirty = false;
    influence.bindGeneration(sites, rules.relations, &strength);
    Probe::allocate(influence);
    const auto here = f.p->index;
    const auto near = f.neighbor(0)->index;
    check(ordinary.dirty && religious.dirty && influence.NumCells() == f.map.GetPlotCount() && !influence.front()[near] &&
          influence.religiousCells().size() == influence.NumCells(), "paired zero allocation");
    check(Probe::player(influence, enemy) && Probe::player(influence, observer), "self and peace ignored");
    rules.relations.war_types.front() = 0;
    check(!Probe::player(influence, enemy) && Probe::unit(influence, unit), "war still requires sight");
    view.SetGroupVisibilityCount(Visibility::combined, here, 1);
    check(!Probe::unit(influence, unit), "visible opponent");
    unit.operations.delayed_death = true;
    check(Probe::unit(influence, unit), "dying opponent");
    unit.operations.delayed_death = false;
    unit.operations.location = PlotCoord::Default();
    check(Probe::unit(influence, unit), "unplaced opponent");
    unit.operations.location = f.p->location;
    moving.combat = unit.health.combat = 0;
    check(Probe::unit(influence, unit), "civilian");
    unit.health.ChangeBombardStrengthModifier(1);
    check(!Probe::unit(influence, unit), "positive bombard modifier qualifies as combat");
    unit.health.ChangeBombardStrengthModifier(-1);
    moving.combat = unit.health.combat = 20;
    moving.hidden_visibility = true;
    check(Probe::unit(influence, unit), "hidden opponent");
    moving.hidden_visibility = false;
    f.grants.types[0].team_visibility = true;
    check(Probe::unit(influence, unit), "team-only opponent");
    f.grants.types[0].team_visibility = false;

    std::vector<bool> locks;
    auto token = f.game.GetSignals().state_locked.Subscribe([&](bool locked) { locks.push_back(locked); });
    moving.domain = 1;
    moving.ranged_combat = 29;
    unit.range = 1;
    f.plot.feature = 0;
    f.defs.features[0].danger_value = 32760;
    influence.religiousCells().clear();
    roster.manager.DoTurnActivate(false);
    check(observer.GetInfluenceMap().GetInfluence(f.p->location) == -32747 &&
          influence.GetInfluence(near) == 29 && !influence.GetInfluence(f.map.GetPlotIndex(8, 6)) &&
          influence.GetReligiousInfluence(here) == 0 && locks == std::vector<bool>{true, false} &&
          !f.game.game_state_locks, "reactivation fills ranged air footprint and adds feature with short wrap");
    influence.religiousCells().at(near) = -97;
    std::stringstream layers;
    Serialization::OStream writer{layers, f.defs, {}};
    writer << influence;
    influence.bindMap(f.map).clear();
    influence.religiousCells().clear();
    Serialization::IStream reader{layers, f.defs, {}};
    ordinary.dirty = religious.dirty = false;
    reader >> influence;
    check(ordinary.dirty && religious.dirty, "loading edits both archived layers");
    ordinary.dirty = religious.dirty = false;
    check(layers.peek() == EOF && influence.GetInfluence(f.p->location) == -32747 &&
          influence.GetReligiousInfluence(near) == -97 && influence.generatesFor(observer),
          "both signed layers and the live generation services survive reload");
    const auto* data = influence.front();
    f.plot.feature = -1;
    unit.operations.delayed_death = true;
    auto& destroyed = f.game.GetSignals().unit_destroyed;
    check(!destroyed.Empty(), "influence listens for unit destruction");
    f.game.turn_state(1).active = true;
    destroyed.Emit(&unit);
    check(influence.GetInfluence(near) == 29, "active NPC influence held until the next update");
    const auto status = f.config.slots[1].status;
    f.config.slots[1].status = 3;
    f.game.turn_state(1).active = false;
    destroyed.Emit(&unit);
    check(!ordinary.dirty && !religious.dirty && influence.GetInfluence(near) == 29, "inactive human also waits for activation");
    f.config.slots[1].status = status;
    roster.manager.DoTurnActivate(true);
    check(ordinary.dirty && religious.dirty && influence.front() == data && !influence.GetInfluence(near) && !influence.GetInfluence(here) &&
          locks.size() == 2, "reuse drops delayed death and removed feature without dispatch");

    PlotYield::DistrictState enemyState{0, true};
    DistrictWork work{enemyState, here};
    work.SetCity(f.city);
    GameCore::District::Combat defense{100};
    work.defenses = &defense;
    GameCore::Player::Districts enemyDistricts{};
    enemy.districts = &enemyDistricts;
    enemyDistricts.districts.emplace(7, &work);
    f.player.max_melee = 33;
    rules.occupants = [](PlotCoord, int) -> Movement::Occupants { return {}; };
    check(!Probe::district(influence, work) && Probe::city(influence, f.city),
          "visible district does not reveal a city's separate center");
    const int center = f.map.GetPlotIndex(f.city.GetLocation());
    view.SetGroupVisibilityCount(Visibility::combined, center, 1);
    check(!Probe::city(influence, f.city), "visible city center");
    view.SetGroupVisibilityCount(Visibility::combined, center, 0);
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(here) == 23 && influence.GetInfluence(near) == 1,
          "district defense and nonattacking ring");
    view.SetGroupVisibilityCount(Visibility::combined, here, 0);
    influence.UpdateInfluenceMap();
    check(Probe::district(influence, work) && !influence.GetInfluence(near), "district lost to fog");
    view.SetGroupVisibilityCount(Visibility::combined, here, 1);
    sites.city_defenses = [](const auto& city) {
        return CityDefenses{.urban_defenses = 50, .max_ranged_strength_trained = city.GetOwner() ? 30 : 15};
    };
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(here) == 23 && influence.GetInfluence(near) == 15,
          "armed district excludes own center");
    auto& friendly = f.cities.players[1].cities.try_emplace(77, WorkerCityID{1, 77}, roster.grants.religion).first->second;
    PlotYield::DistrictState ownState{0, true};
    DistrictWork home{ownState, near};
    home.SetCity(friendly);
    GameCore::District::Combat walls{100};
    home.defenses = &walls;
    GameCore::Player::Districts local{};
    sites.players[1] = &local;
    local.districts.emplace(9, &home);
    f.other(0).owner = 1;
    roster.grants.max_melee = 25;
    f.other(0).feature = 1;
    f.defs.features[1].danger_value = 3;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(here) == 1 && influence.GetInfluence(near) == 3,
          "own defense clears center and floors covered danger before features");
    sites.players.clear();
    f.cities.players.at(1).cities.erase(friendly.GetID());
    enemy.districts = nullptr;
    f.other(0).feature = -1;
    f.other(0).owner = -1;
    unit.operations.delayed_death = false;
    AI::UnitInfluenceJob job;
    AI::UnitInfluenceJob::UnitVector units;
    units.push_back(&unit);
    AI::UnitInfluenceJob::AvailableUnitsVector available;
    available.resize(1);
    Probe::allocate(influence);
    job.bindWorld(sites, nullptr);
    job.Intialize(GameCore::PlayerTypes{1}, &units, &available, &influence.bindMap(f.map),
                  &influence.religiousCells(), nullptr);
    AI::UnitInfluenceJob moved(std::move(job));
    moved.Execute(0);
    moved.Execute(1);
    check(available[0] == 1 && influence.GetInfluence(here) == 29, "worker claims a unit only once");
    moved.ExecuteIndex(0);
    check(influence.GetInfluence(here) == 58, "serial execution adds without claim lookup");
    Platform::CriticalSection section;
    AI::UnitInfluenceJob::InfluenceVector empty;
    moved.Intialize(GameCore::PlayerTypes{1}, &units, &available, &empty, &influence.religiousCells(), &section);
    bool rejected = false;
    try {
        moved.ExecuteIndex(0);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    check(rejected && section.GetLockCount() == -1 && !section.GetRecursionCount() && section.Try(),
          "invalid air cell releases the influence lock");
    section.Leave();

    moving.domain = group.domain = 2;
    moving.ranged_combat = 0;
    unit.range = 0;
    auto& ownSight = sight.EditVisibility(0);
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
        ownSight.SetGroupRevealed(Visibility::combined, i, true);
        ownSight.SetGroupVisibilityCount(Visibility::combined, i, 1);
    }
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.bindSearch(pool, ownSight, {1, 2, 1, 2});
    unit.SetAiPlanner(&planner);
    moving.religious_strength = 46;
    unit.religion.ChangeSpreadCharges(1, f);
    influence.UpdateInfluenceMap();
    check(influence.GetReligiousInfluence(near) == 46 && !influence.GetInfluence(near),
          "one-turn formation search routes charged units to religious cells");
    unit.religion.ChangeSpreadCharges(-1, f);
    unit.range = 1;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(near) == 20 && !influence.GetReligiousInfluence(near),
          "overlapping range extensions counted once and old religious danger cleared");
    AI::GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    using Globals = GameCore::Context::Globals;
    auto* previousParameters = std::exchange(Globals::ms_pkParameters, &active.game.parameters);
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    moving.ranged_combat = 90;
    moving.bombard_combat = 42;
    unit.health.ChangeBombardStrengthModifier(3);
    unit.health.formation = Combat::MilitaryFormation::corps;
    unit.health.formation_adjustment = 2;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(near) == 38,
          "bombard gets corps and unit bonuses before subtracting 17 and excludes ranged combat");
    moving.bombard_combat = 20;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(near) == 32, "stronger melee includes owner formation adjustment");
    unit.health.ChangeBombardStrengthModifier(-3);
    moving.bombard_combat = 0;
    moving.ranged_combat = 30;
    unit.health.ranged_modifier = 1;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(near) == 43, "ranged strength includes formation and hero modifiers");
    const auto ranged = influence.bindMap(f.map);
    unit.SetAiPlanner(nullptr);
    CoastalRaid::Capture capture{f.lifetime, f, f};
    InfluenceSearch search{pool, rules, {1, 2, 1, 2}};
    influence.bindGeneration(sites, rules.relations, &strength, &capture, &search);
    influence.UpdateInfluenceMap();
    check(!unit.GetAiPlanner() && std::ranges::equal(influence.bindMap(f.map), ranged),
          "outside the enemy planning turn a fresh search uses its formation and sight");

    unit.health.formation = Combat::MilitaryFormation::standard;
    unit.health.formation_adjustment = unit.health.ranged_modifier = 0;
    moving.ranged_combat = unit.range = 0;
    moving.domain = group.domain = 0;
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].water = int(i) == here || int(i) == near;
        f.yields.plots.at(i).terrain = plots[i].water ? 1 : 0;
    }
    const auto shore = f.neighbor(1)->index;
    const auto sea = f.neighbor(5)->index;
    plots[sea].water = plots[sea].impassable = true;
    f.yields.plots.at(sea).terrain = 1;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(near) == 20 && !influence.GetInfluence(shore),
          "naval movement alone cannot project melee influence onto land");
    auto& raid = unit.health.raid;
    raid.SetConductRaid(true);
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(shore) == 20 && !influence.GetInfluence(sea) &&
          !influence.GetInfluence(f.map.GetPlotIndex(8, 6)),
          "two reachable water cells share one raid target and exclude water outside movement");
    unit.range = 1;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(shore) == 20 && influence.GetInfluence(sea) == 20,
          "raid and ranged extensions deduplicate land while ranged threats include water");
    raid.SetConductRaid(false);
    moving.domain = group.domain = 2;
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].water = plots[i].impassable = false;
        f.yields.plots.at(i).terrain = 0;
    }
    auto other = f.add(0, 2);
    const auto next = f.neighbor(2)->index;
    view.SetGroupVisibilityCount(Visibility::combined, next, 1);
    other.operations.unit.ranged_combat = 31;
    other.unit.range = 1;
    f.other(0).feature = 1;
    AI::UnitInfluenceJob::InfluenceVector pendingCells;
    pendingCells.resize(f.map.GetPlotCount());
    available[0] = 0;
    AI::UnitInfluenceJob pending;
    pending.bindWorld(sites, &capture, &search, plots);
    pending.Intialize(GameCore::PlayerTypes{1}, &units, &available, &pendingCells, &influence.religiousCells(), nullptr);
    locks.clear();
    {
        JobSubmission submission(global.m_aiJobList);
        global.SubmitJob(pending, "AI Influence Map");
        roster.manager.DoTurnActivate(true);
        const auto serial = influence.bindMap(f.map);
        check(!available[0] && serial[near] == 54, "serial overlap adds both units before feature danger");
        pool.SetMaxPathFinders(2);
        pool.Initialize(f.map);
        roster.manager.DoTurnActivate(false);
        check(available[0] && pendingCells[near] == 20 && std::ranges::equal(serial, influence.bindMap(f.map)) &&
              !global.AreJobsRunning() && locks == std::vector<bool>{true, false, true, false},
              "reactivation drains the shared queue and joins both workers before unlocking");
    }
    f.other(0).feature = -1;
    const auto formation = std::exchange(other.operations.unit.formation, std::nullopt);
    bool failed = false;
    try {
        influence.UpdateInfluenceMap();
    } catch (const std::logic_error&) {
        failed = true;
    }
    other.operations.unit.formation = formation;
    check(failed && !global.AreJobsRunning() && !f.game.game_state_locks,
          "failed formation lookup joins outstanding jobs and releases game state");
    for (auto& finder : pool.finders) {
        check(!finder->GetScratchPointer1() && finder->TryLock(), "influence returns clean pathfinders");
        finder->ReleaseLock();
    }
    other.operations.unit.domain = 1;
    influence.UpdateInfluenceMap();
    check(influence.GetInfluence(next) == 51 && !global.AreJobsRunning() &&
          f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
          "mixed air and formation jobs recover without consuming gameplay randomness");
    f.config.slots[1].status = 3;
    f.game.turn_state(1).active = true;
    ordinary.dirty = religious.dirty = false;
    f.cities.DelayedDestroy(&other.unit);
    check(ordinary.dirty && religious.dirty, "active human death signal edits both layers");
    check(other.unit.operations.IsDelayedDeath() && influence.GetInfluence(next) == 20 &&
          !f.game.game_state_locks && !global.AreJobsRunning() &&
          f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
          "active human sees surviving formation influence on enemy death before removal");
    f.game.turn_state(1).active = false;
    f.config.slots[1].status = status;
    Globals::ms_pkParameters = previousParameters;
    rules.relations.war_types.front() = -1;
    influence.UpdateInfluenceMap();
    check(!influence.GetInfluence(near) && !f.gameplay.calls && !f.game.game_state_locks,
          "peace removes danger without gameplay RNG");
    unit.SetAiPlanner(nullptr);
    influence.religiousCells().at(near) = -11;
    ordinary.dirty = religious.dirty = false;
    influence.Uninitialize();
    check(ordinary.dirty && !religious.dirty && influence.GetReligiousInfluence(near) == -11 &&
          archive.GetID() == UINT32_MAX, "detach preserves religious data and clears the archive ID");
    check(!influence.NumCells() && !influence.generatesFor(observer) && destroyed.Empty(),
          "detached generation releases unit destruction listener");
}

void moveUnitNode() {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::MoveUnitData) == 0x58 && offsetof(BT::MoveUnitData, ChosenUnit) == 0x50);
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    GameCore::AI::InfluenceMap influence;
    player.influence_map = &influence;
    auto& cells = influence.bindMap(f.map);
    check(!influence.GetInfluence(0), "empty influence");
    cells.resize(f.map.GetPlotCount());
    const auto target = f.neighbor(0)->location;
    auto& danger = cells.at(f.map.GetPlotIndex(target));
    danger = -2;
    check(player.GetInfluenceMap().GetInfluence(target) == -2 && !influence.GetInfluence(-1) &&
          !influence.GetInfluence(cells.size()), "signed influence and bounds");

    BT::Manager manager;
    manager.Initialize(&player);
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.editControlId() = 17;
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_MOVEUNIT, {BT::MoveUnitData{}}};
    auto& data = node.Data.get<BT::MoveUnitData>();
    auto update = [&] { return tree.UpdateNode(0, player, node, tree.editDecisions()[0]); };
    auto execute = [&] { BT::MoveUnitNode::Execute(node.Data, tree, manager, player); };
    data.ChosenUnit = 123;
    check(update() == BT_SUCCESS && data.ChosenUnit == UINT32_MAX, "empty controller forgets selection");

    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    NpcUnit view{tree.GetControlId()};
    view.record = &unit;
    unit.SetAiController(view.controller);
    control.units.push_back(&view);
    unit.SetAiGoal(target);
    check(update() == BT_RUNNING, "unplanned group goal");
    auto& board = manager.EditBlackboard();
    auto* flags = board.GetList<bool>(BOOL_DATA);
    data.AllowDanger.Initialize(flags, int(BOOL_DATA), flags->emplace(false));
    execute();
    check(!unit.HasProcessedTurn(), "human execution rejected");
    f.config.slots[0].status = 1;
    execute();
    check(unit.HasProcessedTurn() && unit.GetLocation() == origin, "danger blocks unplanned group after processing");
    roster.manager.SetProcessedTurn(id, false);
    auto* locations = board.GetList<PlotCoord>(MAP_POINT_DATA);
    data.Location.Initialize(locations, int(MAP_POINT_DATA), locations->emplace(target));
    auto* lists = board.GetList<BT::PriorityList<unsigned>>(ID_LIST);
    data.UnitList.Initialize(lists, int(ID_LIST), lists->emplace(BT::PriorityList<unsigned>{}));
    auto& list = lists->at(data.UnitList.Index());
    check(update() == BT_SUCCESS, "bound empty list overrides controller");
    list.emplace_back(0x12345678, 0, BT::BEHAVIOR_TREE_PRIORITY::BTP_HIGH_PRIORITY);
    list.emplace_back(id, 1, BT::BEHAVIOR_TREE_PRIORITY::BTP_LOW_PRIORITY);
    check(update() == BT_FAILURE, "missing ID and dangerous fallback");
    data.ChosenUnit = id;
    check(update() == BT_FAILURE && data.ChosenUnit == id, "selected unit needs planner");
    unit.operations.delayed_death = true;
    execute();
    check(!unit.HasProcessedTurn() && update() == BT_FAILURE && data.ChosenUnit == UINT32_MAX,
          "delayed death clears selection");
    unit.operations.delayed_death = false;

    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::AI::Targets targets;
    GameCore::AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 1);
    unit.SetAiPlanner(&planner);
    planner.AddReachablePosition(target, origin, 1, {}, false);
    check(update() == BT_RUNNING && data.ChosenUnit == id, "no spare movement");
    execute();
    check(unit.HasProcessedTurn() && unit.GetLocation() == origin, "danger blocks selected unit after processing");
    check(update() == BT_SUCCESS && data.ChosenUnit == UINT32_MAX, "danger clears reachable selection");
    roster.manager.SetProcessedTurn(id, false);
    auto* ranges = board.GetList<int>(INT_DATA);
    data.Range.Initialize(ranges, int(INT_DATA), ranges->emplace(1));
    check(update() == BT_RUNNING && update() == BT_RUNNING && data.ChosenUnit == id,
          "range applies to retained unit only");
    planner.AddReachablePosition(origin, origin, 1, Q8{2}, false);
    execute();
    check(unit.HasProcessedTurn() && unit.GetLocation() == origin && *data.Location.Get() == target,
          "range redirects to current location without writing blackboard");
    ranges->at(data.Range.Index()) = 0;
    roster.manager.SetProcessedTurn(id, false);
    data.ChosenUnit = UINT32_MAX;

    MovementOrders orders{f, a, rules, influence};
    danger = 0;
    unit.SetAiPlanner(nullptr);
    check(update() == BT_RUNNING && data.ChosenUnit == id && orders.cache.path.empty(), "const formation preview");
    data.ChosenUnit = UINT32_MAX;
    planner.AddReachablePosition(target, origin, 1, Q8{1}, false);
    unit.SetAiPlanner(&planner);
    tree.editActions()[0] = update();
    check(tree.actions()[0] == BT_SUCCESS && data.ChosenUnit == id && unit.GetAiController() == UINT32_MAX &&
          view.controller == UINT32_MAX, "spare moves release both controller views");
    tree.DoGameCoreActions(tree.GetRequestPriority());
    std::vector<int> inserted;
    for (const auto& [key, event] : f.events)
        if (key == id && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
    check(inserted == std::vector<int>{0, 1} && unit.HasProcessedTurn() && unit.GetLocation() == target &&
          group.location == target && a.operations.unit.GetMovesRemaining() == 256 &&
          f.grants.occupants.GetUnitCount(origin, 0) == 0 && f.grants.occupants.GetUnitCount(target, 0) == 1 &&
          unit.operations.queue.empty() && !f.gameplay.calls, "swap then move updates live formation and map");

    unit.SetAiPlanner(nullptr);
    unit.SetAiController(tree.GetControlId());
    view.controller = tree.GetControlId();
    auto location = data.Location;
    data.Location = {};
    data.Release.Initialize(flags, int(BOOL_DATA), flags->emplace(false));
    check(update() == BT_SUCCESS && data.ChosenUnit == UINT32_MAX && unit.GetAiController() == tree.GetControlId(),
          "missing target respects release setting");
    flags->at(data.Release.Index()) = true;
    check(update() == BT_SUCCESS && unit.GetAiController() == UINT32_MAX && view.controller == UINT32_MAX,
          "release list without target");
    data.Location = location;
    influence.Uninitialize();
    check(cells.empty() && !influence.GetInfluence(target), "uninitialize clears influence");
}

void garrisonCity() {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.game.allocation = {0};
    f.processor.players[0].valid = true;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    player.military_ai = &military;
    AI::Control::Manager control;
    control.initialized = true;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    auto& slot = f.config.slots[0];
    slot.status = 1;
    slot.level = Religion::minor_level;
    auto* tree = manager.CreateBehaviorTree("Simple City Defense", "Defense Geneva", nullptr, nullptr);
    check(tree && tree->definitions().size() == 11, "stock defense loaded");
    auto& op = military.install(0x10003, player);
    tree->AssignOperation(&op);
    tree->AddToAiControl(player, AI::Control::ControlPriority{4});
    auto& team = op.editTeams().emplace_back();
    const auto target = f.neighbor(0)->location;
    op.editTarget().TargetType = AI::AiTargetType{0};
    op.editTarget().Location = target;
    AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto friendly = std::make_unique<GameCore::Definition::TargetType>();
    friendly->SetTargetType("TARGET_FRIENDLY_CITY");
    friendly->SetCollectionIndex(0);
    types.push_back(std::move(friendly));
    targets.targetTypes = &types;
    player.external_targets = &targets;
    auto& node = tree->editDefinitions()[7];
    auto update = [&] { return tree->UpdateNode(7, player, node, tree->editDecisions()[7]); };
    auto execute = [&] { BT::OperationGarrisonCityNode::Execute(node.Data, *tree, manager, player); };
    slot.level = Initialization::major;
    check(update() == BT_FAILURE, "major garrisons remain external");
    slot.level = Religion::minor_level;
    check(update() == BT_FAILURE, "no controlled units");
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto origin = unit.GetLocation();
    NpcUnit controlled{.controller = tree->GetControlId(), .record = &unit};
    control.units.push_back(&controlled);
    unit.SetAiController(controlled.controller);
    // Run the stock priority branch, including parent propagation and the
    // transition from the failed district decision to the garrison leaf.
    for (unsigned i = 5; i < 8; i = tree->Next(i))
        tree->editActions()[i] = tree->UpdateNode(i, player, tree->editDefinitions()[i], tree->editDecisions()[i]);
    check(tree->actions()[5] == BT_RUNNING && tree->actions()[6] == BT_FAILURE && tree->actions()[7] == BT_RUNNING,
          "the stock branch falls back to controlled units without team membership");
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 2);
    unit.SetAiPlanner(&planner);
    AI::InfluenceMap influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    MovementOrders orders{f, a, rules, influence};
    execute();
    check(!unit.HasProcessedTurn() && unit.GetLocation() == origin, "no reachable candidate");
    planner.AddReachablePosition(target, origin, 1, {}, false);
    tree->DoGameCoreActions(tree->GetRequestPriority());
    check(unit.GetLocation() == target && unit.HasProcessedTurn() && !a.operations.unit.GetMovesRemaining(),
          "a melee arrival through the operation queue ends movement");
    team.m_localTeamStrength = 11;
    roster.manager.SetProcessedTurn(unit.GetID(), false);
    a.operations.unit.remaining_q8 = group.remaining_q8 = 256;
    execute();
    check(unit.HasProcessedTurn() && unit.GetAIType() == GameCore::UnitAITypes{4} && a.operations.unit.remaining_q8 == 256,
          "a favorable advantage preserves movement for the incumbent");
    team.m_localTeamStrength = 10;
    roster.manager.SetProcessedTurn(unit.GetID(), false);
    execute();
    check(unit.HasProcessedTurn() && !a.operations.unit.GetMovesRemaining() && !f.gameplay.calls,
          "at ten advantage the incumbent holds the city without RNG");
    // A unit on the city outside the controller is a layer-zero fallback.
    // It supplies no comparison score, so another equal warrior may replace it.
    controlled.controller = UINT32_MAX;
    unit.SetAiController(UINT32_MAX);
    roster.manager.SetProcessedTurn(unit.GetID(), false);
    a.operations.unit.remaining_q8 = group.remaining_q8 = 512;
    auto relief = f.add(0);
    auto& guard = relief.unit;
    NpcUnit incoming{.controller = tree->GetControlId(), .record = &guard};
    guard.SetAiController(incoming.controller);
    control.units.push_back(&incoming);
    auto& reliefGroup = relief.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance reliefRules{f.map, reliefGroup, f.roster.units, 0, 0};
    reliefRules.players = rules.players;
    reliefRules.definitions = rules.definitions;
    reliefRules.visible = rules.visible;
    AI::Planning::Instance reliefPlan;
    reliefPlan.bindPlacement(guard, f.grants, reliefRules, plots);
    reliefPlan.Initialize(&guard, targets, 2);
    reliefPlan.AddReachablePosition(target, origin, 1, Q8{1}, false);
    reliefPlan.AddReachablePosition(origin, origin, 1, Q8{2}, false);
    guard.SetAiPlanner(&reliefPlan);
    MovementOrders swap{f, relief, reliefRules, influence};
    swap.world.edit = [&](const Movement::Unit& moving) {
        return &moving == &a.operations.unit ? &a.operations : &relief.operations;
    };
    execute();
    check(guard.HasProcessedTurn() && unit.HasProcessedTurn() && guard.GetLocation() == target &&
          unit.GetLocation() == origin && guard.GetAIType() == GameCore::UnitAITypes{4} &&
          unit.GetAIType() == AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes{unit.GetType()}) &&
          !relief.operations.unit.GetMovesRemaining() && !f.gameplay.calls,
          "map incumbent swaps with equal melee relief, both processed with new roles");
    guard.SetAiPlanner(nullptr);
    unit.SetAiPlanner(nullptr);
    manager.DestroyTree(tree->GetTreeId(), UINT32_MAX);
}

void operationMoveNode() {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::OperationMoveData) == 0x80 &&
                  offsetof(BT::OperationMoveData, GoodPosition) == 0x70 &&
                  offsetof(BT::OperationMoveData, LeaderAiType) == 0x7c);
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.game.allocation = {0};
    f.processor.players[0].valid = true;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    player.military_ai = &military;
    AI::Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_MOVE, {BT::OperationMoveData{}}};
    auto& data = node.Data.get<BT::OperationMoveData>();
    auto update = [&] { return BT::OperationMoveNode::Update(node.Data, player, tree); };
    auto execute = [&] { BT::OperationMoveNode::Execute(node.Data, tree, manager, player); };
    auto& slot = f.config.slots[0];
    slot.status = 1;
    auto& op = military.install(0x10003, player);
    tree.AssignOperation(&op);
    auto& team = op.editTeams().emplace_back();
    check(update() == BT_FAILURE && team.m_memberStorage.empty(), "major movement remains external");
    slot.level = Religion::minor_level;
    auto* ints = manager.EditBlackboard().GetList<int>(INT_DATA);
    auto* flags = manager.EditBlackboard().GetList<bool>(BOOL_DATA);
    data.NearestUnit.Initialize(ints, int(INT_DATA), ints->emplace(-1));
    data.GoodPosition = true;
    check(update() == BT_ERROR && !data.GoodPosition && !data.VerifyRequestId,
          "bad distance rejected before team allocation");
    ints->at(data.NearestUnit.Index()) = 0;
    check(update() == BT_FAILURE && data.VerifyRequestId == 1 && data.RequestId == 2 &&
          data.LeaderAiType == GameCore::UnitAITypes{-1}, "default update requires a target");
    data.MovePosition.Initialize(ints, int(INT_DATA), ints->emplace(0));
    check(update() == BT_SUCCESS && team.m_memberStorage.size() == 3, "missing rally and reused lists");
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation(), target = f.neighbor(0)->location;
    team.m_teamMembers = {UINT32_MAX, id};
    team.SetTargetPoint(target);
    team.SetRallyPoint(origin);
    ints->at(data.MovePosition.Index()) = 1;
    auto& saved = team.GetUnitList(data.VerifyRequestId);
    auto& held = team.GetUnitList(data.RequestId);
    saved = {id, UINT32_MAX};
    held = {id};
    team.GetUnitListLocation(data.VerifyRequestId) = origin;
    team.m_newTeamMembers = {id};
    check(update() == BT_RUNNING && held.empty() && !data.GoodPosition,
          "new recruit is pulled out of verification and clears hold requests");
    team.m_newTeamMembers.clear();
    saved.clear();
    const auto* recruit = f.grants.InitUnit(0, 1, PlotCoord{origin.x + 3, origin.y});
    team.m_teamMembers.push_back(recruit->GetID());
    team.m_newTeamMembers.push_back(recruit->GetID());
    check(update() == BT_RUNNING && saved == GameCore::IdList{recruit->GetID()} &&
          team.GetUnitListLocation(data.VerifyRequestId) == target, "distant recruit tracked at the current target");
    team.m_newTeamMembers.clear();
    team.m_teamMembers.pop_back();
    team.SetTargetPoint(origin);
    check(update() == BT_SUCCESS && data.GoodPosition, "target change resumes checks at the new point");
    team.SetTargetPoint(target);
    saved.clear();
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    AI::Targets targets;
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 2);
    unit.SetAiPlanner(&planner);
    planner.AddReachablePosition(target, origin, 1, {}, false);
    check(update() == BT_RUNNING, "arrival with no spare moves does not complete the approach");
    planner.AddReachablePosition(target, origin, 1, Q8::FromRaw(1), false);
    check(tree.UpdateNode(0, player, node, tree.editDecisions()[0]) == BT_SUCCESS && !data.GoodPosition,
          "one raw movement tick to spare completes the approach before arrival");
    data.AlwaysRunning.Initialize(flags, int(BOOL_DATA), flags->emplace(true));
    check(update() == BT_RUNNING && !data.GoodPosition, "continuous operation suppresses arrival");
    flags->at(data.AlwaysRunning.Index()) = false;
    data.CanExplore.Initialize(flags, int(BOOL_DATA), flags->emplace(true));
    AI::InfluenceMap influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    MovementOrders orders{f, a, rules, influence};
    {
        // Give the leader its real row-zero role in an isolated definition repository.
        using namespace GameCore::Definition;
        struct RestoreContext {
            GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
            ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
        } restore;
        auto definitions = std::make_unique<Test::DefinitionContext>();
        definitions->context.m_pkDefinitions = std::make_unique<Repository>();
        auto& repo = *definitions->context.m_pkDefinitions;
        auto type = std::make_unique<UnitAiType>();
        type->SetCollectionIndex(0);
        type->SetAiType("UNITAI_SETTLE");
        auto info = std::make_unique<UnitAiInfo>();
        info->SetAiType("UNITAI_SETTLE");
        info->SetUnitAiTypeReference(type.get());
        auto settler = std::make_unique<GameCore::Definition::Unit>();
        settler->SetCollectionIndex(0);
        settler->SetUnitType("UNIT_SETTLER");
        UnitAiInfoReferenceCollection roles;
        roles.push_back(info.get());
        settler->SetAiInfoCollection(std::move(roles));
        const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions()).push_back(std::move(type));
        const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions()).push_back(std::move(info));
        const_cast<UnitCollection&>(repo.GetUnitDefinitions()).push_back(std::move(settler));
        Test::BehaviorTreeGame game(&definitions->global_ai);
        definitions->global_ai.Initialize();
        GameCore::Map::Instance map{f.map, f.world};
        definitions->game.map_instance = f.game.map_instance = &map;
        f.builder.tiles.at(f.p->index).area = 7;
        f.builder.areas.try_emplace(7);
        AI::GrandStrategic strategy;
        player.grand_strategic_ai = &strategy;
        auto* region = map.EditRegions().Add();
        region->SetArea(7);
        auto& choice = AI::GrandStrategicTest::evaluators(strategy).emplace_back();
        choice.region = region->GetID();
        choice.has_location = true;
        auto* tags = manager.EditBlackboard().GetList<String::Basic>(STRING_DATA);
        data.LeaderUnitTag.Initialize(tags, int(STRING_DATA), tags->emplace("UNITAI_SETTLE"));
        data.LeaderAiType = GameCore::UnitAITypes{0};
        const PlotCoord unreachable{origin.x, f.map.GetGridHeight()};
        op.SetTargetAndRallyPoints(unreachable, origin);
        choice.sites = {AI::GrandStrategicTest::site(target, 255)};
        check(update() == BT_FAILURE && op.GetTargetPoint() == unreachable && op.rallyPoint() == origin,
              "sub-unit settlement score leaves both operation points unchanged");
        choice.sites = {AI::GrandStrategicTest::site(origin, 256)};
        check(update() == BT_FAILURE && team.m_opPositions[1] == unreachable,
              "a settlement at the current location fails the second movement test");
        choice.sites = {AI::GrandStrategicTest::site(target, 256)};
        check(update() == BT_SUCCESS && op.GetTargetPoint() == target && op.rallyPoint() == target &&
              team.m_opPositions[0] == target && team.m_opPositions[1] == target &&
              unit.GetLocation() == origin && !f.gameplay.calls,
              "reachable local settlement retargets the operation and team before planner arrival");
        data.LeaderAiType = GameCore::UnitAITypes{-1};
        player.grand_strategic_ai = nullptr;
        definitions->game.map_instance = f.game.map_instance = nullptr;
        definitions->global_ai.Uninitialize();
    }
    unit.operations.timer = 1;
    tree.editActions()[0] = update();
    tree.DoGameCoreActions(tree.GetRequestPriority());
    auto& queue = unit.operations.queue;
    check(unit.HasProcessedTurn() && queue.size() == 1 && queue.front().flags == 0x9000 &&
          queue.front().parameters->target == target, "city-state exploration order uses target and land flags");
    std::weak_ptr<ops::Parameters> pending = queue.front().parameters;
    op.ForceReadiness();
    data.GoodPosition = true;
    execute();
    check(pending.expired() && queue.empty() && !unit.operations.timer && unit.GetLocation() == origin,
          "ready team clears pending operations before stopping");
    slot.level = Initialization::barbarian;
    roster.manager.SetProcessedTurn(id, false);
    unit.operations.timer = 1;
    check(update() == BT_SUCCESS && !data.GoodPosition, "barbarian uses the same planner");
    execute();
    check(unit.HasProcessedTurn() && queue.size() == 1 && queue.front().flags == 0x9001 &&
          queue.front().parameters->target == target, "barbarian keeps the unexplored-plot restriction");
    unit.operations.timer = 0;
    a.operations.Activate();
    check(unit.GetLocation() == target && group.location == target && queue.empty() &&
          f.grants.occupants.GetUnitCount(origin, 0) == 0 && f.grants.occupants.GetUnitCount(target, 0) == 1 &&
          update() == BT_SUCCESS && data.GoodPosition && !f.gameplay.calls, "operation advances the live roster without RNG");
    op.editForceReady() = false;
    a.operations.unit.remaining_q8 = group.remaining_q8 = 256;
    team.m_teamMembers.back() = id ^ 0x10000u;
    held = {team.m_teamMembers.back()};
    roster.manager.SetProcessedTurn(id, false);
    execute();
    check(a.operations.unit.GetMovesRemaining() == 0 && unit.HasProcessedTurn(), "held member finishes movement");
    roster.manager.SetProcessedTurn(id, false);
    execute();
    check(!unit.HasProcessedTurn(), "exhausted member skipped");
    unit.SetAiPlanner(nullptr);
}

GameCore::AI::Operation::OperationDef campOperation(GameCore::Definition::Repository& repo) {
    using namespace GameCore::Definition;
    using GameCore::Utilities::MakeHash;
    auto& types = const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
    auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
    auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
    check(!units.size(), "first unit row supplies the camp warrior");
    UnitAiInfoReferenceCollection roles;
    for (const auto* tag : {"UNITAI_COMBAT", "UNITTYPE_MELEE"}) {
        auto type = std::make_unique<UnitAiType>();
        type->SetCollectionIndex(types.size());
        type->SetAiType(tag);
        auto info = std::make_unique<UnitAiInfo>();
        info->SetAiType(tag);
        info->SetUnitAiTypeReference(type.get());
        roles.push_back(info.get());
        types.push_back(std::move(type));
        infos.push_back(std::move(info));
    }
    auto warrior = std::make_unique<GameCore::Definition::Unit>();
    warrior->SetCollectionIndex(0);
    warrior->SetUnitType("UNIT_WARRIOR");
    warrior->SetAiInfoCollection(std::move(roles));
    units.push_back(std::move(warrior));

    // Simple Early Attack Force, as in the military catalog in check_npc.
    GameCore::AI::Operation::OperationDef def{"Attack Barb Camp", int(MakeHash("Attack Barb Camp")),
        GameCore::AI::AiTargetType{0}, "Simple Operation Attack"};
    def.SelfStart = true;
    def.MinOddsOfSuccess = 0.5f;
    def.MaxDistInRegion = -1;
    def.MaxDistInArea = 25;
    auto& team = def.Teams.emplace_back();
    team.MinUnits = 1;
    team.OngoingStrengthAdvantage = 0.5f;
    const auto require = [&](const char* tag, int minimum, int maximum) {
        auto& row = team.Requirements.emplace_back();
        row.UnitTagHash = int(MakeHash(tag));
        row.MinUnits = minimum;
        row.MaxUnits = maximum;
    };
    require("UNITAI_COMBAT", 1, 10);
    require("UNITTYPE_MELEE", 1, -1);
    require("UNITTYPE_RANGED", 0, 3);
    require("UNITTYPE_CIVILIAN_LEADER", -1, 1);
    require("UNITTYPE_CIVILIAN", -1, 0);
    require("UNITTYPE_NAVAL", -1, 0);
    require("UNITTYPE_AIR", -1, 0);
    return def;
}

void campOrders(Test::DefinitionContext& definitions, bool disperse, bool active = true,
                const GameCore::AI::Operation::OperationDef* recruit = nullptr) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.game.allocation = {0};
    f.processor.players[0].valid = f.processor.players[0].alive = true;
    auto& slot = f.config.slots[0];
    slot.status = 1;
    slot.level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    AI::Control::Manager control;
    control.initialized = true;
    player.ai_control = &control;
    player.military_ai = &military;
    BT::Manager manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    player.behavior_trees = &manager;

    auto actor = f.add(0);
    auto& unit = actor.unit;
    const auto origin = unit.GetLocation();
    const auto* site = disperse ? f.p : f.map.GetPlot(origin.x + 2, origin.y);
    const auto target = site->location;
    GameCore::Rules::Players::Shared::Instance rules{f.map, actor.operations.formation->formation, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto camp = std::make_unique<GameCore::Definition::TargetType>();
    camp->SetTargetType("TARGET_BARBARIAN_CAMP");
    camp->SetCollectionIndex(0);
    types.push_back(std::move(camp));
    targets.targetTypes = &types;
    player.external_targets = &targets;
    AI::InfluenceMap influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    player.influence_map = &influence;
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 2);
    if (!disperse) planner.AddReachablePosition({origin.x + 1, origin.y}, origin, 1, Q8{1}, false);
    unit.SetAiPlanner(&planner);
    MovementOrders orders{f, actor, rules, influence};
    f.game.operations = &orders.registry;
    ImprovementEntry::Rules entry{f.builder, rules.relations, f};
    entry.stats[0] = &f.stats;
    f.grants.entry = &entry;
    f.defs.improvements = {{0x7000}, {0x7001}};
    f.builder.definitions.resize(2);
    auto& improvement = f.builder.definitions[1];
    improvement.camp = true;
    improvement.remove_on_entry = !disperse;
    improvement.dispersal_gold = 10;
    f.yields.plots.at(site->index).improvement = f.cities.plots.at(site->index).improvement = 1;
    GameCore::Barbarian::ClansManager clans;
    GameCore::Barbarian::Manager barbarians;
    if (disperse) barbarians.clans = &clans;
    ClanOperations clanRules{barbarians, f.builder};
    ClanDispersal action{clanRules, entry};
    f.commands.clans = &action;
    f.commands.RegisterDisperseClan();
    manager.barbarians = &barbarians;

    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    auto& terrain = map.GetTerrainBuilder();
    NpcUnit controlled{.record = &unit};
    control.units.push_back(&controlled);
    BT::BehaviorTree* tree;
    AI::GrandStrategic strategy;
    AI::Tactical tactical;
    Initialization::UnitManager unitManager{f.player, f.training, f.pool};
    DistrictConstruction::World sites{f.world, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, rules};
    GameCore::Game::GlobalParameters parameters;
    f.processor.players[0].active = active;
    auto* previousMap = definitions.game.map_instance;
    if (recruit) {
        f.cities.BindPlotYields(f.yields);
        f.game.player_to_index[0] = 0;
        definitions.game.map_instance = f.game.map_instance = &map;
        f.game.visibility = &sight;
        sight.Initialize(16, 12, true, false);
        sight.InitializePlayer(0);
        sight.EditVisibility(0).SetGroupRevealed(Visibility::combined, site->index, true);
        f.builder.areas[4].counts = {0, 1};
        for (auto at : {f.city.GetLocation(), origin, target})
            f.builder.tiles.at(f.map.GetPlotIndex(at)).area = 4;
        f.stats.player = &f.player;
        f.player.statistics = &f.stats;
        f.player.max_melee = unit.health.GetCombat(false);
        f.player.unit_manager = &unitManager;
        player.grand_strategic_ai = &strategy;
        strategy.GetUnitProduction().Initialize(&player);
        player.m_pkTacticalAI = &tactical;
        tactical.bindTurn(player, {unit.GetID()});
        military.bind(player);
        auto& knowledge = targets.EditKnowledgeBase();
        knowledge.parameters = &parameters;
        knowledge.m_playerArmies[0].m_armySize.resize(f.grants.types.size());
        targets.UpdateKnowledgeBase(recruit->Priority, player, sites, strength);
        knowledge.UpdateUnit(GameCore::PlayerTypes{0}, GameCore::UnitTypes{0}, origin, 0,
                             GameCore::MilitaryFormationTypes{0}, unit.GetID());
        auto& candidate = military.addEvaluator(*recruit);
        candidate.Execute(0);
        check(candidate.IsValid() && candidate.GetTarget() == target && candidate.GetRally() == f.city.GetLocation() &&
              candidate.Value().AsInt() == 50, "the city and revealed camp supply the rally and target");
        AI::MilitaryTest::Update(military);
        auto* op = military.EditOperation(0x10000);
        check(op && op->IsActive() && !op->IsReady() && op->teams().size() == 1 &&
              !op->teams()[0].size() && unit.GetAiController() == UINT32_MAX, "free warrior before recruitment");
        const auto treeId = op->GetTreeManagerId();
        const auto priority = recruit->Priority;
        manager.DoTurnActivate(priority, true);
        check(manager.DoTurn(priority), "camp tree finished its decision pass");
        tree = manager.FindById(treeId);
        check(tree && tree->GetOperation() == op && tree->GetActionState() == BT_RUNNING &&
              tree->GetPresentValue().AsInt() == 50 && tree->actions()[5] == BT_SUCCESS &&
              tree->actions()[8] == BT_SUCCESS && tree->actions()[11] == BT_SUCCESS &&
              tree->actions()[12] == BT_READY && tree->actions()[17] == BT_SUCCESS &&
              tree->actions()[21] == BT_RUNNING, "recruit, skip rally movement and run the SQL attack");
        const auto& team = op->teams()[0];
        check(team.m_teamMembers == GameCore::IdList{unit.GetID()} && team.GetNewUnits() == team.m_teamMembers &&
              team.m_perRequirement[0] == 1 && team.m_perRequirement[1] == 1 && op->IsReady() &&
              op->GetCombatStrength() == 20 && controlled.controller == tree->GetControlId() &&
              unit.GetAiController() == controlled.controller, "one warrior fills both roles under the tree controller");
    } else {
        targets.EditKnowledgeBase().m_barbarians.emplace_back(GameCore::Map::Plot::Instance{terrain, *site});
        tree = manager.CreateBehaviorTree("Simple Operation Attack", "Attack Barb Camp", nullptr, nullptr);
        check(tree && tree->nodeCount() == 22 && tree->definitions()[21].NodeType == BT::NODE_TYPE::NT_OPERATION_ATTACK,
              "SQL camp attack leaf");
        auto& op = military.install(0x10003, player);
        op.editTarget().TargetType = AI::AiTargetType{0};
        op.editTarget().Location = target;
        auto& team = op.editTeams().emplace_back();
        team.m_teamMembers = {UINT32_MAX, unit.GetID()};
        tree->AssignOperation(&op);
        tree->AddToAiControl(player, AI::Control::ControlPriority{3});
        controlled.controller = tree->GetControlId();
        auto& node = tree->editDefinitions()[21];
        auto execute = [&] { BT::OperationAttackTarget::Execute(node.Data, *tree, manager, player); };
        team.SetTargetPoint(PlotCoord::Default());
        execute();
        team.SetTargetPoint(target);
        slot.status = 3;
        execute();
        slot.status = 1;
        slot.level = Initialization::major;
        execute();
        slot.level = Religion::minor_level;
        check(!unit.HasProcessedTurn() && unit.GetLocation() == origin && !f.stats.GetBarbarianCampsCleared(),
              "invalid team target, human and external major leave camp untouched");

        tree->editActions()[21] = tree->UpdateNode(21, player, node, tree->editDecisions()[21]);
        check(tree->actions()[21] == BT_RUNNING, "known camp and controlled unit run the attack");
        tree->DoGameCoreActions(tree->GetRequestPriority());
    }
    check(unit.GetLocation() == target && actor.operations.formation->formation.location == target &&
          f.grants.occupants.GetUnitCount(target, 0) == 1 && unit.HasProcessedTurn() &&
          !actor.operations.unit.CanMove() && unit.operations.queue.empty(), "live camp order and movement exhaustion");
    const auto moveCount = std::ranges::count_if(f.events, [&](const auto& e) {
        return e.first == unit.GetID() && e.second.type == ops::EventType::inserted &&
               e.second.first == actor.operations.context.move_to_id;
    });
    check(moveCount == (disperse ? !active : 2),
          "approach then enter, or finish after the rejected clan command with a same-plot move");
    check(f.yields.plots.at(site->index).improvement == (active ? -1 : 1) &&
          f.stats.GetBarbarianCampsCleared() == int(active) &&
          f.player.treasury.GetGoldBalance() == (disperse ? 0 : 10 * 256) &&
          !f.gameplay.calls && f.gameplay.seed == 123, "entry pays gold, clan command disperses without gold or RNG");
    if (recruit) check(f.builder.areas.at(4).counts.at(1) == 0, "entry removes the only camp in the area");
    if (!disperse) check(!f.grants.occupants.GetUnitCount(origin, 0), "entry vacates the origin");
    roster.manager.SetProcessedTurn(unit.GetID(), false);
    BT::OperationAttackTarget::Execute(tree->editDefinitions()[21].Data, *tree, manager, player);
    check(!unit.HasProcessedTurn() && !f.gameplay.calls, "exhausted units skipped on every pass");
    manager.DestroyTree(tree->GetTreeId(), recruit ? tree->operationId() : UINT32_MAX);
    military.Uninitialize();
    manager.Uninitialize();
    unit.SetAiPlanner(nullptr);
    definitions.game.map_instance = previousMap;
}

void retaliationOrders(Test::DefinitionContext& definitions) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.game.allocation = {0, 1};
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Initialization::free_cities;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0}, attacker{transfers, 1};
    CityTransfer::Roster roster{owner}, enemy{attacker};
    for (int id : f.game.allocation) {
        f.game.player_to_index[id] = id;
        f.processor.players[id].valid = f.processor.players[id].alive = true;
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
    }
    auto& player = f.game.players[0];
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    AI::GrandStrategic strategy;
    AI::Tactical tactical;
    AI::Control::Manager control;
    control.initialized = true;
    player.ai_control = &control;
    player.military_ai = &military;
    player.grand_strategic_ai = &strategy;
    player.m_pkTacticalAI = &tactical;
    BT::Manager manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    player.behavior_trees = &manager;

    auto actor = f.add(0);
    auto partner = f.add(0, 4);
    partner.operations.unit.remaining_q8 = partner.operations.formation->formation.remaining_q8 = 0;
    auto& unit = actor.unit;
    const auto origin = unit.GetLocation();
    const PlotCoord rally{origin.x + 2, origin.y}, target{origin.x + 6, origin.y};
    f.city.identity.location = rally;
    f.yields.cities.front().center = f.map.GetPlotIndex(rally);
    auto& cities = f.cities.players.at(1).cities;
    cities.try_emplace(8, WorkerCityID{1, 8}, enemy.grants.religion).first->second.identity.location = origin;
    cities.try_emplace(0x10002, WorkerCityID{1, 0x10002}, enemy.grants.religion).first->second.identity.location = target;
    f.yields.plots.at(f.map.GetPlotIndex(target)).owner = 1;
    f.yields.plots.at(f.map.GetPlotIndex(target)).city_id = 0x10002;
    f.cities.BindPlotYields(f.yields);
    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    definitions.game.map_instance = f.game.map_instance = &map;
    f.game.visibility = &sight;
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    GameCore::Rules::Players::Shared::Instance rules{f.map, actor.operations.formation->formation, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    AI::InfluenceMap influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    player.influence_map = &influence;
    MovementOrders orders{f, actor, rules, influence};
    f.game.operations = &orders.registry;
    Initialization::UnitManager unitManager{f.player, f.training, f.pool};
    f.player.unit_manager = &unitManager;
    f.stats.player = &f.player;
    f.player.statistics = &f.stats;
    f.player.max_melee = unit.health.GetCombat(false);
    strategy.GetUnitProduction().Initialize(&player);
    tactical.bindTurn(player, {unit.GetID(), partner.unit.GetID()});
    NpcUnit first{.record = &unit}, second{.record = &partner.unit};
    control.units = {&first, &second};
    AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto district = std::make_unique<GameCore::Definition::TargetType>();
    district->SetTargetType("TARGET_ENEMY_COMBAT_DISTRICT");
    district->SetCollectionIndex(0);
    types.push_back(std::move(district));
    targets.targetTypes = &types;
    player.external_targets = &targets;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 2);
    planner.AddReachablePosition(rally, origin, 1, {}, false);
    unit.SetAiPlanner(&planner);
    DistrictConstruction::World sites{f.world, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, rules};
    targets.UpdateKnowledgeBase(AI::Control::ControlPriority{4}, player, sites, strength);
    auto& known = targets.EditKnowledgeBase().m_knownCities.emplace_back();
    known.m_id = GameCore::Player::CityID{GameCore::PlayerTypes{1}, 0x10002};
    known.m_location = target;

    AI::Operation::OperationDef raid{"Free Cities Raid", int(MakeHash("Free Cities Raid")),
        AI::AiTargetType{0}, "Free Cities Assault"};
    raid.EnemyType = "WAR";
    raid.OpType = 1;
    raid.MaxDistInArea = raid.MaxDistInRegion = raid.MaxTargetStrength = raid.MaxTargetDefense = -1;
    auto& force = raid.Teams.emplace_back();
    force.MinUnits = 1;
    force.StrengthAdvantage = -40;
    auto& combat = force.Requirements.emplace_back();
    combat.UnitTagHash = int(MakeHash("UNITAI_COMBAT"));
    combat.MinUnits = 2;
    combat.MaxUnits = 6;
    military.bind(player);
    military.addEvaluator(raid, GameCore::PlayerTypes{1});
    military.GetAllowedOperationTypes()[1] = 10;
    const std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{0, f.yields, units};
    npc.live = &player;
    NpcGame services;
    services.occupants = &f.grants.occupants;
    auto& signals = f.game.GetSignals();
    check(signals.combat_occurred.Empty(), "no initial combat observers");
    unsigned treeId;
    {
        GameCore::FreeCities::Manager free;
        free.Initialize(services);
        free.InitializePlayer(npc, f.config.slots[0], [](int) {});
        free.OnCityTransferred({.owner = 1, .location = rally}, 0);
        Test::DistrictEffects effects;
        RangedOperations::Site site{0};
        int hp = 0, walls = 0;
        TurnDistrict damage{9, hp, walls};
        RangedOperations::District district{site, damage, effects};
        district.location = origin;
        GameCore::Combat::Results result;
        result.attack.SetID({PlayerTypes(1), 100, ComponentID::UNIT});
        result.SetDistrict(RangedOperations::Slot::defender, &district);
        signals.combat_occurred.Emit(result);
        treeId = free.cities.front().retaliation_tree;
    }
    check(signals.combat_occurred.Empty() && signals.improvement_pillaged.Empty() &&
          signals.building_pillage_changed.Empty() && signals.district_pillaged.Empty(),
          "manager destruction releases the live retaliation subscriptions");
    auto* tree = manager.FindById(treeId);
    check(tree && tree->GetOperation() && tree->GetOperation()->GetTargetPoint() == target &&
          tree->GetOperation()->rallyPoint() == rally && tree->ownerName() == "Free City 0" &&
          tree->nodeCount() == 16, "retaliation targets the first recycled city slot and rallies at home");
    manager.DoTurnActivate(raid.Priority, true);
    check(manager.DoTurn(raid.Priority), "Free Cities complete the decision pass");
    tree = manager.FindById(treeId);
    check(tree && tree->actions()[1] == BT_SUCCESS && tree->actions()[4] == BT_FAILURE &&
          tree->actions()[7] == BT_SUCCESS && tree->actions()[8] == BT_RUNNING &&
          tree->actions()[9] == BT_READY && tree->GetActionState() == BT_RUNNING,
          "the SQL assault recruits, skips the threat response and approaches the target");
    check(tree->GetOperation()->IsReady() && tree->GetOperation()->teams()[0].size() == 2 &&
          unit.GetAiController() == tree->GetControlId() && first.controller == tree->GetControlId(),
          "both warriors fill the stock combat requirement");
    check(std::ranges::count_if(f.events, [&](const auto& event) {
        return event.first == unit.GetID() && event.second.type == ops::EventType::inserted &&
               event.second.first == actor.operations.context.move_to_id;
    }) == 1, "the assault issues one MoveTo order");
    check(unit.GetLocation() == rally && unit.HasProcessedTurn() && !actor.operations.unit.CanMove() &&
          actor.operations.formation->formation.location == rally && unit.operations.queue.empty() &&
          !f.grants.occupants.GetUnitCount(origin, 0) && f.grants.occupants.GetUnitCount(rally, 0) == 1 &&
          !f.gameplay.calls && f.gameplay.seed == 123, "the live raid advances to the rally without gameplay RNG");
    unit.SetAiPlanner(nullptr);
    const auto raidController = tree->GetControlId();
    manager.DestroyTree(treeId, tree->operationId());
    check(!control.Find(raidController) && unit.GetAiController() == UINT32_MAX &&
          partner.unit.GetAiController() == UINT32_MAX && first.controller == UINT32_MAX &&
          second.controller == UINT32_MAX && !f.gameplay.calls, "raid teardown releases both warriors and views");
    military.Uninitialize();
    manager.Uninitialize();
    definitions.game.map_instance = nullptr;
}

void protectUnitNode() {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::ProtectUnitData) == 0x28 &&
                  offsetof(BT::ProtectUnitData, DamagePercentage) == 0x10 &&
                  offsetof(BT::ProtectUnitData, NumUnitsToProtect) == 0x20);

    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    GameCore::AI::InfluenceMap influence;
    player.influence_map = &influence;
    auto& cells = influence.bindMap(f.map);
    cells.resize(f.map.GetPlotCount());
    BT::Manager manager;
    manager.Initialize(&player);
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.editControlId() = 17;
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_PROTECT_UNIT, {BT::ProtectUnitData{}}};
    auto& data = node.Data.get<BT::ProtectUnitData>();
    auto update = [&] { return BT::ProtectUnitNode::Update(node.Data, player, tree); };
    auto execute = [&] { BT::ProtectUnitNode::Execute(node.Data, tree, manager, player); };
    data.NumUnitsToProtect = 7;
    check(update() == BT_FAILURE && !data.NumUnitsToProtect, "empty protection group resets count");

    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    NpcUnit view{tree.GetControlId()};
    view.record = &unit;
    unit.SetAiController(view.controller);
    control.units.push_back(&view);
    auto& danger = cells.at(f.p->index);
    danger = -1;
    check(update() == BT_SUCCESS && !data.NumUnitsToProtect, "negative influence needs no protection");
    danger = 4;
    check(update() == BT_RUNNING && data.NumUnitsToProtect == 1, "missing threshold includes undamaged units");
    auto& board = manager.EditBlackboard();
    auto* thresholds = board.GetList<Q8>(FIXED_POINT_DATA);
    data.DamagePercentage.Initialize(thresholds, int(FIXED_POINT_DATA), thresholds->emplace(Q8::FromRaw(129)));
    unit.health.damage = 50;
    check(update() == BT_SUCCESS, "fractional damage threshold is not truncated");
    thresholds->at(data.DamagePercentage.Index()).raw = 128;
    check(update() == BT_RUNNING, "damage threshold includes exact equality");
    auto* lists = board.GetList<BT::PriorityList<unsigned>>(ID_LIST);
    data.UnitList.Initialize(lists, int(ID_LIST), lists->emplace(BT::PriorityList<unsigned>{}));
    auto& list = lists->at(data.UnitList.Index());
    check(update() == BT_FAILURE && !data.NumUnitsToProtect, "bound empty list suppresses controller fallback");
    list.emplace_back(id, 0, BT::BEHAVIOR_TREE_PRIORITY::BTP_LOW_PRIORITY);
    list.emplace_back(id, 1, BT::BEHAVIOR_TREE_PRIORITY::BTP_HIGH_PRIORITY);
    check(update() == BT_RUNNING && data.NumUnitsToProtect == 2, "priority entries counted in order without deduplication");
    list.pop_back();
    unit.operations.location = PlotCoord::Default();
    execute();
    check(update() == BT_SUCCESS && !data.NumUnitsToProtect, "missing plot skips protection");
    unit.operations.location = origin;
    check(update() == BT_RUNNING, "restored danger");
    f.config.slots[0].status = 1;
    execute();
    check(!unit.HasProcessedTurn(), "no planner leaves the unit alone");

    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    std::vector<GameCore::Map::Plot::Instance> views;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    views.reserve(plots.size());
    for (unsigned i = 0; i < plots.size(); ++i) {
        views.emplace_back(terrain, *f.map.GetPlot(i));
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::Game::Fallout::Manager fallout{f.map};
    fallout.plots.resize(plots.size());
    influence.bindMovement(views, fallout);
    GameCore::AI::Targets targets;
    GameCore::AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 1);
    unit.SetAiPlanner(&planner);
    const auto* near = f.neighbor(0);
    const auto* far = f.map.GetPlotFromDelta(origin, 2, 0);
    auto safest = [&](int minimum = 0, const GameCore::AI::InfluenceMap::LocationVector* excluded = nullptr) {
        return influence.GetSafestMovePlotFor(&unit, Q8::FromRaw(group.GetMovesRemaining()), excluded, false,
                                             PlotCoord::Default(), minimum);
    };
    planner.AddReachablePosition(near->location, origin, 1, Q8{1}, false);
    planner.AddReachablePosition(far->location, near->location, 1, {}, false);
    check(safest() == &views[far->index] && safest(1) == &views[near->index] && !safest(2),
          "safe plots prefer less remaining movement after the whole move minimum");
    GameCore::AI::InfluenceMap::LocationVector excluded;
    excluded.push_back(far->location);
    check(safest(0, &excluded) == &views[near->index], "excluded safe plot");
    cells[near->index] = cells[far->index] = 3;
    check(safest() == &views[far->index], "equal foreign danger prefers farther plot");
    cells[far->index] = 5;
    check(safest() == &views[near->index] &&
          influence.GetSafestMovePlotFor(&unit, {}, nullptr, false, far->location, 0) == &views[far->index],
          "combat unit accepts higher danger toward a valid goal");
    f.yields.plots[far->index].owner = 0;
    check(safest() == &views[far->index], "owned plot preferred when both positions are dangerous");
    f.yields.plots[far->index].owner = -1;
    cells[far->index] = 3;
    unit.health.combat = 0;
    f.yields.plots[far->index].terrain = 15;
    check(safest() == &views[near->index], "lone civilian avoids dangerous water after land");
    f.yields.plots[far->index].terrain = -1;
    unit.health.combat = f.grants.types[0].combat;
    auto& religious = influence.religiousCells();
    check(!influence.GetReligiousInfluence(0), "empty religious map");
    religious.resize(plots.size());
    religious[near->index] = -4;
    check(influence.GetReligiousInfluence(near->index) == -4 && !influence.GetReligiousInfluence(-1) &&
          !influence.GetReligiousInfluence(plots.size()) && safest() == &views[far->index],
          "religious influence is signed, bounded and ignored without charges");
    unit.religion.ChangeSpreadCharges(1, f);
    check(safest() == &views[near->index], "religious influence can make the nearer plot safe");
    unit.religion.ChangeSpreadCharges(-1, f);
    fallout.plots[far->index].turns = 1;
    cells[near->index] = 0;
    cells[far->index] = -1;
    check(safest() == &views[near->index], "fallout vetoes the preferred safe plot");

    MovementOrders orders{f, a, rules, influence};
    f.config.slots[0].status = 3;
    execute();
    f.config.slots[0].status = 1;
    danger = 0;
    execute();
    danger = 4;
    unit.health.damage = 49;
    execute();
    unit.health.damage = 50;
    data.NumUnitsToProtect = 0;
    execute();
    check(!unit.HasProcessedTurn() && unit.GetLocation() == origin, "human, current influence, damage and count gates");
    tree.editActions()[0] = tree.UpdateNode(0, player, node, tree.editDecisions()[0]);
    check(tree.actions()[0] == BT_RUNNING && data.NumUnitsToProtect == 1, "protection leaf dispatch");
    tree.DoGameCoreActions(tree.GetRequestPriority());
    std::vector<int> inserted;
    for (const auto& [key, event] : f.events)
        if (key == id && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
    check(inserted == std::vector<int>{1, 2} && unit.HasProcessedTurn() && unit.GetLocation() == near->location &&
          group.location == near->location && a.operations.unit.GetMovesRemaining() == 0 &&
          f.grants.occupants.GetUnitCount(origin, 0) == 0 && f.grants.occupants.GetUnitCount(near->location, 0) == 1 &&
          !f.gameplay.calls, "protection moves, fortifies and finishes the live unit without RNG");
    unit.SetAiPlanner(nullptr);
    node.Data.UninitializeData(node.NodeType);
    check(lists->emplace(BT::PriorityList<unsigned>{}) == data.UnitList.Index() &&
          thresholds->emplace(Q8{}) == data.DamagePercentage.Index(),
          "protection releases both shared input slots");
}

void operationPillageCity(bool barbarian, bool raider = false) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::OperationPillageData) == 0x30 &&
                  offsetof(BT::OperationPillageData, PillageImprovements) == 0x10 &&
                  offsetof(BT::OperationPillageData, GoodyHuts) == 0x20);
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.processor.players[0].valid = true;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    player.military_ai = &military;
    AI::Control::Manager control;
    player.ai_control = &control;
    GameCore::Definition::TargetTypeCollection types;
    for (auto* name : {"TARGET_FRIENDLY_CITY", "TARGET_ENEMY_IMPROVEMENT", "TARGET_ENEMY_PASSIVE_DISTRICT",
                       "TARGET_GOODY_HUT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    targets.targetTypes = &types;
    player.external_targets = &targets;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_PILLAGE, {BT::OperationPillageData{}}};
    auto& fields = node.Data.get<BT::OperationPillageData>();
    auto update = [&] { return BT::OperationPillageCityNode::Update(node.Data, player, tree); };
    auto execute = [&] { BT::OperationPillageCityNode::Execute(node.Data, tree, manager, player); };
    auto& slot = f.config.slots[0];
    slot.status = 1;
    slot.level = barbarian ? Initialization::barbarian : Religion::minor_level;
    check(update() == BT_FAILURE, "missing pillage operation");
    auto& op = military.install(0x10003, player);
    tree.AssignOperation(&op);
    op.editTarget().TargetType = AI::AiTargetType{2};
    check(update() == BT_SUCCESS, "finished operation succeeds without controlled units");
    auto* flags = manager.EditBlackboard().GetList<bool>(BOOL_DATA);
    for (auto* field : {&fields.PillageDistricts, &fields.PillageImprovements, &fields.GoodyHuts})
        field->Initialize(flags, int(BOOL_DATA), flags->emplace(false));
    check(update() == BT_ERROR, "all disabled precedes operation completion");
    for (auto* field : {&fields.PillageDistricts, &fields.PillageImprovements, &fields.GoodyHuts}) {
        flags->at(field->Index()) = true;
        check(update() == BT_SUCCESS, "any enabled pillage category permits completion");
        flags->at(field->Index()) = false;
    }
    flags->at(fields.PillageImprovements.Index()) = true;
    op.editTarget().TargetType = AI::AiTargetType{0};
    op.editTarget().Location = f.neighbor(0)->location;
    auto a = f.add(0);
    const auto id = a.unit.GetID();
    const auto origin = a.unit.GetLocation();
    op.editTeams().emplace_back().m_teamMembers = {UINT32_MAX, id ^ 0x10000u};
    check(update() == BT_FAILURE, "pillage team membership alone does not confer tree control");
    NpcUnit view{.controller = tree.GetControlId(), .record = &a.unit};
    control.units.push_back(&view);
    a.unit.operations.delayed_death = true;
    check(update() == BT_FAILURE, "dying controlled unit");
    a.unit.operations.delayed_death = false;
    tree.editActions()[0] = tree.UpdateNode(0, player, node, tree.editDecisions()[0]);
    check(tree.actions()[0] == BT_SUCCESS, "live pillage controller dispatch");

    UnitPillage::World pillage{f.builder, f};
    Score::Player score;
    f.stats.score = &score;
    pillage.players[0].stats = &f.stats;
    pillage.movement_cost = 1;
    f.defs.improvements = {{101}};
    f.builder.definitions.resize(1);
    f.plot.improvement = 0;
    f.plot.owner = -1;
    f.plot.city_id = UINT32_MAX;
    Movement::Relations relations;
    ImprovementEntry::Rules entry{f.builder, relations, f};
    CoastalRaid::Capture capture{f.lifetime, f, f};
    CoastalRaid::World raid{pillage, entry, capture};
    UnitOperations::Definitions rows{{{ops::move_to_hash}, {GameCore::Unit::Operations::Pillage::GetOperationHash()},
                                      {GameCore::Unit::Operations::CoastalRaid::GetOperationHash()}}};
    Components::Context parent;
    Components::Game components{parent, {}};
    auto operations = std::make_unique<UnitOperations::Registry>(rows);
    auto& registry = *operations;
    registry.Initialize();
    const UnitOperations::Worlds worlds{.pillage = &pillage, .coastal_raid = &raid};
    f.game.operations = &registry;
    f.game.operation_worlds = &worlds;
    f.game.InitializeComponents();
    check(dynamic_cast<const GameCore::Unit::Operations::XP2::Pillage*>(registry.GetHandler(1)) &&
          dynamic_cast<const GameCore::Unit::Operations::XP2::CoastalRaid*>(registry.GetHandler(2)),
          "component initialization registers both XP2 orders");
    if (barbarian) {
        f.game.operations = nullptr;
        components.unit_operations_index = components.GetComponentCount();
        components.AddComponent(std::move(operations), "UnitOperations");
        f.game.components = &components;
        check(!f.game.operations && UnitOperations::Registry::Get(components) == &registry,
              "barbarian pillage resolves the registered game component");
    }
    auto& context = f.contexts.at(id);
    registry.Bind(context);
    context.map = &f.map;
    context.player_human = context.unit_human = false;
    GameCore::Pathfinder::ResultNodeArray cache;
    a.operations.cache = &cache;
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.map.GetPlotXY(i);
    AI::Planning::Instance planner;
    planner.bindPlacement(a.unit, f.grants, rules, plots);
    planner.Initialize(&a.unit, targets, 2);
    GameCore::Pathfinder::TwoLayer finder{{16, 12, true, false}, {false, true}};
    ops::MoveServices moves{f.roster, f};
    moves.finder = &finder;
    moves.BindPlacement(rules);
    a.operations.moves = &moves;
    AI::AiTarget target;
    target.Location = origin;
    target.TargetType = AI::AiTargetType{1};
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    list.push_back(target);
    const auto reject = [&](const char* reason) {
        execute();
        check(!a.unit.HasProcessedTurn() && !f.plot.pillaged && !score.tiles_pillaged &&
              f.events.empty() && !f.gameplay.calls, reason);
    };
    reject("ordinary pillage requires planner reachability");
    planner.AddReachablePosition(origin, origin, 2, Q8::FromRaw(1), false);
    a.unit.SetAiPlanner(&planner);
    slot.level = Initialization::major;
    check(update() == BT_FAILURE, "major pillage decisions stay external");
    reject("major pillage orders stay external");
    slot.level = barbarian ? Initialization::barbarian : Religion::minor_level;
    slot.status = 3;
    reject("human pillage orders stay external");
    slot.status = 1;
    f.other(0).city_id = 7;
    reject("mismatched owning city");
    f.other(0).city_id = UINT32_MAX;
    f.plot.terrain = 1;
    reject("land actor cannot pillage water");
    f.plot.terrain = 0;
    f.plot.impassable = true;
    reject("XP2 pillage legality rejects impassable improvement");
    f.plot.impassable = false;
    f.grants.types[0].bombard = 1;
    reject("bombard actor");
    f.grants.types[0].bombard = 0;
    group.remaining_q8 = 255;
    reject("less than one whole formation move");
    group.remaining_q8 = 512;
    plots.at(f.p->index).impassable = true;
    reject("placement checked after cached reachability");
    plots.at(f.p->index).impassable = false;
    list.clear();
    target.TargetType = AI::AiTargetType{2};
    list.push_back(target);
    flags->at(fields.PillageDistricts.Index()) = true;
    // An improvement keeps the command legal while the district filters reject the target.
    PlotYield::DistrictState district{0};
    f.plot.district = &district;
    reject("unfinished passive district");
    district.complete = district.pillaged = true;
    reject("already pillaged passive district");
    district.pillaged = false;
    f.plot.wonder = 0;
    reject("completed wonder excluded from passive districts");
    f.plot.wonder = -1;
    f.plot.district = nullptr;
    list.clear();
    target.TargetType = AI::AiTargetType{1};
    list.push_back(target);
    if (raider) {
        a.operations.unit.domain = 0;
        f.plot.terrain = 1;
        plots.at(f.p->index).water = true;
        a.unit.health.raid.SetConductRaid(true);
        reject("a raider needs an adjacent approach for ordinary pillage targets");
        flags->at(fields.GoodyHuts.Index()) = true;
        list.clear();
        target.TargetType = AI::AiTargetType{3};
        list.push_back(target);
        execute();
    } else if (barbarian) {
        list.clear();
        target.TargetType = AI::AiTargetType{3};
        list.push_back(target);
        reject("disabled hut");
        flags->at(fields.GoodyHuts.Index()) = true;
        a.unit.SetAiPlanner(nullptr);
        group.remaining_q8 = 255;
        list.clear();
        target.Location = f.neighbor(0)->location;
        list.push_back(target);
        reject("even a hut requires the actor on the target tile");
        list.clear();
        target.Location = origin;
        list.push_back(target);
        f.grants.types[1].combat = 10;
        auto second = f.add(1);
        auto& otherContext = f.contexts.at(second.unit.GetID());
        registry.Bind(otherContext);
        otherContext.map = &f.map;
        otherContext.player_human = otherContext.unit_human = false;
        GameCore::Pathfinder::ResultNodeArray otherCache;
        second.operations.cache = &otherCache;
        op.editTeams().emplace_back().m_teamMembers = {second.unit.GetID()};
        check(second.unit.GetLocation() == origin &&
              second.operations.CanStart(GameCore::Unit::Operations::Pillage::MakeRequest(otherContext)),
              "second team has a legal tied hut candidate");
        execute();
        check(!second.unit.HasProcessedTurn() && second.operations.unit.CanMove(),
              "equal distance keeps the first team member");
    } else {
        tree.DoGameCoreActions(tree.GetRequestPriority());
    }
    std::vector<int> inserted;
    for (const auto& [key, event] : f.events)
        if (key == id && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
    if (raider) {
        check(inserted == std::vector<int>{0, 2} && !f.plot.pillaged && !score.tiles_pillaged &&
              a.unit.HasProcessedTurn() && !a.operations.unit.CanMove() && a.unit.GetLocation() == origin &&
              !f.gameplay.calls, "hut fallback sends a same-tile raid and finishes moves despite raid rejection");
    } else {
        check(inserted == std::vector<int>{0, 1} && f.plot.pillaged && score.tiles_pillaged == 1 &&
              a.unit.HasProcessedTurn() && !a.operations.unit.CanMove() && a.unit.GetLocation() == origin &&
              !f.gameplay.calls, "move then XP2 pillage and finish remaining moves without RNG");
    }
    a.unit.SetAiPlanner(nullptr);
    f.game.operations = nullptr;
    f.game.operation_worlds = nullptr;
    f.game.components = nullptr;
    const auto slots = flags->size();
    tree.Uninitialize();
    for (int i = 0; i != 3; ++i)
        check(std::size_t(flags->emplace(false)) < slots, "pillage releases each shared flag");
}

void operationProtectUnits(bool barbarian) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::OperationProtectUnitsData) == 0x28 &&
                  offsetof(BT::OperationProtectUnitsData, ProtectOutsideRange) == 0x10 &&
                  offsetof(BT::OperationProtectUnitsData, EndangeredUnits) == 0x20);
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.game.allocation = {0};
    f.processor.players[0].valid = true;
    f.grants.experience = f.military.experience;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    player.military_ai = &military;
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    auto& cells = influence.bindMap(f.map);
    cells.resize(f.map.GetPlotCount());
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_PROTECT, {BT::OperationProtectUnitsData{}}};
    auto& data = node.Data.get<BT::OperationProtectUnitsData>();
    auto update = [&] { return BT::OperationProtectUnits::Update(node.Data, player, tree); };
    auto execute = [&] { BT::OperationProtectUnits::Execute(node.Data, tree, manager, player); };
    data.EndangeredUnits = true;
    check(update() == BT_FAILURE && data.EndangeredUnits, "missing operation preserves protection flag");
    auto& op = military.install(0x10003, player);
    tree.AssignOperation(&op);
    auto& slot = f.config.slots[0];
    slot.status = 1;
    check(update() == BT_FAILURE, "major protection remains external");
    slot.level = barbarian ? Initialization::barbarian : Religion::minor_level;
    check(update() == BT_SUCCESS && !data.EndangeredUnits, "empty operation resets protection flag");
    op.m_syncArchive.variables[2].dirty = false;
    execute();
    check(!op.m_syncArchive.variables[2].dirty, "clear flag avoids editing teams");
    data.EndangeredUnits = true;
    execute();
    check(op.m_syncArchive.variables[2].dirty, "an endangered pass edits even an empty team list");

    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    const auto destination = f.neighbor(0)->location;
    op.editTarget().Location = destination;
    auto& team = op.editTeams().emplace_back();
    team.m_teamMembers = {UINT32_MAX, id ^ 0x10000u};
    unit.health.damage = 32;
    check(update() == BT_SUCCESS && !data.EndangeredUnits, "below default threshold");
    unit.health.damage = 33;
    check(update() == BT_SUCCESS && data.EndangeredUnits, "recycled lookup at default threshold");
    unit.operations.delayed_death = true;
    check(update() == BT_SUCCESS && !data.EndangeredUnits, "delayed death excluded");
    unit.operations.delayed_death = false;
    auto* ints = manager.EditBlackboard().GetList<int>(INT_DATA);
    data.ProtectPercent.Initialize(ints, int(INT_DATA), ints->emplace(50));
    auto& danger = cells.at(f.p->index);
    danger = 4;
    f.grants.types[0].formation_class = 0xfeeb5b2f;
    check(update() == BT_SUCCESS && !data.EndangeredUnits, "naval formation member covers exposed land unit");
    f.grants.types[0].formation_class = 0x9ad485f8;
    check(update() == BT_SUCCESS && data.EndangeredUnits, "update checks influence even on dry land");
    execute();
    check(!unit.HasProcessedTurn(), "execution requires water or sufficient damage");
    unit.health.damage = 50;
    data.ProtectOutsideRange.Initialize(ints, int(INT_DATA), ints->emplace(2));
    if (barbarian) team.AddEndangeredUnit(id);
    execute();
    check(!unit.HasProcessedTurn(), "strictly inside protected range skips both passes");
    ints->at(data.ProtectOutsideRange.Index()) = 1;
    f.grants.types[0].bombard = 10;
    execute();
    check(!unit.HasProcessedTurn(), "bombard unit skips protection moves");
    f.grants.types[0].bombard = 0;

    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    std::vector<GameCore::Map::Plot::Instance> views;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    views.reserve(plots.size());
    for (unsigned i = 0; i < plots.size(); ++i) {
        views.emplace_back(terrain, *f.map.GetPlot(i));
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::Game::Fallout::Manager fallout{f.map};
    fallout.plots.resize(plots.size());
    influence.bindMovement(views, fallout);
    AI::Targets targets;
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 1);
    unit.SetAiPlanner(&planner);
    UnitPillage::World pillage{f.builder, f};
    Score::Player score;
    f.stats.score = &score;
    pillage.players[0].stats = &f.stats;
    pillage.movement_cost = 1;
    MovementOrders orders{f, a, rules, influence, barbarian ? &pillage : nullptr};
    if (barbarian) {
        a.operations.unit.domain = 0;
        unit.SetAiController(tree.operationId());
        NpcUnit controlled{.controller = tree.operationId(), .record = &unit};
        control.units.push_back(&controlled);
        team.m_endangeredMembers.clear();
        execute();
        check(unit.GetAiController() == UINT32_MAX && controlled.controller == UINT32_MAX &&
              team.m_teamMembers == GameCore::IdList{UINT32_MAX, id ^ 0x10000u} && !unit.HasProcessedTurn(),
              "ship release clears both controller views and leaves team pruning to UpdateUnits");
        control.units.clear();
        a.operations.unit.domain = 2;
        f.defs.improvements = {{101}};
        f.builder.definitions.resize(1);
        f.plot.improvement = 0;
        f.plot.owner = -1;
        f.plot.city_id = UINT32_MAX;
        pillage.improvements[0] = {0xd3765604, 0};
        check(a.operations.CanStart(GameCore::Unit::Operations::Pillage::MakeRequest(a.operations.context)),
              "improvement is legal before checking its reward");
        execute();
        check(!f.plot.pillaged && !score.tiles_pillaged && unit.health.damage == 50,
              "a legal improvement with zero plunder is left intact");
        pillage.improvements[0].amount = 10;
        execute();
        check(f.plot.pillaged && score.tiles_pillaged == 1 && unit.health.damage == 40 &&
              a.operations.unit.CanMove() && !unit.HasProcessedTurn() && !f.gameplay.calls,
              "positive plunder heals before the barbarian retreat gate");
        f.events.clear();
        f.cities.plots.at(f.p->index).water = true;
        check(update() == BT_SUCCESS && data.EndangeredUnits, "exposed land unit remains endangered after healing");
        execute();
        check(unit.HasProcessedTurn() && unit.GetLocation() == origin && a.operations.unit.CanMove(),
              "water exposure triggers a safety search below the healing threshold");
        roster.manager.SetProcessedTurn(id, false);
        f.cities.plots.at(f.p->index).water = false;
        team.AddEndangeredUnit(id);
        f.cities.plots.at(f.p->index).city = true;
        execute();
        check(!unit.HasProcessedTurn(), "barbarian skips city and has no final retreat");
        f.cities.plots.at(f.p->index).city = false;
        execute();
        check(unit.HasProcessedTurn() && a.operations.unit.CanMove() && unit.GetLocation() == origin,
              "endangered search marks processed even without a destination");
        roster.manager.SetProcessedTurn(id, false);
        danger = unit.health.damage = 0;
    }
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    slot.status = 3;
    execute();
    slot.status = 1;
    data.EndangeredUnits = false;
    execute();
    check(!unit.HasProcessedTurn() && unit.GetLocation() == origin, "human and cleared protection flag block orders");
    tree.editActions()[0] = tree.UpdateNode(0, player, node, tree.editDecisions()[0]);
    check(tree.actions()[0] == BT_SUCCESS && data.EndangeredUnits, "successful protection leaf dispatch");
    tree.DoGameCoreActions(tree.GetRequestPriority());
    std::vector<int> inserted;
    for (const auto& [key, event] : f.events)
        if (key == id && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
    check(inserted == (barbarian ? std::vector<int>{1} : std::vector<int>{1, 2}) &&
          unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.GetLocation() == destination &&
          group.location == destination && !f.grants.occupants.GetUnitCount(origin, 0) &&
          f.grants.occupants.GetUnitCount(destination, 0) == 1 && !f.gameplay.calls,
          "range equality allows live retreat, only city-state follows with fortify, no RNG");
    unit.SetAiPlanner(nullptr);
    const auto percentSlot = data.ProtectPercent.Index(), rangeSlot = data.ProtectOutsideRange.Index();
    tree.Uninitialize();
    const auto first = ints->emplace(0), second = ints->emplace(0);
    check(first != second && (first == percentSlot || second == percentSlot) &&
          (first == rangeSlot || second == rangeSlot),
          "both protection handles released");
}

void decodeUnits() {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    // Decoding a unit type also queries every owned city's production bid.
    GameCore::AI::CityManager citiesAI{roster};
    citiesAI.state(f.city.GetID()).unitValues().emplace_back(Q8::FromRaw(3 * 256));
    auto a = f.add(0), b = f.add(1);
    GameCore::Unit::Commands::Request join;
    GameCore::Unit::Commands::EnterFormation::MakeRequests(f.commands, 0, b.unit.id, join);
    f.commands.Start(a, join);
    auto joined = [&] { return a.operations.unit.formation == b.operations.unit.formation; };
    check(joined(), "setup paired actors");
    Simulation::NpcUnit view{42};
    view.record = &a.unit;
    control.units.push_back(&view);
    bt::BehaviorTree tree;
    tree.editControlId() = 18;
    bt::NodeData node{bt::DecodeTriggerData{}};
    auto update = [&] { return bt::DecodeTriggerNode::Update(node, BT_READY, false, player, tree); };
    tree.editTrigger().UnitList = {UINT32_MAX, a.unit.id};
    a.unit.SetAiController(42);
    a.unit.operations.delayed_death = true;
    check(update() == BT_FAILURE && joined() && a.unit.GetAiController() == 42, "missing and dying units ignored");
    a.unit.operations.delayed_death = false;
    f.processor.players[0].active = false;
    check(update() == BT_SUCCESS && joined() && a.unit.GetAiController() == 18 && view.controller == 18,
          "rejected exit still claims live unit");
    f.processor.players[0].active = true;
    tree.editControlId() = 19;
    bt::Blackboard board;
    auto* list = board.GetList<bt::PriorityList<GameCore::UnitTypes>>(bt::DataTypes::UNIT_LIST);
    auto& units = node.get<bt::DecodeTriggerData>().OutputUnits;
    units.Initialize(list, int(bt::DataTypes::UNIT_LIST), list->emplace({}));
    tree.editTrigger().Unit1 = GameCore::UnitTypes{0};
    check(update() == BT_SUCCESS && !joined() && a.unit.GetAiController() == 19 &&
          view.controller == 19 && !f.gameplay.calls, "successful exit updates roster and controller");
    check(units.Get()->size() == 1 && units.Get()->front().Priority == bt::BEHAVIOR_TREE_PRIORITY::BTP_LOW_PRIORITY,
          "owned unit type receives low priority");
    check(!roster.city_manager && tree.GetPresentValue().raw == 3 * 256,
          "unit bid comes from the live city before the roster binds its AI manager");
    tree.editTrigger().UnitList = {b.unit.id};
    check(update() == BT_SUCCESS && b.unit.GetAiController() == 19 && control.findUnit(b.unit.id) &&
          control.findUnit(b.unit.id)->controller == 19,
          "newly controlled singleton visible to subsequent decisions");
}

void revealTraderMap(Fixture& f, GameCore::Trade::Manager& routes) {
    f.game.allocation = {0, 1};
    f.config.slots[1].status = 1;
    f.config.slots[1].level = Initialization::major;
    f.game.players[1].id = 1;
    f.game.players[1].game = &f.game;
    f.game.player_to_index[1] = 1;
    auto& sight = *f.game.visibility;
    sight.InitializePlayer(1);
    f.defs.terrains[0].movement_cost = 1;
    for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
        if (f.yields.plots[i].terrain == -1) f.yields.plots[i].terrain = 0;
        sight.EditVisibility(1).SetGroupRevealed(Visibility::combined, i, true);
        routes.players[1].revealed.insert(i);
    }
}

void plunderTraderMoves(sqlite3* db, Fixture& f, Actor& a, PlotCoord destination, GameCore::AI::Targets& targets,
                        GameCore::AI::Planning::Instance& planner, GameCore::Rules::Players::Shared::Instance& rules) {
    namespace AI = GameCore::AI;
    using Priority = AI::Control::ControlPriority;
    auto& player = f.game.players[0];
    auto& control = player.GetAiControlManager();
    auto& unit = a.unit;
    const auto origin = unit.GetLocation();
    auto& moves = const_cast<GameCore::Definition::AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    check(!sqlite3_exec(db, R"(
        INSERT INTO AllowedMoves VALUES ('Move to Safety',1,1,1), ('End Turn',3,1,0), ('Plunder Trader',23,1,1);
    )", nullptr, nullptr, nullptr), "complete Default Barbarian HL move definitions");
    const auto add = [&](const char* name, int value, bool tactical) {
        auto move = std::make_unique<GameCore::Definition::AllowedMove>();
        move->SetCollectionIndex(moves.GetCount());
        move->SetDatabaseRowId(moves.GetCount() + 1);
        move->SetAllowedMoveType(name);
        move->SetIsIsHomeland(true);
        move->SetIsIsTactical(tactical);
        move->SetValue(value);
        moves.push_back(std::move(move));
    };
    add("Move to Safety", 1, true);
    add("End Turn", 3, false);
    add("Plunder Trader", 23, true);

    GameCore::Definition::TargetTypeCollection types;
    for (auto name : {"TARGET_CIVILIAN_UNIT", "TARGET_TRADER", "TARGET_LOW_PRIORITY_UNIT", "TARGET_MEDIUM_PRIORITY_UNIT",
                      "TARGET_HIGH_PRIORITY_UNIT", "TARGET_BARBARIAN_CAMP"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.GetCount());
        types.push_back(std::move(row));
    }
    targets.targetTypes = &types;
    GameCore::Game::GlobalParameters parameters;
    targets.EditKnowledgeBase().parameters = &parameters;
    rules.relations = {2, {0}, {-1}, {false}};
    targets.relations = &rules.relations;
    DistrictConstruction::World sites{f.world, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, rules};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, f.player.techs, f.player.treasury, f.culture, f.player.culture, influence, stock};
    GameCore::Trade::Manager routes{f.map};
    upkeep.trade.emplace(routes, 0);
    auto* previous = std::exchange(player.roster->manager.upkeep, &upkeep);
    GameCore::Congress::Manager congress;
    TradeOperations::World trade{routes, f.cities, congress, f.defs};
    UnitOperations::Definitions rows{{{TradeOperations::make_route, true}}};
    UnitOperations::Registry registry{rows};
    registry.Initialize();
    check(trade.Register(registry, f.commands), "bind plunder handler to the live route manager");
    routes.gold = f.defs.types.gold;
    routes.base_range = 8;
    routes.base_duration = 20;
    routes.players[0].war.insert(1);
    routes.players[0].roster = &f.player;
    auto& foreign = routes.players[1];
    foreign.roster = &f.grants.State(1);
    foreign.capacity = 2;
    revealTraderMap(f, routes);
    const Trade::CityID from{1, 3}, to{1, 4}, other{1, 5};
    for (const auto& [key, plot] : {std::pair{from, f.map.GetPlotIndex(destination)}, std::pair{to, f.neighbor(1)->index}, std::pair{other, f.neighbor(2)->index}}) {
        auto& roster = f.cities.players[key.owner].cities;
        auto& record = roster.try_emplace(key.id, key, f.grants.State(key.owner).religion).first->second;
        record.identity.location = f.map.GetPlotXY(plot);
        record.EditTrade().plot = plot;
    }
    f.processor.players[1].valid = true;
    f.grants.types[2].layer = 1;
    f.grants.types[2].trader = true;
    f.grants.unit_sight = nullptr;
    auto& first = *f.grants.InitUnit(1, 2, destination);
    auto& second = *f.grants.InitUnit(1, 2, destination);
    f.processor.turn = 1;
    targets.UpdateKnowledgeBase(Priority{4}, player, sites, strength);
    targets.CollectTargets();
    check(!targets.GetTargetList().size(), "idle traders are absent from the map targets");
    check(routes.StartRoute(first.trade, from, to, -1) && routes.StartRoute(second.trade, from, other, -1),
          "two active domestic routes in the trader layer");
    rules.relations.war_types[0] = -1;
    targets.CollectTargets();
    check(!targets.GetTargetList().size(), "peaceful routes are absent from the map targets");
    rules.relations.war_types[0] = 0;
    first.trade.IncrementPlunderImmunity(2);
    targets.CollectTargets();
    check(targets.GetTargetList().size() == 1 && targets.begin()->TargetId.GetID() == second.GetID(),
          "land immunity excludes the protected trader");
    first.trade.DecrementPlunderImmunity(2);
    targets.CollectTargets();
    check(targets.GetTargetList().size() == 2 && targets.begin()->TargetType == AI::AiTargetType{1},
          "both visible enemy traders selected");
    AI::Homeland focused;
    AI::InitializeIndices();
    focused.bindTurn(player, 27, std::array{-1, -1, -1, 0});
    planner.Reinitialize(targets, 1);
    check(focused.DoTurn(Priority{0}) && focused.remainingUnits() == GameCore::IdList{unit.GetID()} &&
          !unit.HasProcessedTurn() && unit.operations.queue.empty(), "unsearched target is not reachable");
    planner.Execute();
    check(planner.CanReach(destination, 1, true, 0, nullptr), "live search leaves movement to plunder");
    unit.SetAiPlanner(nullptr);
    check(focused.DoTurn(Priority{0}) && !unit.HasProcessedTurn() && unit.operations.queue.empty(),
          "missing planner skips pursuit");
    unit.SetAiPlanner(&planner);
    unit.operations.timer = 1;
    check(focused.DoTurn(Priority{0}) && unit.HasProcessedTurn() && focused.remainingUnits().empty() &&
          unit.GetLocation() == origin && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters->target == destination && !unit.operations.queue.front().flags &&
          routes.CountOutgoingRoutes(1) == 2 && !f.player.treasury.GetGoldBalance(),
          "busy mover completes its assignment before plunder admission on the empty origin");
    a.operations.Clear();
    focused.DoTurnEnd(Priority{0});
    player.roster->manager.SetProcessedTurn(unit.GetID(), false);

    AI::Homeland scheduled;
    check(scheduled.Initialize(&player), "initialize the stock barbarian controller");
    const auto& list = scheduled.priorities();
    check(list.end() - list.begin() == 4 && list.begin()[0].GetType() == AI::MoveType{3} &&
          list.begin()[1].GetType() == AI::MoveType{1} && list.begin()[2].GetType() == AI::MoveType{0} &&
          list.begin()[3].GetType() == AI::MoveType{2}, "favored item order puts plunder before safety, exploration and skip");
    f.events.clear();
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && scheduled.remainingUnits().empty() && unit.HasProcessedTurn() &&
          unit.GetAiController() == UINT32_MAX && unit.GetLocation() == destination && !a.operations.unit.CanMove() &&
          first.operations.IsDelayedDeath() && second.operations.IsDelayedDeath() &&
          !f.grants.occupants.GetUnitCount(destination, 1) && !routes.CountOutgoingRoutes(1) &&
          f.player.treasury.GetGoldBalance() == 100 * 256 && !f.gameplay.calls,
          "stock priority zero moves, plunders both routes, processes the scout and releases control without RNG");
    check(std::ranges::count_if(f.events, [](const auto& entry) { return entry.second.type == ops::EventType::inserted; }) == 1,
          "the second reachable target cannot reserve the same unit again");
    scheduled.Uninitialize();
    f.commands.Uninitialize();
    player.roster->manager.upkeep = previous;
    targets.targetTypes = nullptr;
    targets.EditKnowledgeBase().parameters = nullptr;
    targets.relations = nullptr;
}

void homelandTables(sqlite3* raw) {
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE Leaders(LeaderType, InheritFrom);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE Difficulties(DifficultyType);
        CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
        CREATE TABLE AiFavoredItems(ListType, Item, Favored DEFAULT 1, Value DEFAULT 0, StringVal, TooltipString);
        CREATE TABLE AllowedMoves(AllowedMoveType, Value, IsHomeland, IsTactical);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
    )", nullptr, nullptr, nullptr), "Homeland query tables");
}

void scheduledScout(Test::DefinitionContext& definitions, Fixture& f, Actor& a, PlotCoord destination,
                    GameCore::AI::Targets& targets, GameCore::AI::Planning::Instance& planner,
                    GameCore::Rules::Players::Shared::Instance& rules) {
    namespace AI = GameCore::AI;
    using GameCore::Context::Globals;
    using namespace GameCore::Definition;
    auto& player = f.game.players[0];
    auto& control = player.GetAiControlManager();
    auto& slot = f.config.slots[0];
    const auto id = a.unit.GetID();
    auto* view = control.findUnit(id);
    view->SetAIType(2);
    view->SetBarbarianTribeIndex(0);
    slot.level = Initialization::barbarian;
    player.ever_alive = false;
    check(AI::GlobalAi::HasAiPersonality(&player) &&
          AI::GlobalAi::GetLeaderType(&player) == GameCore::LeaderTypes{-1},
          "barbarian personality precedes participation and retries an empty catalog");

    // Start with one allowed move for the scout check, then join all four
    // Default Barbarian HL items from Base leaders.xml and tactics.xml.
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "scout database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto& connection = definitions.context.m_pGameplayDatabase;
    connection = std::make_unique<Database::SQLiteConnection>(raw);
    homelandTables(raw);
    check(!sqlite3_exec(raw, R"(
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_DEFAULT',NULL), ('LEADER_BARBARIAN',NULL);
        INSERT INTO LeaderTraits VALUES ('LEADER_BARBARIAN','TRAIT_LEADER_BARBARIAN');
        INSERT INTO AiLists VALUES ('Default Barbarian HL','TRAIT_LEADER_BARBARIAN','Homeland',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems(ListType,Item) VALUES
            ('Default Barbarian HL','Plunder Trader'), ('Default Barbarian HL','Move to Safety'),
            ('Default Barbarian HL','Explore Land'), ('Default Barbarian HL','End Turn');
        INSERT INTO AllowedMoves VALUES ('Explore Land',2,1,0);
    )", nullptr, nullptr, nullptr), "barbarian Homeland registrations");
    auto& leaders = const_cast<LeaderCollection&>(GameCore::Definitions::GetLeaderDefinitions());
    auto& moves = const_cast<AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    auto minor = std::make_unique<Leader>();
    minor->SetCollectionIndex(0);
    minor->SetIsIsBarbarianLeader(false);
    minor->SetLeaderType("LEADER_MINOR_CIV_DEFAULT");
    leaders.push_back(std::move(minor));
    auto leader = std::make_unique<Leader>();
    leader->SetCollectionIndex(1);
    leader->SetLeaderType("LEADER_BARBARIAN");
    leader->SetIsIsBarbarianLeader(true);
    leaders.push_back(std::move(leader));
    auto move = std::make_unique<AllowedMove>();
    move->SetCollectionIndex(0);
    move->SetDatabaseRowId(1);
    move->SetAllowedMoveType("Explore Land");
    move->SetIsIsHomeland(true);
    move->SetValue(2);
    moves.push_back(std::move(move));

    GameCore::Game::Instance game;
    auto* previousGame = std::exchange(Globals::ms_pkCurrentGame, &game);
    {
        AI::GlobalAi global;
        game.global_ai = &global;
        global.Initialize();
        check(AI::GlobalAi::GetLeaderType(&player) == GameCore::LeaderTypes{1}, "first barbarian leader");
        slot.level = Simulation::Religion::minor_level;
        slot.leader = leaders.At(0)->GetTypeHash();
        check(!AI::GlobalAi::HasAiPersonality(&player), "inactive minor has no personality");
        player.ever_alive = true;
        check(AI::GlobalAi::HasAiPersonality(&player) &&
              AI::GlobalAi::GetLeaderType(&player) == GameCore::LeaderTypes{0}, "participant uses configured leader");
        slot.level = Initialization::barbarian;

        AI::Homeland homeland;
        player.m_pkHomelandAI = &homeland;
        player.InitializeAiSystems();
        player.InitializeAiSystems();
        check(control.IsInitialized() && control.owner == &player && control.IsDoneTurn() &&
              control.m_syncArchive.GetID() == ComponentID{PlayerTypes(0), 0, ComponentID::AI_CONTROL_MANAGER}.GetBits() &&
              &player.GetHomelandAI() == &homeland && homeland.Initialize(&player) &&
              homeland.IsInitialized() && AI::HomelandExplorerTest::archive(homeland) ==
                  ComponentID{PlayerTypes(0), 0, ComponentID::AI_HOMELAND}.GetBits(), "idempotent Homeland archive");
        check(control.controllers.size() == 1 && control.controllers.at(0).run_priority == AI::Control::ControlPriority{0} &&
              !player.GetSignals().turn_activate.Empty() && !player.GetSignals().turn_end.Empty() &&
              player.GetSignals().do_turn.size() == 1 && control.update.size() == 1 && control.finish.size() == 1,
              "one default priority controller and three registered slots");
        const auto& list = homeland.priorities();
        check(list.end() - list.begin() == 1 && list.begin()->GetType() == AI::MoveType{0},
              "stock barbarian leader query enables the explorer");
        a.unit.operations.timer = 1;
        control.DoTurnActivate(true, f.gameplay);
        check(a.unit.operations.queue.empty(), "activation does not issue a move");
        control.DoTurn(true, f.gameplay);
        check(control.IsDoneTurn() && homeland.remainingUnits() == GameCore::IdList{id} &&
              a.unit.operations.queue.size() == 1 && a.unit.operations.queue.front().flags == 0x42 &&
              a.unit.operations.queue.front().parameters->target == destination &&
              a.unit.GetAiController() == UINT32_MAX && view->controller == UINT32_MAX && !f.gameplay.calls,
              "scheduled scout moves toward fog and priority completion releases both views");
        a.operations.Clear();
        auto poll = control.update.front();
        view->controller = control.controllers.at(0).GetID();
        a.unit.SetAiController(view->controller);
        homeland.Uninitialize();
        check(!homeland.IsInitialized() && AI::HomelandExplorerTest::archive(homeland) == UINT32_MAX &&
              !player.m_pkHomelandAI && player.GetSignals().turn_activate.Empty() &&
              player.GetSignals().do_turn.empty() && player.GetSignals().turn_end.Empty() &&
              control.controllers.empty() && control.update.empty() && control.finish.empty() && a.unit.GetAiController() == UINT32_MAX && view->controller == UINT32_MAX &&
              poll(0) && a.unit.operations.queue.empty(), "unbind releases held units and invalidates copied slots");
        player.ever_alive = false;
        {
            AI::Control::Manager early;
            player.ai_control = &early;
            check(homeland.Initialize(&player) && early.controllers.empty() && early.update.size() == 1 &&
                  AI::HomelandExplorerTest::archive(homeland) == UINT32_MAX,
                  "inactive control still receives a subscription without a controller");
        }
        player.ai_control = &control;
        homeland.Uninitialize();
        player.ever_alive = true;
        plunderTraderMoves(raw, f, a, destination, targets, planner, rules);
        global.Uninitialize();
    }
    Globals::ms_pkCurrentGame = previousGame;
    moves.clear();
    leaders.clear();
    connection.release()->Destroy();
}

void planningTurns() {
    struct PlanningContext {
        GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
        std::unique_ptr<Test::DefinitionContext> live;
        explicit PlanningContext(Initialization::Initializer& game)
            : live(std::make_unique<Test::DefinitionContext>(game)) {}
        ~PlanningContext() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
    };
    namespace AI = GameCore::AI;
    Fixture f;
    f.game.grants = &f.grants;
    f.processor.players[0].valid = true;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Initialization::barbarian;
    f.game.allocation = {0};
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    control.owner = &player;
    control.players = f.game.player_view.storage;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    sight.RevealAllPlots(0);
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    auto a = f.add(0), b = f.add(0, 1);
    using Rules = GameCore::Rules::Players::Shared::Instance;
    Rules first{f.map, a.operations.formation->formation, f.roster.units, 0, 0};
    Rules second{f.map, b.operations.formation->formation, f.roster.units, 0, 0};
    AI::Planning::Manager planning;
    planning.bindUnit = [&](auto& planner, auto& unit) {
        auto& rules = &unit == &a.unit ? first : second;
        rules.players[0].player = &f.roster;
        rules.players[0].valid = rules.players[0].alive = true;
        rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
        planner.bindPlacement(unit, f.grants, rules, plots);
        planner.bindSearch(pool, sight.GetVisibility(0), {1, 2, 1, 2});
    };
    check(!planning.IsInitialized() && planning.Initialize(&player) && planning.Initialize(&player) &&
          &player.EditUnitPlanning() == &planning, "planning initialized once");
    planning.DoTurnActivate(AI::Control::ControlPriority{4}, true);
    check(!a.unit.GetAiPlanner() && !b.unit.GetAiPlanner(), "priority four leaves planning idle");
    std::vector<bool> locks;
    auto token = f.game.GetSignals().state_locked.Subscribe([&](bool locked) { locks.push_back(locked); });
    auto& ai = GameCore::Context::Globals::GetGame()->GetGlobalAi();
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    planning.DoTurnActivate(AI::Control::ControlPriority{3}, false);
    auto* left = a.unit.GetAiPlanner();
    auto* right = b.unit.GetAiPlanner();
    check(left && right && left != right && left->GetUnit() == &a.unit && right->GetUnit() == &b.unit &&
          left->size() && right->size() && std::any_of(left->begin(), left->end(),
              [](const auto& move) { return move.NumTurns == 2; }) && !f.game.game_state_locks,
          "second activation plans two turns for both formations and releases the lock");
    {
        PlanningContext context{f.game};
        std::stringstream archive;
        Serialization::OStream out{archive, f.defs, {}};
        out << planning << *left;
        const auto bytes = archive.str();
        check(bytes.size() == 29 && bytes[0] == 1 && bytes[8] == 2 && bytes[20] == 2,
              "manager omits transient caches and each unit planner carries its own version");
        archive.seekg(8);
        AI::Planning::Instance restored;
        Serialization::IStream in{archive, f.defs, {}};
        in >> restored;
        check(archive.peek() == EOF && restored.GetUnit() == &a.unit && !restored.size() &&
              restored.HasPotentialKill() == left->HasPotentialKill() && a.unit.GetAiPlanner() == left,
              "standalone planner resolves a live unit without replacing its active search");
        std::ostringstream rewritten;
        Serialization::OStream output{rewritten, f.defs, {}};
        output << restored;
        check(rewritten.str() == bytes.substr(8), "unit planner rewrites all scalar fields");

        for (unsigned n = 0; n < 8; ++n) {
            std::istringstream partial(bytes.substr(0, n));
            Serialization::IStream input{partial, f.defs, {}};
            bool rejected = false;
            try { input >> planning; } catch (const std::runtime_error&) { rejected = true; }
            check(rejected && a.unit.GetAiPlanner() == left && planning.boundTo(player),
                  "short manager data cannot disconnect a live planner");
        }
    }
    AI::Planning::Instance copy(*left);
    check(left->begin() != copy.begin() && copy.size() == left->size(), "copy owns the reachability cache");
    AI::Planning::Instance other(*right);
    const auto sameMoves = [](const auto& a, const auto& b) {
        return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](const auto& x, const auto& y) {
            return x.ReachablePosition == y.ReachablePosition && x.NumTurns == y.NumTurns &&
                   x.MovesRemaining.raw == y.MovesRemaining.raw;
        });
    };

    AI::Planning::InstanceArray work;
    work.push_back(copy);
    work.push_back(other);
    for (auto& planner : work) planner.Reinitialize(targets, 2);
    work[1].Initialize(&b.unit, targets, 2);
    AI::Planning::PlannerInUseVector claimed;
    claimed.resize(2);
    claimed[0] = 1;
    AI::Planning::UnitPlanningJob initial;
    initial.Intialize(&work, &claimed);
    AI::Planning::UnitPlanningJob job(std::move(initial));
    job.Execute(4);
    check(!work[0].size() && sameMoves(work[1], other) && claimed[0] && claimed[1],
          "moved job scans all slots and skips an earlier claim");
    work[1].Reinitialize(targets, 2);
    job.Execute(0);
    check(!work[1].size(), "job claims survive reentry until batch destruction");

    // A shared pending job is left queued on the serial path and joined by the batch.
    AI::Planning::InstanceArray idle;
    idle.push_back(AI::Planning::Instance{});
    AI::Planning::PlannerInUseVector visited;
    visited.resize(1);
    AI::Planning::UnitPlanningJob pending;
    pending.Intialize(&idle, &visited);
    {
        JobSubmission submission(ai.m_aiJobList);
        ai.SubmitJob(pending, "AI Unit Planning");
        planning.OnWarDeclared();
        check(!visited[0] && sameMoves(*left, copy) && sameMoves(*right, other), "one finder stays serial");
        pool.SetMaxPathFinders(2);
        pool.Initialize(f.map);
        planning.OnWarDeclared();
    }
    check(visited[0] == 1 && !ai.AreJobsRunning() && sameMoves(*left, copy) && sameMoves(*right, other) &&
          locks == std::vector<bool>{true, false, true, false, true, false},
          "two finders join shared jobs under one lock and reproduce ordered serial searches");

    auto plot = first.plot;
    first.plot = [&](PlotCoord) -> const Movement::Plot& {
        check(ai.AreJobsRunning() && f.game.game_state_locks == 1, "movement query outside locked batch");
        throw std::runtime_error("failed planner query");
    };
    bool failed = false;
    try {
        planning.OnWarDeclared();
    } catch (const std::runtime_error& error) {
        failed = std::string_view(error.what()) == "failed planner query";
    }
    first.plot = std::move(plot);
    check(failed && !f.game.game_state_locks && !ai.AreJobsRunning(), "failed search joins workers before unlock");
    for (auto& finder : pool.finders) {
        check(!finder->GetScratchPointer1() && finder->TryLock(), "failed batch returns clean finder");
        finder->ReleaseLock();
    }
    a.unit.operations.delayed_death = true;
    planning.OnWarDeclared();
    check(!left->size() && sameMoves(*right, other) && copy.size() && !ai.AreJobsRunning() &&
          !f.game.game_state_locks && seed == f.gameplay.GetSeed() && calls == f.gameplay.GetCallCount(),
          "war reruns mixed live and delayed-death searches after failure without gameplay draws");
    a.unit.operations.delayed_death = false;
    planning.DoTurnDeactivate(AI::Control::ControlPriority{-1});
    check(!a.unit.GetAiPlanner() && !b.unit.GetAiPlanner(), "deactivation releases both bindings");
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && a.unit.GetAiPlanner() && a.unit.GetAiPlanner()->size(),
          "completed priorities retain planners through deferred orders");
    control.DoTurnDeactivate(true);
    check(!a.unit.GetAiPlanner() && !b.unit.GetAiPlanner(), "final control signal releases planners");
    control.DoTurnActivate(true, f.gameplay);
    {
        PlanningContext context{f.game};
        std::stringstream reload;
        Serialization::OStream out{reload, f.defs, {}};
        out << planning << planning;
        Serialization::IStream in{reload, f.defs, {}};
        in >> planning >> planning;
        check(reload.peek() == EOF && !b.unit.GetAiPlanner() && !a.unit.GetAiPlanner(),
              "interrupted reload drops old planners");
    }
    locks.clear();
    control.DoTurnActivate(true, f.gameplay);
    check(a.unit.GetAiPlanner() && b.unit.GetAiPlanner() && locks == std::vector<bool>{true, false} &&
          seed == f.gameplay.GetSeed() && calls == f.gameplay.GetCallCount(),
          "one priority-three planning dispatch after two reloads without gameplay draws");
    planning.Uninitialize();
    check(!planning.IsInitialized() && !player.unit_planning && !b.unit.GetAiPlanner(),
          "uninitializing inside a turn detaches the planner");
    planning.Initialize(&player);
    control.DoTurnActivate(true, f.gameplay);
    check(a.unit.GetAiPlanner(), "reattach after shutdown");
    player.Construct(f.game, 0);
    check(!planning.IsInitialized() && !player.unit_planning, "slot reset disconnects the receiver");
}

void settlementScores(GameCore::Map::Instance& map) {
    namespace AI = GameCore::AI;
    using Probe = AI::GrandStrategicTest;
    AI::GrandStrategic strategy;
    auto& evaluations = Probe::evaluators(strategy);
    evaluations.resize(4);
    auto& regions = map.EditRegions();
    for (unsigned i = 0; i < evaluations.size(); ++i) {
        auto* region = regions.Add();
        region->SetArea(i == 2 ? 9 : 7);
        evaluations[i].region = region->GetID();
        evaluations[i].has_location = i != 3;
    }
    const PlotCoord first{2, 3}, second{4, 1}, other{1, 1};
    AI::CitySettleSiteEvaluation initial;
    evaluations[0].sites = {initial, Probe::site(second, 512), Probe::site(first, 513)};
    std::stable_sort(evaluations[0].sites.begin(), evaluations[0].sites.end());
    evaluations[1].sites = {Probe::site({3, 4}, 513)};
    evaluations[2].sites = {Probe::site(second, 768)};
    evaluations[3].sites = {Probe::site(other, 1024)};
    auto result = other;
    check(strategy.GetBestSettleLocationInArea(result, 3) == 0 && result == other &&
          strategy.GetBestSettleLocationInArea(result, 7) == 2 && result == first &&
          strategy.GetBestSettleLocationInArea(result, 9) == 3 && result == second,
          "area selection filters absent locations, keeps the first Q8 tie and truncates only the winning score");
    check(strategy.GetSettleScoreFor(second).raw == 512 && strategy.GetSettleScoreFor(other).raw == 1024 &&
          strategy.GetSettleScoreFor({9, 9}).raw == -256 &&
          strategy.GetSettleScoreFor(PlotCoord::Default()).raw == -256,
          "exact location scans the full cache in order even when a region has no selected location");
}

void explorerMoves(Test::DefinitionContext& definitions) {
    namespace AI = GameCore::AI;
    using Explorer = AI::HomelandExplorerTest;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.processor.players[0].valid = true;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Religion::minor_level;
    f.game.allocation = {0};
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    AI::GrandStrategic strategy;
    strategy.bind(player);
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    auto& danger = influence.bindMap(f.map);
    danger.resize(f.map.GetPlotCount());
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    const auto* cell = f.neighbor(0);
    const auto destination = cell->location;
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    MovementOrders orders{f, a, rules, influence};
    control.trackUpgrade(unit);

    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    auto& harvest = map.GetTerrainBuilder().world;
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    auto* previousMap = definitions.game.map_instance;
    definitions.game.map_instance = f.game.map_instance = &map;
    settlementScores(map);
    GameCore::Game::Climate::Manager atmosphere{f.climate, &f.yields};
    RandomEvents::Manager events{atmosphere};
    Simulation::Weather::Context weather{events};
    atmosphere.Initialize(&weather);
    GameCore::Map::Terrain::Manager terrainManager{&f.map};
    atmosphere.BindTerrain(terrainManager);
    map.terrain_manager = &terrainManager;
    GameCore::Unit::Sight::Manager unitSight{f.grants, f.yields, sight};
    f.grants.unit_sight = &unitSight;
    UnitPillage::World pillage{f.builder, f};
    GameCore::Map::Route::Builder routes{pillage, f.climate};
    harvest.routes = &routes;
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    AI::Planning::Instance planner;
    auto* area = map.EditAreas().Add();
    area->ChangePlotCount(f.map.GetPlotCount());
    const auto areaId = unsigned(area->GetID());
    const auto areaSlot = areaId & 0xffff;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
        f.builder.tiles.at(i).area = areaSlot;
        f.yields.plots.at(i).terrain = 0;
    }
    f.builder.tiles.at(cell->index).area = area->GetID();
    f.builder.areas.try_emplace(area->GetID());
    f.grants.plot = [&](const Unit&, const GameCore::Map::IInstance::Plot& tile) {
        const auto& live = f.yields.plots.at(tile.index);
        return Initialization::PlacementPlot{.terrain = live.GetTerrainType(), .owner = live.GetOwner(),
            .impassable = live.impassable, .revealed = view.IsRevealed(tile.index)};
    };
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.bindSearch(pool, view, {1, 2, 1, 2});
    planner.Initialize(&unit, targets, 1);
    unit.SetAiPlanner(&planner);
    unit.sight = 1;
    const auto plot = map.View(cell->index);
    const auto home = map.View(f.p->index);
    const auto who = GameCore::PlayerTypes{0};
    bool hut = true, road = true;
    check(!Explorer::revealed(nullptr, who, 1, hut, road) && !hut && !road &&
          !Explorer::unseen(nullptr, who, 1), "null sight inputs clear both flags");
    check(!Explorer::valid(&unit, &plot), "unrevealed landing rejected");
    view.SetGroupRevealed(Visibility::combined, f.p->index, true);
    view.SetGroupRevealed(Visibility::combined, cell->index, true);
    view.SetGroupVisibilityCount(Visibility::combined, f.p->index, 1);
    view.SetGroupVisibilityCount(Visibility::combined, cell->index, 1);
    check(!Explorer::valid(&unit, &home) && Explorer::valid(&unit, &plot), "explorer must change location");
    weather.storms.emplace_back(0, 1, cell->index, cell->index, 0, 1);
    weather.active_storms = {0};
    check(!Explorer::valid(&unit, &plot), "active storm veto");
    weather.active_storms.clear();
    f.other(0).owner = 1;
    rules.players[1].player = &f.grants.State(1).movement;
    rules.players[1].alive = rules.players[1].valid = true;
    rules.relations = {2, {0}, {-1}, {false}};
    f.processor.turn = targets.GetReleaseTurn() - 1;
    check(Explorer::valid(&unit, &plot), "enemy territory before release returns immediately");
    ++f.processor.turn;
    check(!Explorer::valid(&unit, &plot), "enemy territory after release rejected");
    rules.relations.war_types[0] = -1;
    check(!Explorer::valid(&unit, &plot), "closed borders rejected");
    rules.relations.alliance_types[0] = 0;
    check(Explorer::valid(&unit, &plot), "alliance allows foreign landing");
    f.other(0).owner = -1;
    f.grants.layer_zero_counts[cell->index] = 1;
    check(!Explorer::valid(&unit, &plot), "occupied landing rejected");
    f.grants.layer_zero_counts.erase(cell->index);
    pillage.routes.at(f.p->index).type = 0;
    check(Explorer::revealed(&plot, who, 1, hut, road) == 5 && !hut && road &&
          Explorer::unseen(&plot, who, 1) == 5, "visible road and five new neighbors");
    view.SetGroupVisibilityCount(Visibility::combined, f.p->index, 0);
    check(Explorer::unseen(&plot, who, 1) == 6, "a revealed tile can still be unseen");
    view.SetGroupVisibilityCount(Visibility::combined, f.p->index, 1);
    const auto* nearest = Explorer::area(origin, areaId, &unit);
    check(nearest && !view.IsRevealed(nearest->plot.index) && !Explorer::area(origin, areaSlot, &unit),
          "area search compares the full live ID even when plots store only the slot");
    AI::Homeland::Locations forbidden;
    auto find = [&](bool first) {
        return AI::Homeland::FindExplorationPoint(&unit, 0x40, player, forbidden, first, nullptr);
    };
    check(!AI::Homeland::FindExplorationPoint(nullptr, 0x40, player, forbidden, true, nullptr).IsValid() &&
          !forbidden.size(), "no reservation for null explorer");
    check(find(true) == destination && forbidden.size() == 1 && forbidden.back() == origin,
          "live one-turn search reserves the origin");
    f.defs.improvements = {{101}};
    f.defs.improvements.front().goody = true;
    f.other(0).improvement = 0;
    forbidden.clear();
    check(!Explorer::revealed(&plot, who, 1, hut, road) && hut && !road && !find(false).IsValid() &&
          forbidden.size() == 1 && forbidden.back() == origin,
          "revealed hut skips sight scoring and gives a nonmajor no immediate destination");
    f.other(0).improvement = -1;
    f.defs.improvements.clear();
    forbidden.push_back(destination);
    check(!find(false).IsValid() && forbidden.size() == 3, "reserved plot cannot be reused");
    forbidden.clear();
    danger[cell->index] = 1;
    check(!find(false).IsValid(), "later passes skip positive influence and regional fallback");
    forbidden.clear();
    check(find(true) == nearest->plot.GetLocation() && forbidden.size() == 1,
          "first pass tests the closest unrevealed area destination");
    auto& moves = const_cast<GameCore::Definition::AllowedMoveCollection&>(
        GameCore::Definitions::GetAllowedMoveDefinitions());
    auto row = std::make_unique<GameCore::Definition::AllowedMove>();
    row->SetAllowedMoveType("Explore Land");
    row->SetCollectionIndex(0);
    moves.push_back(std::move(row));
    AI::Homeland homeland;
    AI::InitializeIndices();
    homeland.bindTurn(player, 27, std::array{1});
    const auto run = [&] { return homeland.DoTurn(AI::Control::ControlPriority{0}); };
    {
        // A city four steps west reaches the western neighbor of the scout on its third ring.
        auto& preferences = const_cast<GameCore::Definition::SettlementPreferenceCollection&>(
            GameCore::Definitions::GetSettlementPreferenceDefinitions());
        for (auto name : {"SETTLEMENT_ADDITIONAL_VALUE_PER_CITY", "SETTLEMENT_MIN_VALUE_NEEDED"}) {
            auto entry = std::make_unique<GameCore::Definition::SettlementPreference>();
            entry->SetPreferenceType(name);
            entry->SetCollectionIndex(preferences.GetCount());
            preferences.push_back(std::move(entry));
        }
        AI::GrandStrategic regional;
        regional.bind(player);
        auto& values = regional.EditSettlementValues();
        check(values.size() == 2 && !values[0] && !values[1], "empty settlement list starts at zero");
        values[0] = 7;
        values[1] = 40;
        auto& expansion = regional.GetCityPlanner();
        expansion.ResetExpansionScore(INT32_MAX, 1);
        check(expansion.GetExpansionScore() == INT32_MIN && !expansion.GetTurnsSinceLastCityFounding(),
              "expansion uses the live city count and wraps at 32 bits");

        auto& regions = map.EditRegions();
        auto* center = regions.Add();
        auto* primary = regions.Add();
        auto* secondary = regions.Add();
        auto* current = regions.Add();
        auto* tertiary = regions.Add();
        auto* edge = regions.AddChokepoint();
        check(edge->JoinRegion(primary->GetID()) && edge->JoinRegion(secondary->GetID()), "frontier link");
        primary->JoinTo(edge->GetID());
        secondary->JoinTo(edge->GetID());
        const auto assign = [&](const auto* tile, auto* region) {
            map.GetRegionBuilder().owners.at(tile->index) = region;
            region->ChangePlotCount(1);
        };
        const auto oldCity = std::exchange(f.city.identity.location, PlotCoord{2, 6});
        assign(f.city.GetPlot(f.map), center);
        assign(f.neighbor(4), primary);
        assign(f.neighbor(1), secondary);
        assign(f.p, current);
        assign(f.neighbor(2), current);
        assign(f.neighbor(3), current);
        assign(cell, tertiary);
        assign(f.neighbor(5), tertiary);
        AI::CityManager citiesAI{roster};
        auto& build = citiesAI.state(f.city.GetID());
        build.DoFoundCity();
        using IDs = GameCore::IdList;
        check(expansion.GetExpansionScore() == 47 &&
              regional.GetPrimaryRegions() == IDs{center->GetID(), primary->GetID()} &&
              regional.GetSecondaryRegions() == IDs{secondary->GetID()},
              "city founding resets expansion and promotes the center then the third ring and its neighbor");

        AI::Targets observed;
        observed.relations = &rules.relations;
        player.external_targets = &observed;
        DistrictConstruction::World sites{f.world, {}};
        CityRangeAttack::DistrictStrength strength{f.grants, rules};
        observed.UpdateKnowledgeBase(AI::Control::ControlPriority{4}, player, sites, strength);
        observed.CollectTargets();
        check(regional.GetTertiaryRegions() == IDs{current->GetID(), tertiary->GetID()} &&
              observed.GetRegionPercentRevealed(current->GetID()) == 1.f / 3.f &&
              observed.GetAreaPercentRevealed(areaId) == 2.f / f.map.GetPlotCount(),
              "target observation discovers both regions from the live map");
        const auto choose = [&](std::initializer_list<int> blocked) {
            forbidden.clear();
            for (int direction : blocked) forbidden.push_back(f.neighbor(direction)->location);
            const auto result = find(true);
            check(forbidden.size() == blocked.size() + 1 && forbidden.back() == origin,
                  "one origin reservation per first pass");
            return result;
        };
        check(choose({}) == f.neighbor(3)->location, "current region wins and map order breaks distance ties");
        {
            // Patrol installs its own update listener. Keep the later scout activation independent.
            AI::Control::Manager patrolControl;
            player.ai_control = &patrolControl;
            namespace BT = AI::BehaviorTree;
            BT::Manager manager;
            manager.Initialize(&player);
            BT::BehaviorTree tree;
            tree.Initialize(1, manager, false);
            tree.editControlId() = 17;
            auto& node = tree.editDefinitions().front();
            node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_NAVAL_PATROL, {}};
            node.Data.SyncNodeData(node.NodeType, manager.EditBlackboard());
            const auto update = [&] { return tree.UpdateNode(0, player, node, tree.editDecisions()[0]); };
            const auto execute = [&] { BT::NavalPatrolNode::Execute(node.Data, tree, manager, player); };
            check(update() == BT::ACTION_STATE::BT_FAILURE, "patrol requires controlled units");
            auto& controlled = patrolControl.trackUpgrade(unit);
            controlled.controller = tree.GetControlId();
            unit.SetAiController(controlled.controller);
            unit.operations.delayed_death = true;
            check(update() == BT::ACTION_STATE::BT_FAILURE, "dying units cannot keep a patrol running");
            unit.operations.delayed_death = false;
            tree.editActions()[0] = update();
            check(tree.actions()[0] == BT::ACTION_STATE::BT_RUNNING, "live patrol keeps running");
            const auto movesLeft = std::exchange(a.operations.unit.remaining_q8, 0);
            execute();
            a.operations.unit.remaining_q8 = movesLeft;
            unit.operations.location = PlotCoord::Default();
            execute();
            unit.operations.location = origin;
            check(!unit.HasProcessedTurn() && unit.operations.queue.empty(), "patrol skips exhausted and unplaced units");
            unit.operations.timer = 1;
            tree.DoGameCoreActions(tree.GetRequestPriority());
            check(unit.HasProcessedTurn() && unit.GetLocation() == origin && unit.operations.queue.size() == 1 &&
                  !unit.operations.queue.front().flags &&
                  unit.operations.queue.front().parameters->target == f.neighbor(3)->location &&
                  !view.IsRevealed(f.neighbor(3)->index) && !f.gameplay.calls,
                  "patrol dispatch marks the unit and queues the first tied regional target without revealing it");
            a.operations.Clear();
            roster.manager.SetProcessedTurn(id, false);
            for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
                view.SetGroupRevealed(Visibility::combined, i, true);
                danger[i] = 1;
            }
            observed.CollectTargets();
            execute();
            check(unit.HasProcessedTurn() && unit.operations.queue.empty() && !f.gameplay.calls,
                  "patrol marks the unit even when there is no destination");
            roster.manager.SetProcessedTurn(id, false);
            for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
                const auto index = static_cast<int>(i);
                view.SetGroupRevealed(Visibility::combined, i, index == f.p->index || index == cell->index);
                danger[i] = index == cell->index;
            }
            check(observed.GetRegionPercentRevealed(current->GetID()) == 1.f &&
                  choose({}) == f.neighbor(4)->location,
                  "the current-region gate uses the last observation before the next target scan");
            observed.CollectTargets();
            check(choose({}) == f.neighbor(3)->location, "fresh observation restores the current-region tier");
            controlled.controller = UINT32_MAX;
            unit.SetAiController(UINT32_MAX);
            tree.Uninitialize();
            manager.Uninitialize();
            player.ai_control = &control;
        }
        check(choose({3}) == f.neighbor(4)->location, "blocked nearest skips the rest of its tier for primary");
        check(choose({3, 4}) == f.neighbor(1)->location, "blocked primary falls through to the chokepoint neighbor");
        for (int d : {2, 3}) {
            const auto index = f.neighbor(d)->index;
            view.SetGroupRevealed(Visibility::combined, index, true);
            danger[index] = 1;
        }
        observed.CollectTargets();
        check(observed.GetRegionPercentRevealed(current->GetID()) == 1.f &&
              choose({4, 1}) == f.neighbor(5)->location, "fully explored current region yields to known territory");
        unit.ai_type = 2;
        unit.operations.timer = 1;
        f.processor.turn = observed.GetReleaseTurn();
        check(run() && unit.operations.queue.size() == 1 && unit.operations.queue.front().flags == 0x40 &&
              unit.operations.queue.front().parameters->target == f.neighbor(4)->location &&
              unit.GetLocation() == origin && !unit.HasProcessedTurn() && !f.gameplay.calls,
              "homeland queues the newly primary region ahead of an equally distant known region without taking a step");
        a.operations.Clear();
        unit.sight = 0;
        danger[cell->index] = 0;
        view.SetGroupVisibilityCount(Visibility::combined, cell->index, 0);
        check(choose({4, 1, 5}) == destination && !find(false).IsValid() &&
              !view.IsRevealed(f.neighbor(5)->index) && !f.gameplay.calls,
              "unseen fallback is first-pass only and neither reveals plots nor consumes RNG");
        view.SetGroupVisibilityCount(Visibility::combined, cell->index, 1);
        unit.sight = 1;
        for (int d : {2, 3}) {
            view.SetGroupRevealed(Visibility::combined, f.neighbor(d)->index, false);
            danger[f.neighbor(d)->index] = 0;
        }
        auto& cities = f.cities.players.at(0).cities;
        auto& second = cities.try_emplace(43, WorkerCityID{0, 43}, f.player.religion).first->second;
        second.identity.location = oldCity;
        regional.OnFoundCity(&second);
        check(expansion.GetExpansionScore() == 54 &&
              regional.GetPrimaryRegions() == IDs{center->GetID(), primary->GetID(), tertiary->GetID(),
                  current->GetID(), secondary->GetID()} && regional.GetSecondaryRegions() == IDs{primary->GetID()},
              "a second center resets the score by definition index and promotes adjacent regions once");
        map.GetRegionBuilder().owners.at(second.GetPlot(f.map)->index) = nullptr;
        assign(f.map.GetPlot(4, 6), regions.Add());
        regional.OnFoundCity(&second);
        check(regional.GetPrimaryRegions().size() == 6 && regional.GetPrimaryRegions().back() == UINT32_MAX,
              "regionless center adds only the sentinel and skips nearby regions");
        cities.erase(43);
        f.city.identity.location = oldCity;
        std::fill(map.GetRegionBuilder().owners.begin(), map.GetRegionBuilder().owners.end(), nullptr);
        player.external_targets = &targets;
        player.grand_strategic_ai = &strategy;
        preferences.clear();
    }
    unit.ai_type = 3;
    check(run() && homeland.remainingUnits() == GameCore::IdList{id} && unit.operations.queue.empty(),
          "other unit roles are left for later moves");
    unit.ai_type = 2;
    unit.health.damage = (unit.health.max_damage >> 1) + 1;
    Explorer::explore(homeland, false);
    check(unit.operations.queue.empty(), "more than half damage suppresses exploration");
    --unit.health.damage;
    unit.operations.timer = 1;
    f.processor.turn = targets.GetReleaseTurn();
    check(run() && !unit.HasProcessedTurn() && homeland.remainingUnits() == GameCore::IdList{id} &&
          unit.operations.queue.size() == 1 && unit.operations.queue.front().flags == 0x40 &&
          unit.operations.queue.front().parameters->target == destination && !f.gameplay.calls,
          "release turn submits one owned order and leaves the explorer available");
    // Replacing a queued order deactivates it and resets the busy timer.
    a.operations.Clear();
    check(unit.operations.queue.empty() && !unit.operations.timer, "clearing the explorer order resets its timer");
    unit.operations.timer = 1;
    f.processor.turn = targets.GetReleaseTurn() - 1;
    check(run() && !unit.HasProcessedTurn() && homeland.remainingUnits() == GameCore::IdList{id} &&
          unit.operations.queue.size() == 1 && unit.operations.queue.front().flags == 0x42 &&
          unit.operations.queue.front().parameters->target == destination && !f.gameplay.calls,
          "unreleased order avoids enemy territory");
    a.operations.Clear();
    homeland.DoTurnEnd(AI::Control::ControlPriority{0});
    moves.clear();
    scheduledScout(definitions, f, a, destination, targets, planner, rules);
    unit.SetAiPlanner(nullptr);
    f.grants.unit_sight = nullptr;
    definitions.game.map_instance = previousMap;
    f.game.map_instance = nullptr;
}

struct TacticalScenario {
    Fixture f;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    GameCore::Player::Instance& player = f.game.players[0];
    GameCore::AI::Control::Manager control;
    GameCore::AI::Targets targets;
    GameCore::AI::InfluenceMap influence;
    GameCore::Map::Instance map{f.map, f.world};
    GameCore::Map::Player::Visibility::Manager& sight = map.EditPlayerVisibility();
    Harvest::World& harvest = map.GetTerrainBuilder().world;
    Actor a;
    Unit& unit;
    PlotCoord origin;
    GameCore::Formation::Instance& group;
    GameCore::Rules::Players::Shared::Instance rules;
    std::vector<Movement::Plot> plots;
    GameCore::AI::Planning::Instance planner;

    Actor addUnit(int type, bool naval) {
        f.game.grants = &f.grants;
        f.game.commands = &f.commands;
        f.game.allocation = {0};
        f.config.slots[0].status = 1;
        f.config.slots[0].level = Initialization::barbarian;
        f.processor.players[0].valid = f.processor.players[0].active = true;
        player.id = 0;
        player.game = &f.game;
        player.ever_alive = true;
        player.player_signals = std::make_unique<GameCore::Player::Signals>();
        player.ai_control = &control;
        control.owner = &player;
        control.players = f.game.player_view.storage;
        control.initialized = true;
        player.external_targets = &targets;
        player.influence_map = &influence;
        influence.bindMap(f.map).resize(f.map.GetPlotCount());
        f.grants.experience = f.military.experience;
        if (naval) {
            auto& ship = f.grants.types[type];
            ship.domain = 0;
            if (type == 1) {
                ship.hash = GameCore::Utilities::MakeHash("UNIT_GALLEY");
                ship.formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_NAVAL");
                ship.combat = 30;
                ship.base_moves = 3;
            }
            for (const auto* water : {f.p, f.neighbor(0)}) {
                auto& tile = f.cities.plots.at(water->index);
                tile.water = true;
                tile.landmass = 7;
                f.yields.plots.at(water->index).terrain = 1;
            }
            f.grants.plot = [this](const auto&, const auto& plot) {
                return Initialization::PlacementPlot{.revealed = true, .water = f.cities.plots.at(plot.index).water};
            };
        }
        return f.add(type);
    }

    explicit TacticalScenario(int turns, int type = 0, bool naval = false)
        : a(addUnit(type, naval)), unit(a.unit), origin(unit.GetLocation()), group(a.operations.formation->formation),
          rules{f.map, group, f.roster.units, 0, 0}, plots(f.map.GetPlotCount()) {
        control.trackUpgrade(unit);
        f.game.map_instance = &map;
        rules.players[0].player = &f.roster;
        rules.players[0].valid = rules.players[0].alive = true;
        rules.definitions[type].formation_class_hash = f.grants.types[type].formation_class;
        for (unsigned i = 0; i < plots.size(); ++i) {
            plots[i].location = f.map.GetPlotXY(i);
            plots[i].terrain_cost = 1;
            plots[i].water = f.cities.plots[i].water;
        }
        planner.bindPlacement(unit, f.grants, rules, plots);
        planner.Initialize(&unit, targets, turns);
        unit.SetAiPlanner(&planner);
    }

    void zombieHorde(GameCore::AI::GlobalAi&);
    void formationTurn();
    void militaryFormations();
    void supportFormations();
    void settlerFormation();
    void tacticalRaids();
    void tacticalCoastalRaids(bool scheduled = false);
    void navalPatrol(Test::DefinitionContext&, const GameCore::AI::Operation::OperationDef&, bool);
    void operationDistrictPillage();
    void tacticalWander();
    void tacticalCleanup();
};

void TacticalScenario::zombieHorde(GameCore::AI::GlobalAi& global) {
    namespace AI = GameCore::AI;
    GameCore::Definition::TargetTypeCollection types;
    for (auto name : {"TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_BARBARIAN_CAMP", "TARGET_CIVILIAN_UNIT",
                      "TARGET_RELIGIOUS_CIVILIAN", "TARGET_TRADER", "TARGET_LOW_PRIORITY_UNIT",
                      "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT", "TARGET_ENEMY_IMPROVEMENT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    targets.targetTypes = &types;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    const auto target = [&](const char* name, PlotCoord point, Hash id) {
        AI::AiTarget entry;
        entry.TargetType = AI::AiTargetType(types.FindIndex(name));
        entry.TargetId = {PlayerTypes(0), id, ComponentID::UNIT};
        entry.Location = point;
        return entry;
    };
    const auto append = [&](AI::AiTarget entry) { list.push_back(entry); };
    const auto near = f.neighbor(0)->location;
    const auto far = f.map.GetAdjacentPlot(near, 0)->location;
    const auto id = unit.GetID();
    auto district = target("TARGET_ENEMY_COMBAT_DISTRICT", far, 0x10012);
    district.TargetId.SetType(GameCore::Player::ComponentID::DISTRICT);
    const auto religious = target("TARGET_RELIGIOUS_CIVILIAN", near, 0x10013);
    const auto high = target("TARGET_HIGH_PRIORITY_UNIT", f.neighbor(1)->location, 0x10014);
    f.config.slots[0].leader = GameCore::Definitions::GetLeaderDefinitions().At(1)->GetTypeHash();
    control.findUnit(id)->SetAIType(3);
    rules.visible = [](auto, auto) { return true; };
    MovementOrders orders{f, a, rules, influence};
    AI::Tactical tactical;
    check(tactical.Initialize(&player) && std::ranges::any_of(tactical.priorities(), [](const auto& move) {
        return move.GetType() == AI::GlobalAi::Get().indices.tactics.MOVE_ZOMBIE_HORDE && move.GetType() != AI::MoveType{-1};
    }), "zombie tactical controller uses the Portugal move");
    const auto calls = f.gameplay.GetCallCount();
    const auto seed = f.gameplay.GetSeed();
    using Probe = AI::TacticalTurnTest;
    const auto choose = [&]() {
        roster.manager.SetProcessedTurn(id, false);
        tactical.bindTurn(player, {id});
        return Probe::horde(tactical);
    };
    auto& moving = a.operations.unit;
    moving.remaining_q8 = group.remaining_q8 = 0;
    unit.operations.delayed_death = true;
    check(!choose() && !unit.HasProcessedTurn(), "dying zombie skipped");
    unit.operations.delayed_death = false;
    check(!choose() && unit.HasProcessedTurn() && tactical.usedUnits().empty() &&
          tactical.remainingUnits() == GameCore::IdList{id}, "empty horde search processes without removal");
    append(target("TARGET_CIVILIAN_UNIT", origin, 0x10015));
    append(target("TARGET_ENEMY_IMPROVEMENT", origin, 0x10016));
    append(district);
    append(religious);
    append(high);
    check(choose() == map.BorrowPlot(f.map.GetPlotIndex(near)), "nearest unplanned eligible target keeps first tie");
    planner.Reinitialize(targets, 2);
    check(planner.TargetInfo(district.TargetId, district.TargetType) &&
          planner.TargetInfo(religious.TargetId, religious.TargetType) &&
          choose() == map.BorrowPlot(f.map.GetPlotIndex(far)),
          "first planner entry wins even with no positions and closer passive alternatives");
    list.clear();
    append(target("TARGET_HIGH_PRIORITY_UNIT", origin, 0x10017));
    append(district);
    check(choose() == map.BorrowPlot(f.map.GetPlotIndex(far)), "planned district displaces nearer missing entry");

    list.clear();
    append(district);
    roster.manager.SetProcessedTurn(id, false);
    moving.remaining_q8 = group.remaining_q8 = 512;
    moving.activity = ops::awake;
    unit.operations.timer = 1;
    control.DoTurnActivate(true, f.gameplay);
    check(!unit.HasProcessedTurn() && unit.operations.queue.empty(), "activation only establishes horde priority");
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
          unit.GetAiController() == UINT32_MAX && !moving.CanMove() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters->target == far &&
          unit.operations.queue.front().parameters->modifiers == 0x10 && unit.GetLocation() == origin,
          "barbarian horde queues one busy melee approach, spends movement and releases control");
    a.operations.Clear();
    unit.operations.timer = 0;
    auto other = f.add(2, 3);
    list.clear();
    append(target("TARGET_HIGH_PRIORITY_UNIT", other.unit.GetLocation(), other.unit.GetID()));
    check(!choose() && unit.HasProcessedTurn(), "live type matching the numeric role index is excluded");
    roster.manager.SetProcessedTurn(other.unit.GetID(), false);
    tactical.bindTurn(player, {other.unit.GetID()});
    check(!Probe::horde(tactical) && !other.unit.HasProcessedTurn(), "actor requires the actual AI role");
    // A disabled row can still match the optional move when its index is
    // absent. Keep the unit role present to make dispatch observable.
    list.clear();
    tactical.bindTurn(player, {id});
    roster.manager.SetProcessedTurn(id, false);
    auto& priorities = const_cast<AI::MoveList&>(tactical.priorities());
    std::fill(priorities.begin(), priorities.end(), AI::Move{});
    Probe::assign(tactical);
    check(!unit.HasProcessedTurn(), "disabled moves skip the configured horde");
    global.indices.tactics.MOVE_ZOMBIE_HORDE = AI::MoveType{-1};
    Probe::assign(tactical);
    check(unit.HasProcessedTurn() && tactical.remainingUnits() == GameCore::IdList{id},
          "missing horde index matches disabled rows without invoking missing camp or hut moves");
    check(f.gameplay.GetCallCount() == calls && f.gameplay.GetSeed() == seed, "horde decisions use no gameplay draws");
    tactical.Uninitialize();
    unit.SetAiPlanner(nullptr);
    f.commands.Uninitialize();
}

void zombieMode() {
    using namespace GameCore::Definition;
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "zombie database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    struct Restore {
        GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
        ~Restore() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
    } restore;
    Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<Repository>();
    definitions.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    Test::loadTacticalRules(raw, true);
    auto& repo = *definitions.context.m_pkDefinitions;
    auto& roles = const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
    auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
    auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
    UnitAiInfoReferenceCollection tags;
    for (auto tag : {"UNITAI_COMBAT", "UNITTYPE_MELEE", "UNITTYPE_ZOMBIE"}) {
        auto role = std::make_unique<UnitAiType>();
        role->SetCollectionIndex(roles.size());
        role->SetAiType(tag);
        auto info = std::make_unique<UnitAiInfo>();
        info->SetAiType(tag);
        info->SetUnitAiTypeReference(role.get());
        tags.push_back(info.get());
        roles.push_back(std::move(role));
        infos.push_back(std::move(info));
    }
    auto zombie = std::make_unique<GameCore::Definition::Unit>();
    zombie->SetUnitType("UNIT_MODE_ZOMBIE");
    zombie->SetCollectionIndex(0);
    zombie->SetDomain("DOMAIN_LAND");
    zombie->SetCombat(20);
    zombie->SetAiInfoCollection(std::move(tags));
    auto* row = zombie.get();
    units.push_back(std::move(zombie));
    Test::BehaviorTreeGame active(&definitions.global_ai);
    definitions.global_ai.Initialize();
    {
        auto scenario = std::make_unique<TacticalScenario>(2);
        std::vector<NpcUnitDefinition> roster(1);
        roster[0].name = "UNIT_MODE_ZOMBIE";
        roster[0].clan_excluded = true;
        NpcPlayer npc{0, scenario->f.yields, roster};
        GameCore::Barbarian::ClansManager clans{0, 0, 0};
        check(!clans.IsClanExcludeUnitType(npc, 0), "missing clan property on the active definition");
        check(!sqlite3_exec(raw, R"(
            CREATE TABLE TypeProperties(Type, Name, Value);
            INSERT INTO TypeProperties VALUES ('UNIT_MODE_ZOMBIE','CLAN_EXCLUDE_UNIT_TYPE','true');
        )", nullptr, nullptr, nullptr), "Portugal clan exclusion");
        std::unique_ptr<Database::IDatabaseQuery1> properties(definitions.context.m_pGameplayDatabase->Query(
            "SELECT Name, Value FROM TypeProperties WHERE Type = ?", -1));
        row->_ResolveProperties(properties.get(), row->GetUnitType());
        roster[0].clan_excluded = false;
        check(clans.IsClanExcludeUnitType(npc, 0), "live zombie property overrides the scenario copy");
        scenario->zombieHorde(definitions.global_ai);
    }
    definitions.global_ai.Uninitialize();
}

void TacticalScenario::formationTurn() {
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    a.operations.Clear();
    a.operations.unit.activity = ops::awake;
    a.operations.unit.remaining_q8 = group.remaining_q8 = 512;
    roster.manager.SetProcessedTurn(unit.GetID(), false);
    f.events.clear();
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && unit.GetAiController() == UINT32_MAX &&
          control.findUnit(unit.GetID())->controller == UINT32_MAX &&
          seed == f.gameplay.GetSeed() && calls == f.gameplay.GetCallCount(),
          "formation turn releases the tactical actor without consuming gameplay RNG");
}

void TacticalScenario::militaryFormations() {
    namespace AI = GameCore::AI;
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(f.cities.players.at(0).cities.Slots());
    auto& slot = f.config.slots[0];
    AI::Tactical tactical;
    const auto configure = [&](int leader, Hash level) {
        if (tactical.IsInitialized()) tactical.Uninitialize();
        slot.level = level;
        slot.leader = GameCore::Definitions::GetLeaderDefinitions().At(leader)->GetTypeHash();
        check(tactical.Initialize(&player), "formation priorities");
    };
    auto second = f.add(0, 1);
    auto first = f.add(0, 0);
    for (auto* donor : {&first.unit, &second.unit}) {
        control.trackUpgrade(*donor);
        control.findUnit(donor->GetID())->SetAIType(1);
    }
    const auto id = unit.GetID();
    auto* view = control.findUnit(id);
    view->SetAIType(4);
    const auto rejected = [&] {
        formationTurn();
        check(unit.military_formation == 0 && !unit.HasProcessedTurn() && a.operations.unit.CanMove() &&
              tactical.remainingUnits() == GameCore::IdList{id} &&
              !first.unit.operations.IsDelayedDeath() && !second.unit.operations.IsDelayedDeath(),
              "no military order leaves both candidates and the assignment intact");
    };
    configure(1, Initialization::barbarian);
    rejected();
    configure(2, Initialization::free_cities);
    rejected();
    configure(0, Religion::minor_level);
    f.costs.SetCorpsArmyUnlockCivic(true, true, 55);
    f.training.has_civic = [](Int civic) { return civic != 55; };
    rejected();
    f.costs.SetCorpsArmyUnlockCivic(true, true, -1);
    first.unit.levied = true;
    rejected(); // A rejected first ring match does not fall through to the second unit.
    first.unit.levied = false;
    first.unit.health.damage = 24;
    formationTurn();
    check(unit.military_formation == 1 && unit.health.damage == 12 && first.unit.operations.IsDelayedDeath() &&
          !second.unit.operations.IsDelayedDeath() && !a.operations.unit.CanMove() && unit.HasProcessedTurn() &&
          tactical.remainingUnits().empty() && !f.order.empty() && f.order.back() == form_corps,
          "first adjacent standard unit forms a corps before the later heal priority");
    formationTurn();
    check(unit.military_formation == 2 && unit.health.damage == 6 && second.unit.operations.IsDelayedDeath() &&
          !a.operations.unit.CanMove() && unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
          f.order.back() == form_army, "the surviving corps absorbs the second standard unit next turn");
    tactical.Uninitialize();
    unit.SetAiPlanner(nullptr);
}

void TacticalScenario::supportFormations() {
    namespace AI = GameCore::AI;
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(f.cities.players.at(0).cities.Slots());
    auto& slot = f.config.slots[0];
    slot.level = Religion::minor_level;
    slot.leader = GameCore::Definitions::GetLeaderDefinitions().At(0)->GetTypeHash();
    AI::Control::Callbacks callbacks;
    const auto rival = control.CreateController(&callbacks)->GetID();
    AI::Tactical tactical;
    check(tactical.Initialize(&player), "minor support priorities");
    const auto controller = control.controllers.at(1).GetID();
    const auto id = unit.GetID();
    control.findUnit(id)->SetAIType(3);
    rules.visible = [](auto, auto) { return true; };
    MovementOrders orders{f, a, rules, influence};
    const auto destination = f.neighbor(0)->location;
    planner.AddReachablePosition(destination, origin, 2, Q8{}, false);
    planner.AddReachablePosition(origin, origin, 1, Q8{}, false);
    auto held = f.add(0, 0);
    held.unit.health.combat = 80;
    held.unit.SetAiController(rival);
    control.trackUpgrade(held.unit);
    formationTurn();
    check(!unit.HasProcessedTurn() && tactical.remainingUnits() == GameCore::IdList{id} &&
          held.unit.GetAiController() == rival && control.findUnit(held.unit.id)->controller == rival,
          "another live controller keeps its escort");
    auto available = f.add(0, 0);
    control.trackUpgrade(available.unit);
    control.findUnit(available.unit.id)->SetAIType(1);
    unit.operations.timer = 1;
    formationTurn();
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && !available.unit.HasProcessedTurn() &&
          unit.GetLocation() == origin && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters->target == destination &&
          unit.operations.queue.front().flags == 0 && a.operations.unit.CanMove(),
          "busy support queues plain MoveTo, spends its assignment and leaves the distant partner alone");
    auto escort = f.add(0);
    escort.unit.health.combat = 35;
    control.trackUpgrade(escort.unit);
    control.findUnit(escort.unit.id)->SetAIType(4);
    // Prevent the escort's later corps order while checking that its turn-list entry survives.
    f.training.corps_command = false;
    unit.operations.timer = 0;
    bool assigned = false;
    control.update.emplace_back([&](int priority) {
        if (priority == 1) {
            assigned = unit.GetAiController() == controller && escort.unit.GetAiController() == controller &&
                       control.findUnit(escort.unit.id)->controller == controller;
        }
        return true;
    });
    formationTurn();
    check(assigned && unit.HasProcessedTurn() && escort.unit.HasProcessedTurn() &&
          a.operations.unit.formation == escort.operations.unit.formation &&
          a.operations.unit.formation != available.operations.unit.formation &&
          escort.unit.GetAiController() == UINT32_MAX && control.findUnit(escort.unit.id)->controller == UINT32_MAX &&
          tactical.remainingUnits() == GameCore::IdList{escort.unit.id} && !f.order.empty() && f.order.back() == enter,
          "stronger reachable tactical escort joins, both processed, only support removed");
    control.update.pop_back();
    tactical.Uninitialize();
    control.DestroyController(rival);
    unit.SetAiPlanner(nullptr);
}

void TacticalScenario::settlerFormation() {
    namespace AI = GameCore::AI;
    using namespace GameCore::Definition;
    auto& units = const_cast<UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    auto& yields = const_cast<PseudoYieldCollection&>(GameCore::Definitions::GetPseudoYieldDefinitions());
    check(!units.size() && !yields.size(), "temporary formation definitions");
    auto yield = std::make_unique<PseudoYield>();
    yield->SetCollectionIndex(0);
    yield->SetPseudoYieldType("PSEUDOYIELD_UNIT_SETTLER");
    yields.push_back(std::move(yield));
    for (auto name : {"UNIT_WARRIOR", "UNIT_MEDIC", "UNIT_SETTLER"}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetCollectionIndex(units.size());
        row->SetUnitType(name);
        if (units.size() == 2) row->SetPseudoYieldReference(yields.At(0));
        units.push_back(std::move(row));
    }
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(f.cities.players.at(0).cities.Slots());
    auto& slot = f.config.slots[0];
    slot.level = Religion::minor_level;
    slot.leader = GameCore::Definitions::GetLeaderDefinitions().At(0)->GetTypeHash();
    AI::Tactical tactical;
    check(tactical.Initialize(&player), "minor settler priorities");
    MovementOrders orders{f, a, rules, influence};
    control.findUnit(unit.GetID())->SetAIType(4);
    auto settler = f.add(2);
    control.trackUpgrade(settler.unit);
    control.findUnit(settler.unit.id)->SetAIType(1);
    unit.SetAiPlanner(nullptr);
    formationTurn();
    check(!unit.HasProcessedTurn() && !settler.unit.HasProcessedTurn(), "escort requires an AI planner");
    unit.SetAiPlanner(&planner);
    f.contexts.at(unit.GetID()).tactical_commands = false;
    formationTurn();
    check(unit.HasProcessedTurn() && !settler.unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
          a.operations.unit.formation != settler.operations.unit.formation,
          "rejected formation spends only the escort assignment");
    f.contexts.at(unit.GetID()).tactical_commands = true;
    formationTurn();
    check(unit.HasProcessedTurn() && settler.unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
          a.operations.unit.formation == settler.operations.unit.formation && !f.order.empty() && f.order.back() == enter,
          "land unit selects a free singleton settler by pseudo-yield through the distance fallback");
    tactical.Uninitialize();
    unit.SetAiPlanner(nullptr);
    units.clear();
    yields.clear();
}

void raidTargetTypes(GameCore::Definition::TargetTypeCollection& types) {
    for (auto name : {"TARGET_ENEMY_PASSIVE_DISTRICT", "TARGET_TRADER", "TARGET_ENEMY_IMPROVEMENT",
                      "TARGET_BARBARIAN_CAMP", "TARGET_CIVILIAN_UNIT", "TARGET_LOW_PRIORITY_UNIT",
                      "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.GetCount());
        types.push_back(std::move(row));
    }
}

// Project the Galley and Naval Superiority Force rows in XP2 gameplay.sqlite.
GameCore::AI::Operation::OperationDef navalOperation(GameCore::Definition::Repository& repo) {
    using namespace GameCore::Definition;
    using GameCore::Utilities::MakeHash;
    auto& types = const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
    auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
    auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
    check(units.size() == 1, "the camp warrior competes with the galley");
    UnitAiInfoReferenceCollection roles;
    for (const auto* tag : {"UNITAI_COMBAT", "UNITAI_EXPLORE", "UNITTYPE_MELEE", "UNITTYPE_NAVAL"}) {
        if (types.FindIndex(tag) == -1) {
            auto type = std::make_unique<UnitAiType>();
            type->SetAiType(tag);
            type->SetCollectionIndex(types.size());
            types.push_back(std::move(type));
        }
        auto info = std::make_unique<UnitAiInfo>();
        info->SetAiType(tag);
        info->SetUnitAiTypeReference(types.At(types.FindIndex(tag)));
        roles.push_back(info.get());
        infos.push_back(std::move(info));
    }
    auto galley = std::make_unique<GameCore::Definition::Unit>();
    galley->SetCollectionIndex(1);
    galley->SetUnitType("UNIT_GALLEY");
    galley->SetDomain("DOMAIN_SEA");
    galley->SetFormationClass("FORMATION_CLASS_NAVAL");
    galley->SetCombat(30);
    galley->SetBaseMoves(3);
    galley->SetAiInfoCollection(std::move(roles));
    units.push_back(std::move(galley));

    GameCore::AI::Operation::OperationDef def{"Naval Superiority", int(MakeHash("Naval Superiority")),
        GameCore::AI::AiTargetType{0}, "Naval Superiority Tree"};
    def.SelfStart = true;
    def.Priority = GameCore::AI::Control::ControlPriority{2};
    def.MaxDistInRegion = def.MaxDistInArea = def.MaxDistInWorld = -1;
    def.MaxTargetStrength = def.MaxTargetDefense = def.MustHaveMinUnits = -1;
    auto& team = def.Teams.emplace_back();
    team.MinUnits = 1;
    team.OngoingStrengthAdvantage = 3.f;
    const auto require = [&](const char* tag, int minimum, int maximum, float fraction) {
        auto& row = team.Requirements.emplace_back();
        row.UnitTagHash = int(MakeHash(tag));
        row.MinUnits = minimum;
        row.MaxUnits = maximum;
        row.MinPercentage = fraction;
    };
    require("UNITTYPE_NAVAL", -1, -1, 1.f);
    require("UNITTYPE_MELEE", 1, -1, 0.f);
    require("UNITTYPE_RANGED", 0, -1, 0.f);
    require("UNITTYPE_CIVILIAN_LEADER", -1, 1, 0.f);
    return def;
}

void TacticalScenario::navalPatrol(Test::DefinitionContext& definitions,
                                  const GameCore::AI::Operation::OperationDef& def, bool hostile) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    auto* previous = std::exchange(definitions.game.map_instance, &map);
    f.config.slots[0].level = Religion::minor_level;
    f.processor.players[0].alive = true;
    f.game.player_to_index[0] = 0;
    f.cities.BindPlotYields(f.yields);
    f.cities.landmass_sizes[7] = 10;
    const auto* sea = f.neighbor(0);
    const auto* coast = sea;
    const auto* approach = sea;
    if (hostile) {
        for (int distance = 2; distance <= 4; ++distance) {
            coast = f.map.GetAdjacentPlot(coast->location, 0);
            plots.at(coast->index).water = f.cities.plots.at(coast->index).water = true;
            f.cities.plots.at(coast->index).landmass = 7;
            f.yields.plots.at(coast->index).terrain = 1;
            if (distance == 3) approach = coast;
        }
        f.game.player_to_index[1] = 1;
        f.processor.players[1].valid = f.processor.players[1].alive = true;
        rules.players[1].player = &f.grants.State(1).movement;
        rules.players[1].valid = rules.players[1].alive = true;
        rules.players[1].blocked_entry = {false};
        rules.relations = {2, {0}, {-1}, {false}};
        check(f.grants.InitUnit(1, 1, coast->location), "rival ship on the same coast");
    }
    auto warrior = f.add(0, 3);
    control.trackUpgrade(warrior.unit);
    group.domain = a.operations.unit.domain;
    rules.visible = [](auto, auto) { return true; };
    f.stats.player = &f.player;
    f.player.statistics = &f.stats;
    f.player.max_melee = 20;
    f.training.creation = &f.live;
    f.training.sea_domain_valid = true;
    f.city.queue.effects.units = &f.training;
    f.city.city.population = 3;
    Initialization::UnitManager units{f.player, f.training, f.pool};
    f.player.unit_manager = &units;
    AI::GrandStrategic strategy;
    player.grand_strategic_ai = &strategy;
    strategy.GetUnitProduction().Initialize(&player);
    AI::Tactical tactical;
    player.m_pkTacticalAI = &tactical;
    tactical.bindTurn(player, {unit.GetID(), warrior.unit.GetID()});
    AI::Military military;
    player.military_ai = &military;
    military.bind(player);
    BT::Manager manager;
    manager.grants = &f.grants;
    manager.Initialize(&player);
    player.behavior_trees = &manager;

    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    auto* water = map.EditAreas().Add();
    water->ChangePlotCount(hostile ? 5 : 2);
    f.builder.areas.try_emplace(water->GetID());
    for (auto* cell = f.p; ; cell = f.map.GetAdjacentPlot(cell->location, 0)) {
        f.builder.tiles.at(cell->index).area = water->GetID();
        view.SetGroupRevealed(Visibility::combined, cell->index, true);
        view.SetGroupVisibilityCount(Visibility::combined, cell->index, 1);
        if (cell == coast) break;
    }
    GameCore::Game::Climate::Manager atmosphere{f.climate, &f.yields};
    RandomEvents::Manager events{atmosphere};
    Simulation::Weather::Context weather{events};
    atmosphere.Initialize(&weather);
    GameCore::Map::Terrain::Manager terrainManager{&f.map};
    atmosphere.BindTerrain(terrainManager);
    map.terrain_manager = &terrainManager;
    GameCore::Unit::Sight::Manager unitSight{f.grants, f.yields, sight};
    f.grants.unit_sight = &unitSight;
    UnitPillage::World pillage{f.builder, f};
    GameCore::Map::Route::Builder routes{pillage, f.climate};
    harvest.routes = &routes;
    MovementOrders orders{f, a, rules, influence, &pillage};
    f.game.operations = &orders.registry;
    unit.sight = 1;
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    planner.bindSearch(pool, view, {1, 2, 1, 2});

    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_NAVAL_SUPERIORITY");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    raidTargetTypes(types);
    targets.targetTypes = &types;
    targets.relations = &rules.relations;
    GameCore::Game::GlobalParameters parameters;
    targets.EditKnowledgeBase().parameters = &parameters;
    targets.EditKnowledgeBase().m_playerArmies[0].m_armySize.resize(f.grants.types.size());
    DistrictConstruction::World sites{f.world, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, rules};
    targets.UpdateKnowledgeBase(def.Priority, player, sites, strength);
    targets.CollectTargets();
    check(targets.GetTargetList().size() == unsigned(hostile) &&
          (!hostile || targets.begin()->Location == coast->location), "only a live rival is a naval target");
    planner.Reinitialize(targets, 2);
    planner.Execute();
    auto& candidate = military.addEvaluator(def);
    candidate.Execute(0);
    check(candidate.IsValid() && candidate.GetTarget() == origin && candidate.GetRally() == f.city.GetLocation() &&
          candidate.Value().AsInt() == 100, "coastal city offers the nearest sea target");
    AI::MilitaryTest::Update(military);
    auto* op = military.EditOperation(0x10000);
    check(op && op->IsActive() && !op->IsReady() && !op->teams()[0].size(), "naval operation awaits recruits");
    const auto treeId = op->GetTreeManagerId();
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    auto* tree = manager.FindById(treeId);
    check(control.IsDoneTurn() && tree && tree->GetActionState() == BT_RUNNING &&
          tree->actions()[4] == BT_SUCCESS && tree->actions()[13] == BT_RUNNING &&
          tree->actions()[14] == BT_RUNNING && unit.GetAiController() == tree->GetControlId(),
          "the SQL tree recruits the ship and runs both naval leaves");
    if (hostile) {
        check(tree->actions()[9] == BT_RUNNING && tree->actions()[11] == BT_RUNNING &&
              tree->actions()[12] == BT_SUCCESS && op->GetTargetPoint() == coast->location &&
              op->rallyPoint() == coast->location && f.grants.occupants.GetUnitCount(coast->location, 0) == 1,
              "a visible rival redirects the team and enters the move and attack subtree");
    } else {
        check(tree->actions()[9] == BT_SUCCESS && tree->actions()[11] == BT_READY &&
              tree->actions()[12] == BT_READY && op->GetTargetPoint() == origin,
              "without an enemy ship the tree leaves the move and attack subtree idle");
    }
    check(op->IsReady() && op->GetCombatStrength() == 30 &&
          op->teams()[0].m_teamMembers == GameCore::IdList{unit.GetID()} &&
          warrior.unit.GetAiController() == UINT32_MAX && !warrior.unit.HasProcessedTurn(),
          "the melee requirement accepts the galley and excludes the warrior");
    const auto moved = std::ranges::count_if(f.events, [&](const auto& event) {
        return event.first == unit.GetID() && event.second.type == ops::EventType::inserted &&
               event.second.first == a.operations.context.move_to_id;
    });
    check(moved == 1 && unit.HasProcessedTurn() && unit.GetLocation() == approach->location &&
          group.location == approach->location && !f.grants.occupants.GetUnitCount(origin, 0) &&
          f.grants.occupants.GetUnitCount(approach->location, 0) == 1 && unit.operations.queue.empty() &&
          a.operations.unit.remaining_q8 == (hostile ? 0 : 512) && !f.gameplay.calls && f.gameplay.seed == 123,
          "one Move To either exhausts the ship approaching its rival or spends one point patrolling");
    manager.DestroyTree(treeId, tree->operationId());
    military.Uninitialize();
    manager.Uninitialize();
    unit.SetAiPlanner(nullptr);
    f.game.operations = nullptr;
    f.grants.unit_sight = nullptr;
    definitions.game.map_instance = previous;
}

void TacticalScenario::operationDistrictPillage() {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    namespace Orders = GameCore::Unit::Operations;
    const bool naval = a.operations.unit.GetDomain() == 0;
    GameCore::Definition::TargetTypeCollection types;
    raidTargetTypes(types);
    targets.targetTypes = &types;
    AI::Military military;
    player.military_ai = &military;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& op = military.install(0x10003, player);
    tree.AssignOperation(&op);
    op.editTeams().emplace_back().m_teamMembers = {unit.GetID()};
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_PILLAGE, {BT::OperationPillageData{}}};

    // The initial target must be under the actor. A canal lets a ship leave
    // that land tile, then raid it from adjacent water.
    const auto plot = f.p->index;
    auto& enemy = f.grants.State(1);
    auto& city = f.cities.players[1].cities.try_emplace(
        7, WorkerCityID{1, 7}, enemy.religion).first->second;
    city.identity.location = f.neighbor(3)->location;
    op.editTarget().Location = city.identity.location;
    f.other(3).city_id = f.plot.city_id = city.key.id;
    f.other(3).owner = f.plot.owner = 1;
    f.plot.terrain = 0;
    f.cities.plots.at(plot).water = false;
    f.defs.districts = {{301}};
    PlotYield::DistrictState district{0, true};
    f.plot.district = &district;
    ZoningDefinition definition{};
    definition.canal = naval;
    GameCore::Player::Districts ownerDistricts{{&definition, 1}, {20}};
    DistrictWork work{district, plot, 20};
    GameCore::City::Districts districts{ownerDistricts, f.yields, {&work}};
    city.queue.effects.districts = &districts;
    city.queue.districts_q8.resize(1);
    city.queue.zoning_plots = {-1};

    auto& tile = plots.at(plot);
    tile.water = false;
    tile.owner = 1;
    tile.has_city_attributes = true;
    tile.city_domains = naval ? 5 : 4;
    rules.players[1].player = &enemy.movement;
    rules.players[1].valid = rules.players[1].alive = true;
    rules.players[1].blocked_entry = {false};
    rules.relations.player_count = 2;
    rules.relations.war_types = {0};
    rules.relations.alliance_types = {-1};
    rules.relations.permanent = {false};
    group.domain = a.operations.unit.domain;
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    for (unsigned i = 0; i < plots.size(); ++i) {
        view.SetGroupRevealed(Visibility::combined, i, true);
        view.SetGroupVisibilityCount(Visibility::combined, i, 1);
    }
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    planner.bindSearch(pool, view, {1, 2, 1, 2});
    planner.Execute();
    const auto approach = naval ? f.neighbor(0)->location : origin;
    PlotCoord destination;
    check(planner.CanReach(origin, 2, true, naval, &destination) && destination == approach,
          "district approach found by formation search");

    struct Defenses : CityEndEffects {
        void StartDestroy(Id, int) override {}
        std::span<const Id> DistrictOrder(Id) const override { return {}; }
        TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
        void SignalBesieged(Id) override {}
        void NotifyBesieged(int, Id, Id) override {}
        int GarrisonHeal() const override { return 0; }
        bool IsMajor(int) const override { return false; }
        bool CanRaze(Id, int) const override { return false; }
        void ReportDamage(Id, Id, int, int) override {}
    } defenses;
    GameCore::Game::Climate::Manager climate{f.climate, &f.yields};
    GameCore::Game::RandomEvents damage{climate, f.builder, f.lifetime, f, defenses};
    Score::Player score;
    f.stats.score = &score;
    UnitPillage::World pillage{f.builder, f};
    pillage.players[0].stats = &f.stats;
    pillage.movement_cost = 1;
    pillage.at_war = [&](int a, int b) { return rules.relations.IsAtWar(a, b); };
    pillage.first_pillagable_building = [&](const auto& owner, const auto& district) {
        return damage.GetFirstPillagableBuilding(owner, district);
    };
    ImprovementEntry::Rules entry{f.builder, rules.relations, f};
    CoastalRaid::Capture capture{f.lifetime, f, f};
    unit.health.raid.SetConductRaid(naval);
    CoastalRaid::World raid{pillage, entry, capture};
    MovementOrders orders{f, a, rules, influence, &pillage, nullptr, &raid};
    f.game.operations = &orders.registry;
    AI::AiTarget target;
    target.TargetType = AI::AiTargetType(types.FindIndex("TARGET_ENEMY_PASSIVE_DISTRICT"));
    target.Location = origin;
    const_cast<AI::TargetList&>(targets.GetTargetList()).push_back(target);
    const auto calls = f.gameplay.GetCallCount();
    BT::OperationPillageCityNode::Execute(node.Data, tree, manager, player);
    std::vector<Hash> inserted;
    for (const auto& [id, event] : f.events)
        if (id == unit.GetID() && event.type == ops::EventType::inserted)
            inserted.push_back(orders.registry.GetHandlerHash(*event.first));
    const auto action = naval ? Orders::CoastalRaid::GetOperationHash() : Orders::Pillage::GetOperationHash();
    check(inserted == std::vector<Hash>{ops::move_to_hash, action} && unit.GetLocation() == approach &&
          unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.operations.queue.empty(),
          "district orders execute in sequence at the selected approach");
    check(district.pillaged && city.queue.districts_q8[0] == 15 * 256 &&
          city.queue.zoning_plots[0] == int(plot) && score.tiles_pillaged == 1 &&
          f.gameplay.GetCallCount() == calls, "district damage, repair progress and score without RNG");
    unit.SetAiPlanner(nullptr);
    tree.Uninitialize();
    f.game.operations = nullptr;
    f.commands.Uninitialize();
}

void TacticalScenario::tacticalCoastalRaids(bool scheduled) {
    namespace AI = GameCore::AI;
    GameCore::Definition::TargetTypeCollection types;
    raidTargetTypes(types);
    targets.targetTypes = &types;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    const auto approach = f.neighbor(0)->location;
    const auto* site = f.map.GetAdjacentPlot(approach, 0);
    const auto target = [&](const char* type) {
        AI::AiTarget entry;
        entry.TargetType = AI::AiTargetType(types.FindIndex(type));
        entry.Location = site->location;
        list.push_back(entry);
    };
    rules.visible = [](auto, auto) { return true; };
    auto& moving = a.operations.unit;
    if (!scheduled) {
        target("TARGET_ENEMY_IMPROVEMENT");
        planner.AddReachablePosition(approach, origin, 2, Q8{}, false);
        check(moving.GetDomain() == 0 && planner.CanReach(site->location, 2, false, 1, nullptr) &&
              !planner.CanReach(site->location, 1, false, 1, nullptr), "ship has a two-turn approach");
    }

    Score::Player score;
    f.stats.score = &score;
    UnitPillage::World pillage{f.builder, f};
    pillage.players[0].stats = &f.stats;
    pillage.movement_cost = 1;
    f.defs.improvements = {{101}};
    f.builder.definitions.resize(1);
    auto& tile = f.yields.plots.at(site->index);
    tile.improvement = f.cities.plots.at(site->index).improvement = 0;
    Movement::Relations relations;
    ImprovementEntry::Rules entry{f.builder, relations, f};
    CoastalRaid::Capture capture{f.lifetime, f, f};
    CoastalRaid::World raid{pillage, entry, capture};
    MovementOrders orders{f, a, rules, influence, &pillage, nullptr, &raid};
    auto& modifiers = unit.health.raid;
    auto* view = control.findUnit(unit.GetID());
    view->SetAIType(3);
    AI::Tactical tactical;
    check(tactical.Initialize(&player), "barbarian coastal raid controller");
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    const auto run = [&] {
        a.operations.Clear();
        moving.activity = ops::awake;
        f.events.clear();
        control.DoTurnActivate(true, f.gameplay);
        control.DoTurn(true, f.gameplay);
        check(control.IsDoneTurn() && unit.GetAiController() == UINT32_MAX && view->controller == UINT32_MAX &&
              !unit.HasProcessedTurn() && tactical.remainingUnits() == GameCore::IdList{unit.GetID()} &&
              f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
              "coastal raids release control without processing, removing or drawing RNG");
        std::vector<Hash> inserted;
        for (const auto& [id, event] : f.events)
            if (id == unit.GetID() && event.type == ops::EventType::inserted)
                inserted.push_back(orders.registry.GetHandlerHash(*event.first));
        return inserted;
    };
    f.cities.landmass_sizes[7] = 10;
    if (scheduled) {
        unit.SetAiPlanner(nullptr);
        group.domain = moving.domain;
        tile.terrain = 0;
        tile.owner = f.cities.plots.at(site->index).owner = 1;
        rules.relations = {2, {0}, {-1}, {false}};
        pillage.at_war = [&](int one, int two) { return rules.relations.IsAtWar(one, two); };
        modifiers.SetConductRaid(true);
        f.game.player_to_index[0] = 0;
        f.processor.players[0].alive = true;
        f.game.visibility = &sight;
        sight.Initialize(16, 12, true, false);
        sight.InitializePlayer(0);
        auto& visibility = sight.EditVisibility(0);
        for (auto* cell : {f.p, f.neighbor(0), site}) {
            visibility.SetGroupRevealed(Visibility::combined, cell->index, true);
            visibility.SetGroupVisibilityCount(Visibility::combined, cell->index, 1);
        }
        DistrictConstruction::World sites{f.world, {}};
        CityRangeAttack::DistrictStrength strength{f.grants, rules};
        targets.relations = &rules.relations;
        check(targets.Initialize(&player, sites, strength), "subscribe coastal target observation");
        GameCore::Formation::Movement pool{{false, true}};
        pool.Initialize(f.map);
        AI::Planning::Manager planning;
        planning.bindUnit = [&](auto& plan, auto& ship) {
            plan.bindPlacement(ship, f.grants, rules, plots);
            plan.bindSearch(pool, visibility, {1, 2, 1, 2});
        };
        check(planning.Initialize(&player), "subscribe ship planning");
        f.processor.turn = targets.GetReleaseTurn();
        const auto inserted = run();
        const std::vector<Hash> expected{ops::move_to_hash, GameCore::Unit::Operations::CoastalRaid::GetOperationHash()};
        check(list.size() == 1 && targets.begin()->Location == site->location &&
              targets.begin()->TargetType == AI::AiTargetType(types.FindIndex("TARGET_ENEMY_IMPROVEMENT")) &&
              unit.GetAiPlanner() && unit.GetAiPlanner()->CanReach(site->location, 1, false, 1, nullptr),
              "target scan and one-turn approach come from the live coast");
        check(inserted == expected && unit.GetLocation() == approach && group.location == approach &&
              !f.grants.occupants.GetUnitCount(origin, 0) && f.grants.occupants.GetUnitCount(approach, 0) == 1 &&
              tile.pillaged && score.tiles_pillaged == 1 && !moving.CanMove() && unit.operations.queue.empty(),
              "scheduled raid moves the ship and pillages exactly once");
        control.DoTurnDeactivate(true);
        targets.CollectTargets();
        check(!unit.GetAiPlanner() && !list.size() && f.gameplay.GetSeed() == seed &&
              f.gameplay.GetCallCount() == calls, "a pillaged coast drops out of the next scan without RNG");
        planning.Uninitialize();
        targets.Uninitialize();
        tactical.Uninitialize();
        f.commands.Uninitialize();
        return;
    }
    check(run().empty(), "ordinary naval unit lacks the raid ability");
    modifiers.SetConductRaid(true);
    f.cities.landmass_sizes[7] = 9;
    check(run().empty(), "small lake is excluded");
    f.cities.landmass_sizes[7] = 10;
    unit.SetAiPlanner(nullptr);
    check(run().empty(), "coastal raid needs a planner");
    unit.SetAiPlanner(&planner);
    auto& context = f.contexts.at(unit.GetID());
    const std::vector<Hash> pair{ops::move_to_hash, GameCore::Unit::Operations::CoastalRaid::GetOperationHash()};
    context.tactical_commands = false;
    check(run() == pair && unit.GetLocation() == origin && !tile.pillaged && moving.remaining_q8 == 512,
          "raid plot check follows rejected movement and both operations enforce permissions");
    context.tactical_commands = true;
    list.clear();
    target("TARGET_ENEMY_PASSIVE_DISTRICT");
    tile.impassable = true;
    unit.operations.timer = 1;
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters->modifiers == 0x10 &&
          unit.operations.queue.front().parameters->target == approach,
          "passive district issues modified approach before the live plot veto");
    unit.operations.timer = 0;
    tile.impassable = false;
    list.clear();
    target("TARGET_ENEMY_IMPROVEMENT");
    target("TARGET_ENEMY_PASSIVE_DISTRICT");
    check(run() == pair && unit.GetLocation() == approach && tile.pillaged && score.tiles_pillaged == 1 &&
          !moving.CanMove() && unit.operations.queue.empty(),
          "first raid moves and pillages, exhaustion skips the second candidate");
    tactical.Uninitialize();
    unit.SetAiPlanner(nullptr);
    f.commands.Uninitialize();
}

void TacticalScenario::tacticalRaids() {
    namespace AI = GameCore::AI;
    GameCore::Definition::TargetTypeCollection types;
    raidTargetTypes(types);
    targets.targetTypes = &types;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    auto& moving = a.operations.unit;
    const auto destination = f.neighbor(0)->location;
    auto* view = control.findUnit(unit.GetID());
    rules.visible = [](auto, auto) { return true; };
    planner.AddReachablePosition(origin, origin, 1, Q8{}, false);
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    UnitPillage::World pillage{f.builder, f};
    Score::Player score;
    f.stats.score = &score;
    pillage.players[0].stats = &f.stats;
    pillage.movement_cost = 1;
    f.defs.improvements = {{101}};
    f.builder.definitions.resize(1);
    f.plot.improvement = 0;
    f.plot.owner = -1;
    f.plot.city_id = UINT32_MAX;
    GameCore::Trade::Manager routes{f.map};
    GameCore::Congress::Manager congress;
    TradeOperations::World trade{routes, f.cities, congress, f.defs};
    MovementOrders orders{f, a, rules, influence, &pillage, &trade};
    const auto pillageAndSkip = std::vector<Hash>{GameCore::Unit::Operations::Pillage::GetOperationHash(), ops::skip_hash};

    AI::Tactical tactical;
    check(tactical.Initialize(&player), "barbarian tactical raid controller");
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    const auto target = [&](int type, PlotCoord location, const Unit* victim = nullptr) {
        AI::AiTarget entry;
        if (victim) entry.TargetId = UnitLifetime::GetComponentID(*victim);
        entry.TargetType = AI::AiTargetType(type);
        entry.Location = location;
        list.push_back(entry);
    };
    const auto run = [&] {
        a.operations.Clear();
        moving.remaining_q8 = group.remaining_q8 = 512;
        moving.activity = ops::awake;
        roster.manager.SetProcessedTurn(unit.GetID(), false);
        f.events.clear();
        control.DoTurnActivate(true, f.gameplay);
        control.DoTurn(true, f.gameplay);
        check(control.IsDoneTurn() && unit.GetAiController() == UINT32_MAX && view->controller == UINT32_MAX &&
              f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls, "raid controller release and RNG");
        std::vector<Hash> inserted;
        for (const auto& [id, event] : f.events)
            if (id == unit.GetID() && event.type == ops::EventType::inserted)
                inserted.push_back(orders.registry.GetHandlerHash(*event.first));
        return inserted;
    };
    view->SetAIType(4);
    target(2, origin);
    check(run().empty() && !unit.HasProcessedTurn() && !f.plot.pillaged, "a lone defender is deferred");
    view->SetAIType(3);
    plots.at(f.p->index).impassable = true;
    check(run().empty() && !unit.HasProcessedTurn() && !f.plot.pillaged, "placement rechecked after planning");
    plots.at(f.p->index).impassable = false;
    {
        std::vector<NpcUnitDefinition> definitions(f.grants.types.size());
        NpcPlayer npc{0, f.yields, definitions};
        GameCore::Barbarian::ClansManager clans{0, 0, 0};
        GameCore::Barbarian::Manager manager;
        manager.player = &npc;
        manager.clans = &clans;
        auto& tribe = manager.tribes.emplace_back();
        tribe.bribes.resize(2);
        f.grants.barbarians = &manager;
        f.grants.clans_active = true;
        rules.players[1].player = &f.grants.State(1).movement;
        rules.players[1].valid = rules.players[1].alive = true;
        rules.players[1].blocked_entry.resize(definitions.size());
        rules.relations = {2, {0}, {-1}, {false}};
        plots.at(f.p->index).owner = f.plot.owner = 1;
        pillage.at_war = [](int a, int b) { return a == 0 && b == 1; };
        view->SetBarbarianTribeIndex(0);
        tribe.SetPlayerBribeTurnsRemaining(npc, 1, 1);
        check(run().empty() && !unit.HasProcessedTurn() && moving.remaining_q8 == 512 &&
              !f.plot.pillaged && !score.tiles_pillaged, "live bribe blocks an already planned tactical raid");

        // Portugal's zombie exemption applies to placement, but PathValid
        // still rejects an edge leaving the bribing player's territory.
        definitions[unit.GetType()].clan_excluded = true;
        const ops::MoveExecution movement{a.operations};
        check(rules.IsValidLocation(moving, origin, 0) == 1 && !movement.GeneratePathTo(destination, 0, false).found &&
              orders.finder.path.GetBarbarianTribeIndex() == 0, "placement exemption does not waive the path check");
        definitions[unit.GetType()].clan_excluded = false;
        f.grants.clans_active = false;
        check(rules.IsValidLocation(moving, origin, 0) == 1 && movement.GeneratePathTo(destination, 0, false).found,
              "inactive mode bypasses both movement gates");
        f.grants.clans_active = true;
        tribe.ChangePlayerBribeTurnsRemaining(npc, 1, -1);
        check(rules.IsValidLocation(moving, origin, 0) == 1 && movement.GeneratePathTo(destination, 0, false).found,
              "expiry restores placement and paths without rebinding");
        view->SetBarbarianTribeIndex(-1);
        f.grants.clans_active = false;
        f.grants.barbarians = nullptr;
        plots.at(f.p->index).owner = f.plot.owner = -1;
    }
    list.clear();
    target(2, destination);
    check(run().empty() && !unit.HasProcessedTurn(), "do not leave an improvement for another improvement");
    target(2, origin);
    check(run() == pillageAndSkip && unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
          f.plot.pillaged && score.tiles_pillaged == 1 && moving.remaining_q8 == 256 && moving.activity == ops::hold,
          "next target receives XP2 pillage then skip even with zero planned movement left");
    list.clear();
    target(0, origin);
    check(run() == pillageAndSkip && unit.HasProcessedTurn() && score.tiles_pillaged == 1 &&
          moving.remaining_q8 == 512 && moving.activity == ops::hold, "stale district still skips after pillage rejection");

    routes.gold = f.defs.types.gold;
    routes.base_range = 8;
    routes.base_duration = 20;
    routes.players[0].war.insert(1);
    routes.players[0].roster = &f.player;
    auto& foreign = routes.players[1];
    foreign.roster = &f.grants.State(1);
    foreign.capacity = 1;
    sight.Initialize(16, 12, true, false);
    f.game.visibility = &sight;
    revealTraderMap(f, routes);
    const Trade::CityID from{1, 3}, to{1, 4};
    for (const auto& [key, plot] : {std::pair{from, f.map.GetPlotIndex(destination)}, std::pair{to, f.neighbor(1)->index}}) {
        auto& roster = f.cities.players[key.owner].cities;
        auto& record = roster.try_emplace(key.id, key, f.grants.State(key.owner).religion).first->second;
        record.identity.location = f.map.GetPlotXY(plot);
        record.EditTrade().plot = plot;
    }
    f.grants.types[2].layer = 1;
    f.grants.types[2].trader = true;
    auto& trader = *f.grants.InitUnit(1, 2, destination);
    check(routes.StartRoute(trader.trade, from, to, -1), "foreign trader on an active route");
    // Plunder precedes district pillage in the stock list, regardless of target order.
    target(1, destination);
    trader.trade.IncrementPlunderImmunity(2);
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.GetLocation() == destination && unit.HasProcessedTurn() &&
          tactical.remainingUnits().empty() && routes.CountOutgoingRoutes(1) == 1 && !trader.operations.IsDelayedDeath() &&
          !f.player.treasury.GetGoldBalance(), "movement succeeds but immunity blocks the command");
    trader.trade.DecrementPlunderImmunity(2);
    check(run().empty() && unit.HasProcessedTurn() && tactical.remainingUnits().empty() && !moving.CanMove() &&
          !routes.CountOutgoingRoutes(1) && trader.operations.IsDelayedDeath() &&
          !f.grants.occupants.GetUnitCount(destination, 1) && f.player.treasury.GetGoldBalance() == 50 * 256,
          "plunder on the current tile removes the route and trader and awards gold");

    // Chase uses the last reachable low-priority target. The first would keep us at destination.
    list.clear();
    f.processor.players[1].valid = true;
    rules.players[1].player = &foreign.roster->movement;
    rules.players[1].valid = rules.players[1].alive = true;
    rules.relations.player_count = 2;
    rules.relations.war_types = {0};
    rules.relations.alliance_types = {-1};
    rules.relations.permanent = {false};
    const auto near = f.map.GetAdjacentPlot(destination, 0)->location;
    const auto far = f.neighbor(3)->location;
    auto& first = *f.grants.InitUnit(1, 0, near);
    auto& last = *f.grants.InitUnit(1, 0, far);
    target(5, near, &first);
    target(5, far, &last);
    view->SetAIType(4); // Deferred by Attack Low Priority, still eligible for Chase Target.
    planner.Reinitialize(targets, 2);
    planner.AddReachablePosition(destination, destination, 1, Q8{2}, false);
    planner.AddReachablePosition(origin, destination, 1, Q8{1}, false);
    planner.AddReachablePosition(near, destination, 2, Q8{}, false);
    planner.AddReachablePosition(far, origin, 2, Q8{}, false);
    auto& blocker = *f.grants.InitUnit(0, 0, origin);
    roster.manager.SetProcessedTurn(blocker.GetID(), true);
    check(run().empty() && !unit.HasProcessedTurn() && unit.GetLocation() == destination &&
          tactical.remainingUnits() == GameCore::IdList{unit.GetID()}, "same-layer friendly blocks the chase");
    f.grants.Set(blocker, f.neighbor(4)->location, 0);
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.GetLocation() == origin &&
          unit.HasProcessedTurn() && !moving.CanMove() && tactical.remainingUnits().empty(),
          "chase the second two-turn target via the first empty one-turn plot");

    // A moved civilian still has a stale target record. Reachability tests its live position.
    list.clear();
    view->SetAIType(3);
    const auto current = f.neighbor(2)->location;
    auto& civilian = *f.grants.InitUnit(1, 1, current);
    target(4, destination, &civilian);
    planner.Reinitialize(targets, 2);
    planner.AddReachablePosition(current, origin, 2, Q8{}, false);
    civilian.operations.delayed_death = true;
    check(run().empty() && !unit.HasProcessedTurn(), "delayed-death civilian is skipped");
    civilian.operations.delayed_death = false;
    auto& context = f.contexts.at(unit.GetID());
    context.tactical_commands = false;
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.GetLocation() == origin &&
          unit.HasProcessedTurn() && !moving.CanMove() && tactical.remainingUnits().empty(),
          "operation permission rejection still exhausts the melee attacker");
    context.tactical_commands = true;
    unit.operations.timer = 1;
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.HasProcessedTurn() &&
          unit.operations.queue.size() == 1 && unit.operations.queue.front().parameters->modifiers == 0x10 &&
          unit.operations.queue.front().parameters->target == destination && unit.GetLocation() == origin,
          "busy attacker retains the recorded location and attack modifier");
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.GetLocation() == destination &&
          unit.HasProcessedTurn() && !moving.CanMove() && tactical.remainingUnits().empty() &&
          civilian.GetLocation() == current && !civilian.operations.IsDelayedDeath(),
          "move to the recorded target without capturing the relocated civilian");

    // With no attack positions the rampaging unit still pursues a known target.
    GameCore::Barbarian::Manager barbarians;
    auto& tribe = barbarians.tribes.emplace_back();
    tribe.index = 0;
    tribe.rampage_target = 1;
    f.grants.barbarians = &barbarians;
    view->SetBarbarianTribeIndex(0);
    list.clear();
    target(5, near, &first);
    planner.Reinitialize(targets, 2);
    unit.operations.timer = 1;
    check(run() == std::vector<Hash>{ops::move_to_hash} && unit.HasProcessedTurn() && !moving.CanMove() &&
          tactical.remainingUnits().empty() && unit.GetLocation() == destination && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().flags == 0 && unit.operations.queue.front().parameters->modifiers == 0x10 &&
          unit.operations.queue.front().parameters->target == near, "rampage queues a melee attack with parameter modifier 16");
    f.grants.barbarians = nullptr;
    tactical.Uninitialize();
    unit.SetAiPlanner(nullptr);
    f.commands.Uninitialize();
}

void TacticalScenario::tacticalCleanup() {
    using GameCore::AI::TacticalTurnTest;
    using GameCore::Unit::Commands::Delete;
    auto other = f.add(0, 3);
    f.grants.Set(other.unit, origin, 0);
    control.trackUpgrade(other.unit);
    const auto first = unit.GetID(), second = other.unit.GetID();
    MovementOrders orders{f, a, rules, influence};
    GameCore::Rules::Players::Shared::Instance otherRules{
        f.map, other.operations.formation->formation, f.roster.units, 0, 0};
    otherRules.players = rules.players;
    otherRules.definitions = rules.definitions;
    GameCore::AI::Planning::Instance otherPlanner;
    otherPlanner.bindPlacement(other.unit, f.grants, otherRules, plots);
    MovementOrders otherOrders{f, other, otherRules, influence};
    check(&rules.formation() != &otherRules.formation() &&
          &a.operations.moves->placement_rules->formation() == f.roster.GetFormation(first) &&
          &other.operations.moves->placement_rules->formation() == f.roster.GetFormation(second),
          "blocked actors retain their own live formations");
    UnitOwner::Manager owners{f.lifetime, f.live, f, f, f.military.experience};
    DismissalCommands::State dismissal{owners, {}};
    f.commands.worlds.dismissal = &dismissal;
    f.commands.Initialize();
    const auto request = Delete::MakeRequest(f.commands);
    UnitCommands::Actor actor{a.operations, unit};
    check(f.commands.CanStart(actor, request), "ordinary unit can be dismissed");
    unit.health.damage = 1;
    check(!f.commands.CanStart(actor, request), "damage rejects a validated Delete request");

    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    GameCore::Unit::Sight::Manager vision{f.grants, f.yields, sight};
    f.grants.unit_sight = &vision;
    const auto& view = sight.GetVisibility(0);
    for (auto* member : {&unit, &other.unit}) {
        member->sight = 1;
        vision.UpdateMap(*member, origin, true);
    }
    check(view.GetVisibilityCount(origin) == 2 && f.grants.layer_zero_counts.at(f.p->index) == 2,
          "both stacked units contribute sight and occupancy");

    std::vector<Hash> searches, deaths;
    for (auto& plot : f.yields.plots) plot.impassable = true;
    f.grants.plot = [&](const Unit& subject, const auto&) {
        if (searches.empty() || searches.back() != subject.GetID()) searches.push_back(subject.GetID());
        return Initialization::PlacementPlot{};
    };
    f.cities.dispatch = [&](FoundCity::Step step, auto*, auto* dying, Int) {
        if (step != FoundCity::Step::delayed_death) return;
        check(searches == std::vector<Hash>{first, second}, "all alternate searches precede the first Delete");
        deaths.push_back(dying->GetID());
    };
    GameCore::AI::Tactical tactical;
    tactical.bindTurn(player, {});
    auto& slot = f.config.slots[0];
    slot.status = 3;
    TacticalTurnTest::deactivate(tactical);
    slot.status = 1;
    f.grants.types[0].spy = true;
    TacticalTurnTest::deactivate(tactical);
    f.grants.types[0].spy = false;
    f.grants.types[0].trader = true;
    TacticalTurnTest::deactivate(tactical);
    f.grants.types[0].trader = false;
    unit.operations.delayed_death = other.unit.operations.delayed_death = true;
    TacticalTurnTest::deactivate(tactical);
    unit.operations.delayed_death = other.unit.operations.delayed_death = false;
    check(searches.empty() && deaths.empty(), "human, spy, trader and delayed-death units skip stack repair");
    TacticalTurnTest::deactivate(tactical);
    check(deaths == std::vector<Hash>{first, second} && f.player.GetCount() == 0 &&
          f.roster.units.empty() && f.roster.formations.empty() && control.units.empty(),
          "direct Delete removes both stranded units in slot order, including the injured one");
    check(f.grants.occupants.GetUnits(origin).empty() && !f.grants.layer_zero_counts.at(f.p->index) &&
          !view.GetVisibilityCount(origin) && !view.GetVisibilityCount(f.neighbor(0)->location) &&
          view.IsRevealed(origin) && !f.gameplay.calls && f.gameplay.seed == 123,
          "stack removal clears live occupancy and overlapping sight while preserving exploration and RNG");
    f.grants.unit_sight = nullptr;
    f.commands.Uninitialize();
}

void TacticalScenario::tacticalWander() {
    namespace AI = GameCore::AI;
    auto& cells = influence.bindMap(f.map);
    const PlotCoord hostile{11, 6};
    check(f.grants.InitUnit(1, 0, hostile), "foreign occupant on the fifth ring");
    const auto id = unit.GetID();
    const auto first = f.neighbor(0)->location;
    const auto second = f.neighbor(1)->location;
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    rules.players[1].player = &f.grants.State(1).movement;
    rules.players[1].valid = rules.players[1].alive = true;
    rules.relations = {2, {0}, {-1}, {false}};
    rules.visible = [&view](int, PlotCoord p) { return view.IsVisible(p); };
    MovementOrders orders{f, a, rules, influence};
    const auto offer = [&](PlotCoord plot, unsigned turn = 1) {
        planner.AddReachablePosition(plot, origin, turn, Q8{1}, false);
    };
    const std::vector<NpcUnitDefinition> types;
    NpcPlayer npc{0, f.yields, types};
    GameCore::Barbarian::Manager barbarians;
    barbarians.player = &npc;
    f.grants.barbarians = &barbarians;
    auto& tribe = barbarians.tribes.emplace_back();
    tribe.camp = origin;
    tribe.SetAlive(false);
    auto disconnect = BindCampLocation(f.game, &barbarians);
    AI::Tactical tactical;
    auto& slot = f.config.slots[0];
    slot.status = 1;
    const auto configure = [&](int leader, Hash level) {
        if (tactical.IsInitialized()) tactical.Uninitialize();
        slot.level = level;
        slot.leader = GameCore::Definitions::GetLeaderDefinitions().At(leader)->GetTypeHash();
        check(tactical.Initialize(&player), "wander priorities");
    };
    const auto run = [&](int timer = 1, int moves = 512) {
        a.operations.Clear();
        unit.operations.timer = timer;
        roster.manager.SetProcessedTurn(id, false);
        a.operations.unit.remaining_q8 = moves;
        f.roster.UpdateAttributes(*a.operations.unit.formation, f);
        a.operations.unit.activity = ops::awake;
        control.DoTurnActivate(true, f.gameplay);
        control.DoTurn(true, f.gameplay);
        check(unit.GetAiController() == UINT32_MAX && tactical.remainingUnits() == GameCore::IdList{id} &&
              tactical.usedUnits().empty(), "wander releases control without erasing the recruited ID");
    };
    const auto queued = [&](PlotCoord target, int flags) {
        return unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.operations.queue.size() == 1 &&
               unit.operations.queue.front().flags == flags && unit.operations.queue.front().parameters &&
               unit.operations.queue.front().parameters->target == target;
    };
    configure(1, Initialization::barbarian);
    auto* agent = control.findUnit(id);
    agent->SetAIType(3);
    run();
    check(!unit.HasProcessedTurn() && a.operations.unit.CanMove(), "no camp assignment");
    agent->SetBarbarianTribeIndex(0);
    run();
    check(!unit.HasProcessedTurn() && unit.operations.queue.empty(), "dead tribe leaves moves intact");
    tribe.SetAlive(true);
    auto& units = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    check(!units.size(), "temporary wander role definition");
    auto warrior = std::make_unique<GameCore::Definition::Unit>();
    warrior->SetUnitType("UNIT_WARRIOR");
    warrior->SetCollectionIndex(0);
    units.push_back(std::move(warrior));
    agent->SetAIType(2);
    run();
    check(!unit.HasProcessedTurn() && a.operations.unit.CanMove(), "role two cannot wander around a camp");
    agent->SetAIType(3);
    run(1, 0);
    check(!unit.HasProcessedTurn() && !f.gameplay.calls, "exhausted unit skips wander");

    offer(origin);
    offer(f.neighbor(2)->location);
    offer(f.neighbor(3)->location, 2);
    offer(hostile);
    f.yields.plots.at(f.map.GetPlotIndex(hostile)).city_id = 42;
    offer({12, 6});
    f.other(3).city_id = f.yields.plots.at(f.map.GetPlotIndex({12, 6})).city_id = 42;
    run();
    check(queued(origin, 0x1000) && !f.gameplay.calls,
          "friendly and enemy occupants, wrong city, second turn and radius six leave only the camp fallback");
    f.other(0).city_id = f.other(1).city_id = 42;
    cells.at(f.neighbor(1)->index) = 1;
    view.SetGroupRevealed(Visibility::combined, f.neighbor(1)->index, true);
    offer(first);
    offer(second);
    run();
    check(queued(second, 0) && f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u,
          "camp roll selects index one despite weights four and one");
    disconnect();
    GameCore::FreeCities::Manager free{&npc};
    free.cities.emplace_back().location = origin;
    disconnect = BindCampLocation(f.game, &free);
    configure(2, Initialization::free_cities);
    f.other(1).city_id = 43;
    run();
    check(queued(first, 0) && f.gameplay.calls == 2 && f.gameplay.seed == 1476151025u,
          "Free Cities resolves the indexed center and consumes a singleton draw");
    disconnect();

    configure(0, Religion::minor_level);
    agent->SetAIType(2);
    unit.SetAiPlanner(nullptr);
    auto& cities = f.cities.players.at(0).cities;
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(cities.Slots());
    run();
    check(!unit.HasProcessedTurn() && a.operations.unit.CanMove() && unit.operations.queue.empty() &&
          f.gameplay.calls == 2, "city-state without a city skips the entire priority");
    heldCities.Swap(cities.Slots());
    // Wander retains the ID and exhausts movement. Heal would erase it and
    // leave the busy unit's movement intact even though both queue Fortify.
    view.SetGroupRevealed(Visibility::combined, f.neighbor(1)->index, false);
    const auto fallback = [&] {
        run();
        check(unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.operations.queue.size() == 1 &&
              unit.operations.queue.front().runtime_id == orders.registry.GetHandlerIDFromHash(Fortify::fortify_hash) &&
              f.gameplay.calls == 2, "rejected healing falls through to city fortification without a draw");
    };
    fallback();
    unit.health.damage = 1;
    a.operations.unit.embarked = true;
    fallback();
    a.operations.unit.embarked = false;
    cells.at(f.p->index) = 1;
    fallback();
    cells.at(f.p->index) = 0;
    unit.health.damage = 0;
    view.SetGroupRevealed(Visibility::combined, f.neighbor(1)->index, true);
    run();
    check(queued(second, 0x1000) && f.gameplay.calls == 2, "radius three finds the revealed alternate");
    unit.SetAiPlanner(&planner);
    planner.Reinitialize(targets, 1);
    offer(first);
    offer(second);
    // Keep the adjacent unit as an occupancy blocker until the city-state unlocks corps.
    f.costs.SetCorpsArmyUnlockCivic(true, true, 55);
    f.training.has_civic = [](Int civic) { return civic != 55; };
    auto blocker = f.add(0, 0);
    view.SetGroupVisibilityCount(Visibility::combined, f.neighbor(1)->index, 1);
    run(0);
    check(unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.GetLocation() == second &&
          group.location == second && !f.grants.occupants.GetUnitCount(origin, 0) &&
          f.grants.occupants.GetUnitCount(second, 0) == 1 && blocker.unit.GetLocation() == first &&
          f.gameplay.calls == 3 && f.gameplay.seed == 1668141782u,
          "city wander rechecks live occupancy and moves across the city boundary");
    planner.Reinitialize(targets, 1);
    offer(origin);
    cells.at(f.neighbor(1)->index) = 0;
    f.contexts.at(id).move_disabled = true;
    run(0);
    check(unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.GetLocation() == second &&
          unit.operations.queue.empty() && f.gameplay.calls == 4 && f.gameplay.seed == 864299351u,
          "permission rejection consumes the selected order and its draw");

    // A stale serial still names the same live slot. Rejecting the fallback
    // MoveTo must not cause a Fortify retry or a random draw.
    unit.SetAiPlanner(nullptr);
    view.SetGroupRevealed(Visibility::combined, f.map.GetPlotIndex(f.city.GetLocation()), true);
    f.contexts.at(id).move_disabled = false;
    run();
    check(queued(f.city.GetLocation(), 0x1000) && f.gameplay.calls == 4,
          "city fallback includes the center without a draw");
    a.operations.Clear();
    f.contexts.at(id).move_disabled = true;
    roster.manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = group.remaining_q8 = 512;
    const GameCore::IdList ids{UINT32_MAX, id ^ 0x10000u};
    tactical.bindTurn(player, ids);
    slot.level = Initialization::major;
    agent->SetAIType(4);
    agent->SetBarbarianTribeIndex(42);
    AI::TacticalTurnTest::wander(tactical);
    check(!unit.HasProcessedTurn() && a.operations.unit.CanMove() && unit.operations.queue.empty() &&
          f.gameplay.calls == 4, "major assigned-city orders remain external");
    slot.level = Religion::minor_level;
    agent->SetBarbarianTribeIndex(-1);
    agent->SetAIType(1);
    AI::TacticalTurnTest::wander(tactical);
    check(!unit.HasProcessedTurn() && a.operations.unit.CanMove(), "city wander skips missing and low-role units");
    agent->SetAIType(4);
    AI::TacticalTurnTest::wander(tactical);
    check(unit.HasProcessedTurn() && !a.operations.unit.CanMove() && unit.GetLocation() == second &&
          unit.operations.queue.empty() && tactical.remainingUnits() == ids && tactical.usedUnits().empty() &&
          f.gameplay.calls == 4 && f.gameplay.seed == 864299351u,
          "minor role four ignores the missing assignment and finishes the live slot on rejection without a draw");
    units.clear();
    tactical.Uninitialize();
}

void unitControllerStartup(Fixture& f) {
    namespace AI = GameCore::AI;
    auto& player = f.game.players[2];
    auto& slot = f.config.slots[2];
    player.game = &f.game;
    player.id = 2;
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    AI::Control::Manager control;
    AI::Homeland homeland;
    AI::Tactical tactical;
    player.ai_control = &control;
    player.m_pkHomelandAI = &homeland;
    player.m_pkTacticalAI = &tactical;
    slot.SetAsAI();
    slot.level = Initialization::major;
    player.InitializeAiSystems();
    slot.SetAsHuman();
    slot.level = Religion::minor_level;
    player.InitializeAiSystems();
    check(!influence.boundTo(player) && !control.IsInitialized() && !homeland.IsInitialized() && !tactical.IsInitialized(),
          "external players never register automated unit orders");
    slot.SetAsAI();
    player.InitializeAiSystems();
    player.InitializeAiSystems();
    check(influence.boundTo(player) && control.IsInitialized() && control.owner == &player && control.m_syncArchive.GetID() == UINT32_MAX &&
          &player.GetHomelandAI() == &homeland && &player.GetTacticalAI() == &tactical &&
          control.controllers.size() == 2 && control.Find(0x10000) && control.Find(0x20001) &&
          control.Find(0x10000)->run_priority == AI::Control::ControlPriority{0} &&
          control.Find(0x20001)->run_priority == AI::Control::ControlPriority{1} &&
          control.update.size() == 2 && control.finish.size() == 2 && player.GetSignals().do_turn.size() == 2 &&
          !player.GetSignals().turn_deactivate.Empty(), "minor startup registers both receivers once in native order");
    AI::Homeland other;
    AI::Tactical otherTactical;
    check(!other.Initialize(&player) && !otherTactical.Initialize(&player) && control.controllers.size() == 2 &&
          player.GetSignals().do_turn.size() == 2, "another receiver cannot steal a live player binding");
    auto poll = player.GetSignals().do_turn.back();
    auto finish = control.finish.front();
    player.initialized = true;
    f.game.UninitializePlayerInstance(2);
    check(!player.influence_map && !influence.boundTo(player) && !player.player_signals && !player.ai_control && !player.m_pkHomelandAI && !player.m_pkTacticalAI &&
          !homeland.IsInitialized() && !tactical.IsInitialized() && !control.IsInitialized() &&
          control.controllers.empty() && control.update.empty() && control.finish.empty() && poll(1),
          "player shutdown disconnects cached slots before destroying its signals");
    finish(0);
    player.ai_control = &control;
    player.m_pkHomelandAI = &homeland;
    player.m_pkTacticalAI = &tactical;
    player.InitializeAiSystems();
    check(player.GetSignals().do_turn.size() == 2 && control.controllers.size() == 2 && poll(1),
          "a stale poll cannot target a new registration at the same address");
    homeland.Uninitialize();
    check(player.GetSignals().do_turn.size() == 1 && control.update.size() == 1 && control.finish.size() == 1 &&
          control.controllers.size() == 1 && !player.GetSignals().turn_deactivate.Empty(),
          "Homeland release preserves Tactical and its deactivation slot");
    check(!control.Find(0x10000) && control.Find(0x20001) && homeland.Initialize(&player) &&
          control.Find(0x30000) && !control.Find(0x10000) && control.Find(0x20001) &&
          control.controllers.size() == 2, "Homeland reuses its slot without replacing Tactical");
    homeland.Uninitialize();
    tactical.Uninitialize();
    control.Uninitialize();
}

// Stock entries from Base tactics.xml and XP2 expansion1_leaders.xml.
// Collection indexes intentionally differ from AllowedMoves.Value.
void tacticalTurns(sqlite3* db, Fixture& f, Actor& a, GameCore::AI::GlobalAi& global) {
    namespace AI = GameCore::AI;
    using namespace GameCore::Definition;
    using Priority = AI::Control::ControlPriority;
    Test::loadTacticalRules(db);
    auto& moves = const_cast<AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    auto& leaders = const_cast<LeaderCollection&>(GameCore::Definitions::GetLeaderDefinitions());
    global.Initialize();
    unitControllerStartup(f);
    std::make_unique<TacticalScenario>(2)->tacticalRaids();
    std::make_unique<TacticalScenario>(2)->militaryFormations();
    std::make_unique<TacticalScenario>(2, 1)->supportFormations();
    std::make_unique<TacticalScenario>(2)->settlerFormation();
    std::make_unique<TacticalScenario>(2, 0, true)->tacticalCoastalRaids();
    std::make_unique<TacticalScenario>(2, 0, true)->tacticalCoastalRaids(true);
    for (const bool naval : {false, true})
        std::make_unique<TacticalScenario>(2, 0, naval)->operationDistrictPillage();
    auto& player = f.game.players[0];
    auto& control = player.GetAiControlManager();
    control.owner = &player;
    control.players = f.game.player_view.storage;
    control.initialized = true;
    f.game.allocation = {0};
    player.ever_alive = true;
    auto& slot = f.config.slots[0];
    auto& unit = a.unit;
    const auto id = unit.GetID();
    control.findUnit(id)->SetAIType(4);
    const auto playerPolls = player.GetSignals().do_turn.size();
    const auto updates = control.update.size();
    const auto finishes = control.finish.size();
    const auto controllers = control.controllers.size();
    AI::Tactical tactical;
    const auto configure = [&](int leader, Hash level, std::vector<int> expected) {
        slot.level = level;
        slot.leader = leaders.At(leader)->GetTypeHash();
        check(tactical.Initialize(&player) && tactical.Initialize(&player) && tactical.IsInitialized() &&
              &player.GetTacticalAI() == &tactical && control.controllers.size() == controllers + 1 &&
              control.controllers.at(controllers).run_priority == Priority{1} && player.GetSignals().do_turn.size() == playerPolls + 1 &&
              !player.GetSignals().turn_activate.Empty() && !player.GetSignals().turn_end.Empty() &&
              control.update.size() == updates + 1 && control.finish.size() == finishes + 1 &&
              !player.GetSignals().turn_deactivate.Empty(),
              "one tactical controller and four subscriptions");
        std::vector<int> actual;
        for (const auto& move : tactical.priorities())
            if (move.GetType() != AI::MoveType{-1}) actual.push_back(int(move.GetType()));
        check(actual == expected, "SQL tactical order uses favored row IDs and definition indexes");
    };
    configure(0, Religion::minor_level, {17, 1, 0, 2, 4, 10, 15, 3, 6, 7, 12});
    tactical.bindTurn(player, {id});
    player.roster->manager.SetProcessedTurn(id, false);
    check(!AI::TacticalTurnTest::horde(tactical) && !unit.HasProcessedTurn(), "absent zombie role skips the search");
    auto& xp = f.xp(unit);
    xp.Reset();
    xp.can_promote = true;
    unit.health.damage = 60;
    player.roster->manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = 0;
    unit.operations.queue.emplace_back(a.operations.context.skip_id, 0, ops::awake, -1);
    slot.status = 3;
    check(tactical.DoTurn(Priority{1}) && !unit.HasProcessedTurn(), "human orders remain external");
    slot.status = 1;
    slot.level = Initialization::major;
    check(tactical.DoTurn(Priority{1}) && !unit.HasProcessedTurn(), "major orders remain external");
    slot.level = Religion::minor_level;
    check(tactical.DoTurn(Priority{2}) && !unit.HasProcessedTurn(), "tactical priority mismatch");
    int polls = 0;
    control.update.emplace_back([&](int priority) {
        if (priority != 1) return true;
        ++polls;
        check(unit.HasProcessedTurn() && unit.GetAiController() == control.controllers.at(controllers).GetID(),
              "controller retained across retry until all listeners complete");
        return polls > 1;
    });
    control.DoTurnActivate(true, f.gameplay);
    check(!unit.HasProcessedTurn() && !unit.operations.queue.empty(), "activation establishes priorities without orders");
    control.DoTurn(true, f.gameplay);
    check(polls == 2 && control.IsDoneTurn() && unit.operations.queue.empty() && xp.can_promote &&
          unit.promotions.empty() && tactical.remainingUnits().empty() && unit.GetAiController() == UINT32_MAX &&
          control.findUnit(id)->controller == UINT32_MAX, "rejected tactical promotion still consumes the assignment");
    control.update.pop_back();
    player.roster->manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = 256;
    control.DoTurnActivate(false, f.gameplay);
    control.DoTurnDeactivate(true);
    check(xp.HasPromotion(0) && !xp.HasPromotion(1) && unit.health.damage == 10 && unit.HasProcessedTurn() &&
          !a.operations.unit.CanMove() && tactical.remainingUnits().empty() && unit.GetAiController() == UINT32_MAX &&
          !f.gameplay.calls, "deactivation drains pending tactical priorities and promotes the first tied unit");

    auto& influence = player.GetInfluenceMap();
    auto& cells = player.influence_map->bindMap(f.map);
    const auto origin = unit.GetLocation();
    const auto destination = f.neighbor(1)->location;
    GameCore::Rules::Players::Shared::Instance rules{f.map, a.operations.formation->formation, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    MovementOrders orders{f, a, rules, influence};
    auto& moving = a.operations.unit;
    auto& danger = cells.at(f.map.GetPlotIndex(origin));
    const auto minorTurn = [&](int damage, int influenceValue, int movement = 512) {
        player.roster->manager.SetProcessedTurn(id, false);
        moving.activity = ops::awake;
        moving.remaining_q8 = movement;
        unit.operations.timer = 1;
        unit.health.damage = damage;
        danger = influenceValue;
        control.DoTurnActivate(true, f.gameplay);
        control.DoTurn(true, f.gameplay);
        check(unit.GetAiController() == UINT32_MAX && !f.gameplay.calls &&
              moving.remaining_q8 == movement && unit.GetLocation() == origin,
              "busy city-state orders leave position, movement and RNG unchanged");
    };
    const auto healTurn = [&](int damage, int influenceValue, int movement = 512) {
        minorTurn(damage, influenceValue, movement);
        check(unit.health.damage == damage, "ordering healing does not apply it immediately");
    };
    const auto available = [&] {
        return !unit.HasProcessedTurn() && tactical.remainingUnits() == GameCore::IdList{id} &&
               unit.operations.queue.empty();
    };
    // Both Promotion and Heal apply. The promotion leaves movement and damage,
    // so only removal from the turn list prevents a second order.
    xp.Reset();
    xp.ChangePromoteNoFinishMoves(1);
    xp.can_promote = true;
    minorTurn(60, 0);
    check(xp.HasPromotion(0) && !xp.can_promote && unit.health.damage == 10 &&
          unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.empty(),
          "promotion takes precedence over healing even when moves remain");
    healTurn(10, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().runtime_id == orders.registry.GetHandlerIDFromHash(Fortify::fortify_hash),
          "the same unit can fortify for its residual damage on the next turn");
    a.operations.Clear();
    // Exhaustion prevents the later Wander Near City order at 0x2199361.
    // Heal itself never checks movement.
    healTurn(0, 0, 0);
    check(available(), "undamaged units remain available");
    moving.embarked = true;
    healTurn(1, 0, 0);
    check(available(), "embarked units cannot heal");
    moving.embarked = false;
    healTurn(1, 1, 0);
    check(available(), "any positive influence blocks healing even below the retreat threshold");
    healTurn(1, -1, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().runtime_id == orders.registry.GetHandlerIDFromHash(Fortify::fortify_hash),
          "one damage at negative influence schedules fortification even without movement");
    a.operations.Clear();
    moving.domain = 0;
    healTurn(20, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().runtime_id == orders.registry.GetHandlerIDFromHash(ops::skip_hash),
          "ships on owned plots skip the turn");
    f.plot.owner = -1;
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{.water = true}; };
    healTurn(20, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.empty(),
          "successful naval placement submits a default request, clearing the previous order");
    auto& cities = f.cities.players.at(0).cities;
    auto& tied = cities.try_emplace(43, WorkerCityID{0, 43}, f.player.religion).first->second;
    tied.identity.location = destination;
    const auto savedPlots = f.yields.plots;
    for (auto& plot : f.yields.plots) plot.impassable = true;
    healTurn(20, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().runtime_id == orders.registry.GetHandlerIDFromHash(ops::move_to_hash) &&
          !unit.operations.queue.front().flags && unit.operations.queue.front().parameters->target == f.city.GetLocation(),
          "failed naval placement issues an unflagged move to the first of two tied cities");
    cities.erase(43);
    f.yields.plots.at(f.map.GetPlotIndex(destination)).impassable = false;
    f.grants.plot = [](const auto&, const auto&) {
        return Initialization::PlacementPlot{.revealed = true, .water = true};
    };
    auto alternate = f.city.GetLocation();
    check(f.grants.IsValidLocation(unit, alternate, 0x10, &alternate, INT32_MAX) == 2 && alternate == destination,
          "one revealed alternate naval placement");
    healTurn(20, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.empty(),
          "alternate naval placement clears the previous move without ordering a move to the alternate");
    f.plot.owner = 0;
    healTurn(20, 0);
    check(unit.operations.queue.size() == 1, "an owned plot supplies a pending skip");
    f.plot.owner = -1;
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(cities.Slots());
    healTurn(20, 0);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.operations.queue.empty(),
          "a ship with no home city submits the default request and clears its pending skip");
    heldCities.Swap(cities.Slots());
    std::ranges::copy(savedPlots, f.yields.plots.begin());
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
    f.plot.owner = 0;
    moving.domain = 2;
    tactical.Uninitialize();

    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    std::vector<GameCore::Map::Plot::Instance> views;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    views.reserve(plots.size());
    for (unsigned i = 0; i < plots.size(); ++i) {
        views.emplace_back(terrain, *f.map.GetPlot(i));
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::Game::Fallout::Manager fallout{f.map};
    fallout.plots.resize(plots.size());
    player.influence_map->bindMovement(views, fallout);
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, *player.external_targets, 1);
    unit.SetAiPlanner(&planner);
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    configure(1, Initialization::barbarian, {16, 1, 5, 4, 14, 13, 9, 8, 2, 0, 3, 7, 11});
    cells.at(f.map.GetPlotIndex(origin)) = 100;
    unit.health.damage = 49;
    a.operations.unit.remaining_q8 = 512;
    a.operations.unit.activity = ops::awake;
    player.roster->manager.SetProcessedTurn(id, false);
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(!unit.HasProcessedTurn() && tactical.remainingUnits() == GameCore::IdList{id} &&
          unit.GetAiController() == UINT32_MAX, "barbarian with less than half damage stays available");

    // Defend Camps is index 5 in this catalog, despite AllowedMoves.Value being 8.
    TargetTypeCollection targetTypes;
    for (auto name : {"TARGET_BARBARIAN_CAMP", "TARGET_GOODY_HUT", "TARGET_HIGH_PRIORITY_UNIT",
                      "TARGET_TRADER", "TARGET_RELIGIOUS_CIVILIAN"}) {
        auto row = std::make_unique<TargetType>();
        row->SetCollectionIndex(targetTypes.size());
        row->SetTargetType(name);
        targetTypes.push_back(std::move(row));
    }
    auto& targets = *player.external_targets;
    const auto* previousTypes = std::exchange(targets.targetTypes, &targetTypes);
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    auto& tile = f.yields.plots.at(f.map.GetPlotIndex(destination));
    const auto oldTile = tile;
    const auto oldDefinitions = f.builder.definitions.size();
    tile.owner = player.id;
    tile.improvement = oldDefinitions;
    f.builder.definitions.emplace_back().camp = true;
    AI::AiTarget camp;
    camp.TargetType = AI::AiTargetType{1};
    camp.Location = destination;
    list.push_back(camp);
    const auto defend = [&] {
        control.DoTurnActivate(true, f.gameplay);
        control.DoTurn(true, f.gameplay);
    };
    unit.operations.timer = 1;
    defend();
    check(!unit.HasProcessedTurn() && unit.operations.queue.empty(), "ignore non-camp targets");
    list.begin()->TargetType = AI::AiTargetType{0};
    control.findUnit(id)->SetAIType(3);
    defend();
    check(tactical.remainingUnits() == GameCore::IdList{id} && !unit.HasProcessedTurn() &&
          unit.operations.queue.empty(), "recruited unit lacks the defense role");
    control.findUnit(id)->SetAIType(4);
    planner.Reinitialize(targets, 1);
    planner.AddReachablePosition(destination, origin, 4, Q8{}, false);
    defend();
    check(!unit.HasProcessedTurn() && unit.operations.queue.empty() && a.operations.unit.remaining_q8 == 512,
          "a four-turn approach is too late");
    planner.AddReachablePosition(destination, origin, 3, Q8{}, false);
    defend();
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.GetAiController() == UINT32_MAX &&
          !a.operations.unit.GetMovesRemaining() && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().flags == 0x10 && unit.operations.queue.front().parameters->target == destination &&
          tile.GetOwner() == player.id && !f.gameplay.calls,
          "three turns with zero moves on arrival qualifies and exhausts the defending unit");
    a.operations.Clear();
    player.roster->manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = 512;
    a.operations.unit.activity = ops::awake;
    tile = oldTile;
    f.builder.definitions.resize(oldDefinitions);
    list.clear();
    targets.targetTypes = previousTypes;
    planner.Reinitialize(targets, 1);
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    tactical.Uninitialize();
    configure(2, Initialization::free_cities, {1, 2, 0, 3, 11});
    unit.health.damage = 50;
    unit.operations.timer = 1;
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(unit.HasProcessedTurn() && tactical.remainingUnits().empty() && unit.GetLocation() == origin &&
          unit.operations.queue.size() == 1 && unit.operations.queue.front().flags == 0x10 &&
          unit.operations.queue.front().parameters->target == destination && !a.operations.unit.CanMove() &&
          unit.GetAiController() == UINT32_MAX && !f.gameplay.calls, "Free Cities safety reserves a live reachable tile");
    a.operations.Clear();
    unit.SetAiPlanner(nullptr);
    // A second unit on the same layer triggers the deactivation repair pass.
    auto other = f.add(0, 3);
    f.grants.Set(other.unit, origin, 0);
    f.grants.plot = [destination](const auto&, const auto& tile) {
        return Initialization::PlacementPlot{.revealed = tile.location == destination};
    };
    check(f.grants.occupants.GetUnitCount(origin, 0) == 2, "two same-class units share the origin");
    control.DoTurnDeactivate(false);
    check(unit.GetLocation() == destination && other.unit.GetLocation() == origin &&
          f.grants.occupants.GetUnitCount(origin, 0) == 1 && f.grants.occupants.GetUnitCount(destination, 0) == 1 &&
          !f.gameplay.calls, "deactivation relocates the first formation before inspecting later units");
    auto poll = control.update.back();
    tactical.Uninitialize();
    check(!tactical.IsInitialized() && !player.m_pkTacticalAI && player.GetSignals().turn_deactivate.Empty() &&
          control.controllers.size() == controllers && player.GetSignals().do_turn.size() == playerPolls &&
          player.GetSignals().turn_activate.Empty() && player.GetSignals().turn_end.Empty() &&
          control.update.size() == updates && control.finish.size() == finishes && poll(1), "shutdown disconnects every tactical receiver");
    std::make_unique<TacticalScenario>(2)->tacticalCleanup();
    std::make_unique<TacticalScenario>(2)->tacticalWander();
    global.Uninitialize();
    moves.clear();
    leaders.clear();
}

void unitModifierValues(Fixture& f, Test::DefinitionContext& definitions, GameEffects::Instance& effects,
                        GameCore::AI::GlobalAi& global, Unit& unit, Unit& scout, GameCore::AI::Targets& targets) {
    namespace AI = GameCore::AI;
    namespace Def = GameCore::Definition;
    using GameCore::Utilities::MakeHash;
    AI::GameModifierAnalysis analysis;
    AI::AiMapChanges changes;
    auto& analyzer = global.GetEffectAnalyzer();
    const auto initialize = [&](const char* id, AI::ModifierAnalyzer& entry) {
        const auto mod = effects.GetModifierSystem().GetModifierDefinition(id);
        check(mod && analyzer.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(mod), entry),
              "initialize unit analysis from stock modifier");
    };
    auto& yields = const_cast<Def::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto gold = std::make_unique<Def::Yield>();
    gold->SetYieldType("YIELD_GOLD");
    gold->SetDefaultValue(2.0f);
    gold->SetCollectionIndex(yields.size());
    yields.push_back(std::move(gold));
    auto& abilities = const_cast<Def::UnitAbilityCollection&>(GameCore::Definitions::GetUnitAbilityDefinitions());
    check(!abilities.size(), "temporary ability collection");
    Def::UnitAbilityModifier xp;
    xp.SetModifierId("BARRACKS_TRAINED_UNIT_XP");
    Def::UnitAbilityModifier missing;
    missing.SetModifierId("MISSING");
    auto ability = std::make_unique<Def::UnitAbility>();
    ability->SetUnitAbilityType("ABILITY_BARRACKS_TRAINED_UNIT_XP");
    ability->SetCollectionIndex(0);
    auto& links = ability->m_UnitAbilityModifierCollection;
    links.push_back(&xp);
    abilities.push_back(std::move(ability));
    auto& db = effects.GetDatabaseUtility();
    const auto rows = db.GetModifierDefinitions(db.GetBuildingModifiersSql(), "BUILDING_BARRACKS");
    AI::ValueManager::ModList modifiers;
    auto& barracks = modifiers.emplace_back();
    check(rows.size() == 1 && analyzer.InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(rows.front()), barracks) &&
          AI::GameEffectAnalyzer::SupportsBuildingModifier(barracks) &&
          dynamic_cast<AI::CityTrainedUnitsAnalyzer*>(barracks.CollectionAnalyzer) &&
          dynamic_cast<AI::GrantAbilityEffect*>(barracks.EffectAnalyzer), "Barracks grants a training ability");
    auto& training = *barracks.CollectionAnalyzer;
    analysis.CollectionIndex.IteratorIndex = 9;
    analysis.CollectionIndex.IteratorIndex2 = 7;
    training.Reset(analysis);
    check(!training.GetNext(analysis) && !analysis.CollectionIndex.IteratorIndex &&
          analysis.CollectionIndex.IteratorIndex2 == 7, "training cursor needs a city");
    auto& rates = f.city.yields.emplace(f.city.city, f.city.citizens, f.queue, f.yields, f.city.plot_state);
    rates.locked = true;
    rates.cache.resize(6);
    rates.cache.at(yields.FindIndex("YIELD_PRODUCTION")) = 12 * 256 + 128;
    analysis.City = &f.city;
    analysis.Player = &f.game.players[0];
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 4;
    {
        using Data = std::unique_ptr<AI::GameEffectAnalysis::AnalysisData>;
        AI::GameModifierAnalysis input;
        input.Player = &f.game.players[0];
        input.City = &f.city;
        input.StartTurn = 1;
        input.TimeHorizon = 4;
        AI::AdjustUnitMovement movement;
        Data amount(movement.InitializeData({{"Amount", "2"}}));
        check(movement.Analyze(input, amount.get(), changes) && input.ExpectedBonusValue == 75,
              "city fallback multiplies fractional production before three turns of income");
        input.Unit = &unit;
        input.City = nullptr;
        AI::AdjustUnitAttackWallEffect attack;
        AI::AdjustUnitBypassWallEffect bypass;
        for (const auto* effect : std::array<const AI::GameEffectAnalysis*, 2>{&attack, &bypass}) {
            Data disabled(effect->InitializeData({{"Enable", "0"}}));
            check(!effect->Analyze(input, nullptr, changes) && effect->Analyze(input, disabled.get(), changes) &&
                  input.ExpectedBonusValue == 75, "wall actions only check for data");
        }

        auto& classes = const_cast<Def::UnitPromotionClassCollection&>(
            GameCore::Definitions::GetUnitPromotionClassDefinitions());
        check(!classes.size(), "temporary wall class catalog");
        auto melee = std::make_unique<Def::UnitPromotionClass>();
        melee->SetCollectionIndex(0);
        melee->SetPromotionClassType("PROMOTION_CLASS_MELEE");
        classes.push_back(std::move(melee));
        const Stats::Unit counted[] = {{unit.health, 0, 2}, {scout.health, 1, 2}};
        f.stats_types[0].promotion_class = 0;
        f.stats.units = counted;
        f.player.statistics = &f.stats;
        AI::AdjustUnitAttackWallWholeGamePromotionClassEffect walls;
        Data enabled(walls.InitializeData({{"PromotionClass", "PROMOTION_CLASS_MELEE"}}));
        Data disabled(walls.InitializeData({{"PromotionClass", "PROMOTION_CLASS_MELEE"}, {"Enable", "0"}}));
        Data unknown(walls.InitializeData({}));
        check(!walls.Analyze(input, nullptr, changes) && walls.Analyze(input, unknown.get(), changes) &&
              walls.Analyze(input, disabled.get(), changes) && input.ExpectedBonusValue == 75 &&
              walls.Analyze(input, enabled.get(), changes) && input.ExpectedBonusValue == 78,
              "only enabled matching promotion class receives timed combat income");
        classes.clear();
        f.stats.units = {};
        f.player.statistics = nullptr;

        AI::AdjustUnitGrantExperienceEffect grant;
        Data small(grant.InitializeData({{"Amount", "14"}}));
        Data full(grant.InitializeData({{"Amount", "1000"}}));
        Data negative(grant.InitializeData({{"Amount", "-1"}}));
        auto& level = f.xp(unit).level;
        const auto saved = level;
        level = 2;
        input.ExpectedBonusValue = 0;
        check(!grant.Analyze(input, nullptr, changes) && grant.Analyze(input, small.get(), changes) &&
              !input.ExpectedBonusValue && grant.Analyze(input, full.get(), changes) && input.ExpectedBonusValue == 2 &&
              grant.Analyze(input, negative.get(), changes) && input.ExpectedBonusValue == 4,
              "experience uses live threshold and caps negative or oversized grants at the level");
        level = saved;
        input.Unit = nullptr;
        input.Unit1 = GameCore::UnitTypes{0};
        check(grant.Analyze(input, small.get(), changes) && input.ExpectedBonusValue == 4 &&
              grant.Analyze(input, full.get(), changes) && input.ExpectedBonusValue == 5,
              "prospective unit scores at level one");

        AI::AdjustUnitCannotAttackEffect pacifist;
        auto& manager = global.GetReligiousManager();
        auto& contextPlayer = definitions.game.players[0];
        const auto previousId = contextPlayer.id;
        const auto valid = definitions.processor.players[0].valid;
        contextPlayer.id = 0;
        definitions.processor.players[0].valid = true;
        manager.OnPlayerIntroduced(GameCore::PlayerTypes{0});
        check(!pacifist.InitializeData({}) && pacifist.Analyze(input, nullptr, changes) &&
              input.ExpectedBonusValue == 5, "no favored religion leaves bonus unchanged");
        manager.GetReligiousAi(GameCore::PlayerTypes{0}).SetFavoredReligion(GameCore::ReligionTypes{1});
        Def::TargetTypeCollection types;
        auto targetType = std::make_unique<Def::TargetType>();
        targetType->SetCollectionIndex(0);
        targetType->SetTargetType("TARGET_RELIGIOUS_CIVILIAN");
        types.push_back(std::move(targetType));
        targets.targetTypes = &types;
        auto& cities = targets.EditKnowledgeBase().m_knownCities;
        for (int i = 0; i < 5; ++i) {
            auto& city = cities.emplace_back();
            city.m_turnsSinceObservation = i == 4 ? 3 : 2;
            city.m_cityReligion = GameCore::ReligionTypes{i == 3 ? 1 : 2};
        }
        auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
        AI::AiTarget target;
        target.TargetType = AI::AiTargetType{1};
        list.push_back(target);
        check(pacifist.Analyze(input, nullptr, changes) && input.ExpectedBonusValue == 5,
              "other targets fail the half-city threshold");
        target.TargetType = AI::AiTargetType{0};
        list.push_back(target);
        input.TimeHorizon = 5;
        check(pacifist.Analyze(input, nullptr, changes) && input.ExpectedBonusValue == 4,
              "one target against three recent cities qualifies and discounts a truncated third");
        input.Unit1 = GameCore::UnitTypes{-1};
        check(!pacifist.Analyze(input, nullptr, changes), "cannot attack requires unit context");
        cities.clear();
        list.clear();
        targets.targetTypes = nullptr;
        manager.Destroy();
        contextPlayer.id = previousId;
        definitions.processor.players[0].valid = valid;

        auto& operations = const_cast<Def::UnitOperationCollection&>(GameCore::Definitions::GetUnitOperationDefinitions());
        check(!operations.size(), "temporary spy operations");
        for (const auto* name : {"UNITOPERATION_SPY_DISRUPT_ROCKETRY", "UNITOPERATION_SPY_GAIN_SOURCES",
                                 "UNITOPERATION_SPY_GREAT_WORK_HEIST", "UNITOPERATION_SPY_RECRUIT_PARTISANS",
                                 "UNITOPERATION_SPY_SABOTAGE_PRODUCTION", "UNITOPERATION_SPY_SIPHON_FUNDS",
                                 "UNITOPERATION_SPY_STEAL_TECH_BOOST"}) {
            auto row = std::make_unique<Def::UnitOperation>();
            row->hash = MakeHash(name);
            row->index = operations.size();
            row->operation_type = name;
            operations.push_back(std::move(row));
        }
        auto& database = effects.GetDatabaseUtility();
        const auto rows = database.GetModifierDefinitions(database.GetUnitPromotionModifiersSql(), "PROMOTION_SPY_LINGUIST");
        check(rows.size() == 7, "all Linguist links");
        for (const auto& row : rows) {
            AI::ModifierAnalyzer entry;
            check(!analyzer.InitializeModifierAnalysis(std::make_shared<Modifiers::DefinitionRef>(row), entry) &&
                  dynamic_cast<AI::AdjustUnitSpyOperationTimeEffect*>(entry.EffectAnalyzer) &&
                  entry.CollectionAnalyzer && !entry.EffectAnalyzerData,
                  "stock Linguist binds but supplies ReductionPercent where XP2 analysis reads Amount");
        }
        auto& weights = const_cast<Def::PseudoYieldCollection&>(GameCore::Definitions::GetPseudoYieldDefinitions());
        auto weight = std::make_unique<Def::PseudoYield>();
        weight->SetCollectionIndex(weights.size());
        weight->SetPseudoYieldType("PSEUDOYIELD_UNIT_SPY");
        weight->SetDefaultValue(20.0f);
        weights.push_back(std::move(weight));
        AI::AdjustUnitSpyOperationTimeEffect spy;
        Data time(spy.InitializeData({{"Amount", "25"}, {"OperationType", "UNITOPERATION_SPY_GAIN_SOURCES"}}));
        input.Player = nullptr;
        check(!spy.InitializeData({{"Amount", "25"}}) && !spy.Analyze(input, nullptr, changes) &&
              spy.Analyze(input, time.get(), changes) && input.ExpectedBonusValue == 4, "operation and spy context gates");
        input.Unit = &unit;
        const int prior = unit.operations.espionage_operation;
        unit.operations.espionage_operation = 0;
        check(spy.Analyze(input, time.get(), changes) && input.ExpectedBonusValue == 6, "half weight off mission");
        unit.operations.espionage_operation = 1;
        check(spy.Analyze(input, time.get(), changes) && input.ExpectedBonusValue == 11 && !changes.size(),
              "matching operation uses owner and full spy weight");
        unit.operations.espionage_operation = prior;
        operations.clear();
    }
    check(training.GetNext(analysis) && !training.GetNext(analysis), "one visit per training city");
    training.ClearCollection(analysis);
    check(analysis.City == &f.city && analysis.CollectionIndex.FoundItem &&
          AI::ValueManager::ModifierValue(analysis, modifiers, changes) == Q8{18} && !changes.size(),
          "Barracks uses fractional production and normalized gold before discounting");
    links.push_back(nullptr);
    links.push_back(&missing);
    links.push_back(&xp);
    AI::ModifierAnalyzer twice;
    initialize("BARRACKS_TRAINED_UNIT_XP_MODIFIER", twice);
    analysis.ExpectedBonusValue = 1;
    check(twice.EffectAnalyzer->Analyze(analysis, twice.EffectAnalyzerData, changes) &&
          analysis.ExpectedBonusValue == 37 && !analysis.AnalysisDepth,
          "ability links accumulate independently, skipping absent definitions");
    analysis.AnalysisDepth = 3;
    check(twice.EffectAnalyzer->Analyze(analysis, twice.EffectAnalyzerData, changes) &&
          analysis.ExpectedBonusValue == 37 && analysis.AnalysisDepth == 3, "nested depth rejection stays local");
    analysis.AnalysisDepth = 0;
    analysis.Unit = &unit;
    AI::ModifierAnalyzer experience;
    initialize("BARRACKS_TRAINED_UNIT_XP_MODIFIER", experience);
    initialize("BARRACKS_TRAINED_UNIT_XP", experience);
    check(experience.ModifierId == "BARRACKS_TRAINED_UNIT_XP" &&
          experience.EffectAnalyzer != twice.EffectAnalyzer && experience.EffectAnalyzerData,
          "replacing a nested ability releases its links and binds the experience effect");
    check(!experience.EffectAnalyzer->InitializeData({}) && !twice.EffectAnalyzer->InitializeData({}) &&
          !twice.EffectAnalyzer->Analyze(analysis, nullptr, changes) &&
          analyzer.AnalyzeModifier(analysis, experience, changes) &&
          analysis.ExpectedBonusValue == f.xp(unit).GetLevel() * 2,
          "combat unit level takes precedence over city income and ignores start turn");
    analysis.City = nullptr;
    {
        AI::ModifierAnalyzer production;
        initialize("MINOR_CIV_PRODUCTION_BUILDERS", production);
        check(!production.EffectAnalyzer->InitializeData({}) &&
              !production.EffectAnalyzer->Analyze(analysis, nullptr, changes), "builder production needs data");
        AI::Military military;
        auto& player = f.game.players[0];
        player.military_ai = &military;
        player.GetGrandStrategicAI().unitPriorityBoosts().resize(5);
        AI::CityManager manager{*player.roster};
        auto& build = manager.state(f.city.GetID());
        const GameCore::UnitTypes builder{4};
        check(build.OddsOfBuilding(builder, 4) == Q8{}, "no odds without trainability");
        f.queue.effects.units = &f.training;
        f.queue.units_q8.resize(5);
        f.queue.unit_modifiers.resize(5);
        f.costs.entries.resize(5);
        f.costs.entries[4].cost = 60;
        f.training.major = false;
        check(build.OddsOfBuilding(builder, 4) == Q8{0.5f}, "base odds for a trainable unit");
        AI::Control::Factory factory;
        for (const auto& [type, priority] : {std::pair{0, 5}, std::pair{4, 3}, std::pair{4, 1}}) {
            auto raw = factory.CreateContract(AI::Control::ContractType::CreateUnit);
            build.contracts().push_back(raw.As<AI::Control::UnitRequestContract>()->Initialize(
                GameCore::UnitTypes{type}, player, 19, AI::Control::ControlPriority{priority}, 0, 42, false));
        }
        check(build.OddsOfBuilding(builder, 1) == Q8{1.1f}, "best matching priority can lift odds above one");
        f.queue.units_q8[4] = 256;
        check(build.OddsOfBuilding(builder, 4) == Q8{1}, "stored progress overrides requests");
        f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                         {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
        rates.effects[1].change = 10;
        build.yields = &rates;
        {
            const GameCore::UnitTypes none{-1};
            build.evaluators.clear();
            check(build.CachedPresentValueOf(none) == Q8{-9999}, "missing plot evaluations precede sentinel");
            build.evaluators.emplace_back();
            build.unitValues().clear();
            for (int value : {0, 1, -1, 2, 0}) build.unitValues().push_back(Q8{value});
            build.CalculateYields();
            build.unitValues().clear();
            check(build.CachedPresentValueOf(none) == Q8{} && build.CachedPresentValueOf(builder) == Q8{},
                  "unit cache sentinel and zero entry");
            AI::GameModifierAnalysis input;
            input.Player = &player;
            AI::AdjustUnitGrantExperienceEffect grant;
            std::unique_ptr<AI::GameEffectAnalysis::AnalysisData> data(grant.InitializeData({{"Amount", "15"}}));
            check(grant.Analyze(input, data.get(), changes) && input.ExpectedBonusValue == 2,
                  "untyped grants count positive cached unit values once per definition");
            build.evaluators.clear();
        }
        analysis.Unit = nullptr;
        analysis.City = &f.city;
        check(analyzer.AnalyzeModifier(analysis, production, changes) && analysis.ExpectedBonusValue == 40,
              "200 percent builder modifier earns two turns of production before completion");
        analysis.TimeHorizon = 2;
        analysis.City = nullptr;
        check(analyzer.AnalyzeModifier(analysis, production, changes) && analysis.ExpectedBonusValue == 20,
              "empire-wide production caps income at the remaining horizon");
        player.military_ai = nullptr;
        f.queue.effects.units = nullptr;
    }
    f.city.yields.reset();
    abilities.clear();

    analysis.Unit = &unit;
    using Data = AI::GameRequirementAnalysis::AnalysisData;
    AI::UnitTypeRequirement type;
    AI::UnitTagRequirement tag;
    std::unique_ptr<const Data> warrior(type.InitializeData({{"UnitType", "UNIT_WARRIOR"}}, {}));
    std::unique_ptr<const Data> wrongCase(type.InitializeData({{"UnitType", "unit_warrior"}}, {}));
    std::unique_ptr<const Data> melee(tag.InitializeData({{"Tag", "CLASS_MELEE"}}, {}));
    std::unique_ptr<const Data> typeCopy(type.clone(warrior.get())), tagCopy(tag.clone(melee.get()));
    warrior.reset();
    melee.reset();
    auto previousTags = std::move(definitions.context.m_pkTags);
    using Tags = GameCore::Tag::Repository;
    definitions.context.m_pkTags = std::make_unique<Tags>(Tags{{"UNIT_WARRIOR"}, {"CLASS_MELEE"},
        {{MakeHash("UNIT_WARRIOR"), 0}}, {{0, 0}}});
    check(!type.InitializeData({}, {}) && !tag.InitializeData({}, {}) && wrongCase &&
          !type.MeetsRequirement(analysis, wrongCase.get(), changes) &&
          type.MeetsRequirement(analysis, typeCopy.get(), changes) &&
          tag.MeetsRequirement(analysis, tagCopy.get(), changes), "unit type and tag clones outlive sources");
    analysis.Unit = &scout;
    check(!type.MeetsRequirement(analysis, typeCopy.get(), changes) &&
          !tag.MeetsRequirement(analysis, tagCopy.get(), changes), "another unit fails both filters");
    definitions.context.m_pkTags = std::move(previousTags);

    auto& armies = targets.EditKnowledgeBase().m_playerArmies;
    auto& army = armies[63].m_armySize;
    army.resize(2);
    army[0].emplace_back().UnitId = unit.GetID();
    army[1].emplace_back().UnitId = unit.GetID();
    army[1].emplace_back().UnitId = UINT32_MAX;
    army[1].emplace_back().UnitId = scout.GetID();
    army[1].emplace_back().UnitId = unit.GetID();
    scout.operations.delayed_death = true;
    AI::AllUnitsAnalyzer all;
    all.Reset(analysis);
    check(!analysis.Unit && all.GetNext(analysis) && analysis.Unit == &unit &&
          analysis.CollectionIndex.IteratorIndex3 == 3 && !all.GetNext(analysis) &&
          analysis.CollectionIndex.IteratorIndex == 64, "known armies preincrement per type and skip stale and dying IDs");
    all.ClearCollection(analysis);
    check(!analysis.Unit && !type.MeetsRequirement(analysis, typeCopy.get(), changes) &&
          !tag.MeetsRequirement(analysis, tagCopy.get(), changes), "cleared unit subject");
    scout.operations.delayed_death = false;
    army.clear();

    AI::ModifierAnalyzer sea;
    initialize("MATHEMATICS_ADJUST_SEA_MOVEMENT", sea);
    auto& moving = f.roster.units.at(scout.GetID());
    const auto domain = moving.domain;
    analysis.StartTurn = 0;
    check(!sea.EffectAnalyzer->InitializeData({}) && analyzer.AnalyzeModifier(analysis, sea, changes) &&
          !analysis.ExpectedBonusValue, "no sea movement value for land units");
    moving.domain = 0;
    check(analyzer.AnalyzeModifier(analysis, sea, changes) && analysis.ExpectedBonusValue == 5,
          "naval movement uses half production cost divided by maximum moves");
    moving.domain = domain;
    AI::ModifierAnalyzer extra, zoc, paradrop;
    initialize("HEAVYCHARIOT_FASTER_CLEAR_TERRAIN", extra);
    initialize("IGNOREZOC_IGNORE_ZOC", zoc);
    initialize("SPEC_OPS_PARADROP_ABILITY", paradrop);
    analysis.StartTurn = 1;
    analysis.TimeHorizon = 4;
    check(analyzer.AnalyzeModifier(analysis, extra, changes) && !analysis.ExpectedBonusValue &&
          analyzer.AnalyzeModifier(analysis, zoc, changes) && !analysis.ExpectedBonusValue,
          "no prospective movement value until a live subject is bound");
    analysis.Unit = &unit;
    check(!extra.EffectAnalyzer->InitializeData({}) && analyzer.AnalyzeModifier(analysis, extra, changes) &&
          analysis.ExpectedBonusValue == 12, "additional movement scales efficiency over the timed interval");
    analysis.Unit = &scout;
    check(analyzer.AnalyzeModifier(analysis, zoc, changes) && analysis.ExpectedBonusValue == 3,
          "zone of control discount uses unit cost");
    moving.ignores_zoc = true;
    check(analyzer.AnalyzeModifier(analysis, zoc, changes) && !analysis.ExpectedBonusValue &&
          analyzer.AnalyzeModifier(analysis, paradrop, changes) && !analysis.ExpectedBonusValue,
          "existing movement immunity and missing paradrop comparison type");
    moving.ignores_zoc = false;
    analysis.Unit1 = GameCore::UnitTypes{0};
    check(analyzer.AnalyzeModifier(analysis, paradrop, changes) && analysis.ExpectedBonusValue == 69,
          "paradrop uses comparison base moves and current subject cost");
    analysis.Unit = nullptr;
    analysis.Unit1 = GameCore::UnitTypes{-1};
    Components::Context parent;
    Components::Game components{parent, {}};
    components.unit_upgrade_index = components.GetComponentCount();
    components.AddComponent(std::make_unique<GameCore::Unit::Upgrade::Manager>(f.lifetime, f.training, f.live,
        f.climate, f, f, f.military.experience), "UnitUpgrade");
    f.game.components = &components;
    AI::ModifierAnalyzer discount;
    initialize("MINOR_CIV_GOLD_MILITARY_UPGRADE", discount);
    check(analyzer.AnalyzeModifier(analysis, discount, changes) && !analysis.ExpectedBonusValue,
          "no value without a visible upgrade");
    auto previousBuildUnits = std::move(f.player.build_units);
    f.player.build_units = {0, 1};
    f.grants.types[0].upgrades = {1};
    f.costs.entries[0].cost = 20;
    check(f.military.GetUpgradeCost(&unit) == 30 && analyzer.AnalyzeModifier(analysis, discount, changes) &&
          analysis.ExpectedBonusValue == 45, "visible upgrades use normalized gold at three quarters despite empty treasury");
    f.grants.types[0].upgrades.clear();
    f.player.build_units = std::move(previousBuildUnits);
    f.game.components = nullptr;
}

void promotionMoves(Test::DefinitionContext& definitions) {
    namespace AI = GameCore::AI;
    using GameCore::Context::Globals;
    using GameCore::UnitPromotionTypes;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.processor.players[0].valid = true;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    AI::GrandStrategic strategy;
    strategy.bind(player);
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    f.grants.types[1].combat = 10;
    f.grants.types[1].base_moves = 3;
    f.grants.types[1].formation_class = f.grants.types[0].formation_class;
    auto scout = f.add(1, 0);
    f.grants.experience = f.military.experience;
    auto& xp = f.xp(unit);
    control.trackUpgrade(unit);
    ops::MoveServices movement{f.roster, f};
    a.operations.moves = &movement;
    auto& context = f.contexts.at(id);
    context.player_human = context.unit_human = false;
    GameCore::Map::Instance map{f.map, f.world};

    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "promotion database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto& connection = definitions.context.m_pGameplayDatabase;
    connection = std::make_unique<Database::SQLiteConnection>(raw);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE Types(Type, Hash);
        CREATE TABLE DynamicModifiers(ModifierType, CollectionType, EffectType);
        CREATE TABLE Modifiers(ModifierId, ModifierType, RunOnce, Permanent, NewOnly, Repeatable,
                               OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit);
        CREATE TABLE ModifierArguments(ModifierId, Name, Value, Type, Extra, SecondExtra);
        CREATE TABLE UnitPromotionModifiers(UnitPromotionType, ModifierId);
        CREATE TABLE BuildingModifiers(BuildingType, ModifierId);
        INSERT INTO BuildingModifiers VALUES ('BUILDING_BARRACKS','BARRACKS_TRAINED_UNIT_XP_MODIFIER');
        INSERT INTO DynamicModifiers VALUES
            ('MODIFIER_PLAYER_UNIT_ADJUST_SPY_OPERATION_TIME','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME');
        INSERT INTO ModifierArguments VALUES
            ('SPY_LINGUIST_ROCKETRYTIME','OperationType','UNITOPERATION_SPY_DISRUPT_ROCKETRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_SOURCESTIME','OperationType','UNITOPERATION_SPY_GAIN_SOURCES','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_HEISTTIME','OperationType','UNITOPERATION_SPY_GREAT_WORK_HEIST','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_PARTISANSTIME','OperationType','UNITOPERATION_SPY_RECRUIT_PARTISANS','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_SABOTAGETIME','OperationType','UNITOPERATION_SPY_SABOTAGE_PRODUCTION','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_SIPHONTIME','OperationType','UNITOPERATION_SPY_SIPHON_FUNDS','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPY_LINGUIST_STEALTECHTIME','OperationType','UNITOPERATION_SPY_STEAL_TECH_BOOST','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO UnitPromotionModifiers SELECT 'PROMOTION_SPY_LINGUIST', ModifierId FROM ModifierArguments;
        INSERT INTO Modifiers SELECT ModifierId,'MODIFIER_PLAYER_UNIT_ADJUST_SPY_OPERATION_TIME',0,0,0,0,NULL,NULL,NULL,NULL
            FROM UnitPromotionModifiers;
        INSERT INTO ModifierArguments SELECT ModifierId,'ReductionPercent','25','ARGTYPE_IDENTITY',NULL,NULL
            FROM UnitPromotionModifiers;
        INSERT INTO DynamicModifiers VALUES
            ('MODIFIER_PLAYER_UNIT_ADJUST_CLEAR_TERRAIN_START_MOVEMENT','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_ZOC','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_IGNORE_ZOC'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_PARADROP_ABILITY','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_PARADROP_ABILITY'),
            ('MODIFIER_PLAYER_UNITS_ADJUST_UNIT_PRODUCTION','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_PRODUCTION'),
            ('MODIFIER_SINGLE_CITY_GRANT_ABILITY_FOR_TRAINED_UNITS','COLLECTION_CITY_TRAINED_UNITS','EFFECT_GRANT_ABILITY'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_UNIT_EXPERIENCE_MODIFIER','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER'),
            ('MODIFIER_PLAYER_UNITS_ADJUST_SEA_MOVEMENT','COLLECTION_PLAYER_UNITS','EFFECT_ADJUST_UNIT_SEA_MOVEMENT'),
            ('MODIFIER_PLAYER_ADJUST_UNIT_UPGRADE_DISCOUNT_PERCENT','COLLECTION_OWNER','EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT'),
            ('MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH','COLLECTION_UNIT_COMBAT','EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_TERRAIN_COST','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_SEE_THROUGH_FEATURES','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES'),
            ('MODIFIER_PLAYER_UNIT_GRANT_AIR_SLOTS','COLLECTION_OWNER','EFFECT_GRANT_AIR_SLOTS'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_MOVE_AND_ATTACK','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_MOVEMENT','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_MOVEMENT'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_SIGHT','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_SIGHT'),
            ('MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_CLIFF_WALLS','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS'),
            ('MODIFIER_PLAYER_UNITS_ATTACH_MODIFIER','COLLECTION_PLAYER_UNITS','EFFECT_ATTACH_MODIFIER');
        INSERT INTO Modifiers VALUES
            ('HEAVYCHARIOT_FASTER_CLEAR_TERRAIN','MODIFIER_PLAYER_UNIT_ADJUST_CLEAR_TERRAIN_START_MOVEMENT',0,0,0,0,NULL,NULL,NULL,NULL),
            ('IGNOREZOC_IGNORE_ZOC','MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_ZOC',0,0,0,0,NULL,NULL,NULL,NULL),
            ('SPEC_OPS_PARADROP_ABILITY','MODIFIER_PLAYER_UNIT_ADJUST_PARADROP_ABILITY',0,0,0,0,NULL,NULL,NULL,NULL),
            ('MINOR_CIV_PRODUCTION_BUILDERS','MODIFIER_PLAYER_UNITS_ADJUST_UNIT_PRODUCTION',0,0,0,0,NULL,NULL,NULL,NULL),
            ('BARRACKS_TRAINED_UNIT_XP_MODIFIER','MODIFIER_SINGLE_CITY_GRANT_ABILITY_FOR_TRAINED_UNITS',0,0,0,0,NULL,NULL,NULL,NULL),
            ('BARRACKS_TRAINED_UNIT_XP','MODIFIER_PLAYER_UNIT_ADJUST_UNIT_EXPERIENCE_MODIFIER',0,0,0,0,NULL,NULL,NULL,NULL),
            ('MATHEMATICS_ADJUST_SEA_MOVEMENT','MODIFIER_PLAYER_UNITS_ADJUST_SEA_MOVEMENT',0,0,0,0,NULL,NULL,NULL,NULL),
            ('MINOR_CIV_GOLD_MILITARY_UPGRADE','MODIFIER_PLAYER_ADJUST_UNIT_UPGRADE_DISCOUNT_PERCENT',0,0,0,0,NULL,NULL,NULL,NULL),
            ('HOLD_THE_LINE_COMBAT_BONUS','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'ANTI_CAVALRY_OPPONENT_REQUIREMENTS',NULL,NULL),
            ('RANGER_IGNORE_FOREST_MOVEMENT_PENALTY','MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_TERRAIN_COST',0,0,0,0,NULL,NULL,NULL,NULL),
            ('ALPINE_IGNORE_HILLS_MOVEMENT_PENALTY','MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_TERRAIN_COST',0,0,0,0,NULL,NULL,NULL,NULL),
            ('SENTRY_SEE_THROUGH_FEATURES','MODIFIER_PLAYER_UNIT_ADJUST_SEE_THROUGH_FEATURES',0,0,0,0,NULL,NULL,NULL,NULL),
            ('SPYGLASS_BONUS_SIGHT','MODIFIER_PLAYER_UNIT_ADJUST_SIGHT',0,0,0,0,NULL,NULL,NULL,NULL),
            ('BATTLECRY_BONUS_VS_MELEE_RANGED','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'BATTLECRY_REQUIREMENTS',NULL,NULL),
            ('TORTOISE_DEFENSE_BONUS_VS_RANGED_COMBAT','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'TORTOISE_REQUIREMENTS',NULL,NULL),
            ('COMMANDO_BONUS_IGNORE_CLIFF_WALLS','MODIFIER_PLAYER_UNIT_ADJUST_IGNORE_CLIFF_WALLS',0,0,0,0,NULL,NULL,NULL,NULL),
            ('COMMANDO_BONUS_MOVEMENT','MODIFIER_PLAYER_UNIT_ADJUST_MOVEMENT',0,0,0,0,NULL,NULL,NULL,NULL),
            ('ZWEIHANDER_BONUS_VS_ANTI_CAVALRY','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'ZWEIHANDER_REQUIREMENTS',NULL,NULL),
            ('VOLLEY_BONUS_VS_LAND_UNITS','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'VOLLEY_REQUIREMENTS',NULL,NULL),
            ('HOLD_THE_LINE_BONUS','MODIFIER_PLAYER_UNITS_ATTACH_MODIFIER',0,0,0,0,NULL,'HOLD_THE_LINE_REQUIREMENTS',NULL,NULL),
            ('EXPERT_CREW_BONUS_ATTACK_AFTER_MOVING','MODIFIER_PLAYER_UNIT_ADJUST_MOVE_AND_ATTACK',0,0,0,0,NULL,NULL,NULL,NULL),
            ('FLIGHT_DECK_BONUS_AIRCRAFT_SLOT','MODIFIER_PLAYER_UNIT_GRANT_AIR_SLOTS',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES
            ('HEAVYCHARIOT_FASTER_CLEAR_TERRAIN','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('IGNOREZOC_IGNORE_ZOC','Ignore','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPEC_OPS_PARADROP_ABILITY','CanDrop','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('MINOR_CIV_PRODUCTION_BUILDERS','UnitType','UNIT_BUILDER','ARGTYPE_IDENTITY',NULL,NULL),
            ('MINOR_CIV_PRODUCTION_BUILDERS','Amount','200','ARGTYPE_IDENTITY',NULL,NULL),
            ('BARRACKS_TRAINED_UNIT_XP_MODIFIER','AbilityType','ABILITY_BARRACKS_TRAINED_UNIT_XP','ARGTYPE_IDENTITY',NULL,NULL),
            ('BARRACKS_TRAINED_UNIT_XP','Amount','25','ARGTYPE_IDENTITY',NULL,NULL),
            ('MATHEMATICS_ADJUST_SEA_MOVEMENT','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('MINOR_CIV_GOLD_MILITARY_UPGRADE','Amount','100','ARGTYPE_IDENTITY',NULL,NULL),
            ('HOLD_THE_LINE_COMBAT_BONUS','Amount','10','ARGTYPE_IDENTITY',NULL,NULL),
            ('RANGER_IGNORE_FOREST_MOVEMENT_PENALTY','Ignore','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('RANGER_IGNORE_FOREST_MOVEMENT_PENALTY','Type','FOREST','ARGTYPE_IDENTITY',NULL,NULL),
            ('ALPINE_IGNORE_HILLS_MOVEMENT_PENALTY','Ignore','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('ALPINE_IGNORE_HILLS_MOVEMENT_PENALTY','Type','HILLS','ARGTYPE_IDENTITY',NULL,NULL),
            ('SENTRY_SEE_THROUGH_FEATURES','CanSee','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('SPYGLASS_BONUS_SIGHT','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('BATTLECRY_BONUS_VS_MELEE_RANGED','Amount','7','ARGTYPE_IDENTITY',NULL,NULL),
            ('TORTOISE_DEFENSE_BONUS_VS_RANGED_COMBAT','Amount','10','ARGTYPE_IDENTITY',NULL,NULL),
            ('COMMANDO_BONUS_IGNORE_CLIFF_WALLS','Ignore','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('COMMANDO_BONUS_MOVEMENT','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('ZWEIHANDER_BONUS_VS_ANTI_CAVALRY','Amount','7','ARGTYPE_IDENTITY',NULL,NULL),
            ('VOLLEY_BONUS_VS_LAND_UNITS','Amount','5','ARGTYPE_IDENTITY',NULL,NULL),
            ('HOLD_THE_LINE_BONUS','ModifierId','HOLD_THE_LINE_COMBAT_BONUS','ARGTYPE_IDENTITY',NULL,NULL),
            ('EXPERT_CREW_BONUS_ATTACK_AFTER_MOVING','CanAttack','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('FLIGHT_DECK_BONUS_AIRCRAFT_SLOT','Amount','1','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO UnitPromotionModifiers VALUES
            ('PROMOTION_RANGER','RANGER_IGNORE_FOREST_MOVEMENT_PENALTY'),
            ('PROMOTION_ALPINE','ALPINE_IGNORE_HILLS_MOVEMENT_PENALTY'),
            ('PROMOTION_SENTRY','SENTRY_SEE_THROUGH_FEATURES'),
            ('PROMOTION_SPYGLASS','SPYGLASS_BONUS_SIGHT'),
            ('PROMOTION_BATTLECRY','BATTLECRY_BONUS_VS_MELEE_RANGED'),
            ('PROMOTION_TORTOISE','TORTOISE_DEFENSE_BONUS_VS_RANGED_COMBAT'),
            ('PROMOTION_COMMANDO','COMMANDO_BONUS_IGNORE_CLIFF_WALLS'),
            ('PROMOTION_COMMANDO','COMMANDO_BONUS_MOVEMENT'),
            ('PROMOTION_ZWEIHANDER','ZWEIHANDER_BONUS_VS_ANTI_CAVALRY'),
            ('PROMOTION_VOLLEY','VOLLEY_BONUS_VS_LAND_UNITS'),
            ('PROMOTION_HOLD_THE_LINE','HOLD_THE_LINE_BONUS'),
            ('PROMOTION_EXPERT_CREW','EXPERT_CREW_BONUS_ATTACK_AFTER_MOVING'),
            ('PROMOTION_FLIGHT_DECK','FLIGHT_DECK_BONUS_AIRCRAFT_SLOT');
        CREATE TABLE RequirementSets(RequirementSetId,RequirementSetType);
        INSERT INTO RequirementSets VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','REQUIREMENTSET_TEST_ANY'),
            ('BATTLECRY_REQUIREMENTS','REQUIREMENTSET_TEST_ALL'),
            ('TORTOISE_REQUIREMENTS','REQUIREMENTSET_TEST_ALL'),
            ('ZWEIHANDER_REQUIREMENTS','REQUIREMENTSET_TEST_ALL'),
            ('VOLLEY_REQUIREMENTS','REQUIREMENTSET_TEST_ALL'),
            ('HOLD_THE_LINE_REQUIREMENTS','REQUIREMENTSET_TEST_ALL');
        CREATE TABLE RequirementSetRequirements(RequirementSetId,RequirementId);
        INSERT INTO RequirementSetRequirements VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC'),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC'),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC'),
            ('BATTLECRY_REQUIREMENTS','PLAYER_IS_ATTACKER_REQUIREMENTS'),
            ('BATTLECRY_REQUIREMENTS','BATTLECRY_OPPONENT_REQUIREMENTS_MET'),
            ('TORTOISE_REQUIREMENTS','RANGED_COMBAT_REQUIREMENTS'),
            ('TORTOISE_REQUIREMENTS','PLAYER_IS_DEFENDER_REQUIREMENTS'),
            ('ZWEIHANDER_REQUIREMENTS','OPPONENT_ANTI_CAVALRY_REQUIREMENT'),
            ('VOLLEY_REQUIREMENTS','OPPONENT_IS_LAND_UNIT_REQUIREMENTS'),
            ('VOLLEY_REQUIREMENTS','PLAYER_IS_ATTACKER_REQUIREMENTS'),
            ('HOLD_THE_LINE_REQUIREMENTS','HOLD_THE_LINE_ADJACENT_UNIT_REQUIREMENT'),
            ('HOLD_THE_LINE_REQUIREMENTS','UNIT_IS_NOT_ANTICAV_REQUIREMENT');
        CREATE TABLE Requirements(RequirementId,RequirementType,Inverse,Persistent,Reverse,Triggered,Impact,Likeliness,ProgressWeight);
        INSERT INTO Requirements VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,0,1),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,0,1),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,0,1),
            ('BATTLECRY_OPPONENT_REQUIREMENTS_MET','REQUIREMENT_REQUIREMENTSET_IS_MET',0,0,0,0,0,0,1),
            ('OPPONENT_ANTI_CAVALRY_REQUIREMENT','REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES',0,0,0,0,0,0,1),
            ('RANGED_COMBAT_REQUIREMENTS','REQUIREMENT_COMBAT_TYPE_MATCHES',0,0,0,0,0,0,1),
            ('PLAYER_IS_DEFENDER_REQUIREMENTS','REQUIREMENT_PLAYER_IS_ATTACKING',1,0,0,0,0,0,1),
            ('PLAYER_IS_ATTACKER_REQUIREMENTS','REQUIREMENT_PLAYER_IS_ATTACKING',0,0,0,0,0,0,1),
            ('OPPONENT_IS_LAND_UNIT_REQUIREMENTS','REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES',0,0,0,0,0,0,1),
            ('HOLD_THE_LINE_ADJACENT_UNIT_REQUIREMENT','REQUIREMENT_PLOT_ADJACENT_TO_OWNER',0,0,0,0,0,0,1),
            ('UNIT_IS_NOT_ANTICAV_REQUIREMENT','REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES',1,0,0,0,0,0,1);
        CREATE TABLE RequirementArguments(RequirementId,Name,Value,Type,Extra,SecondExtra);
        INSERT INTO RequirementArguments VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC','Tag','CLASS_LIGHT_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC','Tag','CLASS_HEAVY_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC','Tag','CLASS_RANGED_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('BATTLECRY_OPPONENT_REQUIREMENTS_MET','RequirementSetId','BATTLECRY_OPPONENT_REQUIREMENTS','ARGTYPE_IDENTITY',NULL,NULL),
            ('OPPONENT_ANTI_CAVALRY_REQUIREMENT','UnitPromotionClass','PROMOTION_CLASS_ANTI_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('RANGED_COMBAT_REQUIREMENTS','CombatType','COMBAT_RANGED','ARGTYPE_IDENTITY',NULL,NULL),
            ('OPPONENT_IS_LAND_UNIT_REQUIREMENTS','UnitDomain','DOMAIN_LAND','ARGTYPE_IDENTITY',NULL,NULL),
            ('UNIT_IS_NOT_ANTICAV_REQUIREMENT','UnitPromotionClass','PROMOTION_CLASS_ANTI_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('HOLD_THE_LINE_ADJACENT_UNIT_REQUIREMENT','MinDistance','1','ARGTYPE_IDENTITY',NULL,NULL);
    )", nullptr, nullptr, nullptr), "stock promotion and requirement rows");
    auto types = std::unique_ptr<Database::IDatabaseQuery1>(connection->Query(R"(
        SELECT ModifierType FROM DynamicModifiers UNION SELECT CollectionType FROM DynamicModifiers
        UNION SELECT EffectType FROM DynamicModifiers UNION SELECT RequirementType FROM Requirements
        UNION SELECT RequirementSetType FROM RequirementSets)", -1));
    while (types->Step()) {
        const auto* name = types->GetText(0);
        auto insert = std::unique_ptr<Database::IDatabaseQuery1>(connection->Query("INSERT INTO Types VALUES (?, ?)", -1));
        check(insert && insert->Bind(1, name, false) && insert->Bind(2, int(MakeHash(name))), "bind promotion type");
        insert->Step();
    }
    types.reset();
    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    for (auto name : {"COLLECTION_UNIT_COMBAT", "COLLECTION_PLAYER_UNITS", "COLLECTION_CITY_TRAINED_UNITS"}) {
        auto collection = std::make_shared<Modifiers::CollectionFactory>();
        collection->type = MakeHash(name);
        bindings.modifiers.collections.push_back(collection);
    }
    auto effectTypes = std::unique_ptr<Database::IDatabaseQuery1>(
        connection->Query("SELECT DISTINCT EffectType FROM DynamicModifiers", -1));
    while (effectTypes->Step()) {
        auto effect = std::make_shared<Modifiers::EffectFactory>();
        effect->type = MakeHash(effectTypes->GetText(0));
        bindings.modifiers.effects.push_back(effect);
    }
    effectTypes.reset();
    GameEffects::Instance effects(objects, std::move(bindings));
    f.game.game_effects = &effects.GetModifierSystem();
    GameCore::Game::Instance game;
    auto global = std::make_unique<AI::GlobalAi>();
    game.global_ai = global.get();
    game.effects = &effects;
    global->m_valueHorizons = {3};
    auto* previousGame = Globals::ms_pkCurrentGame;
    auto* previousParams = Globals::ms_pkParameters;
    auto* previousMap = definitions.game.map_instance;
    Globals::ms_pkCurrentGame = &game;
    Globals::ms_pkParameters = &game.parameters;
    definitions.game.map_instance = f.game.map_instance = &map;
    auto& database = effects.GetDatabaseUtility();
    const auto mods = database.GetModifierDefinitions(database.GetUnitPromotionModifiersSql(), "PROMOTION_FLIGHT_DECK");
    AI::ModifierAnalyzer analysis;
    check(mods.size() == 1 && !global->GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(mods.front()), analysis) &&
          analysis.ModifierId == "FLIGHT_DECK_BONUS_AIRCRAFT_SLOT" && !analysis.EffectAnalyzer &&
          analysis.CollectionAnalyzer, "stock owner modifier has no registered AI effect analyzer");

    auto& rows = const_cast<GameCore::Definition::UnitPromotionCollection&>(
        GameCore::Definitions::GetUnitPromotionDefinitions());
    for (auto name : {"PROMOTION_FLIGHT_DECK", "SAME_LEVEL", "HIGHER_LEVEL", "PROMOTION_RANGER", "PROMOTION_ALPINE"}) {
        auto row = std::make_unique<GameCore::Definition::UnitPromotion>();
        row->SetCollectionIndex(rows.size());
        row->SetUnitPromotionType(name);
        row->SetLevel(rows.size() == 2 ? 2 : 1);
        rows.push_back(std::move(row));
    }
    f.promotions[2].prerequisites = {0};
    const auto recon = MakeHash("PROMOTION_CLASS_RECON");
    f.promotions[3].promotion_class = f.promotions[4].promotion_class = recon;
    auto& production = strategy.GetUnitProduction();
    auto& units = production.m_offenseUnits;
    units.resize(2);
    units[0].UnitType = units[1].UnitType = GameCore::UnitTypes{0};
    units[0].RawEfficiency = Q8{8};
    units[1].RawEfficiency = Q8{42};
    check(production.GetUnitEfficiency(GameCore::UnitTypes{0}) == Q8{8} &&
          production.GetUnitEfficiency(GameCore::UnitTypes{1}) == Q8{}, "first matching raw efficiency or zero");
    unit.health.damage = 60;
    AI::ValueManager::ModList empty;
    const auto value = [&](int index, int start, int end, const AI::ValueManager::ModList* list) {
        return AI::ValueManager::Value(UnitPromotionTypes(index), Q8{}, start, end, unit, list);
    };
    check(value(0, 0, 3, nullptr) == Q8{8} && value(0, 0, 3, &empty) == Q8{13} &&
          value(0, 3, 3, &empty) == Q8{5} && value(0, 4, 3, &empty).raw == AICities::invalid_value &&
          value(2, 0, 3, &empty) == Q8{}, "healing cap, discounted interval, optional level floor and legality");
    auto* activeContext = std::exchange(Globals::ms_pkCurrentContext, nullptr);
    check(value(2, 0, 3, &empty) == Q8{}, "missing prerequisite rejects before owner or map lookup");
    Globals::ms_pkCurrentContext = activeContext;

    unit.health.damage = 33;
    check(value(0, 0, 3, &empty).raw == 2630, "healing truncates 8 times 33 percent to 675 Q8 before discount");
    unit.health.damage = 60;

    auto& moves = const_cast<GameCore::Definition::AllowedMoveCollection&>(
        GameCore::Definitions::GetAllowedMoveDefinitions());
    auto move = std::make_unique<GameCore::Definition::AllowedMove>();
    move->SetAllowedMoveType("Promotion");
    move->SetCollectionIndex(0);
    moves.push_back(std::move(move));
    AI::Homeland homeland;
    AI::InitializeIndices();
    homeland.bindTurn(player, 27, std::array{1});
    const auto run = [&] { return homeland.DoTurn(AI::Control::ControlPriority{0}); };
    check(run() && !unit.HasProcessedTurn() && unit.promotions.empty(), "readiness guard");
    xp.can_promote = xp.notify_needed = true;
    a.operations.unit.remaining_q8 = 256;
    unit.health.damage = 0;
    rows.begin()[0]->SetLevel(0);
    rows.begin()[1]->SetLevel(0);
    check(run() && unit.GetExperience().CanPromote() && !unit.HasProcessedTurn() && unit.promotions.empty() &&
          homeland.remainingUnits() == GameCore::IdList{id} && a.operations.unit.remaining_q8 == 256 &&
          !f.gameplay.calls && f.gameplay.seed == 123, "zero scores leave a ready unit available");
    rows.begin()[0]->SetLevel(1);
    rows.begin()[1]->SetLevel(1);
    unit.health.damage = 60;
    a.operations.unit.remaining_q8 = 0;
    check(run() && xp.can_promote && !unit.HasProcessedTurn() && homeland.remainingUnits() == GameCore::IdList{id} &&
          unit.promotions.empty(), "command rejection retains unprocessed unit");
    a.operations.unit.remaining_q8 = 256;
    check(run() && xp.HasPromotion(0) && !xp.HasPromotion(1) && !xp.HasPromotion(2) &&
          xp.level == 2 && !xp.can_promote && !xp.notify_needed && unit.health.damage == 10 &&
          !a.operations.unit.CanMove() && unit.HasProcessedTurn() && homeland.remainingUnits().empty(),
          "equal positive scores keep first legal command and consume moves");
    roster.manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = 256;
    xp.can_promote = true;
    check(run() && xp.HasPromotion(2) && !xp.HasPromotion(1) && unit.HasProcessedTurn() &&
          unit.health.damage == 0 && xp.level == 3 && !f.gameplay.calls,
          "higher level beats earlier legal row with no random tie break");

    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto food = std::make_unique<GameCore::Definition::Yield>();
    food->SetYieldType("YIELD_FOOD");
    food->SetCollectionIndex(yields.size());
    yields.push_back(std::move(food));
    auto yield = std::make_unique<GameCore::Definition::Yield>();
    yield->SetYieldType("YIELD_PRODUCTION");
    yield->SetDefaultValue(1.0f);
    yield->SetCollectionIndex(yields.size());
    yields.push_back(std::move(yield));
    f.costs.entries.resize(2);
    f.costs.entries[1].cost = 30;
    f.builder.tiles.at(scout.unit.GetPlot(f.map)->index).area = 7;
    f.builder.areas.try_emplace(7);
    f.classes[1].promotion_class = recon;
    auto& scoutXp = f.xp(scout.unit);
    scout.operations.moves = &movement;
    auto& scoutContext = f.contexts.at(scout.unit.GetID());
    scoutContext.player_human = scoutContext.unit_human = false;
    control.trackUpgrade(scout.unit);
    const auto ranger = database.GetModifierDefinitions(database.GetUnitPromotionModifiersSql(), "PROMOTION_RANGER");
    AI::ValueManager::ModList terrainMods;
    auto& terrainMod = terrainMods.emplace_back();
    check(ranger.size() == 1 && global->GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(ranger.front()), terrainMod) &&
          terrainMod.EffectAnalyzerData && dynamic_cast<AI::AdjustUnitTerrainEffect*>(terrainMod.EffectAnalyzer),
          "registered terrain effect owns its analysis data");
    AI::GameModifierAnalysis info;
    AI::AiMapChanges changes;
    info.ExpectedBonusValue = 2;
    info.Player = &player;
    auto analyze = [&] { return terrainMod.EffectAnalyzer->Analyze(info, terrainMod.EffectAnalyzerData, changes); };
    check(analyze() && info.ExpectedBonusValue == 2, "absent unit has no terrain benefit");
    info.Unit = &scout.unit;
    scout.unit.operations.delayed_death = true;
    check(analyze() && info.ExpectedBonusValue == 2, "dying unit has no terrain benefit");
    scout.unit.operations.delayed_death = false;
    check(analyze() && info.ExpectedBonusValue == 22 && !changes.size(),
          "scout cost times 0.33 truncated before doubling accumulated bonus on unexplored area");
    check(AI::ValueManager::Value(UnitPromotionTypes{3}, Q8{}, 0, 3, scout.unit, &terrainMods) == Q8{18},
          "terrain analysis exceeds the level floor");
    scout.operations.unit.remaining_q8 = 256;
    scoutXp.can_promote = true;
    roster.manager.SetProcessedTurn(id, false);
    xp.Reset();
    xp.can_promote = true;
    a.operations.unit.remaining_q8 = 0;
    check(run() && xp.can_promote && !unit.HasProcessedTurn() && homeland.remainingUnits() == GameCore::IdList{id} &&
          scoutXp.HasPromotion(3) && !scoutXp.HasPromotion(4) && scout.unit.HasProcessedTurn() &&
          !f.gameplay.calls, "rejected promotion leaves the first unit available while the scout chooses Ranger over tied Alpine");

    auto& catalog = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    auto& weights = const_cast<GameCore::Definition::PseudoYieldCollection&>(
        GameCore::Definitions::GetPseudoYieldDefinitions());
    check(!catalog.size() && !weights.size(), "temporary promotion definitions");
    auto weight = std::make_unique<GameCore::Definition::PseudoYield>();
    weight->SetCollectionIndex(0);
    weight->SetPseudoYieldType("PSEUDOYIELD_UNIT_COMBAT");
    weight->SetDefaultValue(1.0f);
    weights.push_back(std::move(weight));
    auto addEnemy = [&](const char* name, const char* promotionClass, const char* domain, int strength, int ranged) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetCollectionIndex(catalog.size());
        row->SetUnitType(name);
        row->SetPromotionClass(promotionClass);
        row->SetBaseMoves(2);
        row->SetDomain(domain);
        row->SetCombat(strength);
        row->SetRangedCombat(ranged);
        catalog.push_back(std::move(row));
    };
    addEnemy("UNIT_WARRIOR", "PROMOTION_CLASS_MELEE", "DOMAIN_LAND", 20, 0);
    addEnemy("UNIT_SCOUT", "PROMOTION_CLASS_RECON", "DOMAIN_LAND", 10, 0);
    addEnemy("UNIT_ARCHER", "PROMOTION_CLASS_RANGED", "DOMAIN_LAND", 15, 25);
    addEnemy("UNIT_SPEARMAN", "PROMOTION_CLASS_ANTI_CAVALRY", "DOMAIN_LAND", 25, 0);
    addEnemy("UNIT_BUILDER", "", "DOMAIN_LAND", 0, 0);
    unitModifierValues(f, definitions, effects, *global, unit, scout.unit, targets);
    auto& hostile = const_cast<AI::CivKnowledge&>(targets.GetKnowledgeBase()).m_totalHostileArmiesOfType;
    hostile.Reset(0);
    auto load = [&](const char* promotion, AI::ValueManager::ModList& list) {
        const auto definitions = database.GetModifierDefinitions(database.GetUnitPromotionModifiersSql(), promotion);
        check(!definitions.empty(), "promotion modifiers from gameplay query");
        list.reserve(definitions.size());
        for (const auto& definition : definitions)
            global->GetEffectAnalyzer().InitializeModifierAnalysis(
                std::make_shared<Modifiers::DefinitionRef>(definition), list.emplace_back());
    };
    AI::ValueManager::ModList battlecry, tortoise, volley, zweihander, hold, commando, expert, sentry, spyglass;
    load("PROMOTION_BATTLECRY", battlecry);
    load("PROMOTION_TORTOISE", tortoise);
    load("PROMOTION_VOLLEY", volley);
    load("PROMOTION_ZWEIHANDER", zweihander);
    load("PROMOTION_HOLD_THE_LINE", hold);
    load("PROMOTION_COMMANDO", commando);
    load("PROMOTION_EXPERT_CREW", expert);
    load("PROMOTION_SENTRY", sentry);
    load("PROMOTION_SPYGLASS", spyglass);
    check(dynamic_cast<AI::UnitCombatAnalyzer*>(battlecry[0].CollectionAnalyzer) &&
          dynamic_cast<AI::PlayerUnitStrengthEffect*>(battlecry[0].EffectAnalyzer) &&
          battlecry[0].EffectAnalyzerData && battlecry[0].SubjectRequirementHash == MakeHash("BATTLECRY_REQUIREMENTS"),
          "combat effect and subject cached from stock gameplay data");
    info.Unit = &unit;
    const auto score = [&](const AI::ValueManager::ModList& list) {
        return AI::ValueManager::ModifierValue(info, list, changes);
    };
    check(score(battlecry) == Q8{} && score(tortoise) == Q8{}, "no known hostile armies");
    const auto originalCombat = unit.health.combat;
    unit.health.combat = 20;
    hostile[0] = 4;
    hostile[2] = 1;
    auto& combat = *battlecry[0].CollectionAnalyzer;
    combat.Reset(info);
    check(combat.GetNext(info) && int(info.Unit1) == 0 && info.Count == 4 &&
          combat.GetNext(info) && int(info.Unit1) == 2 && info.Count == 1 && !combat.GetNext(info),
          "combat collection skips empty entries in definition order");
    combat.ClearCollection(info);
    check(int(info.Unit1) == -1 && !info.Count && info.Unit == &unit &&
          score(battlecry) == Q8{5} && score(tortoise) == Q8{} && score(volley) == Q8{5},
          "maximum across hostile types, ignored nested requirement, inverse attacking and domain filters");
    {
        using Data = AI::GameRequirementAnalysis::AnalysisData;
        const auto clone = [](const AI::GameRequirementAnalysis& leaf, const char* key, const char* value) {
            const std::unique_ptr<const Data> source(leaf.InitializeData({{key, value}}, {}));
            check(bool(source), "typed requirement data");
            return std::unique_ptr<const Data>(leaf.clone(source.get()));
        };
        AI::CombatTypeMatchesRequirement ranged;
        auto shot = clone(ranged, "CombatType", "COMBAT_RANGED");
        AI::OpponentUnitDomainRequirement domain;
        auto sea = clone(domain, "UnitDomain", "DOMAIN_SEA");
        AI::OpponentPromotionClassRequirement opponent;
        auto archer = clone(opponent, "UnitPromotionClass", "PROMOTION_CLASS_RANGED");
        AI::UnitPromotionClassMatchesRequirement subject;
        auto melee = clone(subject, "UnitPromotionClass", "PROMOTION_CLASS_MELEE");
        info.Unit1 = GameCore::UnitTypes{2};
        check(ranged.MeetsRequirement(info, shot.get(), changes) && !domain.MeetsRequirement(info, sea.get(), changes) &&
              opponent.MeetsRequirement(info, archer.get(), changes) && subject.MeetsRequirement(info, melee.get(), changes),
              "clones retain independent hostile and current unit filters after source destruction");
        info.Unit1 = GameCore::UnitTypes{-1};
        AI::OpponentIsFortifiedRequirement fortified;
        const int previous = unit.operations.fortify_turns;
        unit.operations.fortify_turns = 1;
        check(!fortified.InitializeData({}, {}) && fortified.MeetsRequirement(info, nullptr, changes),
              "fortification checks the current unit");
        unit.operations.fortify_turns = previous;
        AI::OpponentIsDistrictRequirement district;
        AI::DistrictMatchesRequirement match;
        auto& districts = const_cast<GameCore::Definition::DistrictCollection&>(
            GameCore::Definitions::GetDistrictDefinitions());
        check(!districts.size(), "temporary district definition");
        auto center = std::make_unique<GameCore::Definition::District>();
        center->SetCollectionIndex(0);
        center->SetDistrictType("DISTRICT_CITY_CENTER");
        districts.push_back(std::move(center));
        auto cityCenter = clone(match, "DistrictType", "DISTRICT_CITY_CENTER");
        auto unknown = clone(match, "DistrictType", "district_city_center");
        info.District = GameCore::DistrictTypes{0};
        check(!match.InitializeData({}, {}) && unknown && !match.MeetsRequirement(info, unknown.get(), changes),
              "absent and mismatched district arguments never select the center");
        check(!district.InitializeData({}, {}) && !district.MeetsRequirement(info, nullptr, changes) &&
              match.MeetsRequirement(info, cityCenter.get(), changes), "district instance and type are separate");
        info.District = GameCore::DistrictTypes{-1};
        districts.clear();
        AI::PlotHasDistrict plot;
        check(!plot.InitializeData({}, {}) && !plot.MeetsRequirement(info, nullptr, changes), "absent plot");
        const auto view = map.View(unit.GetPlot(f.map)->index);
        info.Plot = &view;
        AI::AiMapChanges planned;
        auto& change = planned.emplace_back();
        change.PlotIndex = view.plot.index;
        change.AddedDistrict = GameCore::DistrictTypes{0};
        check(plot.MeetsRequirement(info, nullptr, planned), "planned district matches plot index");
        info.Plot = nullptr;
    }
    auto& rosterCollection = *hold[0].CollectionAnalyzer;
    scout.unit.operations.delayed_death = true;
    rosterCollection.Reset(info);
    check(rosterCollection.GetNext(info) && info.Unit == &unit && !rosterCollection.GetNext(info),
          "player unit collection skips delayed death");
    rosterCollection.ClearCollection(info);
    check(!info.Unit, "player unit collection clears its subject");
    scout.unit.operations.delayed_death = false;
    info.Unit = &unit;
    hostile[2] = 2;
    check(score(battlecry) == Q8{10} && score(zweihander) == Q8{} && score(hold) == Q8{},
          "combat bonus capped at ten, class mismatch and attached empty ANY set");
    unit.health.combat = 30;
    hostile[3] = 1;
    check(score(zweihander) == Q8{5}, "opponent promotion class match");
    check(commando.size() == 2 && !commando[0].EffectAnalyzer && commando[1].EffectAnalyzerData &&
          commando[0].ModifierId == "COMMANDO_BONUS_IGNORE_CLIFF_WALLS" &&
          commando[1].ModifierId == "COMMANDO_BONUS_MOVEMENT", "missing handler preserves modifier ordering");
    info.Unit = &scout.unit;
    const auto originalSight = scout.unit.sight;
    scout.unit.sight = 2;
    check(score(commando) == Q8{9} && score(sentry) == Q8{7} && score(spyglass) == Q8{3},
          "movement pseudo-yield and scouting production values truncate independently");
    scout.unit.sight = originalSight;
    const auto originalAttack = scout.unit.attack_after_moving;
    scout.unit.attack_after_moving = false;
    check(score(expert) == Q8{3}, "Expert Crew values a new move and attack capability");
    scout.unit.attack_after_moving = true;
    check(score(expert) == Q8{}, "existing move and attack capability");
    scout.unit.attack_after_moving = originalAttack;

    // Put the defensive choice first to separate the level floor from a positive combat score.
    auto previousRows = std::move(rows);
    for (auto name : {"PROMOTION_TORTOISE", "PROMOTION_BATTLECRY"}) {
        auto row = std::make_unique<GameCore::Definition::UnitPromotion>();
        row->SetCollectionIndex(rows.size());
        row->SetUnitPromotionType(name);
        row->SetLevel(1);
        rows.push_back(std::move(row));
    }
    unit.health.combat = 20;
    xp.Reset();
    xp.can_promote = true;
    unit.health.damage = 33;
    a.operations.unit.remaining_q8 = 256;
    roster.manager.SetProcessedTurn(id, false);
    check(run() && xp.HasPromotion(1) && !xp.HasPromotion(0) && unit.HasProcessedTurn() &&
          !xp.can_promote && unit.health.damage == 0 && !a.operations.unit.CanMove() &&
          !f.gameplay.calls && f.gameplay.seed == 123,
          "known hostile archers lift Battlecry above earlier Tortoise without a random tie break");
    rows = std::move(previousRows);
    unit.health.combat = originalCombat;
    hostile.Reset(0);
    catalog.clear();
    weights.clear();

    namespace BT = AI::BehaviorTree;
    AI::Military military;
    player.military_ai = &military;
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    BT::Manager manager;
    manager.Initialize(&player);
    manager.grants = &f.grants;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_PROTECT, {BT::OperationProtectUnitsData{}}};
    auto& op = military.install(0x10003, player);
    tree.AssignOperation(&op);
    op.editTeams().emplace_back().m_teamMembers = {id};
    xp.Reset();
    xp.can_promote = true;
    unit.health.damage = 60;
    roster.manager.SetProcessedTurn(id, false);
    a.operations.unit.remaining_q8 = 256;
    unit.operations.queue.emplace_back(context.skip_id, 0, ops::awake, -1);
    check(BT::OperationProtectUnits::Update(node.Data, player, tree) == BT::ACTION_STATE::BT_SUCCESS,
          "operation promotion damage gate");
    BT::OperationProtectUnits::Execute(node.Data, tree, manager, player);
    check(xp.HasPromotion(0) && !xp.HasPromotion(1) && xp.level == 2 && !xp.can_promote &&
          unit.health.damage == 10 && unit.operations.queue.empty() && unit.HasProcessedTurn() &&
          !a.operations.unit.CanMove() && !f.gameplay.calls,
          "protection clears pending order, promotes first tied choice, heals and exhausts before retreat");
    homeland.DoTurnEnd(AI::Control::ControlPriority{0});
    moves.clear();
    tacticalTurns(raw, f, a, *global);
    definitions.game.map_instance = previousMap;
    Globals::ms_pkParameters = previousParams;
    Globals::ms_pkCurrentGame = previousGame;
    connection.reset();
}

void homelandMoves() {
    namespace AI = GameCore::AI;
    namespace Orders = GameCore::Unit::Operations;
    using Priority = AI::Control::ControlPriority;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.processor.players[0].valid = true;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    auto& cells = influence.bindMap(f.map);
    cells.resize(f.map.GetPlotCount());
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto origin = unit.GetLocation();
    const auto destination = f.neighbor(0)->location;
    auto& group = a.operations.formation->formation;
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    rules.visible = [](auto, auto) { return true; };
    MovementOrders orders{f, a, rules, influence};
    control.trackUpgrade(unit);
    auto& slot = f.config.slots[0];

    auto& moves = const_cast<GameCore::Definition::AllowedMoveCollection&>(
        GameCore::Definitions::GetAllowedMoveDefinitions());
    for (auto name : {"Heal", "Move to Safety", "End Turn", "Explore Land"}) {
        auto row = std::make_unique<GameCore::Definition::AllowedMove>();
        row->SetAllowedMoveType(name);
        row->SetCollectionIndex(moves.GetCount());
        moves.push_back(std::move(row));
    }
    AI::Homeland homeland;
    AI::InitializeIndices();
    const auto& fields = AI::HomelandExplorerTest::fields(homeland);
    check(fields.size() == 4 && fields[0].name == "m_controlId" && fields[1].name == "m_priority" &&
          fields[2].name == "m_additionalPriority" && fields[3].name == "m_prioritizedMoves" &&
          *static_cast<const unsigned*>(fields[0].value) == UINT32_MAX &&
          *static_cast<const Priority*>(fields[1].value) == Priority{0} &&
          *static_cast<const Priority*>(fields[2].value) == Priority{-1} &&
          fields[3].value == &homeland.priorities() &&
          std::none_of(fields.begin(), fields.end(), [](const auto& field) { return field.dirty; }),
          "Homeland registers four clean fields in native order");
    auto bind = [&](int safety, int end) {
        homeland.bindTurn(player, 27, std::array{5, safety, end, -1});
    };
    bind(5, 1);
    const auto& list = homeland.priorities();
    check(list.end() - list.begin() == 4 && list.begin()[0].GetType() == AI::MoveType{2} &&
          list.begin()[1].GetType() == AI::MoveType{0} && list.begin()[2].GetType() == AI::MoveType{1} &&
          list.begin()[3].GetType() == AI::MoveType{-1}, "stable priorities followed by disabled moves");
    const auto run = [&] { return homeland.DoTurn(Priority{0}); };
    slot.level = Religion::minor_level;
    check(run() && unit.GetAiController() == UINT32_MAX, "human control left alone");
    slot.status = 1;
    slot.level = Initialization::major;
    check(run() && unit.GetAiController() == UINT32_MAX, "major orders remain external");
    slot.level = Religion::minor_level;
    homeland.DoTurnActivate(Priority{0}, true);
    check(fields[0].dirty && !fields[1].dirty && fields[2].dirty && fields[3].dirty &&
          *static_cast<const unsigned*>(fields[0].value) == 27,
          "activation updates the bound archive without changing base priority");
    check(homeland.DoTurn(Priority{3}) && unit.GetAiController() == UINT32_MAX, "unmatched priority");
    f.grants.types[0].trader = true;
    check(run() && homeland.remainingUnits().empty(), "trader not recruited");
    f.grants.types[0].trader = false;
    f.grants.types[0].spy = true;
    check(run() && homeland.remainingUnits().empty(), "spy not recruited");
    f.grants.types[0].spy = false;
    unit.operations.delayed_death = true;
    check(run() && homeland.remainingUnits().empty(), "delayed death not recruited");
    unit.operations.delayed_death = false;

    bind(0, -1);
    auto& danger = cells.at(f.p->index);
    danger = 100;
    unit.health.damage = 25;
    check(run() && !unit.HasProcessedTurn() && unit.GetAiController() == 27 &&
          homeland.remainingUnits() == GameCore::IdList{id}, "city-state without a safe plot leaves unit available");
    auto inserted = [&] {
        std::vector<int> result;
        for (const auto& [key, event] : f.events)
            if (key == id && event.type == ops::EventType::inserted) result.push_back(*event.first);
        return result;
    };
    slot.level = Initialization::barbarian;
    unit.health.damage = 0;
    check(run() && !unit.HasProcessedTurn(), "healthy barbarian ignores danger");
    unit.health.damage = 24;
    check(run() && !unit.HasProcessedTurn(), "damaged land unit below quarter threshold");
    unit.health.damage = 25;
    danger = 0;
    check(run() && !unit.HasProcessedTurn(), "zero influence prevents retreat");
    danger = 1;
    check(run() && unit.HasProcessedTurn() && homeland.remainingUnits().empty() &&
          inserted() == std::vector<int>{2}, "quarter damage triggers barbarian fortification");
    homeland.DoTurnEnd(Priority{0});
    check(unit.GetAiController() == UINT32_MAX && control.findUnit(id)->controller == UINT32_MAX,
          "end turn releases both controller views");

    slot.level = Religion::minor_level;
    roster.manager.SetProcessedTurn(id, false);
    bind(2, 1);
    f.contexts.at(id).disabled = true;
    check(run() && unit.HasProcessedTurn() && homeland.remainingUnits().empty() &&
          inserted() == std::vector<int>{2, 3} && a.operations.unit.activity != ops::hold,
          "rejected skip still marks complete and removes the ID before safety");
    f.contexts.at(id).disabled = false;
    check(run() && inserted().size() == 2, "already processed unit not issued a second order");
    roster.manager.SetProcessedTurn(id, false);
    check(run() && unit.HasProcessedTurn() && a.operations.unit.activity == ops::hold &&
          inserted() == std::vector<int>{2, 3, 3}, "end turn submits the live skip request");

    roster.manager.SetProcessedTurn(id, false);
    a.operations.unit.activity = ops::awake;
    unit.health.damage = 0;
    bind(0, -1);
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    std::vector<GameCore::Map::Plot::Instance> views;
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    views.reserve(plots.size());
    for (unsigned i = 0; i < plots.size(); ++i) {
        views.emplace_back(terrain, *f.map.GetPlot(i));
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::Game::Fallout::Manager fallout{f.map};
    fallout.plots.resize(plots.size());
    influence.bindMovement(views, fallout);
    AI::Planning::Instance planner;
    planner.bindPlacement(unit, f.grants, rules, plots);
    planner.Initialize(&unit, targets, 1);
    unit.SetAiPlanner(&planner);
    planner.AddReachablePosition(destination, origin, 1, Q8{1}, false);
    danger = 35;
    check(run() && !unit.HasProcessedTurn(), "danger equal to combat plus fifteen leaves the unit available");
    danger = 36;
    bind(0, 1);
    unit.operations.timer = 1;
    check(run() && unit.HasProcessedTurn() && unit.GetLocation() == origin &&
          inserted() == std::vector<int>{2, 3, 3, 1} && unit.operations.queue.size() == 1 &&
          unit.operations.queue.front().parameters && unit.operations.queue.front().parameters->target == destination,
          "busy queue owns movement after the order batch is cleared, suppressing later skip");
    std::weak_ptr<ops::Parameters> pending = unit.operations.queue.front().parameters;
    unit.operations.timer = 0;
    a.operations.Activate();
    check(unit.GetLocation() == destination && group.location == destination && pending.expired() &&
          f.grants.occupants.GetUnitCount(origin, 0) == 0 && f.grants.occupants.GetUnitCount(destination, 0) == 1 &&
          !f.gameplay.calls, "resumed move updates placement and releases its target without RNG");
    unit.SetAiPlanner(nullptr);

    // Copy and relocate both requests before their original owners go away.
    std::weak_ptr<ops::Parameters> movement;
    std::weak_ptr<UnitCommands::Parameters> command;
    {
        AI::HomelandUnit saved;
        {
            AI::HomelandUnit initial;
            auto move = Orders::MoveTo::MakeRequest(a.operations.context, destination.x, destination.y, 7);
            move.append = move.from_user = true;
            movement = move.parameters;
            Orders::Request retained;
            retained = Orders::Request{move};
            initial.SetUnitOrder(retained);
            GameCore::Unit::Commands::Request join;
            GameCore::Unit::Commands::EnterFormation::MakeRequests(f.commands, 0, id, join);
            command = join.parameters;
            initial.SetUnitCommand(join);
            auto copy = initial;
            auto moved = std::move(copy);
            saved.SetUnitCommand(moved.GetUnitCommand());
            saved.SetUnitOrder(moved.GetUnitOrder());
        }
        auto queue = saved.GetUnitOrder().queueRequest();
        check(queue.parameters && queue.parameters == movement.lock() && queue.parameters->target == destination &&
              queue.append && queue.from_user && queue.flags == 7 && !command.expired() &&
              command.lock() == saved.GetUnitCommand().parameters, "orders own both deferred payloads");
    }
    check(movement.expired() && command.expired(), "last order releases both payloads");
    moves.clear();
}

void formationNode() {
    namespace BT = GameCore::AI::BehaviorTree;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::Military military;
    player.military_ai = &military;
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.editControlId() = 18;
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_MAKE_FORMATION, {BT::MakeFormationData{}}};
    auto& op = military.install(0x10003, player);
    op.editTeams().assign(1, {});
    tree.AssignOperation(&op);

    auto a = f.add(0);
    auto b = f.add(1);
    Simulation::NpcUnit view{tree.GetControlId()};
    view.record = &a.unit;
    control.units.push_back(&view);
    auto joined = [&] { return a.operations.unit.formation == b.operations.unit.formation; };
    auto execute = [&] { BT::MakeFormationNode::Execute(node.Data, tree, manager, player); };
    f.processor.players[0].active = true;
    execute();
    check(!joined(), "unpaired unit");
    op.editTeams()[0].m_formationPairs.push_back({a.unit.id, b.unit.id, a.unit.GetLocation()});
    execute();
    check(!joined(), "human player");
    f.config.slots[0].status = 1;
    f.processor.players[0].active = false;
    execute();
    check(!joined(), "inactive player command rejected");
    f.processor.players[0].active = true;
    tree.editActions()[0] = BT::ACTION_STATE::BT_RUNNING;
    tree.MarkForDestroy(); // Isolate execution from ReleaseUnusedUnits.
    tree.DoGameCoreActions(tree.GetRequestPriority());
    check(joined() && !a.unit.processed_turn && !b.unit.processed_turn, "running leaf enters formation");
    auto* flags = manager.EditBlackboard().GetList<bool>(BT::DataTypes::BOOL_DATA);
    node.Data.get<BT::MakeFormationData>().DestroyFormation.Initialize(
        flags, int(BT::DataTypes::BOOL_DATA), flags->emplace(true));
    execute();
    check(!joined(), "exit formation");
    const auto events = f.events.size();
    execute();
    check(f.events.size() == events && f.gameplay.calls == 0, "single unit exit leaves state unchanged");

    // Missing movement handlers reject each request. Both processed flags still commit.
    UnitOperations::Definitions rows{{}};
    UnitOperations::Registry registry{rows};
    auto c = f.add(1, 0);
    GameCore::Pathfinder::ResultNodeArray approachCache, swapCache;
    a.operations.cache = &approachCache;
    c.operations.cache = &swapCache;
    registry.Bind(f.contexts.at(a.unit.id));
    registry.Bind(f.contexts.at(c.unit.id));
    flags->at(node.Data.get<BT::MakeFormationData>().DestroyFormation.Index()) = false;
    op.editTeams()[0].m_formationPairs.front() = {a.unit.id, c.unit.id, c.unit.GetLocation()};
    execute();
    check(a.unit.processed_turn && c.unit.processed_turn && !b.unit.processed_turn &&
          a.unit.operations.queue.empty() && c.unit.operations.queue.empty() &&
          a.unit.GetLocation() != c.unit.GetLocation() && !f.gameplay.calls, "failed approach and swap");
}

void factories() {
    Fixture f;
    GameCore::XP2::Unit::Commands::Manager registry;
    check(GameCore::Unit::Commands::EnterFormation::Create(f.state)->GetHash() == enter, "EnterFormation factory");
    GameCore::Unit::Commands::EnterFormation::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::EnterFormation*>(registry.GetHandlerFromHash(enter)), "EnterFormation registration");
    check(GameCore::Unit::Commands::ExitFormation::Create(f.state)->GetHash() == exit_formation, "ExitFormation factory");
    GameCore::Unit::Commands::ExitFormation::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::ExitFormation*>(registry.GetHandlerFromHash(exit_formation)), "ExitFormation registration");
    check(GameCore::Unit::Commands::FormCorps::Create(f.state)->GetHash() == form_corps, "FormCorps factory");
    GameCore::Unit::Commands::FormCorps::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::FormCorps*>(registry.GetHandlerFromHash(form_corps)), "FormCorps registration");
    check(GameCore::Unit::Commands::FormArmy::Create(f.state)->GetHash() == form_army, "FormArmy factory");
    GameCore::Unit::Commands::FormArmy::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::FormArmy*>(registry.GetHandlerFromHash(form_army)), "FormArmy registration");
}

void requests() {
    Unit0 key;
    check(key.AsUnitID() == no_unit, "default UnitID");
    key.SetAsUnitID(65538, 0x80000001);
    check(key.AsUnitID() == Component{PlayerTypes(2), 0x80000001, ComponentID::UNIT}, "owner narrowing and unsigned ID");
    key.SetAsUnitID({PlayerTypes(1), 42, ComponentID::UNIT});
    check(key.AsUnitID() == Component{PlayerTypes(1), 42, ComponentID::UNIT}, "UnitID copy");
    GameCore::SharedParameters::SingleUnit read;
    Values input;
    input.scalars = {{0xd6ee6f87, 2}, {0x438a2440, -3}, {0x97b20a17, 17}};
    check(read.Read(input) && read.target == Component{PlayerTypes(2), UINT32_MAX - 2, ComponentID::UNIT}, "shared keys");
    check(GameCore::SharedParameters::SingleUnit::Read(input, 0xd6ee6f87, 7, read.target) && read.target == no_unit,
          "missing field resets both");
    check(GameCore::SharedParameters::SingleUnit::Read(input, 0x438a2440, 0xd6ee6f87, read.target) &&
          read.target == Component{PlayerTypes(-3), 2, ComponentID::UNIT}, "explicit keys");
    Fixture f;
    auto& m = f.commands;
    GameCore::Unit::Commands::Request r;
    check(m.MakeRequest(enter, input, r) && r.parameters->modifiers == 17 &&
          dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == Component{PlayerTypes(2), UINT32_MAX - 2, ComponentID::UNIT},
          "typed map dispatch");
    const auto verify = [&]<typename Handler>(Int id, Hash hash) {
        Handler h(f.state);
        check(h.GetHash() == hash && h.GetCommandType(m) == id &&
              dynamic_cast<Handler*>(m.GetHandler(id)), "replacement slot");
        const auto param = std::dynamic_pointer_cast<GameCore::SharedParameters::SingleUnit>(h.MakeParameters());
        check(param && param->target == no_unit, "fresh parameters");
        check(h.MakeRequests(m, key.target, r) && r.runtime_id == id &&
              dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == key.target, "component request");
        check(h.MakeRequests(m, 7, 32, r) && r.runtime_id == id &&
              dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == Component{PlayerTypes(7), 32, ComponentID::UNIT}, "scalar request");
    };
    verify.operator()<GameCore::Unit::Commands::FormArmy>(8, form_army);
    verify.operator()<GameCore::Unit::Commands::FormCorps>(7, form_corps);
    verify.operator()<GameCore::Unit::Commands::EnterFormation>(3, enter);
    GameCore::Unit::Commands::ExitFormation exit(f.state);
    r.flags = 8;
    check(exit.GetHash() == exit_formation && exit.GetCommandType(m) == 4 &&
          exit.MakeRequests(m, r) && r.runtime_id == 4 && !r.parameters && r.flags == 8,
          "exit discards target");
}

void membership() {
    Fixture f;
    auto soldier = f.add(0), support = f.add(1), civilian = f.add(2), exclusive = f.add(4);
    auto& s = f.state;
    const auto group = *soldier.operations.unit.formation;
    const auto one = *support.operations.unit.formation;
    const auto two = *civilian.operations.unit.formation;
    const auto id = support.unit.id;
    check(!s.CanAddUnit(0, group, nullptr) && !s.CanAddUnit(0, group, 567u) &&
          !s.CanAddUnit(0, group, soldier.unit.id) && !s.CanAddUnit(0, group, exclusive.unit.id) &&
          !s.CanAddUnit(0, one, &civilian.unit) && !s.CanAddUnit(0, two, &support.unit),
          "null, stale, self, class four and singleton conflicts");
    auto& row = f.grants.types[1];
    auto& moving = support.operations.unit;
    moving.domain = 1;
    check(!s.CanAddUnit(0, group, id), "air candidate");
    f.roster.formations[77].id = 77;
    check(s.CanAddUnit(0, 77, &support.unit), "empty formation accepts first");
    f.roster.formations.Destroy(f.roster.formations.Find(77));
    moving.domain = 2;
    support.unit.health.damage = 100;
    check(!s.CanAddUnit(0, group, id), "dead candidate");
    support.unit.health.damage = 0;
    support.unit.operations.delayed_death = true;
    check(!s.CanAddUnit(0, group, id), "delayed");
    support.unit.operations.delayed_death = false;
    row.spy = true;
    check(!s.CanAddUnit(0, group, id), "spy");
    row.spy = false;
    row.trader = true;
    check(!s.CanAddUnit(0, group, id), "trader");
    row.trader = false;
    check(!s.CanAddUnit(0, group, f.add(1, 0).unit.id), "different plot");
    SetFormation(moving, {});
    check(!moving.formation, "clear formation");
    check(s.CanAddUnit(0, *exclusive.operations.unit.formation, id), "absent comparison group");
    SetFormation(moving, one);
    check(moving.formation == one, "assign formation");

    std::vector<Component> first;
    s.report = [&](Hash event, Component joined, Component initial) {
        check(event == 0x7222312b && joined.GetType() == Component::UNIT, "join event");
        first.push_back(initial);
    };
    moving.remaining_q8 = 17;
    s.AddUnit(0, group, id);
    auto& peers = f.roster.formations.at(group);
    check(GetUnitCount(peers) == 2 && peers.members == std::vector<Hash>{soldier.unit.id, id} &&
          peers.remaining_q8 == 17 && !f.roster.formations.contains(one) &&
          moving.formation == group,
          "attachment, destruction and movement");
    check(GetUnitID(peers, 0) == soldier.unit.id && GetUnitID(peers, 1) == id &&
          GetUnitID(peers, 2) == UINT32_MAX && GetUnitID(peers, UINT32_MAX) == UINT32_MAX &&
          support.operations.formation == soldier.operations.formation, "IDs and member view");
    s.AddUnit(0, group, id);
    check(!s.CanAddUnit(0, *f.add(1).operations.unit.formation, soldier.unit.id),
          "non-leading member of source group conflicts");
    s.AddUnit(0, group, civilian.unit.id);
    check(GetUnitCount(peers) == 3 && first == std::vector<Component>{
          UnitLifetime::GetComponentID(soldier.unit), no_unit}, "duplicate rejected, third joins");
}

void escorts() {
    Fixture f;
    GameCore::Unit::Commands::EnterFormation enter_handler(f.state);
    GameCore::Unit::Commands::ExitFormation exit_handler(f.state);
    auto a = f.add(0), b = f.add(1);
    const auto group = *a.operations.unit.formation;
    auto& m = f.commands;
    GameCore::Unit::Commands::Request r;
    Values output;
    m.MakeRequest(enter, {}, r);
    check(!exit_handler.CanStart(a, {}, false, nullptr) &&
          enter_handler.CanStart(a, r, false, nullptr), "implicit target");
    f.grants.types[0].religious_all = true;
    check(!m.CanStart(a, r, true, &output) && output.components.empty(), "religious actor");
    f.grants.types[0].religious_all = false;
    f.grants.types[0].spy = true;
    check(!m.CanStart(a, r), "spy actor");
    f.grants.types[0].spy = false;
    f.grants.types[0].trader = true;
    check(!m.CanStart(a, r), "trader actor");
    f.grants.types[0].trader = false;
    a.operations.unit.domain = 1;
    check(!m.CanStart(a, r), "air actor");
    a.operations.unit.domain = 2;
    auto c = f.add(2);
    f.grants.occupants.AddUnit({PlayerTypes(1), b.unit.id, ComponentID::UNIT}, f.p->location, 0, f.map);
    const auto kb = UnitLifetime::GetComponentID(b.unit);
    const auto kc = UnitLifetime::GetComponentID(c.unit);
    check(!m.CanStart(a, r), "ambiguous");
    enter_handler.MakeRequests(m, 0, 999, r);
    check(!m.CanStart(a, r) && m.CanStart(a, r, false, &output) &&
          output.components.at(candidates) == std::vector<Component>{kb, kc},
          "result query ignores selected target and preserves cell order");
    m.hold_cycling[enter] = true;
    check(m.HoldCycling(a), "hold cycling uses result branch");
    enter_handler.MakeRequests(m, kb, r);
    a.unit.operations.queue.emplace_back(8, 0, ops::awake, -1);
    b.unit.operations.queue.emplace_back(8, 0, ops::awake, -1);
    check(m.CanStart(a, r), "explicit singleton target");
    enter_handler.Start(a, r);
    check(a.operations.unit.formation == group && b.operations.unit.formation == group &&
          a.operations.formation == b.operations.formation && a.unit.operations.queue.empty() &&
          b.unit.operations.queue.empty() && a.operations.unit.activity == ops::awake &&
          b.operations.unit.activity == ops::awake && f.events.back().second.subtype == enter,
          "explicit singleton moves to actor, both queues cleared before start event");
    check(f.events.size() == 7, "two clear and wake sequences, then command");
    for (int i : {0, 3}) {
        const auto id = i == 0 ? a.unit.id : b.unit.id;
        check(f.events[i].first == id && f.events[i].second.type == ops::EventType::deactivated &&
              f.events[i+1].first == id && f.events[i+1].second.type == ops::EventType::emptied &&
              f.events[i+2].first == id && f.events[i+2].second.type == ops::EventType::activity,
              "actor clears and wakes first");
    }
    check(exit_handler.CanStart(b, r, false, nullptr), "multiple members");
    enter_handler.MakeRequests(m, kb, r);
    check(m.CanStart(c, r), "explicit multi-member target");
    m.Execute(c, r);
    check(c.operations.unit.formation == group && c.operations.formation == a.operations.formation,
          "actor joins larger target");
    exit_handler.MakeRequests(m, r);
    exit_handler.Start(b, r);
    const auto new_group = *b.operations.unit.formation;
    check(new_group != group && f.roster.formations.at(new_group).members == std::vector<Hash>{b.unit.id}
          && f.player.movement.formations.at(new_group).GetLocation() == f.p->location &&
          f.roster.formations.at(group).members == std::vector<Hash>{a.unit.id, c.unit.id} &&
          f.grants.layer_zero_counts[f.p->index] == 3 && f.events.back().second.subtype == exit_formation,
          "split, re-place and notify");
    m.MakeRequest(enter, {}, r);
    check(m.CanStart(b, r), "several peers in one group");
    m.Execute(b, r);
    check(b.operations.unit.formation == group && f.gameplay.calls == 0, "implicit join");
}

void implicit_singleton() {
    Fixture f;
    auto a = f.add(0), b = f.add(1);
    GameCore::Unit::Commands::Request r;
    f.commands.MakeRequest(enter, {}, r);
    const auto old = b.operations.unit.formation;
    f.commands.Execute(a, r);
    check(a.operations.unit.formation == old && b.operations.unit.formation == old,
          "implicit singleton keeps peer formation");
    Values out;
    check(!f.commands.CanStart(a, r, false, &out) && out.components.at(candidates).empty(),
          "empty candidate output");
}

void military_gates() {
    Fixture f;
    auto a = f.add(0), late = f.add(0, 5), early = f.add(0, 0), another = f.add(0, 0);
    auto wrong_type = f.add(1, 2);
    wrong_type.operations.unit.combat = 8;
    f.grants.occupants.AddUnit({PlayerTypes(0), 77, ComponentID::UNIT}, f.neighbor(3)->location, 0, f.map);
    auto& m = f.commands;
    GameCore::Unit::Commands::FormCorps corps(f.state);
    GameCore::Unit::Commands::FormArmy army(f.state);
    GameCore::Unit::Commands::Request r;
    Values out;
    const auto kl = UnitLifetime::GetComponentID(late.unit);
    const auto ke = UnitLifetime::GetComponentID(early.unit);
    const auto ka = UnitLifetime::GetComponentID(another.unit);
    const auto selected = UnitLifetime::GetComponentID(a.unit);
    check(corps.CanStart(a, {}, false, &out) &&
          out.components.at(candidates) == std::vector<Component>{ke, ka, kl},
          "six directions then unit order with stale and wrong-type peers");
    check(!army.CanStart(a, {}, true, &out) && out.components.at(candidates).empty(),
          "no corps nearby");
    late.unit.military_formation = 1;
    check(army.CanStart(a, {}, false, &out) && out.components.at(candidates) == std::vector<Component>{kl},
          "singleton accepts adjacent corps");
    army.MakeRequests(m, ke, r);
    check(!army.CanStart(a, r, false, &out) && out.components.at(candidates) == std::vector<Component>{kl},
          "selected army target dominates even with output");
    m.Execute(a, r);
    check(f.events.empty() && f.gameplay.calls == 0 && a.unit.military_formation == 0 &&
          early.unit.operations.location.IsValid(), "rejected command untouched");
    a.unit.military_formation = 1;
    check(m.CanStart(a, r) && !corps.CanStart(a, {}, true, nullptr) &&
          army.CanStart(a, {}, false, &out) &&
          out.components.at(candidates) == std::vector<Component>{ke, ka}, "corps accepts singleton");
    a.unit.military_formation = 0;
    f.training.army_command = false;
    check(!army.CanStart(a, {}, true, nullptr), "army command definition absent");
    f.training.corps_command = false;
    check(!corps.CanStart(a, {}, true, nullptr), "corps command definition absent");
    f.training.corps_command = true;
    f.costs.SetCorpsArmyUnlockCivic(true, true, 55);
    f.training.has_civic = [](Int id) { return id != 55; };
    check(!corps.CanStart(a, {}, true, nullptr), "locked civic");
    f.costs.SetCorpsArmyUnlockCivic(true, true, -1);
    f.slots = 1;
    check(!corps.CanStart(a, {}, true, nullptr), "carrier");
    f.slots = 0;
    a.operations.unit.remaining_q8 = 0;
    check(!corps.CanStart(a, {}, true, nullptr), "immobile actor");
    a.operations.unit.remaining_q8 = 1;
    corps.MakeRequests(m, selected, r);
    check(!m.CanStart(a, r), "same cell");
    corps.MakeRequests(m, kl, r);
    check(!m.CanStart(a, r), "cannot take a corps into another corps");
    corps.MakeRequests(m, ke, r);
    early.unit.levied = true;
    check(!m.CanStart(a, r), "levied target");
    early.unit.levied = false;
    early.operations.unit.remaining_q8 = 0;
    check(m.CanStart(a, r), "target needs no moves");
    corps.MakeRequests(m, no_unit, r);
    m.Execute(a, r);
    check(f.events.size() == 1 && f.events.front().second.subtype == form_corps &&
          a.unit.military_formation == 0 && a.operations.unit.remaining_q8 == 1,
          "unselected legal query only emits base event");
}

void merge_corps() {
    Fixture f;
    auto a = f.add(0), b = f.add(0, 0);
    auto& xp = f.xp(a.unit);
    auto& donor = f.xp(b.unit);
    a.unit.health.damage = 33;
    b.unit.health.damage = 12;
    a.unit.build_charges = 2;
    b.unit.build_charges = 5;
    SetParkCharges(a.unit, 4);
    SetParkCharges(b.unit, 2);
    check(GetParkCharges(b.unit) == 2, "park charges");
    xp.points = 14;
    donor.level = 2;
    donor.points = 8;
    a.unit.promotions = {0};
    b.unit.promotions = {0, 1, 2, 3};
    f.promotions[2].prerequisites = {1};
    f.promotions[3].prerequisites = {4};
    b.unit.citizen_name = 7;
    f.military.abilities = {{true, true}, {false, true}, {true, true}};
    a.unit.veteran.abilities = {1};
    b.unit.veteran.abilities = {1, 2, 2};
    f.live.formation_report = [&](Hash event, const Unit& unit) {
        check(event == 0x577efb25 && unit.health.damage == 33, "rank precedes damage");
        f.order.push_back(1);
    };
    xp.promoted = [&](Int promotion) { f.order.push_back(10 + promotion); };
    f.cities.dispatch = [&](auto step, auto*, auto* unit, Int) {
        if (step != FoundCity::Step::delayed_death) return;
        check(unit == &b.unit && unit->operations.location.IsValid() &&
              a.operations.unit.remaining_q8 > 0 && a.unit.citizen_name == 7, "delay before removal");
        f.order.push_back(4);
    };
    const auto before = b.unit.operations.location;
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::FormCorps handler(f.state);
    handler.MakeRequests(f.commands, 0, b.unit.id, r);
    check(handler.CanStart(a, r, false, nullptr), "formed pair");
    handler.Start(a, r);
    check(f.order == std::vector<Hash>{1, 2, 11, 12, 4, 5, form_corps}, "ordered military effects");
    check(a.unit.military_formation == 1 && a.unit.health.formation == Combat::MilitaryFormation::corps &&
          a.unit.health.damage == 22 && a.unit.build_charges == 5 && GetParkCharges(a.unit) == 4,
          "truncated mean and independent maximum charges");
    check(xp.level == 2 && xp.points == 14 && a.unit.promotions == std::set<Int>{0, 1, 2} &&
          a.unit.citizen_name == 7 && a.unit.veteran.abilities ==
          std::vector<Int>{1, 0, 1}, "XP, valid grants, name and missing permanent abilities");
    check(b.unit.operations.IsDelayedDeath() && f.grants.occupants.GetUnits(before).empty() &&
          f.player.units.size() == 2 && a.operations.unit.remaining_q8 == 0 && f.gameplay.calls == 0,
          "delayed removal, actor exhausted, no ordinary draw");
    check(f.lifetime.DoDelayedDeath(b.unit) && f.player.units.size() == 1, "cleanup boundary");
}

void merge_army() {
    Fixture f;
    auto a = f.add(0), b = f.add(0, 1);
    a.unit.citizen_name = 3;
    b.unit.citizen_name = 4;
    b.unit.military_formation = 1;
    f.xp(b.unit).points = 15;
    f.classes[0].random_choices = 1;
    f.pool.selections = {{0, 0}, {1, 0}, {2, 0}};
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::FormArmy handler(f.state);
    handler.MakeRequests(f.commands, UnitLifetime::GetComponentID(b.unit), r);
    check(handler.CanStart(a, r, false, nullptr), "army selected");
    handler.Start(a, r);
    check(a.unit.military_formation == 2 && a.unit.health.formation == Combat::MilitaryFormation::army &&
          a.unit.citizen_name == 3 && b.unit.health.delayed_death && a.operations.unit.remaining_q8 == 0 &&
          f.events.back().second.subtype == form_army, "army retains actor name and actor ID");
    check(f.xp(a.unit).can_promote && f.gameplay.calls == 3 && f.gameplay.seed == 1668141782u &&
          f.pool.proposed == std::vector<ProposedPromotion>{{1, a.unit.id}},
          "threshold reached during XP transfer draws for random promotion choices");
}

void minorHomeland(Test::DefinitionContext& definitions, sqlite3* raw) {
    using namespace GameCore::Definition;
    auto& connection = definitions.context.m_pGameplayDatabase;
    homelandTables(raw);
    check(!sqlite3_exec(raw, R"(
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_GENEVA','LEADER_MINOR_CIV_SCIENTIFIC'),
            ('LEADER_MINOR_CIV_SCIENTIFIC','LEADER_MINOR_CIV_DEFAULT'),('LEADER_MINOR_CIV_DEFAULT',NULL);
        INSERT INTO LeaderTraits VALUES ('LEADER_MINOR_CIV_GENEVA','MINOR_CIV_GENEVA_TRAIT'),
            ('LEADER_MINOR_CIV_SCIENTIFIC','MINOR_CIV_SCIENTIFIC_TRAIT');
        INSERT INTO LeaderTraits VALUES ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT');
        INSERT INTO AiLists VALUES ('Minor Civ Homeland','MINOR_CIV_DEFAULT_TRAIT','Homeland',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems(ListType,Item) VALUES
            ('Minor Civ Homeland','First Turn Settler'), ('Minor Civ Homeland','Move to Safety'),
            ('Minor Civ Homeland','Promotion'), ('Minor Civ Homeland','Builder Outside Ring'),
            ('Minor Civ Homeland','End Turn');
    )", nullptr, nullptr, nullptr), "Minor Civ Homeland in tactics.xml order");
    auto& leaders = const_cast<LeaderCollection&>(GameCore::Definitions::GetLeaderDefinitions());
    auto leader = std::make_unique<Leader>();
    leader->SetCollectionIndex(0);
    leader->SetLeaderType("LEADER_MINOR_CIV_GENEVA");
    leaders.push_back(std::move(leader));
    auto& moves = const_cast<AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    const auto add = [&](const char* name, int value, bool tactical = false) {
        std::unique_ptr<Database::IDatabaseQuery1> insert(connection->Query(
            "INSERT INTO AllowedMoves VALUES (?,?,1,?)", -1));
        check(insert && insert->Bind(1, name, false) && insert->Bind(2, value) && insert->Bind(3, int(tactical)),
              "minor move row");
        insert->Step();
        auto move = std::make_unique<AllowedMove>();
        move->SetCollectionIndex(moves.GetCount());
        move->SetDatabaseRowId(moves.GetCount() + 1);
        move->SetAllowedMoveType(name);
        move->SetValue(value);
        move->SetIsIsHomeland(true);
        move->SetIsIsTactical(tactical);
        moves.push_back(std::move(move));
    };
    add("First Turn Settler", 0);
    add("Move to Safety", 1, true);
    add("End Turn", 3);
    add("Promotion", 17, true);
    add("Builder Outside Ring", 30);
}

void cityStateOpening(int monumentCulture) {
    namespace AI = GameCore::AI;
    using namespace GameCore::Definitions;
    using GameCore::Context::Globals;

    Opening f;
    auto& cities = f.cities.players.at(0).cities;
    GameCore::Player::Cities::CityList heldCities;
    heldCities.Swap(cities.Slots());
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.ever_alive = true;
    player.location = f.p->location;
    player.difficulty = 0;
    f.processor.players[0].active = f.processor.players[0].alive = true;
    f.game.lists.alive = f.game.lists.minors = f.game.lists.ever_alive = {0};
    f.cities.BindPlotYields(f.yields);
    f.cities.workers = [&](GameCore::City::Instance& city) {
        return CityWorkers(f.cities, city, f.workers);
    };

    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open city-state rules");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto* previousContext = Globals::GetContext();
    Test::DefinitionContext definitions{f.game};
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    definitions.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    GameCore::Game::GlobalParameters parameters;
    auto* previousParameters = std::exchange(Globals::ms_pkParameters, &parameters);
    GameCore::Game::Instance active;
    active.global_ai = &definitions.global_ai;
    auto* previousGame = std::exchange(Globals::ms_pkCurrentGame, &active);
    minorHomeland(definitions, raw);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE SavingTypes(SavingType);
        INSERT INTO SavingTypes VALUES ('SAVING_SLUSH_FUND'),('SAVING_UNITS'),('SAVING_PLOTS'),('SAVING_GREAT_PEOPLE');
        INSERT INTO AiLists VALUES ('DefaultSavings','MINOR_CIV_DEFAULT_TRAIT','SavingTypes',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems(ListType,Item,Favored,Value) VALUES
            ('DefaultSavings','SAVING_GREAT_PEOPLE',1,1),('DefaultSavings','SAVING_PLOTS',1,1),
            ('DefaultSavings','SAVING_SLUSH_FUND',1,3),('DefaultSavings','SAVING_UNITS',1,4);
        CREATE TABLE Buildings(BuildingType);
        INSERT INTO Buildings VALUES ('BUILDING_MONUMENT');
        CREATE TABLE AiOperationTypes(OperationType);
        CREATE TABLE AiScoutUses(ScoutUseType);
        CREATE TABLE BoostHandlers(HandlerId);
        CREATE TABLE Districts(DistrictType);
        CREATE TABLE AiBuildSpecializations(SpecializationType);
        CREATE TABLE CityEvents(EventType);
        CREATE TABLE UnitPromotionClasses(PromotionClassType);
        CREATE TABLE SettlementPreferences(PreferenceType);
        CREATE TABLE PlotEvalConditions(ConditionType);
        INSERT INTO PlotEvalConditions VALUES ('Nearest Enemy City'),('Nearest Friendly City'),('New Resources'),
            ('Inner Ring Yield'),('Total Yield'),('Coastal'),('Fresh Water'),('Specific Resource'),
            ('Specific Feature'),('Resource Class'),('Foreign Continent'),('Cultural Pressure');
        INSERT INTO AiLists VALUES ('StandardSettlePlot','TRAIT_LEADER_MAJOR_CIV','PlotEvaluations',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems(ListType,Item,Favored,Value) VALUES ('StandardSettlePlot','Fresh Water',0,20);
    )", nullptr, nullptr, nullptr), "the default minor trait inherits no major settlement weights");
    const auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows,
                                   auto setType) -> T& {
        auto row = std::make_unique<T>();
        auto& ref = *row;
        row->SetCollectionIndex(rows.GetCount());
        setType(*row);
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
        check(rows.Find(ref.GetTypeHash()) == &ref, "opening definition resolves by type hash");
        return ref;
    };
    auto& slot = f.config.slots[0];
    slot.SetAsAI();
    slot.leader = GetLeaderDefinitions().At(0)->GetTypeHash();
    slot.civilization = 0;
    append(GetCivilizationDefinitions(), [](auto& row) { row.SetCivilizationType("CIVILIZATION_GENEVA"); });
    auto& grass = append(GetTerrainDefinitions(), [](auto& row) { row.SetTerrainType("TERRAIN_GRASS"); });
    f.defs.terrains[0].SetTerrainType(grass.GetTerrainType());
    f.defs.terrains[0].SetCollectionIndex(grass.GetCollectionIndex());
    for (auto name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"}) {
        auto& yield = append(GetYieldDefinitions(), [name](auto& row) { row.SetYieldType(name); });
        yield.SetDefaultValue(1.0f);
    }
    for (auto name : {"SAVING_SLUSH_FUND", "SAVING_UNITS", "SAVING_PLOTS", "SAVING_GREAT_PEOPLE"})
        append(GetSavingTypeDefinitions(), [name](auto& row) {
            row.SetDatabaseRowId(row.GetCollectionIndex() + 1);
            row.SetSavingType(name);
        });
    f.defs.city_production = 2;
    for (auto name : {"SETTLEMENT_MIN_VALUE_NEEDED", "SETTLEMENT_ADDITIONAL_VALUE_PER_CITY", "SETTLEMENT_DECAY_TURNS",
                      "SETTLEMENT_DECAY_AMOUNT", "SETTLEMENT_CITY_MINIMUM_VALUE", "SETTLEMENT_CITY_VALUE_MULTIPLIER"})
        append(GetSettlementPreferenceDefinitions(), [name](auto& row) { row.SetPreferenceType(name); });
    for (auto name : {"Nearest Enemy City", "Nearest Friendly City", "New Resources", "Inner Ring Yield",
                      "Total Yield", "Coastal", "Fresh Water", "Specific Resource", "Specific Feature",
                      "Resource Class", "Foreign Continent", "Cultural Pressure"}) {
        append(GetPlotEvalConditionDefinitions(), [name](auto& row) {
            row.SetDatabaseRowId(row.GetCollectionIndex() + 1);
            row.SetConditionType(name);
        });
    }
    append(GetCivilizationLevelDefinitions(), [&](auto& row) { row.m_CivilizationLevelTypeHash = slot.level; });
    for (auto name : {"PSEUDOYIELD_UNIT_COMBAT", "PSEUDOYIELD_UNIT_EXPLORER", "PSEUDOYIELD_UNIT_NAVAL_COMBAT",
                      "PSEUDOYIELD_NUCLEAR_WEAPON", "PSEUDOYIELD_STANDING_ARMY_VALUE"}) {
        auto& weight = append(GetPseudoYieldDefinitions(), [name](auto& row) { row.SetPseudoYieldType(name); });
        weight.SetDefaultValue(1.0f);
    }
    auto& settler = append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_SETTLER"); });
    settler.SetIsFoundCity(true);
    settler.SetBaseMoves(2);
    settler.SetFormationClass("FORMATION_CLASS_CIVILIAN");
    settler.SetDomain("DOMAIN_LAND");
    f.grants.types[0].hash = f.training_types[0].hash = settler.GetUnitTypeHash();
    f.grants.types[0].combat = settler.GetCombat();
    f.grants.types[0].formation_class = settler.GetFormationClassHash();
    f.training_types[0].found_city = true;
    f.training.major = false;
    auto& warrior = append(GetUnitDefinitions(), [](auto& row) { row.SetUnitType("UNIT_WARRIOR"); });
    warrior.SetDomain("DOMAIN_LAND");
    warrior.SetIsCanTrain(true);
    warrior.SetBaseMoves(2);
    warrior.SetCombat(20);
    f.grants.types[1].hash = f.training_types[1].hash = warrior.GetUnitTypeHash();
    f.grants.types[1].combat = f.training_types[1].combat = warrior.GetCombat();
    f.training_types[0].domain = f.training_types[1].domain = 2;
    f.costs.entries.resize(2);
    f.costs.entries[0].cost = 80;
    f.costs.entries[1].cost = 40;
    f.costs.build_units = {0, 1};
    Initialization::UnitManager units{f.player, f.training, f.pool};
    f.player.unit_manager = &units;

    // Supply construction rules for this small catalog. Both bids must be
    // computed by the new city's center evaluator before the queue is edited.
    auto& monument = append(GetBuildingDefinitions(), [](auto& row) { row.SetBuildingType("BUILDING_MONUMENT"); });
    GameCore::Definition::Building_YieldChange change;
    change.SetYieldReference(GetYieldDefinitions().At(4));
    change.SetYieldChange(monumentCulture);
    monument.m_YieldChanges.push_back(&change);
    f.cities.capital_buildings.resize(1);
    std::array<GameCore::Definition::Building_XP2, 1> growth{};
    BuildingWork work;
    std::optional<BuildingCompletion> completion;
    PlayerBuildingProduction buildings;
    buildings.build_buildings = {0};
    BuildingDefinition building;
    building.rules.type_hash = monument.GetBuildingTypeHash();
    building.rules.cost = 60;
    BuildingProduction construction{{&building, 1}};
    construction.major = false;
    construction.player = &buildings;
    construction.game = &f.cities;
    definitions.global_ai.InitializeAnalyzers();
    definitions.global_ai.m_unitAbilityModifiers.resize(2);
    definitions.global_ai.m_valueHorizons = {10, 100};
    definitions.global_ai.m_defaultAiDiscount = 0; // Compare undiscounted full turns of income.
    player.era = 0;
    f.stats.player = &f.player;
    f.player.statistics = &f.stats;
    f.game.player_to_index[0] = 0;
    GameCore::Player::Influence envoys;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, f.player.techs, f.player.treasury, f.culture, f.player.culture, envoys, stock};
    UnitOwner::Manager ownership{f.lifetime, f.live, f, f,
        [&](auto& u) -> GameCore::Unit::Experience& { return f.xp(u); }};
    const bool founders[]{settler.IsFoundCity(), warrior.IsFoundCity()};
    DismissalCommands::State levies{ownership, founders};
    levies.players[0].production = &f.costs;
    upkeep.levies = &levies;
    GameCore::Trade::Manager routes{f.map};
    routes.yield_count = 6;
    routes.base_range = 6;
    routes.players[0].Initialize(0, true, {6, 1, 0});
    routes.players[0].major = false;
    routes.players[0].city_state = true;
    for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) routes.players[0].revealed.insert(i);
    upkeep.trade.emplace(routes, 0);
    roster.manager.upkeep = &upkeep;
    GameCore::Game::DiplomaticRelations relations{1};
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Deals::Treaties terms{relations};
    terms.alive = f.game.lists.alive;
    Deals::Context context;
    context.treaties = &terms;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    diplomacy.yield_count = GetYieldDefinitions().GetCount();
    diplomacy.Bind();
    GameCore::Player::Diplomacy participant;
    relations.players[0] = &participant;
    participant.Initialize(0, diplomacy, {});
    // Fresh diplomacy initializes the first-impression table twice.
    check(f.gameplay.calls == 128, "separate diplomacy setup from opening-turn draws");
    const auto beforeTurn = f.gameplay;
    Components::Context parent;
    Components::Game components{parent, {}};
    components.great_people_index = components.GetComponentCount();
    components.AddComponent(GameCore::Game::GreatPeople::CreateComponent(), "GreatPeople");
    auto& people = *GameCore::Game::GreatPeople::Edit(components);
    components.unit_upgrade_index = components.GetComponentCount();
    components.AddComponent(std::make_unique<GameCore::Unit::Upgrade::Manager>(f.lifetime, f.training, f.live,
        f.climate, f, f, [&](auto& u) -> GameCore::Unit::Experience& { return f.xp(u); }), "UnitUpgrade");
    f.game.components = &components;
    GameCore::Map::Instance map{f.map, f.world};
    auto& sight = map.EditPlayerVisibility();
    sight.Initialize(16, 12, true, false);
    sight.InitializePlayer(0);
    f.game.visibility = &sight;
    sight.RevealAllPlots(0);
    f.game.map_instance = &map;
    auto* region = map.EditRegions().Add();
    region->SetArea(map.EditAreas().Add()->GetID());
    for (auto& plot : map.GetRegionBuilder().owners) {
        plot = region;
        region->ChangePlotCount(1);
    }
    map.View(f.neighbor(0)->index).ChangeRiverCrossingCount(1);
    definitions.global_ai.Initialize();
    definitions.global_ai.InitializeFromStartPositions();

    AI::Targets targets;
    player.external_targets = &targets;
    targets.EditKnowledgeBase().Initialize(&player);
    AI::InfluenceMap influence;
    influence.Initialize(&player);
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    auto a = f.add(0);
    auto& unit = a.unit;
    const auto id = unit.GetID();
    const auto start = unit.GetLocation();
    GameCore::Rules::Players::Shared::Instance rules{f.map, a.operations.formation->formation, f.roster.units, 0, 0};
    rules.players[0].player = &f.roster;
    rules.players[0].valid = rules.players[0].alive = true;
    rules.definitions[0].formation_class_hash = f.grants.types[0].formation_class;
    MovementOrders orders{f, a, rules, influence};
    std::vector<Movement::Plot> plots(f.map.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.map.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.map);
    AI::Planning::Manager planning;
    planning.bindUnit = [&](auto& planner, auto& record) {
        planner.bindPlacement(record, f.grants, rules, plots);
        planner.bindSearch(pool, sight.GetVisibility(0), {1, 2, 1, 2});
    };
    AI::Control::Manager control;
    AI::CityManager cityManager{roster};
    AI::GrandStrategic strategy;
    AI::Homeland homeland;
    AI::Research research;
    AI::CultureAi culture;
    AI::Military military;
    player.research_ai = &research;
    player.culture_ai = &culture;
    player.military_ai = &military;
    f.defs.districts = {{PlotYield::city_center}};
    std::array<ZoningDefinition, 1> zones{};
    GameCore::Player::Districts districts{zones, {0}};
    districts.owner = &player;
    PlotYield::DistrictState center{0, true};
    DistrictWork cityCenter{center, -1};
    GameCore::City::Districts zoning{districts, f.yields, {&cityCenter}};
    // At founding 512 base Production becomes 461 Q8 with one missing
    // amenity. The Warrior gets the new melee-strength bonus.
    constexpr int warriorValue = (100 - 23) * (256 + 128);
    const int monumentValue = (100 - 34) * monumentCulture * 256;
    const ProductionItem expected = monumentValue > warriorValue ?
        ProductionItem{ProductionKind::building, 0} : ProductionItem{ProductionKind::unit, 1};
    Religion::FaithInputs faith{f.faith};
    std::optional<CityPurchase> purchase;
    cityManager.configure = [&](AI::CityBuild& build) {
        auto& city = build.city();
        purchase.emplace(city.queue, city.GetID(), roster.grants.treasury, roster.grants.religion, faith, f);
        purchase->territory = &f.cities;
        purchase->plot_purchase_enabled = true;
        build.purchase = &*purchase;
    };
    int foundedAt = -1;
    f.cities.dispatch = [&](FoundCity::Step step, auto* city, auto*, int) {
        if (step == FoundCity::Step::district_complete) {
            purchase->center = work.center = f.map.GetPlotIndex(city->GetLocation());
            zoning.center = cityCenter.plot = work.center;
            cityCenter.SetCity(*city);
            f.yields.plots.at(work.center).district = &center;
            city->yields->buildings.resize(1);
            city->growth.buildings = growth;
            completion.emplace(city->buildings, 0);
            completion->work = &work;
            building.completion = &*completion;
            construction.city = city;
            city->queue.effects.buildings = &construction;
            city->queue.effects.districts = &zoning;
            f.training.city = &city->city;
            city->queue.effects.units = &f.training;
        } else if (step == FoundCity::Step::city_ai) {
            foundedAt = control.priority;
            const auto& build = city->GetCityBuildAI();
            check(routes.cities.empty() && routes.FindCityTrade(city->key) == &city->GetTrade() &&
                  &city->GetTrade().GetCity() == city && city->GetTrade().plot == work.center &&
                  city->yields->trade == &city->GetTrade() && city->yields->trade_manager == &routes,
                  "placement binds the city-owned trade component and its yield queries");
            check(city->yields->GetYieldFromTiles(1) == 2 * 256 && city->yields->GetProductionYield() == 461 &&
                  build.HasAnalyzedSurroundings() && !definitions.global_ai.AreJobsRunning() &&
                  build.evaluators.size() == 37 && build.evaluators[0].GetEvaluation().Owned &&
                  std::ranges::count(build.plots, true, &AICities::PlotEvaluation::owned) == 7 &&
                  build.UnitValue(0) == (100 - 45) * 256 && build.UnitValue(1) == warriorValue &&
                  build.BuildingValue(0, nullptr) == monumentValue && city->queue.IsEmpty(),
                  "joined city analysis prices Settler, Warrior and Monument before any order");
        }
    };
    player.ai_control = &control;
    player.unit_planning = &planning;
    player.m_pkHomelandAI = &homeland;
    player.grand_strategic_ai = &strategy;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    control.Initialize(&player);
    cityManager.Initialize(control);
    roster.grants.treasury.SetGoldBalance(1280 * 256);
    player.InitializeAiSystems();
    auto& economy = player.GetEconomicAI();
    check(economy.IsInitialized() && &economy == &cityManager.economy && economy.people == &people &&
          player.GetTreasury() == &roster.grants.treasury && economy.balance() == 0 &&
          economy.yieldPriorityBoosts().size() == GetYieldDefinitions().GetCount(),
          "Geneva inherits DefaultSavings from the minor trait and binds the live timeline and treasury");
    std::vector<int> moves;
    for (const auto& move : homeland.priorities()) moves.push_back(int(move.GetType()));
    check(control.IsInitialized() && planning.IsInitialized() && control.controllers.size() == 1 &&
          moves == std::vector<int>{0, 1, 3, 4, 2} && control.units.empty() &&
          !unit.GetAiPlanner() && f.grants.occupants.GetUnitCount(start, 0) == 1,
          "Geneva inherits all five minor Homeland moves before activation");

    // Replace the registry before dispatch. Only the Homeland reader can
    // recover the controller callback that keeps this slot alive at BeginTurn.
    AI::ValueManager movementValues{};
    std::stringstream movement;
    Serialization::OStream writer{movement, movementValues, {}};
    writer << control.controllers << influence << planning << homeland;
    const auto homeId = control.controllers.at(0).GetID();
    control.controllers.Clear();
    Serialization::IStream reader{movement, movementValues, {}};
    reader >> control.controllers;
    check(control.Find(homeId) && !control.Find(homeId)->callbacks, "controller callback is transient");
    reader >> influence >> planning >> homeland;
    check(planning.boundTo(player) && influence.NumCells() == f.map.GetPlotCount(),
          "restored Geneva planning and influence before the priority passes");
    check(movement.peek() == EOF && control.Find(homeId)->callbacks &&
          homeland.priorities().begin()->GetType() == AI::MoveType{0},
          "loaded minor controller recovers First Turn Settler before founding");

    // A prior generation of the Homeland controller slot cannot retain the settler.
    unit.SetAiController(control.controllers.at(0).GetID() ^ 0x10000u);
    control.BeginTurn();
    control.DoTurnActivate(true, f.gameplay);
    // Q8 shares 85, 113, 28, 28 leave ten gold unassigned. No class is available.
    const std::array<Q8, 4> openingSavings{575, 565, 140, 0};
    check(economy.balance() == 1280 && std::ranges::equal(economy.savings(), openingSavings),
          "economic activation allocates the treasury and releases the great person reserve before founding");
    const auto* planner = unit.GetAiPlanner();
    check(sight.GetVisibility(0).IsRevealed(start) && f.cities.IsValidFoundLocation(0, start) &&
          map.View(f.neighbor(0)->index).IsFreshWater() && strategy.boundTo(player) &&
          strategy.IsDoneOffTurn() && !definitions.global_ai.AreJobsRunning() &&
          strategy.GetCityPlanner().GetSettlePreferences().size() == 12 &&
          strategy.GetSettleScoreFor(start) == Q8{0} && strategy.GetSettleScoreFor(f.neighbor(0)->location) == Q8{0} &&
          planner && planner->CanReach(f.neighbor(0)->location, 1, true, 0, nullptr) &&
          control.units.size() == 1 && control.units[0]->record == &unit &&
          unit.GetAiController() == UINT32_MAX && control.findUnit(id)->controller == UINT32_MAX &&
          cities.empty() && f.events.empty(), "joined region scores and live reachability precede orders");
    check(research.HasAnalyzedTechTree() && culture.HasAnalyzedPolicyTree() && military.HasAnalyzedForces() &&
          player.GetDiplomaticAI().HasAnalyzedDiplomaticRelations(),
          "the control passes finish the city's analysis prerequisites before Homeland");
    std::vector<int> priorities;
    control.update.emplace_back([&](int priority) {
        if (!cities.empty()) {
            const auto& queue = cities.begin()->second.queue;
            if (priority > 2) check(queue.IsEmpty(), "CheckProduction leaves founding orders empty");
            else {
                priorities.push_back(priority);
                check(queue.entries.size() == 1 && queue.Front()->item == expected,
                      "the higher bid is present on the first priority-two dispatch and persists");
            }
        }
        return true;
    });
    control.DoTurn(true, f.gameplay);
    std::vector<int> inserted;
    for (const auto& [key, event] : f.events)
        if (key == id && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
    check(control.IsDoneTurn() && f.orderPriorities == std::vector<int>{3} &&
          inserted == std::vector<int>{7} && cities.size() == 1 &&
          unit.HasProcessedTurn() && unit.operations.IsDelayedDeath() && !unit.GetLocation().IsValid() &&
          !f.grants.occupants.GetUnitCount(start, 0) && homeland.remainingUnits().empty(),
          "zero scores leave the legal founder in place for one Found City operation");
    // FoundCity::Start sets bAction only (0x2d9e66e). Activate stops on delayed death before continuing the node.
    check(unit.operations.queue.size() == 1 && unit.operations.queue.front().runtime_id == 7 &&
          a.operations.unit.activity == ops::operation && !unit.operations.timer,
          "the AI founder retains its single Found City node without a human animation timer");
    const auto& city = cities.begin()->second;
    check(city.GetLocation() == start && city.IsCapital() && city.center_complete && city.city.population == 1 &&
          player.capital == start && city.turn.culture.plots_acquired == 6 && city.HasCityBuildAI() &&
          cityManager.Find(city.city_build_ai_id) == &city.GetCityBuildAI() && city.GetCityBuildAI().priority() == 2 &&
          strategy.GetPrimaryRegions() == GameCore::IdList{region->GetID()},
          "the city manager owns the founded capital and the strategy promotes its region");
    // Empty tech and civic graphs report 100 percent progress, scaling the base 50 to 250.
    const auto frontier = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, city, 7)->location;
    check(purchase && city.GetCityBuildAI().purchase == &*purchase &&
          purchase->GetPlotPurchaseCost(frontier) == 250 && economy.CanPurchasePlot(frontier) &&
          !economy.TryPurchasePlot(frontier) && std::ranges::equal(economy.savings(), openingSavings) &&
          economy.balance() == 1280 && player.GetTreasury()->GetGoldBalance() == 1280 * 256,
          "the capital quotes its frontier but the city-state annexation rule blocks spending its plot reserve");
    check(foundedAt == 3 && priorities == std::vector<int>{2, 1, 0} &&
          !city.queue.units_q8[1] && !city.queue.buildings_q8[0] &&
          cityManager.Find(city.city_build_ai_id)->defaultBuildValue().raw == std::max(warriorValue, monumentValue),
          "the new capital selects its computed bid at priority two and keeps it through zero");
    for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
        const bool owned = f.map.GetPlotDistance(start, f.map.GetPlotXY(i)) <= 1;
        const auto& tile = f.cities.plots.at(i);
        check(tile.owner == (owned ? 0 : -1) && map.View(i).tile().GetOwner() == tile.owner &&
              (tile.purchased == city.key) == owned && (tile.working == city.key) == owned,
              "center and six neighbors agree across placement, plot yields and working city");
    }
    control.DoTurnDeactivate(true);
    check(!unit.GetAiPlanner() && f.gameplay.calls == beforeTurn.calls && f.gameplay.seed == beforeTurn.seed && !f.map_rng.calls && !f.map_rng.seed,
          "deactivation releases the planner without a gameplay or map draw");
    // Dispatch the next off-turn in stages. The city is visited before the
    // player subscribers and may submit only after the last dependency joins.
    control.BeginTurn();
    auto& build = cities.begin()->second.EditCityBuildAI();
    const auto blocked = [&] {
        return build.DoOffTurn([] { return OffTurnStatus::stop; }) == OffTurnStatus::more &&
               !build.doneOffTurn() && !build.evaluation.IsUpdated() && !definitions.global_ai.AreJobsRunning();
    };
    const auto pass = [&] {
        const bool more = control.DispatchOffTurn(true);
        definitions.global_ai.WaitForJobs();
        return more;
    };
    check(!research.HasAnalyzedTechTree() && !culture.HasAnalyzedPolicyTree() &&
          !player.GetDiplomaticAI().HasAnalyzedDiplomaticRelations() && blocked(),
          "a new turn cannot reuse the founding analysis");
    check(pass() && research.HasAnalyzedTechTree() && !culture.HasAnalyzedPolicyTree() && blocked(),
          "technology alone does not unlock city evaluation");
    check(pass() && culture.HasAnalyzedPolicyTree() &&
          !player.GetDiplomaticAI().HasAnalyzedDiplomaticRelations() && blocked(),
          "city evaluation still waits for diplomacy after policy analysis");
    for (int i = 0; i < 3 && !player.GetDiplomaticAI().HasAnalyzedDiplomaticRelations(); ++i) pass();
    check(player.GetDiplomaticAI().HasAnalyzedDiplomaticRelations() && !build.doneOffTurn(),
          "diplomatic completion releases the city on its next visit");

    routes.players[1].Initialize(1, true, {6, 1, 0});
    const WorkerCityID key{1, 42};
    auto& destination = f.cities.players[1].cities.try_emplace(key.id, key, f.grants.State(1).religion).first->second;
    destination.identity.location = {10, 6};
    destination.EditTrade().plot = f.map.GetPlotIndex(destination.GetLocation());
    auto& known = targets.EditKnowledgeBase().m_knownCities.emplace_back();
    known.m_id = GameCore::Player::CityID(GameCore::PlayerTypes{1}, key.id);
    known.m_location = destination.GetLocation();
    check(routes.FindCityTrade(key) == &destination.GetTrade() && !build.GetTrade().HasTradePathTo(known.GetId()),
          "a newly observed destination has no cached path");
    pass();
    check(cityManager.IsDoneOffTurn() && build.GetTrade().HasTradePathTo(known.GetId()) &&
          city.queue.entries.size() == 1 && city.queue.Front()->item == expected &&
          f.gameplay.calls == beforeTurn.calls && f.gameplay.seed == beforeTurn.seed,
          "the joined city job leaves the existing order and gameplay RNG alone");
    // The queue chosen by the previous turn's priority-two listener now
    // receives the live city's first production, without a supplied rate.
    transfers.RefreshViews();
    roster.ActivateCity(city.GetID());
    check(city.queue.entries.size() == 1 && city.queue.Front()->item == expected &&
          city.queue.GetCurrentBuildProgress() == 461 && city.yields->happiness == Happiness::Displeased &&
          build.focus.data() == city.citizens.focus.data() && f.workers.size() == FoundCity::CityHexspace::GetNumPlots() &&
          f.gameplay.calls == beforeTurn.calls && f.gameplay.seed == beforeTurn.seed && !f.map_rng.calls,
          "the first city activation applies the live amenity penalty to the selected Warrior or Monument");

    const auto slotId = city.city_build_ai_id;
    auto& wonders = f.game.GetSignals().wonder_started;
    auto& contracts = player.GetSignals().received_new_contract;
    const auto wonderCount = wonders.GetSubscriptionCount(), contractCount = contracts.GetSubscriptionCount();
    cities.begin()->second.ReleaseCityBuildAI();
    check(!city.HasCityBuildAI() && !cityManager.Find(slotId) &&
          wonders.GetSubscriptionCount() + 1 == wonderCount && contracts.GetSubscriptionCount() + 1 == contractCount &&
          city.queue.GetCurrentBuildProgress() == 461, "releasing the city AI detaches its game and player handles");
    economy.Uninitialize();
    player.GetDiplomaticAI().Uninitialize();
    military.Uninitialize();
    culture.Uninitialize();
    research.Uninitialize();
    participant.Uninitialize();
    f.game.player_lifecycle.diplomacy = nullptr;
    f.game.components = nullptr;
    roster.manager.upkeep = nullptr;
    homeland.Uninitialize();
    planning.Uninitialize();
    cityManager.Uninitialize();
    control.Uninitialize();
    definitions.global_ai.Uninitialize();
    definitions.context.m_pGameplayDatabase.release()->Destroy();
    Globals::ms_pkCurrentGame = previousGame;
    Globals::ms_pkParameters = previousParameters;
    Globals::ms_pkCurrentContext = previousContext;
}

void builderResourceGrab(Test::DefinitionContext& definitions) {
    namespace AI = GameCore::AI;
    using GameCore::Context::Globals;
    using GameCore::Utilities::MakeHash;
    using namespace GameCore::Definition;
    using Build = GameCore::Unit::Operations::XP2::BuildImprovement;

    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "minor Homeland database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto& connection = definitions.context.m_pGameplayDatabase;
    connection = std::make_unique<Database::SQLiteConnection>(raw);
    minorHomeland(definitions, raw);
    auto& leaders = const_cast<LeaderCollection&>(GameCore::Definitions::GetLeaderDefinitions());
    auto& moves = const_cast<AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    auto& resources = const_cast<ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    Fixture f;
    f.defs.resources.resize(3);
    f.viewer.unlocked.resize(3);
    for (auto category : {"RESOURCECLASS_BONUS", "RESOURCECLASS_STRATEGIC", "RESOURCECLASS_LUXURY"}) {
        auto row = std::make_unique<Resource>();
        row->SetCollectionIndex(resources.GetCount());
        row->SetResourceClassType(category);
        row->hash = 400 + resources.GetCount();
        auto& view = f.defs.resources.at(resources.GetCount());
        view.SetCollectionIndex(row->GetCollectionIndex());
        view.SetResourceClassType(category);
        view.hash = row->GetTypeHash();
        resources.push_back(std::move(row));
    }
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    f.grants.experience = f.military.experience;
    f.processor.players[0].valid = true;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Religion::minor_level;
    f.config.slots[0].leader = leaders.At(0)->GetTypeHash();
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.ever_alive = true;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    player.ai_control = &control;
    AI::Targets targets;
    player.external_targets = &targets;
    AI::InfluenceMap influence;
    player.influence_map = &influence;
    influence.bindMap(f.map).resize(f.map.GetPlotCount());
    GameCore::Map::Instance map{f.map, f.world};
    f.game.map_instance = &map;

    f.grants.types[1].hash = MakeHash("UNIT_BUILDER");
    auto a = f.add(1);
    auto& unit = a.unit;
    unit.ai_type = 1;
    unit.build_charges = 3;
    auto& context = f.contexts.at(unit.GetID());
    context.map = &f.map;
    context.player_human = context.unit_human = false;
    context.visible_to_any_human = [](auto) { return false; };
    GameCore::Pathfinder::ResultNodeArray cache;
    a.operations.cache = &cache;
    UnitOperations::Definitions rows{{{ops::skip_hash}, {ops::move_to_hash}, {Build::GetOperationHash()}}};
    UnitOperations::Registry registry{rows};
    registry.Initialize();
    registry.RegisterAvailable({.build = &f.builder});
    registry.Bind(context);

    GameCore::Game::Instance game;
    AI::GlobalAi global;
    game.global_ai = &global;
    auto* previousGame = std::exchange(Globals::ms_pkCurrentGame, &game);
    global.Initialize();
    control.Initialize(&player);
    AI::Homeland homeland;
    check(homeland.Initialize(&player), "minor controller");
    std::vector<int> order;
    for (const auto& move : homeland.priorities()) order.push_back(int(move.GetType()));
    check(order == std::vector<int>{0, 1, 3, 4, 2}, "settler, safety, promotion, builder then skip");
    const auto run = [&](int wanted, bool busy = true) {
        a.operations.Clear();
        unit.operations.timer = busy;
        roster.manager.SetProcessedTurn(unit.GetID(), false);
        f.events.clear();
        control.DoTurnActivate(true, f.gameplay);
        check(!unit.HasProcessedTurn() && unit.operations.queue.empty(), "activation only prepares the move list");
        control.DoTurn(true, f.gameplay);
        check(control.IsDoneTurn() && unit.HasProcessedTurn() && homeland.remainingUnits().empty() &&
              unit.GetAiController() == UINT32_MAX && control.findUnit(unit.GetID())->controller == UINT32_MAX &&
              !f.gameplay.calls, "one completed builder turn releases both controller views without RNG");
        std::vector<int> inserted;
        for (const auto& [id, event] : f.events)
            if (id == unit.GetID() && event.type == ops::EventType::inserted) inserted.push_back(*event.first);
        check(inserted == std::vector<int>{wanted}, "exactly the selected minor operation");
    };

    f.city.identity.location = {2, 6};
    f.yields.cities.front().center = f.map.GetPlotIndex(f.city.GetLocation());
    f.plot.resource = 0;
    auto& first = f.other(0);
    first.owner = 0;
    first.city_id = 42;
    first.resource = 1;
    f.defs.resources[1].tech = 0;
    f.techs.definitions = {{25}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    f.viewer.techs = &f.player.techs;
    f.yields.techs = &f.techs;
    auto& second = f.other(1);
    second.owner = 0;
    second.city_id = 42;
    second.resource = 2;
    check(f.yields.GetVisibleResource(0, 1) == -1, "strategic resource hidden");
    run(1);
    const auto& queue = unit.operations.queue;
    check(queue.size() == 1 && queue.front().flags == 8 && queue.front().parameters->target == f.neighbor(0)->location,
          "unrevealed strategic precedes an equidistant luxury while the bonus underfoot is ignored");
    first.improvement = 0;
    run(1);
    check(queue.size() == 1 && queue.front().parameters->target == f.neighbor(1)->location,
          "improved plot gives way to luxury");
    second.owner = 1;
    run(0);
    second.owner = 0;
    second.city_id = 99;
    run(0);
    second.city_id = 42;
    f.city.identity.location = {4, 6};
    f.plot.owner = -1;
    run(0); // The inner-ring fallback does not reach the queue.
    f.city.identity.location = {2, 6};
    f.plot.owner = 0;
    unit.build_charges = 0;
    run(0);
    unit.build_charges = 3;
    f.plot.resource = 2;
    run(0); // No valid improvement on the nearest plot, even though a farther resource exists.

    f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold}};
    f.defs.improvements = {{MakeHash("IMPROVEMENT_PLANTATION")}};
    f.builder.definitions.resize(1);
    auto& plantation = f.builder.definitions.front();
    plantation.SetImprovementType("IMPROVEMENT_PLANTATION");
    plantation.resources = {{2}};
    plantation.units = {{0}};
    run(2, false);
    check(f.plot.improvement == -1 && unit.build_charges == 3 && a.operations.unit.CanMove(),
          "XP2 build handler rejects a mismatched builder without a second skip");
    plantation.units = {{1}};
    f.city.city.ChangePopulation(1);
    f.city.citizens.plots.resize(2);
    std::array<WorkerPlot, 2> plots{};
    plots[0].location = f.city.GetLocation();
    plots[1].location = f.p->location;
    std::array<WorkerYield, 3> yields{{{0}, {1}, {2}}};
    f.cities.workers = [&](GameCore::City::Instance& city) {
        WorkerInputs inputs{city.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.yield_rules = &f.yields;
        return inputs;
    };
    run(2, false);
    check(f.plot.improvement == 0 && unit.build_charges == 2 && !a.operations.unit.CanMove(),
          "ring four plantation consumes one charge and ends movement");

    // Supply an agenda after the stock minor turns. Both receivers must modify
    // their own existing priorities and re-sort before the next activation.
    check(!sqlite3_exec(raw, R"(
        INSERT INTO Difficulties VALUES ('EASY'), ('HARD');
        INSERT INTO AgendaTraits VALUES ('AGENDA_MOVES','TRAIT_MOVES');
        INSERT INTO AiLists VALUES ('Adjust HL',NULL,'Homeland','HARD',NULL,'TRAIT_MOVES'),
                                  ('Adjust TA',NULL,'Tactics','HARD',NULL,'TRAIT_MOVES');
        INSERT INTO AiFavoredItems(ListType,Item,Value) VALUES
            ('Adjust HL','First Turn Settler',1), ('Adjust TA','Promotion',4),
            ('Adjust TA','Move to Safety',5);
    )", nullptr, nullptr, nullptr), "movement agenda registrations");
    auto& agendas = const_cast<AgendaCollection&>(GameCore::Definitions::GetAgendaDefinitions());
    auto agenda = std::make_unique<Agenda>();
    const int index = agendas.GetCount();
    agenda->SetCollectionIndex(index);
    agenda->SetAgendaType("AGENDA_MOVES");
    agendas.push_back(std::move(agenda));
    AI::Tactical tactical;
    check(tactical.Initialize(&player), "agenda tactical receiver");
    const auto types = [](const AI::MoveList& list) {
        std::vector<int> result;
        for (const auto& move : list) result.push_back(int(move.GetType()));
        return result;
    };
    AI::MoveList unchanged;
    unchanged = tactical.priorities();
    unchanged.Modify(GameCore::AgendaTypes{index}, AI::MoveListType{-1}, GameCore::HandicapTypes{1});
    unchanged.Update();
    check(types(unchanged) == types(tactical.priorities()), "unknown move list ignores the agenda");
    const auto seed = f.gameplay.GetSeed();
    const auto level = std::exchange(player.difficulty, 0);
    player.InitializeAgenda(index);
    check(types(homeland.priorities()) == order && int(tactical.priorities().begin()->GetType()) == -1,
          "both movement handlers reject an agenda above player difficulty");
    player.difficulty = 1;
    player.InitializeAgenda(index);
    check(types(homeland.priorities()) == order &&
          types(tactical.priorities()) == std::vector<int>{3, 1, -1, -1, -1},
          "equal priorities keep collection order and the tactical list receives separate additions");
    player.InitializeAgenda(-1);
    check(types(homeland.priorities()) == order, "missing agenda leaves the tied priorities alone");
    player.InitializeAgenda(index);
    check(types(homeland.priorities()) == std::vector<int>{1, 0, 3, 4, 2} &&
          !f.gameplay.calls && f.gameplay.GetSeed() == seed, "agenda additions accumulate without RNG");
    player.difficulty = level;
    tactical.Uninitialize();
    agendas.clear();
    homeland.Uninitialize();
    control.Uninitialize();
    global.Uninitialize();
    Globals::ms_pkCurrentGame = previousGame;
    resources.clear();
    moves.clear();
    leaders.clear();
    connection.release()->Destroy();
}

}

int main() {
    zombieMode();
    // Targets constructs CityTradeInfo, which reads both yield counts even for movement-only tests.
    Simulation::Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    check(GameCore::Context::Globals::GetContext() == &definitions.context &&
          GameCore::Context::Globals::GetDefinitions() != nullptr,
          "formation AI uses the active definition repository");
    influenceGeneration();
    moveUnitNode();
    operationMoveNode();
    protectUnitNode();
    operationPillageCity(false);
    operationPillageCity(true);
    operationPillageCity(true, true);
    operationProtectUnits(false);
    operationProtectUnits(true);
    decodeUnits();
    {
        GameCore::Game::Instance active;
        active.global_ai = &definitions.global_ai;
        auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
        firstTurnSettler(definitions);
        homelandMoves();
        planningTurns();
        explorerMoves(definitions);
        GameCore::Context::Globals::ms_pkCurrentGame = previous;
    }
    check(!definitions.game.map_instance && GameCore::Context::Globals::GetContext() == &definitions.context,
          "exploration releases the borrowed map without replacing the definitions context");
    cityStateOpening(1);
    cityStateOpening(2);
    builderResourceGrab(definitions);
    formationNode();
    factories();
    requests();
    membership();
    escorts();
    implicit_singleton();
    military_gates();
    merge_corps();
    merge_army();
    promotionMoves(definitions);
    {
        const auto attack = campOperation(*definitions.context.m_pkDefinitions);
        const auto naval = navalOperation(*definitions.context.m_pkDefinitions);
        std::optional<Test::CampAttackRules> rows;
        Test::BehaviorTreeGame game(&definitions.global_ai);
        definitions.global_ai.Initialize();
        rows.emplace(true, false, Test::simpleCityDefense);
        GameCore::AI::BehaviorTree::BehaviorTree::InitializeUpdateFunctions();
        GameCore::AI::BehaviorTree::Factory::Edit().Initialize();
        for (bool hostile : {false, true})
            std::make_unique<TacticalScenario>(2, 1, true)->navalPatrol(definitions, naval, hostile);
        garrisonCity();
        campOrders(definitions, false);
        campOrders(definitions, true, false);
        campOrders(definitions, true);
        campOrders(definitions, false, true, &attack);
        GameCore::AI::BehaviorTree::Factory::Edit().Uninitialize();
        rows.reset();
        auto& repo = *definitions.context.m_pkDefinitions;
        const_cast<GameCore::Definition::BehaviorTreeCollection&>(repo.GetBehaviorTreeDefinitions()).clear();
        const_cast<GameCore::Definition::NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions()).clear();
        Test::AssaultRules assault;
        GameCore::AI::BehaviorTree::Factory::Edit().Initialize();
        retaliationOrders(definitions);
    }
}

// XP2 test 0x2d51f40 SingleUnit::toString
