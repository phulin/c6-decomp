#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "DefinitionContext.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameEffects/Effects/AdjustUnitDisasterCharges.hpp"
#include "GameCore/Game/RandomEvents/Operations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::DisasterDamage;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
namespace re = Simulation::RandomEvents;
namespace py = Simulation::PlotYield;
using List = std::vector<Id>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter,
                 ops::Effects, Combat::HealthEffects, CityEndEffects {
    using Id = re::Id;
    Simulation::Map::LiveCityMap map{5, 5, false, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields yields{map, defs};
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &yields};
    GameCore::Game::Fallout::Manager fallout{map};
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random rng, map_rng;
    init::Initializer game{config, processor, rng, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Map::Improvement::Builder builder{cities, yields};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Game::RandomEvents damage{climate, builder, lifetime, *this, *this};
    re::Manager& events = damage.events;
    World::RandomEvents& world = damage.world;
    Simulation::Weather::Context weather{events};
    GameCore::Governor::Instance governor{};
    py::DistrictState center{0, true}, campus{1, true};
    Id garrison = 0, outer = 0;
    TurnDistrict defense{8, garrison, outer};
    DistrictWork work{campus, 11, 0, &defense};
    std::map<Hash, ops::Context> contexts{};
    std::map<Hash, GameCore::Unit::Operations::Manager> operations{};
    List hits{}, kills{}, reports{};
    GameCore::Game::PlayerRandomDamageArray counts{};

    GameCore::Player::Instance& initialize_player(Id id) {
        if (!game.manager_initialized) {
            game.InitializePlayerManager();
            game.player_lifecycle.definitions.random_events = 2;
        }
        config.slots[id].level = init::major;
        return *game.ManagerInitializePlayer(id, 0);
    }

    Fixture() {
        rng.Initialize(1);
        processor.turn = 18;
        events.definitions = {{.type=1, .effect_operator=re::one_off, .hexes=1}};
        events.event_index = [](Id key) { return key == 10001 ? 1 : key; };
        events.alive_players = {2};
        events.weather = &weather;
        fallout.OnMapInitialized();
        events.fallout = &fallout;
        defs.buildings.resize(4);
        defs.districts = {{py::city_center}, {55}};
        defs.improvements = {{77}, {78}};
        cities.plots.resize(map.GetPlotCount());
        cities.players[2].cities.try_emplace(4, WorkerCityID{2, 4}, grants.State(2).religion);
        city().identity.location = map.GetPlotXY(12);
        city().city.ChangePopulation(3);
        city().buildings.entries = {{11}, {11}, {11}, {12}};
        for (auto& tile : yields.plots) tile.terrain = 0;
        for (Id plot : {10, 11, 12}) {
            yields.plots[plot].owner = 2;
            yields.plots[plot].city_id = 4;
        }
        yields.plots[11].district = &campus;
        yields.plots[12].district = &center;
        damage.buildings = {{4}, {20}, {20}, {80}};
        damage.districts[11] = &work;
        damage.assigned = [&](WorkerCityID) { return &governor; };
        governor.ChangePreventStructuralDamage(1);
        damage.operations = [&](GameCore::Unit::Instance& unit) -> GameCore::Unit::Operations::Manager& { return operations.at(unit.id); };
        damage.Bind();
        check(events.damage_manager == &damage, "event manager binds live disaster dispatch");
    }
    GameCore::City::Instance& city() { return cities.players.at(2).cities.at(4); }
    void improve(Id type) {
        yields.plots[10].improvement = cities.plots[10].improvement = type;
        yields.plots[10].pillaged = false;
    }
    GameCore::Unit::Instance& unit(Id owner, Hash id, Id type, Id domain, bool civilian = false) {
        auto& player = grants.State(owner);
        auto& u = player.units.emplace(id, GameCore::Unit::Instance{owner, type, id}).first->second;
        u.layer = 0;
        if (civilian) u.health.formation_class = Combat::FormationClass::civilian;
        u.operations.location = map.GetPlotXY(10);
        u.operations.queue.emplace_back(3, 1, 0, -1);
        grants.occupants.AddUnit({GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::UNIT}, u.operations.location, 0, map);
        ++grants.layer_zero_counts[10];
        auto& moving = player.movement.units[id];
        moving.domain = domain;
        auto& context = contexts[id];
        context.owner = owner;
        context.unit_id = id;
        context.skip_id = 3;
        context.move_to_id = 4;
        operations.emplace(id, GameCore::Unit::Operations::Manager{moving, u.operations, nullptr, context, *this});
        return u;
    }
    void dispatch(Hash type, Id plot, Id low = 0, Id high = 0, Id duration = 0) {
        damage.rules = {{type, 10001, low, high, duration}};
        damage.DealEventDamage(0, plot, counts, rng);
    }
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    std::vector<std::pair<Hash, ops::Event>> operation_events;
    void Send(Id, Hash unit, ops::Event event) override { operation_events.emplace_back(unit, event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void DamageChanged(const Combat::MeleeUnit& u, Id, Id, Id) override { hits.push_back(u.id); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    void Kill(Combat::MeleeUnit& unit, bool delay, Id player) override {
        check(delay && player == -1, "combat death request");
        kills.push_back(unit.id);
        lifetime.Kill(unit, delay, player);
    }
    void StartDestroy(Hash, Id) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(Id, Hash) override { return nullptr; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(Id, Hash, Hash) override {}
    Id GarrisonHeal() const override { return 0; }
    bool IsMajor(Id) const override { return true; }
    bool CanRaze(Hash, Id) const override { return false; }
    void ReportDamage(Hash district, Hash, Id current, Id) override {
        check(district == 8, "reported district");
        reports.push_back(current);
    }
};

void player_effects_in_game() {
    Fixture f;
    f.game.InitializePlayerManager();
    f.game.player_lifecycle.definitions.random_events = 2;
    f.config.slots[2].level = f.config.slots[4].level = init::major;
    auto& owner = *f.game.ManagerInitializePlayer(2, 0);
    auto& visitor = *f.game.ManagerInitializePlayer(4, 0);
    auto& unit = f.unit(4, 2, 11, 2);
    f.lifetime.at_war = [](Id a, Id b) { return a == 4 && b == 2; };
    Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::RandomEvent>();
    row->SetRandomEventType("FLOOD");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::RandomEventCollection&>(GameCore::Definitions::GetRandomEventDefinitions()).push_back(std::move(row));
    Modifiers::Events::Objects objects{f.cities, f.yields};
    GameEffects::Instance effects{objects.pool};
    auto source = objects.MakeObject(&owner);
    auto target = objects.MakeObject(&visitor);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->arguments = {{"RandomEventType", "FLOOD"}, {"Amount", "50"}, {"NoDamage", "true"}};
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(def), source};
    using namespace GameEffects::Effects;
    auto increase = GameEffects::Factories::EffectFactory<AdjustRandomEventModifiedDamageOpposingPlayer>{}.Create(params);
    auto immunity = GameEffects::Factories::EffectFactory<AdjustRandomEventNoUnitDamage>{}.Create(params);
    check(increase && immunity && increase->Apply(source, 1) && immunity->Apply(target, 1), "live player modifiers");
    Id affected = -1;
    f.damage.DamageUnit(10, 2, 10, 10, 1, affected, f.rng);
    check(affected == 4 && !unit.health.damage && f.rng.calls == 1, "immunity keeps damage draw");
    immunity->Remove(target, 1);
    f.damage.targets[1].units = {11};
    f.damage.DamageSpecifiedUnit(10, 10001, affected, 10, 10, f.rng);
    check(unit.health.damage == 15 && f.rng.calls == 2, "raw event and tile owner bonus");
    increase->Remove(source, 1);
    f.damage.DamageUnit(10, 2, 10, 10, 1, affected, f.rng);
    check(unit.health.damage == 25 && f.rng.calls == 3, "bonus removed immediately");
    owner.SetAvoidedRandomEvents(GameCore::RandomEventTypes(1));
    check(f.damage.AvoidsRandomEvent(10, 1) && !f.damage.AvoidsRandomEvent(9, 1) &&
          !f.damage.AvoidsRandomEvent(10, 2), "territory reads event list");
    GameCore::Map::Player::Visibility::Manager sight(f.game);
    f.game.visibility = &sight;
    sight.Initialize(5, 5, false, false);
    Visibility::Builder reveal{sight};
    reveal.SetRevealed(4, 10, true);
    List recipients;
    f.damage.report_avoidance = [&](Id recipient, Hash notice, PlotCoord coord, Id event, Id player) {
        check(notice == 0x2dbbe750 && coord == f.map.GetPlotXY(10) && event == 1 && player == 2,
              "avoided flood notification payload");
        recipients.push_back(recipient);
    };
    owner.SetAvoidedRandomEvents(GameCore::RandomEventTypes(42));
    check(!f.damage.AvoidsRandomEvent(10, 42) && !f.damage.AvoidsRandomEvent(-1, 1) &&
          !f.damage.AvoidsRandomEvent(10, 10001) && f.damage.AvoidsRandomEvent(10, 1),
          "definition and plot validity, unconverted event key for list membership");
    f.damage.AvoidsRandomEventNotification(-1, 1);
    f.damage.AvoidsRandomEventNotification(10, 42);
    f.damage.AvoidsRandomEventNotification(9, 1);
    f.damage.AvoidsRandomEventNotification(10, 1);
    check(recipients == List{4}, "only revealed recipients");
    reveal.SetRevealed(2, 10, true);
    f.damage.AvoidsRandomEventNotification(10, 1);
    check(recipients == List{4, 2, 4}, "alive major allocation order");
    f.config.slots[2].level = init::barbarian;
    f.game.InitializeLists();
    check(!f.damage.AvoidsRandomEvent(10, 1), "non-major owners excluded");
    f.damage.AvoidsRandomEventNotification(10, 1);
    check(recipients == List{4, 2, 4}, "excluded owner produces no notice");
    f.config.slots[2].level = init::major;
    f.game.InitializeLists();
    f.resources.roster = &f.game;
    f.resources.definitions[3] = {2, 10};
    def->arguments = {{"Amount", "25"}, {"ResourceUsageType", "RESOURCE_USAGE_BUILDING"}};
    auto reduction = GameEffects::Factories::EffectFactory<AdjustCO2GenerationReduction>{}.Create(params);
    check(reduction && reduction->Apply(source, 2), "emissions effect");
    f.resources.ConsumeResource(2, 3, 4, 0, true);
    check(f.resources.consumed.at(0).amount_q8 == 3 * 256 && f.resources.co2_by_usage[0] == 60,
          "live emissions reduction");
    f.game.UninitializePlayer(2);
    check(!f.damage.AvoidsRandomEvent(10, 1) && !f.resources.GetCO2GenerationReduction(2, 0),
          "callbacks tolerate player removal");
    f.game.ManagerInitializePlayer(2, 0);
    check(!f.damage.AvoidsRandomEvent(10, 1) && !f.resources.GetCO2GenerationReduction(2, 0),
          "slot reuse does not inherit modifiers");
}

void counters() {
    Fixture f;
    auto& a = f.counts;
    check(a.empty() && a.GetDistrictsPillaged().empty(), "empty event");
    for (const auto& row : a.counts)
        for (Id value : row) check(!value, "all 64 by 19 counters start at zero");
    for (Id slot = 0; slot < 19; ++slot) a.add_count(63, slot, 1 << slot);
    check(a.GetAffectedTilesCount(63) == 1+2+16+32+4+2048+32768+4+131072 &&
          a.GetKilledPopCount(63) == 64 && a.GetKilledUnitsCount(63) == 256+512+128+65536,
          "exact native slot sums include specified pillage twice");
    a.AdjustFertility(63, -1);
    a.add_count(64, 1, 5);
    a.add_count(-1, 6, 5);
    a.AdjustFertility(64, 2);
    a.AdjustFertility(-1, 2);
    check(a.GetFertilityAdded(63) == 8191 && a.at(63).fertility == 8191 && a.totals.size() == 1, "fertility slot");
    for (Id invalid : {-1, 64}) {
        check(!a.GetAffectedTilesCount(invalid) && !a.GetKilledPopCount(invalid) &&
              !a.GetKilledUnitsCount(invalid) && !a.GetFertilityAdded(invalid),
              "unsigned player range guard");
    }
    f.dispatch(0x5c2e7a7d, 10);
    List trace;
    f.events.effects.damage_signal = [&](Id type, const GameCore::Game::PlayerRandomDamageArray& raw) {
        check(type == 1 && &raw == &a, "raw array first");
        trace.push_back(-1);
    };
    f.weather.alive_majors = {4, 2};
    f.events.effects.player_damage = [&](Id type, Id player, Hash tiles, Hash pop, Hash units) {
        check(type == 1 && !tiles && !units && pop == (player == 2), "per-major payload");
        trace.push_back(player);
    };
    a.SendSignal(f.events, 1);
    check(trace == List{-1, 4, 2}, "includes unaffected majors in roster order");
    f.events.weather = nullptr;
    f.events.alive_majors = {2};
    a.SendSignal(f.events, 1);
    check(trace == List{-1, 4, 2, -1, 2}, "fallback major roster");
}

void improvements() {
    Fixture f;
    auto& d = f.damage;
    Id owner = 77;
    auto& tile = f.yields.plots[10];
    check(!d.PillageImprovement(10, owner) && owner == 77, "absent improvement");
    f.improve(0);
    f.governor.established = true;
    check(!d.DestroyImprovement(10, owner) && !d.PillageImprovement(10) &&
          tile.improvement == 0 && !tile.pillaged, "established governor");
    f.governor.established = false;
    f.builder.drought_improvements[1] = {1};
    check(!d.PillageSpecifiedImprovement(10, 10001, owner) &&
          !d.DestroySpecifiedImprovement(10, 10001, owner), "unmatched improvement");
    d.resistant.insert(0);
    check(d.DestroyImprovement(10, owner) && owner == 77 && tile.pillaged &&
          tile.improvement == 0, "resistance drops output player");
    f.dispatch(0x33c793b8, 10);
    check(f.counts.empty(), "resistance suppresses report");
    check(d.PillageImprovement(10, owner) && owner == 2 && d.PillageImprovement(10),
          "repeated pillage counts");
    f.dispatch(0x8400a083, 10);
    f.builder.drought_improvements[1].push_back(0);
    check(d.PillageSpecifiedImprovement(10, 10001, owner), "specified pillage resolves hash");
    f.dispatch(0x02593f1f, 10);
    check(d.DestroySpecifiedImprovement(10, 10001, owner) && tile.improvement == -1 &&
          f.cities.plots[10].improvement == -1 && !tile.pillaged, "specified bypasses resistance");
    f.improve(1);
    f.dispatch(0xcaf81548, 10);
    f.improve(1);
    check(d.DestroyImprovement(10) && tile.improvement == -1, "destruction overload");
    f.improve(1);
    f.dispatch(0x33c793b8, 10);
    check(f.counts.at(2).tiles == 4 && !f.rng.calls, "four improvement operations");
    for (Id slot = 0; slot < 4; ++slot) check(f.counts.counts[2][slot] == 1, "improvement slot");
    f.improve(1);
    tile.owner = -1;
    check(!d.PillageImprovement(10) && !d.DestroyImprovement(10), "unowned");
    tile.owner = 2;
    tile.city_id = 42;
    check(!d.PillageImprovement(10) && !tile.pillaged, "lost city");
}

void repair_progress() {
    Fixture f;
    auto& queue = f.city().queue;
    queue.buildings_q8.resize(4);
    queue.districts_q8.resize(2);
    queue.zoning_plots.resize(2, -1);
    ZoningDefinition types[2]{};
    types[1].canal = true;
    GameCore::Player::Districts costs{types, {10, 52}};
    GameCore::City::Districts districts{costs, f.yields, {&f.work}};
    f.work.cost = 33;
    PillageEffects effects{f.map};
    effects.plots = f.cities.plots;
    effects.plots[11].valid_domains = 7;
    List order;
    effects.building_changed = [&](Id b, bool value) {
        check(value && queue.buildings_q8[b] == 15 * 256, "whole building progress before signal");
        order.push_back(b);
    };
    effects.district_pillaged = [&](DistrictWork& work) {
        check(work.IsPillaged() && queue.districts_q8[1] == 24 * 256 &&
              queue.zoning_plots[1] == 11 && effects.plots[11].valid_domains == 6,
              "repair progress and closed canal before district signal");
        order.push_back(9);
    };
    effects.notify = [](auto, auto, auto) { throw std::runtime_error("no named pillager"); };
    queue.effects.pillage = &effects;
    queue.effects.districts = &districts;
    f.damage.building_cost = [](const GameCore::City::Instance&, Id) { return 21; };
    check(f.damage.PillageDistrict(11) && f.damage.PillageDistrict(11) &&
          order == List{0, 1, 2, 9, 9} && f.defense.pillaged && !f.rng.calls,
          "same district hit twice, changed buildings signal once");
}

void structures() {
    Fixture f;
    auto& d = f.damage;
    auto& buildings = f.city().buildings;
    Id owner = -1;
    check(d.GetFirstPillagableBuilding(f.city(), f.work) == 1, "first highest cost");
    d.buildings[1].pillage = false;
    check(!d.PillageBuilding(11, owner) && !d.PillageBuilding(12, owner) && owner == -1,
          "first is protected, no fallback, center excluded");
    d.buildings[1].pillage = true;
    check(d.PillageBuilding(11, owner) && owner == 2 && buildings.IsPillaged(1), "single pillage");
    f.dispatch(0x940c14e1, 11);
    check(buildings.IsPillaged(2), "skip pillaged");
    f.defense.garrison_max = 1;
    check(d.GetFirstPillagableBuilding(f.city(), f.work) == -1, "garrison");
    f.defense.garrison_max = 0;
    f.defs.districts[1].internal_only = true;
    check(d.GetFirstPillagableBuilding(f.city(), f.work) == -1, "internal only");
    f.defs.districts[1].internal_only = false;
    d.buildings[0].wonder = true;
    check(d.GetWonderAtLocation(buildings, 11) == 0 && d.GetWonderAtLocation(buildings, 12) == -1 &&
          !d.PillageDistrict(11, owner), "wonder immunity");
    f.dispatch(0x17548057, 11);
    f.dispatch(0x17548057, 12);
    d.buildings[0].wonder = false;
    f.campus.complete = false;
    check(!d.PillageDistrict(11), "incomplete district");
    f.campus.complete = true;
    f.defs.districts[1].hash = 0x62f1b509;
    check(!d.PillageDistrict(11), "excluded district type");
    f.defs.districts[1].hash = 55;
    d.buildings[0].pillage = false;
    buildings.entries[1].pillaged = buildings.entries[2].pillaged = false;
    List trace;
    d.building_pillaged = [&](GameCore::City::Instance&, Id index) { trace.push_back(index); };
    d.district_pillaged = [&](GameCore::City::Instance&, DistrictWork&) { trace.push_back(9); };
    check(d.PillageDistrict(11) && f.defense.pillaged && f.campus.pillaged &&
          !buildings.IsPillaged(0) && trace == List{1, 2, 9}, "building order and district state");
    f.dispatch(0x17548057, 11);
    check(f.counts.GetDistrictsPillaged() == List{11, 12, 11} && f.counts.counts[2][5] == 1,
          "district attempts include rejections");
    check(!d.PillageSpecifiedDistrict(11, 10001, owner), "missing district target");
    d.targets[1].districts = {1};
    trace.clear();
    check(d.PillageSpecifiedDistrict(11, 10001, owner) && trace == List{0, 1, 2, 9} &&
          buildings.IsPillaged(0), "specified district ignores XP2 building exclusion");
    f.dispatch(0x94d0056f, 11);
    check(f.counts.at(2).tiles == 3, "district and building totals");
    d.targets[1].buildings = {-1, 2, 1, 2, 3};
    trace.clear();
    d.remove_building = [&](GameCore::City::Instance&, Id index) { trace.push_back(index); };
    check(!d.DestroySpecifiedBuilding(11, 10001, owner) &&
          !d.DestroySpecifiedBuilding(12, 9, owner), "requires center and definition");
    f.dispatch(0xb8eaa363, 12);
    check(trace == List{2, 1, 3} && buildings.HasBuilding(0) && !buildings.HasBuilding(1) &&
          !buildings.IsPillaged(1) && f.counts.counts[2][18] == 1 &&
          d.DestroySpecifiedBuilding(12, 10001, owner), "resolved city counts even with no removals");
}

void cities() {
    Fixture f;
    Id owner = 42;
    auto& d = f.damage;
    auto& city = f.city();
    f.governor.established = true;
    check(d.LosePopulation(11, owner) && owner == 2 && city.city.GetPopulation() == 2,
          "loss on non-center bypasses governor");
    f.dispatch(0x5c2e7a7d, 12);
    owner = 42;
    check(!d.LosePopulation(10, owner) && owner == 42 && city.city.GetPopulation() == 1 &&
          f.counts.at(2).population == 1, "last citizen protected");
    check(!d.DestroyCity(10, owner) && !d.DestroyCity(8, owner), "center required");
    List trace;
    d.city_signal = [&](Id id, GameCore::City::Instance& target) {
        check(id == 2 && &target == &city, "destruction signal payload");
        trace.push_back(1);
    };
    d.destroy_and_move_capital = [&](GameCore::City::Instance& target, bool flag) {
        check(!flag && &target == &city, "destruction request");
        trace.push_back(2);
    };
    check(d.DestroyCity(12, owner) && owner == 2 && trace == List{1, 2}, "signal then destroy");
    f.dispatch(0x24424839, 12);
    check(f.counts.counts[2][14] == 1 && !f.counts.at(2).tiles, "city count separate");
}

void defenses() {
    Fixture f;
    auto& d = f.damage;
    Id owner = 77;
    check(!d.DamageGarrison(11, 1, 10, 1, owner, f.rng) &&
          !d.DamageOuterDefenses(11, 1, 10, 1, owner, f.rng), "no hit points");
    f.defense.garrison_max = 12;
    f.defense.outer_max = 20;
    f.governor.established = true;
    check(!d.DamageOuterDefenses(11, 1, 10, 1, owner, f.rng) &&
          !d.DamageGarrison(11, 1, 10, 1, owner, f.rng) && !f.rng.calls, "no rolls on prevention");
    f.governor.ChangePreventStructuralDamage(-1);
    check(d.DamageGarrison(11, 10, 20, 1, owner, f.rng) && f.garrison == 12 &&
          f.defense.last_turn_damaged == 18 && owner == 77, "garrison roll and output untouched");
    check(d.DamageOuterDefenses(11, 10, 20, 1, owner, f.rng) && f.outer == 15 && owner == 77,
          "outer roll");
    f.dispatch(0xd1597c97, 11, 5, 5);
    f.dispatch(0xff852d6c, 11, 10, 20);
    f.dispatch(0xff852d6c, 11, 10, 20);
    check(f.counts.empty() && f.outer == 20 && f.reports == List{12, 15, 20} &&
          f.rng.calls == 4 && f.rng.seed == 3295386429u,
          "full garrison still draws, full walls skip, neither reports a player");
}

void civilians() {
    Fixture f;
    auto& d = f.damage;
    auto& a = f.unit(3, 1, 9, 2, true);
    auto& b = f.unit(4, 2, 8, 2, true);
    auto& c = f.unit(5, 3, 7, 2, true);
    auto& e = f.unit(6, 4, 6, 2, true);
    f.unit(3, 5, 9, 2);
    d.retreat_on_capture.insert(8);
    Id owner = 71;
    check(!d.KillCivilian(10, 42, owner) && owner == 71, "unresolved civilian event");
    auto& immune = f.initialize_player(5);
    immune.random_event_no_unit_damage = {0, 1};
    List trace;
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance*, GameCore::Unit::Instance* victim, Id) {
        if (step == FoundCity::Step::delayed_death) trace.push_back(-victim->owner);
    };
    check(d.KillCivilian(10, 10001, owner) == 2 && owner == 6 &&
          trace == List{-3, -6}, "collect first, kill in map order, credit last owner");
    check(a.health.delayed_death && e.health.delayed_death && !c.health.delayed_death &&
          !b.health.delayed_death && f.grants.layer_zero_counts[10] == 3, "retreat and immunity");
    immune.random_event_no_unit_damage[1] = 0;
    f.dispatch(0xb1e8a5d9, 10);
    check(f.counts.at(5).units == 1 && !f.rng.calls, "civilian slot");
}

void units() {
    Fixture f;
    auto& d = f.damage;
    auto& a = f.unit(3, 1, 10, 2);
    auto& b = f.unit(4, 2, 11, 2);
    auto& c = f.unit(5, 3, 12, 2);
    auto& e = f.unit(6, 4, 13, 0);
    auto& g = f.unit(6, 5, 14, 2, true);
    auto& h = f.unit(7, 6, 15, 2);
    auto& j = f.unit(8, 7, 16, 2);
    auto& k = f.unit(9, 8, 17, 2);
    a.health.damage = 95;
    c.disaster_charges = 1;
    d.retreat_xp1.insert(15);
    k.health.delayed_death = true;
    Id owner = -1;
    f.lifetime.at_war = [](Id attacker, Id defender) { return attacker == 4 && defender == 2; };
    auto& opposing = f.initialize_player(2);
    opposing.opposing_damage = {0, 50};
    auto& immune = f.initialize_player(8);
    immune.random_event_no_unit_damage = {0, 1};
    check(d.DamageUnit(10, 2, 10, 20, 1, owner, f.rng) == 1 && owner == 8 &&
          f.rng.calls == 5 && f.rng.seed == 4182499122u, "roll before immunity on matching units");
    check(a.health.delayed_death && f.kills == List{1} && f.hits == List{1, 2} &&
          b.health.damage == 22 && !c.health.damage && !h.health.damage && !j.health.damage,
          "death during traversal, 15 times 150 percent truncates to 22");
    for (const auto* survivor : {&b, &c, &h, &j})
        check(survivor->operations.queue.empty() &&
              f.operations.at(survivor->id).unit.activity == ops::awake, "wake even when immune");
    check(!a.operations.queue.empty() && !e.operations.queue.empty() && !g.operations.queue.empty()
          && !k.operations.queue.empty(), "dead, other domain, civilian and delayed excluded");
    d.targets[1].units = {-1, 14, 14, 12, 15};
    immune.random_event_no_unit_damage[1] = 0;
    check(!d.DamageSpecifiedUnit(10, 42, owner, 5, 5, f.rng) && f.rng.calls == 5,
          "missing event does not draw");
    check(!d.DamageSpecifiedUnit(10, 10001, owner, 5, 65541, f.rng) && owner == 7 &&
          c.health.damage == 5 && g.health.damage == 10 && h.health.damage == 5 &&
          !g.operations.queue.empty() && f.rng.calls == 9 && f.rng.seed == 3210001534u,
          "specified duplicate hits, 16-bit range, bypass charges and retreat without waking");
    d.targets[1].units = {14};
    f.dispatch(0xfdf34e62, 10, 100, 100);
    check(g.health.delayed_death && f.counts.counts[6][16] == 1, "specified civilian death");
    f.dispatch(0x5e6ed6b7, 10, 100, 100);
    f.dispatch(0xe8571d69, 10, 100, 100);
    check(e.health.delayed_death && b.health.delayed_death && j.health.delayed_death &&
          f.counts.counts[6][9] == 1 && f.counts.counts[8][8] == 2 &&
          f.counts.at(6).units == 2, "domain counters use last owner");
}

void disaster_charges() {
    Fixture f;
    auto& unit = f.unit(2, 1, 0, 2, true);
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, {.unit_grants = &f.grants}};
    effects.units()->lifetime = &f.lifetime;
    effects.units()->unit_reports = &f;
    GameEffects::Effects::AdjustUnitDisasterCharges effect;
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"Amount", "2.75"}};
    check(effect.Initialize({effects, std::make_shared<Modifiers::DefinitionRef>(definition), {}}) && effect.Apply(&unit) &&
          effect.Remove(&unit) && !unit.GetDisasterCharges() && !unit.operations.IsDelayedDeath(),
          "cannot recharge or kill an exhausted unit");
    unit.ChangeDisasterCharges(-1, &f);
    unit.ChangeDisasterCharges(0, &f);
    check(f.operation_events.size() == 1 &&
          f.operation_events[0].second == ops::Event{ops::EventType(0xb2176dc4), 0, 0, 0},
          "nonzero adjustment reports even when clamped");
    unit.ChangeDisasterCharges(1, &f);
    check(effect.Apply(&unit) && unit.GetDisasterCharges() == 3 && effect.Remove(&unit) &&
          unit.GetDisasterCharges() == 1 && !unit.operations.IsDelayedDeath(), "promotion and reversal");
    check(effect.Remove(&unit) && !unit.GetDisasterCharges() && unit.operations.IsDelayedDeath() &&
          f.operation_events.back().second == ops::Event{ops::EventType(0xb2176dc4), 0, 0, 1},
          "charge removal clamps before delayed kill");
}

void apocalypse_operations() {
    namespace uo = Simulation::UnitOperations;
    Fixture f;
    f.config.slots[2].civilization = 200;
    f.initialize_player(2);
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(5, 5, false, false);
    Visibility::Builder reveal{sight};
    Harvest::World harvest{f.builder, sight};
    Wonders::World land{f.builder};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    GameCore::Map::River::Instance river{2, {10}};
    GameCore::Map::River::Manager rivers{f.yields, {&river}};
    f.events.rivers = &rivers;
    MapTurn::VolcanoManager features{terrain, f.world, f.events, rivers};
    f.events.definitions[0].effect_operator = re::floodplain;
    f.events.triggerable = {{1, 4, 2}, {1, 8, 2}};
    auto& unit = f.unit(2, 1, 0, 2, true);
    unit.operations.queue.clear();
    f.grants.CreateFormation(unit);
    auto& actor = f.operations.at(1);
    auto& context = f.contexts.at(1);
    context.tactical_commands = context.turn_active = context.has_plot = true;
    context.map = &f.map;
    f.grants.types.resize(2);
    f.grants.types[0].hash = GameCore::Utilities::MakeHash("UNIT_SOOTHSAYER");
    f.grants.types[1].formation_class = 0x9ad485f8;
    GameCore::Definition::Unit_XP2 units[1];
    units[0].m_UnitTypeHash = f.grants.types[0].hash;
    constexpr Hash cause = 0xa92585ad, sacrifice = 0x6e290af6;
    GameCore::Definition::UnitOperation_XP2 rows[2];
    rows[0].m_OperationTypeHash = cause;
    rows[0].SetCO2Production(50000);
    rows[1].m_OperationTypeHash = sacrifice;
    rows[1].SetCO2Production(30000);
    Operations rules{f.damage, features, units, rows};
    uo::Definitions definitions({{cause}, {sacrifice}});
    uo::Registry registry(definitions);
    registry.RegisterAvailable({.disasters = &rules});
    registry.Bind(context);
    uo::Disabled disabled{definitions, {false, true}};
    context.disabled_operations = &disabled;
    const auto* disaster = registry.GetHandlerFromHash(cause);
    const auto* offering = registry.GetHandlerFromHash(sacrifice);
    check(disaster && offering, "stock XP3 registrations");
    ops::Operation request{disaster->GetType()};
    ops::Operation sacrifice_order{offering->GetType()};
    actor.unit.remaining_q8 = 256;
    const auto initial = f.rng.GetCallCount();
    check(!actor.CanStart(request) && !actor.CanStart(sacrifice_order), "charges and disabled sacrifice");
    unit.disaster_charges = 2;
    check(!actor.CanStart(request), "unit expansion row permission");
    units[0].SetIsCanCauseDisasters(true);
    check(!actor.CanStart(request) && actor.CanStart(request, {}, true), "preview bypasses reveal gate");
    reveal.SetRevealed(2, 10, true);
    f.yields.plots[10].owner = 3;
    uo::Results failure;
    check(!actor.CanStart(request, {}, false, &failure) && failure.reports.at(0x87150719).size() == 2,
          "territory and event failure both reported");
    f.yields.plots[10].owner = 2;
    check(actor.CanStart(request) && f.rng.GetCallCount() == initial, "legal flood takes no preview draw");
    GameCore::Random expected = f.rng;
    const Id severity = f.events.triggerable[expected.Get(2)].severity;
    f.events.effects.notify = [&](const auto& event, bool, auto, Id) {
        check(event.plot == 10 && event.severity == severity && unit.GetDisasterCharges() == 2,
              "selected copy gets actor plot before charges");
    };
    f.climate.report_sequestered = [&](Id player, Id amount) {
        check(player == 2 && amount == -50000 && unit.GetDisasterCharges() == 1 &&
              f.events.history.size() == 1 && actor.unit.CanMove(), "event, charge, carbon, finish order");
    };
    ops::StartData data;
    disaster->Start(actor, GameCore::Unit::Operations::Node(request), data);
    f.events.effects.notify = {};
    f.climate.report_sequestered = {};
    check(f.rng.GetSeed() == expected.GetSeed() && f.rng.GetCallCount() == initial + 1 &&
          !actor.unit.CanMove() && !actor.CanStart(request) && f.events.triggerable[0].plot == -1 &&
          f.climate.GetValues().GetPlayerCarbonSequestered(2) == -50000, "one draw and movement spent");
    actor.unit.remaining_q8 = 256;
    disabled.SetOperationDisabled(sacrifice_order.runtime_id, false);
    uo::Results targets;
    check(actor.CanStart(sacrifice_order) && !actor.CanStart(sacrifice_order, {}, false, &targets),
          "no target and no results differs from preview without victims");
    auto& victim = f.unit(2, 2, 1, 2);
    victim.health.combat = 30;
    terrain.volcanoes = &f.world.volcanoes;
    terrain.volcano_by_plot[11] = {false, 0};
    terrain.volcanoes->normal.emplace_back(4, 11);
    check(!actor.CanStart(sacrifice_order, {}, false, &targets), "inactive volcano");
    terrain.volcanoes->normal.front().active_since = 1;
    check(actor.CanStart(sacrifice_order, {}, false, &targets) &&
          targets.arrays.at(0x7341ab55) == std::vector<Hash>{10} &&
          targets.arrays.at(0x257d8b5f) == std::vector<Hash>{0x34fec04d}, "paired victim plots and modifiers");
    sacrifice_order.parameters = offering->MakeParameters();
    const auto& handler = dynamic_cast<const GameCore::Unit::Operations::XP3::SacrificeUnit&>(*offering);
    auto* location = handler.EditParameters(sacrifice_order.parameters.get());
    check(location && handler.GetParameters(location) == location && !handler.GetParameters(nullptr),
          "shared single location parameters");
    check(sacrifice_order.parameters->Read({{uo::Key::x, 4}, {uo::Key::y, 4}}) &&
          !actor.CanStart(sacrifice_order), "distant tile rejected");
    location->SetAsLocation(unit.GetLocation().x, unit.GetLocation().y);
    victim.health.combat = 0;
    check(!actor.CanStart(sacrifice_order), "no combat strength");
    victim.health.combat = 30;
    f.grants.types[1].formation_class = 0xf1c32241;
    check(!actor.CanStart(sacrifice_order), "wrong formation class");
    f.grants.types[1].formation_class = 0x9ad485f8;
    auto& foreign = f.unit(3, 3, 1, 2);
    foreign.health.combat = 30;
    check(actor.CanStart(sacrifice_order), "own combat unit on susceptible tile");
    bool signaled = false;
    f.game.GetSignals().unit_sacrificed.Subscribe([&](auto* target, auto* source) {
        signaled = target == &victim && source == &unit && !target->operations.IsDelayedDeath() &&
                   actor.unit.CanMove();
    });
    offering->Start(actor, GameCore::Unit::Operations::Node(sacrifice_order), data);
    check(data.remove && signaled && victim.operations.IsDelayedDeath() && !foreign.operations.IsDelayedDeath() &&
          !actor.unit.CanMove() &&
          f.rng.GetCallCount() == initial + 1 && unit.GetDisasterCharges() == 1 &&
          f.climate.GetValues().GetPlayerCarbonSequestered(2) == -80000,
          "sacrifice dispatch precedes delayed death and consumes no RNG or charges");
    actor.unit.remaining_q8 = 256;
    f.events.definitions[0].effect_operator = re::storm;
    f.events.definitions[0].duration = 2;
    f.events.definitions[0].movement = 1;
    f.weather.winds = {{1, -90, 90, 10}};
    f.climate.weather = &f.weather;
    check(actor.CanStart(request), "last charge can trigger a storm");
    expected.Get(2);
    expected.Get(10);
    disaster->Start(actor, GameCore::Unit::Operations::Node(request), data);
    check(unit.operations.IsDelayedDeath() && !unit.GetDisasterCharges() && f.events.history.size() == 2 &&
          f.climate.GetValues().GetPlayerCarbonSequestered(2) == -130000 &&
          f.climate.GetPlayerCO2Footprint(2, false) == 130 &&
          f.climate.GetStormModel().GetFirstActiveStorm() == GameCore::StormID{0} &&
          f.rng.GetSeed() == expected.GetSeed() && f.rng.GetCallCount() == initial + 3,
          "last charge consumes actor after storm selection, wind and carbon production");
}

void triggerable() {
    Fixture f;
    auto& d = f.damage;
    f.game.InitializePlayerManager();
    f.config.slots[2].civilization = 200;
    f.game.ManagerInitializePlayer(2, 0);
    f.game.ManagerInitializePlayer(3, 0);
    f.processor.players[3].alive = true;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(5, 5, false, false);
    Visibility::Builder reveal{sight};
    Simulation::Movement::Relations relations{4, List(6, -1)};
    d.relations = &relations;
    f.events.definitions[0].effect_operator = re::floodplain;
    f.events.river_index = [](Id id) { return id == 22 ? 2 : id; };
    GameCore::Map::River::Instance river{2, {7, 9, 11, 12, 14}};
    GameCore::Map::River::Manager rivers{f.yields, {&river}};
    f.events.rivers = &rivers;
    f.events.triggerable = {{10001, 5, 22}, {99}, {10001, 6, 22}};
    f.yields.plots[9].owner = 3;
    f.yields.plots[11].impassable = true;
    for (Id plot : {7, 9, 11, 12, 15}) reveal.SetRevealed(2, plot, true);
    const std::vector<PossibleEvent> expected{{1, 5, 2}, {1, 6, 2}};
    check(!d.IsPossibleToTriggerEventForTile(-1, 7) && !d.IsPossibleToTriggerEventForTile(2, -1) &&
          !d.IsPossibleToTriggerEventForTile(2, 11) && !d.IsPossibleToTriggerEventForTile(2, 14) &&
          !d.IsPossibleToTriggerEventForTile(2, 15), "player, map, passability, reveal and event gates");
    check(d.GetPossibleTriggerableEventsForTile(2, 11) == expected &&
          d.GetPossibleTriggerableEventsForTile(2, 14) == expected &&
          d.GetPossibleTriggerableEventsForTile(2, 9).empty() &&
          d.GetPossibleTriggerableEventsForTile(-1, 12).empty() &&
          d.GetPossibleTriggerableEventsForTile(2, 25).empty() &&
          f.events.triggerable.front() == PossibleEvent{10001, 5, 22},
          "event list resolves copies, retaining order and checking ownership only");
    List plots{66};
    d.GetLocationsForPossibleTriggerableEvents(-1, plots);
    check(plots == List{66}, "missing actor leaves output alone");
    d.GetLocationsForPossibleTriggerableEvents(2, plots);
    check(plots == List{7, 12}, "clear then enumerate revealed unowned and friendly sites");
    relations.war_types.assign(6, 0);
    d.GetLocationsForPossibleTriggerableEvents(2, plots, 3);
    check(plots == List{9} && d.GetPossibleTriggerableEventsForTile(2, 9) == expected,
          "live war and optional plot owner filter");
    f.processor.players[3].alive = false;
    check(!d.IsPossibleToTriggerEventForTile(2, 9), "dead opponent");
    f.config.slots[2].civilization = init::none;
    check(!d.IsPossibleToTriggerEventForTile(2, 12), "invalid actor");
}

void spread() {
    Fixture f;
    auto& d = f.damage;
    auto& row = f.events.definitions[0];
    const auto* center = f.map.GetPlot(12);
    check(d.IsAdjacent(*center, f.map.GetPlot(17)) && !d.IsAdjacent(*center, nullptr) &&
          !d.IsAdjacent(*center, center) && !d.IsAdjacent(*center, f.map.GetPlot(24)),
          "six neighbors");
    PossibleEvent e{10001, -2, 22, 33, 44};
    f.events.river_index = [](Id i) { return i == 22 ? 2 : i; };
    f.events.volcano_index = [](Id i) { return i == 33 ? 3 : i; };
    f.events.feature_index = [](Id i) { return i == 44 ? 4 : i; };
    row.effect_operator = re::volcano;
    f.world.volcanoes.normal = {{3, 11}};
    check(d.IsPossibleEventOkayForTile(e, 12) && e == PossibleEvent{1, -2, 2, 3, 4} &&
          !d.IsPossibleEventOkayForTile(e, 11), "resolve four keys and check volcano proximity");
    row.effect_operator = re::feature;
    f.world.volcanoes.wonders = {{4, {0, 17}}};
    check(d.IsPossibleEventOkayForTile(e, 12) && !d.IsPossibleEventOkayForTile(e, 24),
          "wonder footprint");
    row.effect_operator = re::floodplain;
    GameCore::Map::River::Instance river{2, {2, 12}};
    GameCore::Map::River::Manager rivers{f.yields, {&river}};
    f.events.rivers = &rivers;
    check(d.IsPossibleEventOkayForTile(e, 12) && !d.IsPossibleEventOkayForTile(e, 11),
          "floodplain membership");
    row.effect_operator = re::nuclear_accident;
    check(!d.IsPossibleEventOkayForTile(e, -1), "unset reactor");
    e.plot = 11;
    check(!d.IsPossibleEventOkayForTile(e, 12) && d.IsPossibleEventOkayForTile(e, 11),
          "reactor only");
    for (Hash effect : {re::storm, re::drought, re::one_off, re::fire, re::meteor_shower,
                        re::comet_strike, re::solar_flare}) {
        row.effect_operator = effect;
        row.hexes = 1;
        check(d.IsPossibleEventOkayForTile(e, 12), "weather eligibility");
        row.hexes = 0;
        check(!d.IsPossibleEventOkayForTile(e, 12), "score uses complete footprint");
    }
    row.effect_operator = 0;
    row.hexes = 1;
    check(!d.IsPossibleEventOkayForTile(e, 12), "other operator");
    row.effect_operator = re::one_off;
    std::vector<PossibleEvent> found;
    d.CollectSpread(found, 10001, *center);
    d.CollectSpread(found, 99, *center);
    check(found == std::vector{PossibleEvent{1, -2, -1, -1, -1, 12}}, "spread marker");
    Id owner = 71;
    f.governor.established = true;
    f.events.effects.damage_signal = [&](Id, const GameCore::Game::PlayerRandomDamageArray&) {
        f.yields.plots[16].impassable = true;
    };
    check(!d.SpreadEvent(12, 0, owner, f.rng) && d.SpreadEvent(12, 10001, owner, f.rng) == 6 &&
          owner == 71, "return original candidate count, no output owner");
    List history;
    for (const auto& event : f.events.history) {
        check(event.type == 1 && event.spread && event.start_turn == 18, "nested history row");
        history.push_back(event.start_plot);
    }
    check(history == List{17, 7, 6, 13}, "ring order, governor rejection and second tile check");
    f.dispatch(0x73b29801, 12);
    check(f.events.history.size() == 8 && f.counts.empty() && !f.rng.calls, "spread dispatch");
}

void event() {
    Fixture f;
    auto& d = f.damage;
    d.DealEventDamage(999, -1, f.counts, f.rng);
    f.dispatch(0, -1);
    f.dispatch(0xef4e980b, 10, 0, 0, -1);
    check(!f.fallout.HasFallout(10) && f.counts.empty() && !f.rng.calls, "missing or inert rule");
    f.improve(0);
    auto& unit = f.unit(2, 1, 10, 2);
    unit.health.damage = 84;
    d.rules = {{0x8400a083, 10001}, {0x5c2e7a7d, 10001}, {0xe8571d69, 10001, 10, 20},
               {0xef4e980b, 10001, 0, 0, 3}, {0x33c793b8, 10001}};
    f.events.definitions[0].damage = {{0, 100}, {1, 100}, {2, 100}, {3, 100}, {4, 58}};
    List trace;
    f.weather.alive_majors = {2};
    f.events.effects.damage_signal = [&](Id, const GameCore::Game::PlayerRandomDamageArray& raw) {
        check(f.events.history.empty() && raw.counts[2][0] == 1 && raw.counts[2][1] == 0 &&
              raw.counts[2][6] == 1 && raw.counts[2][8] == 1, "raw signal before history");
        trace.push_back(1);
    };
    f.events.effects.player_damage = [&](Id event, Id player, Hash tiles, Hash pop, Hash units) {
        check(event == 1 && player == 2 && tiles == 1 && pop == 1 && units == 1, "player signal");
        trace.push_back(2);
    };
    f.events.ApplyEvent(f.world, {.type=10001, .plot=10}, 18, f.rng);
    const auto& record = f.events.history.at(0);
    check(record.damage.tiles == 1 && record.damage.population == 1 && record.damage.units == 1 &&
          trace == List{1, 2}, "signal order and event totals");
    check(f.city().city.GetPopulation() == 2 && unit.health.delayed_death &&
          f.yields.plots[10].pillaged && f.fallout.GetFalloutTurnsRemaining(10) == 3 &&
          f.rng.calls == 6 && f.rng.seed == 2516284547u, "shared roll stream and live one-off state");
}

} // namespace

int main() try {
    counters();
    player_effects_in_game();
    improvements();
    repair_progress();
    structures();
    cities();
    defenses();
    civilians();
    units();
    disaster_charges();
    apocalypse_operations();
    triggerable();
    spread();
    event();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

// XP2 test 0x2a0f720 RandomEvents::LogPossibleEvents
