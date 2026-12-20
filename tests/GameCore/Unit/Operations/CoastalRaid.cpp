#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "UnitOwnerFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Functions.hpp"

#include <iostream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;
using namespace Simulation::CoastalRaid;
using owner_tests::check;
using owner_tests::center;
namespace init = Initialization;
namespace py = PlotYield;
namespace uo = UnitOperations;

constexpr Id ship = 1, civilian = 0;
constexpr Hash hash = 0xcfb9b561;

struct Fixture : owner_tests::Fixture {
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    Simulation::Movement::Relations relations{};
    Score::Player score;
    UnitPillage::World pillage{build, *this};
    ImprovementEntry::Rules entry{build, relations, *this};
    Capture capture{lifetime, *this, *this};
    CoastalRaid::World world{pillage, entry, capture};
    GameCore::Unit::Operations::XP2::CoastalRaid raid{world};
    const GameCore::Map::IInstance::Plot& site = *map.GetAdjacentPlot(center, 4);
    py::Plot& tile = yields.plots.at(site.index);
    ops::Context context{0, 0, 0, -1, 4, 9, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    Unit* actor = nullptr;
    ops::Operation request{1, -1, raid.MakeParameters()};

    Fixture() {
        grants.types[ship].domain = 0;
        grants.types[ship].base_moves = 5;
        grants.types[civilian].build_charges = 3;
        grants.types[civilian].formation_class = 0xf1c32241;
        grants.plot = [](const Unit&, const GameCore::Map::IInstance::Plot& p) {
            return init::PlacementPlot{.revealed = true, .water = p.location == center};
        };
        actor = grants.InitUnit(0, ship, center);
        context.unit_id = actor->id;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        context.handlers[1] = &raid;
        moving(*actor).activity = ops::awake;
        request.parameters->target = site.location;
        modifiers().SetConductRaid(true);
        capture.become[civilian] = civilian;
        stats.score = &score;
        pillage.players[0].stats = &stats;
        pillage.at_war = [](Id a, Id b) { return (a == 0 && b == 1) || (a == 1 && b == 0); };
        pillage.escalation = 0;
        yields.plots.at(map.GetPlotIndex(center)).terrain = 15;
        tile.improvement = cities.plots.at(site.index).improvement = 0;
        defs.improvements = {{7}};
        defs.districts = {{8}};
        build.definitions.resize(1);
        techs.definitions.resize(1);
        culture.definitions.resize(1);
    }

    CoastalRaid::Modifiers& modifiers() { return actor->health.raid; }
    GameCore::Unit::Operations::Manager orders() { return {moving(*actor), actor->operations, &cache, context, *this}; }
    Unit& add(Id player = 1) { return *grants.InitUnit(player, civilian, site.location); }
    void start() {
        auto m = orders();
        ops::StartData data;
        raid.Start(m, GameCore::Unit::Operations::Node(request), data);
        check(data.remove && data.action, "valid location completes the operation");
    }
};

void effects() {
    Fixture f;
    auto cost = [&] { return f.world.GetMinimumCoastalRaidMovement(*f.actor); };
    check(cost() == 3, "normal cost");
    f.actor->health.SetAdvancedPillaging(true);
    check(cost() == 1, "pillage modifier");
    f.modifiers().advanced = 1;
    check(cost() == 0, "raid modifier");
    f.world.advanced_cost = 4;
    check(cost() == 1, "cheapest eligible cost");
    f.world.advanced_cost = f.pillage.advanced_cost = f.pillage.movement_cost = INT32_MAX;
    check(cost() == 5, "fallback to maximum");
}

void requests() {
    Fixture f;
    uo::Definitions rows{{{9}, {hash}}};
    Registry registry{rows};
    registry.Initialize();
    ops::Request request;
    request.flags = 17;
    check(!GameCore::Unit::Operations::CoastalRaid::MakeRequest(registry, center, request) && request.runtime_id == -1,
          "missing handler");
    GameCore::Unit::Operations::CoastalRaid base{f.world};
    GameCore::Unit::Operations::XP2::CoastalRaid expansion{f.world};
    check(GameCore::Unit::Operations::CoastalRaid::GetOperationHash() == hash && GameCore::Unit::Operations::XP2::CoastalRaid::GetOperationHash() == hash &&
          base.hash == hash && expansion.hash == hash, "same definition");
    auto first = GameCore::Unit::Operations::CoastalRaid::Create(f.world);
    auto second = GameCore::Unit::Operations::XP2::CoastalRaid::Create(f.world);
    check(first->hash == hash && &second->world == &f.world, "factories");
    check(GameCore::Unit::Operations::CoastalRaid::Register(registry, f.world) &&
          !dynamic_cast<GameCore::Unit::Operations::XP2::CoastalRaid*>(registry.GetHandler(1)), "base slot");
    auto params = base.MakeParameters();
    check(dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params.get()) && !params->target.IsValid(),
          "single location");
    check(GameCore::Unit::Operations::XP2::CoastalRaid::Register(registry, f.world) && registry.SlotCount() == 2 &&
          dynamic_cast<GameCore::Unit::Operations::XP2::CoastalRaid*>(registry.GetHandler(1)), "XP2 replaces base");
    registry.Uninitialize();
    registry.Initialize();
    registry.RegisterAvailable({.coastal_raid = &f.world});
    check(dynamic_cast<GameCore::Unit::Operations::XP2::CoastalRaid*>(registry.GetHandler(1)), "shared registry replaces base raid");
    check(GameCore::Unit::Operations::CoastalRaid::MakeRequest(registry, center, request) && request.runtime_id == 1 &&
          request.parameters->target == center && request.flags == 17, "typed request");
    const auto target = f.site.location;
    check(registry.MakeRequest(hash, {{uo::Key::x, Hash(target.x)}, {uo::Key::y, Hash(target.y)}}, request)
          && request.parameters->target == target, "map request");
    registry.Bind(f.context);
    auto manager = f.orders();
    f.tile.impassable = true;
    check(manager.Execute(request) == ops::Result::rejected_removed && !f.tile.pillaged &&
          manager.unit.remaining_q8 == 5 * 256 && f.score.tiles_pillaged == 0 &&
          manager.operations.queue.empty(), "queue rejection preserves resources");
    f.tile.impassable = false;
    check(manager.Execute(request) == ops::Result::started && f.tile.pillaged &&
          f.score.tiles_pillaged == 1 && manager.unit.remaining_q8 == 0 &&
          manager.operations.queue.empty(), "queued raid");
    f.unchanged_rng();
}

void eligibility() {
    Fixture f;
    auto m = f.orders();
    auto valid = [&] { return f.raid.CanStart(m, f.request, center, false); };
    auto legal = [&] { return f.raid.CanRaidPlot(m, &f.site); };
    check(valid() && legal() && !f.raid.CanRaidPlot(m, nullptr), "seam neighbor");
    m.unit.domain = 2;
    check(!valid(), "sea domain");
    m.unit.domain = 0;
    m.unit.combat = 0;
    check(!valid(), "combat");
    m.unit.combat = 20;
    f.context.has_plot = false;
    check(!valid() && !legal(), "missing origin");
    f.context.has_plot = true;
    f.modifiers().conduct = false;
    check(!f.raid.CanStart(m, {}, true, nullptr), "raid ability");
    f.modifiers().conduct = true;
    m.unit.remaining_q8 = 3 * 256 - 1;
    Preview preview;
    check(f.raid.CanStart(m, {}, true, nullptr) && !f.raid.CanStart(m, f.request, false, &preview) &&
          preview.insufficient_moves, "visibility bypasses cost and target");
    m.unit.remaining_q8++;
    check(valid(), "exact cost");
    f.pillage.movement_cost = 7;
    m.unit.remaining_q8 = 5 * 256;
    check(valid(), "full moves bypass minimum");
    f.tile.terrain = 15;
    check(!legal(), "water target");
    f.tile.terrain = -1;
    f.tile.impassable = true;
    check(!legal(), "impassable target");
    f.tile.impassable = false;
    f.yields.plots.at(f.map.GetPlotIndex(center)).terrain = -1;
    check(!legal(), "dry origin");
    f.yields.plots.at(f.map.GetPlotIndex(center)).terrain = 15;
    f.cities.plots.at(f.site.index).improvement_owner = 0;
    check(!legal(), "our improvement");
    f.cities.plots.at(f.site.index).improvement_owner = 1;
    f.tile.pillaged = true;
    check(!legal(), "spent improvement");
    f.tile.pillaged = false;
    f.tile.owner = 2;
    check(!legal(), "not at war with landowner");
    f.tile.owner = 1;
    const auto* first = f.map.GetAdjacentPlot(center, 1);
    f.yields.plots.at(first->index).improvement = 0;
    check(!f.raid.CanStart(m, {}, false, nullptr) &&
          f.raid.CanStart(m, {}, false, &preview) &&
          preview.plots == std::vector<Hash>{Hash(first->index), Hash(f.site.index)}, "direction order");
    f.request.parameters->target = {3, 3};
    f.yields.plots.at(f.map.GetPlotIndex(3, 3)).improvement = 0;
    check(!valid(), "remote target");
    f.request.parameters->target = init::invalid;
    ops::StartData data;
    f.raid.Start(m, GameCore::Unit::Operations::Node(f.request), data);
    check(!data.remove && !data.action && !f.tile.pillaged, "invalid coordinate");
    f.unchanged_rng();
}

void occupants() {
    Fixture f;
    auto m = f.orders();
    auto valid = [&] { return f.raid.CanStart(m, f.request, false, nullptr); };
    f.tile.improvement = -1;
    auto& victim = f.add();
    f.moving(victim).religious_strength = 10;
    check(!valid(), "religious unit alone");
    f.moving(victim).religious_strength = 0;
    f.tile.owner = 2;
    Preview preview;
    check(valid() && !f.raid.CanStart(m, {}, false, &preview), "explicit enemy in neutral territory");
    f.tile.owner = 0;
    check(!valid(), "our territory");
    f.tile.owner = 1;
    py::DistrictState defense{0, true, false, true};
    f.tile.district = &defense;
    check(!valid(), "defensible district before civilian");
    f.tile.district = nullptr;
    auto& other = f.add();
    f.moving(other).ranged_combat = 2;
    check(!valid(), "later defender veto");
    f.moving(other).ranged_combat = 0;
    f.add(2);
    check(!valid(), "other peaceful unit veto");
    f.unchanged_rng();
}

void base_raid() {
    Fixture f;
    auto m = f.orders();
    uo::Definitions rows{{{hash}}};
    Registry registry{rows};
    registry.Initialize();
    check(GameCore::Unit::Operations::CoastalRaid::Register(registry, f.world), "register base raid");
    registry.Bind(f.context);
    check(GameCore::Unit::Operations::CoastalRaid::GetOperationType(f.context) == 0 &&
          GameCore::Unit::Operations::XP2::CoastalRaid::GetOperationType(f.context) == 0,
          "both raid types resolve the loaded slot");
    ops::Request order;
    check(GameCore::Unit::Operations::CoastalRaid::MakeRequest(registry, f.site.location, order), "base raid order");
    auto* base = dynamic_cast<GameCore::Unit::Operations::CoastalRaid*>(registry.GetHandler(0));
    f.modifiers().advanced = 1;
    f.world.advanced_cost = 1;
    m.unit.remaining_q8 = 2 * 256;
    Preview preview;
    check(base && !base->CanStart(m, order, false, &preview) && preview.insufficient_moves &&
          f.raid.CanStart(m, order, center, false), "only XP2 uses advanced coastal cost");
    f.actor->health.SetAdvancedPillaging(true);
    check(base->CanStart(m, {}, false, &preview) && preview.plots == std::vector<Hash>{Hash(f.site.index)},
          "base preview applies advanced pillaging");
    ops::StartData invalid;
    base->Start(m, GameCore::Unit::Operations::Node(ops::Operation{0, -1, base->MakeParameters()}), invalid);
    check(!invalid.action && !invalid.remove && m.unit.remaining_q8 == 512, "invalid coordinate leaves order untouched");
    f.modifiers().bonus = 4;
    f.actor->build_charges = 3;
    f.pillage.improvements[0] = {0x3df735fb, 7};
    f.pillage.on_pillage = [&](Unit&, Id improvement, Id, Id, Id index) {
        check(index == f.site.index && improvement == 0 && m.unit.remaining_q8 == 256 &&
              f.grants.State(0).treasury.GetGoldBalance() == 11 * 256, "base cost and rewards precede signal");
        f.trace += "signal ";
    };
    check(m.Execute(order) == ops::Result::started && f.tile.pillaged && f.score.tiles_pillaged == 1 &&
          f.trace.find("signal ") != std::string::npos && f.actor->build_charges == 3 && !m.unit.remaining_q8 &&
          m.operations.queue.empty(), "base always finishes movement after signal");
    f.unchanged_rng();
}

void rewards() {
    Fixture f;
    auto& balance = f.grants.State(0).treasury;
    auto& moves = f.moving(*f.actor).remaining_q8;
    f.modifiers().bonus = 10;
    f.pillage.improvements[0] = {0x3df735fb, 8};
    f.pillage.on_pillage = [&](Unit& actor, Id improvement, Id building, Id district, Id index) {
        check(&actor == f.actor && improvement == 0 && building == -1 && district == -1 &&
              index == f.site.index && f.tile.pillaged && f.score.tiles_pillaged == 1 &&
              balance.GetGoldBalance() == 18 * 256 && moves == 2 * 256, "signal follows cost and rewards");
        f.trace += "signal ";
    };
    f.start();
    check(moves == 0 && f.trace == "signal ", "ordinary raid spends all movement after signal");
    moves = 5 * 256;
    f.start();
    check(f.score.tiles_pillaged == 1 && moves == 0 && balance.GetGoldBalance() == 18 * 256,
          "already damaged target still ends movement");
    f.pillage.on_pillage = {};
    f.modifiers().advanced = 1;
    f.world.advanced_cost = 2;
    f.modifiers().bonus = -5;
    f.tile.pillaged = false;
    moves = 5 * 256;
    f.start();
    check(moves == 3 * 256 && balance.GetGoldBalance() == 26 * 256, "advanced raid ignores negative bonus");
    f.unchanged_rng();
}

void activation() {
    Fixture f;
    f.defs.improvements[0].goody = true;
    f.build.definitions[0].remove_on_entry = true;
    f.entry.village = [&](Unit* unit, const GameCore::Map::IInstance::Plot& p, Id type) {
        check(unit == f.actor && &p == &f.site && type == 0, "village");
        f.trace += "hut ";
    };
    f.modifiers().bonus = 3;
    f.grants.economic = Economic{150};
    f.pillage.improvements[0] = {0x3df735fb, 20};
    f.pillage.on_pillage = [&](Unit&, Id improvement, Id, Id, Id) {
        check(improvement == 0 && f.tile.improvement == -1, "signal preserves old improvement");
        f.trace += "signal ";
    };
    f.start();
    check(f.trace == "hut signal " && f.score.tiles_pillaged == 0 &&
          f.grants.State(0).treasury.GetGoldBalance() == 4 * 256, "hut skips stat and uses live plunder");
    f.tile.improvement = f.cities.plots.at(f.site.index).improvement = 0;
    f.defs.improvements[0].goody = false;
    f.build.definitions[0].camp = true;
    f.pillage.clans_active = true;
    GameCore::Barbarian::Manager manager;
    ClanOperations rules{manager, f.build};
    ClanDispersal clans{rules, f.entry};
    f.world.clans = &clans;
    clans.destroyed = [&](Id type, Unit* unit) {
        check(type == 0 && unit == f.actor, "direct camp clearing");
        f.trace += "camp ";
    };
    f.start();
    check(f.trace == "hut signal camp signal " && f.score.tiles_pillaged == 1, "clans");
    f.unchanged_rng();
}

void structures() {
    Fixture f;
    f.tile.improvement = -1;
    f.tile.owner = 1;
    f.tile.city_id = 65536;
    auto& city = f.cities.players[1].cities.try_emplace(
        f.tile.city_id, WorkerCityID{1, f.tile.city_id}, f.grants.State(1).religion).first->second;
    auto& queue = city.queue;
    py::DistrictState state{0, true};
    f.tile.district = &state;
    auto legal = [&] { return f.raid.CanRaidPlot(f.orders(), &f.site); };
    check(legal(), "complete enemy district");
    f.world.district_owner = [](const auto&) { return 2; };
    check(!legal(), "district owner differs from tile owner");
    f.world.district_owner = {};
    f.defs.districts[0].internal_only = true;
    check(!legal(), "internal only");
    f.defs.districts[0].internal_only = false;
    state.complete = false;
    check(!legal(), "incomplete");
    state.complete = true;
    ZoningDefinition definition{};
    GameCore::Player::Districts player{{&definition, 1}, {20}};
    DistrictWork work{state, f.site.index, 20};
    GameCore::City::Districts districts{player, f.yields, {&work}};
    queue.effects.districts = &districts;
    queue.buildings_q8.resize(1);
    queue.districts_q8.resize(1);
    queue.zoning_plots = {-1};
    city.buildings.entries.resize(1);
    city.buildings.SetBuildingLocation(0, f.site.index);
    f.pillage.first_pillagable_building = [&](const auto&, const auto&) {
        return city.buildings.IsPillaged(0) ? -1 : 0;
    };
    f.pillage.production_cost = [](const auto&, Id) { return 20; };
    std::vector<std::pair<Id, Id>> targets;
    f.pillage.on_pillage = [&](Unit&, Id improvement, Id building, Id district, Id) {
        check(improvement == -1, "structure signal");
        targets.emplace_back(building, district);
    };
    f.start();
    check(city.buildings.IsPillaged(0) && !state.pillaged && legal(), "building first");
    f.start();
    check(state.pillaged && !legal() && queue.districts_q8[0] == 15 * 256, "district second");
    f.start();
    check(targets == std::vector<std::pair<Id, Id>>{{0, -1}, {-1, 0}} && f.score.tiles_pillaged == 2,
          "no repeat rewards");
    f.unchanged_rng();
}

void civilian_capture() {
    Fixture f;
    auto& victim = f.add();
    auto& original = f.moving(victim);
    original.original_owner = 2;
    original.religion = 4;
    original.religious_strength = 7;
    victim.build_charges = 1;
    victim.health.damage = 17;
    f.modifiers().advanced = 1;
    f.world.advanced_cost = 2;
    Unit* next = nullptr;
    auto& player = f.game.players[0];
    if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
    bool dispatched = false;
    f.actor->SetAiController(123);
    auto acquired = player.GetSignals().unit_event.SubscribeHandle([&](GameCore::AI::AiEvent event, const auto* analysis) {
        check(event == GameCore::AI::AiEvent{2} && next && analysis &&
              analysis->UnitList == std::vector<unsigned>{next->GetID()}, "controlled nonbarbarian stays with its prior order");
        dispatched = true;
    });
    f.capture.captured = [&](Unit& replacement) {
        check(victim.operations.IsDelayedDeath() && !victim.operations.location.IsValid() &&
              replacement.owner == 0 && replacement.processed_turn && f.moving(replacement).remaining_q8 == 0,
              "capture signal occurs after transfer");
        next = &replacement;
    };
    f.capture.notify = [&](const Unit& old, const Unit& replacement) {
        check(&old == &victim && next == &replacement && dispatched, "capture report follows player AI dispatch");
        f.trace += "notice ";
    };
    f.world.on_capture = [&](Unit& actor, Unit& old) {
        check(&actor == f.actor && &old == &victim && f.trace.ends_with("notice "), "raid signal identity");
        f.trace += "raid ";
    };
    // Execution checks hostility and combat status, without the eligibility
    // test's religious strength filter. The improvement makes this legal.
    check(f.raid.CanRaidPlot(f.orders(), &f.site), "religious target over improvement");
    f.start();
    check(next && next != &victim && next->operations.location == f.site.location &&
          next->build_charges == 1 && next->health.damage == 17 && f.moving(*next).religion == 4 &&
          f.moving(*next).religious_strength == 7 && f.moving(*next).original_owner == 1,
          "replacement carries the previous owner and unit state");
    check(!victim.operations.location.IsValid() && f.trace.ends_with("notice raid ") &&
          !f.tile.pillaged && f.score.tiles_pillaged == 0 && f.moving(*f.actor).remaining_q8 == 5 * 256,
          "advanced capture skips site and cost");
    f.unchanged_rng();

    Fixture g;
    auto& passenger = g.add();
    auto& state = g.moving(passenger);
    state.can_embark = true;
    auto context = g.context;
    context.owner = 1;
    context.unit_id = passenger.id;
    GameCore::Unit::Operations::Manager old_orders{state, passenger.operations, nullptr, context, g};
    g.capture.operations = [&](Unit& u) -> GameCore::Unit::Operations::Manager& {
        check(&u == &passenger && u.operations.location == center, "old unit relocates to ship");
        return old_orders;
    };
    passenger.operations.SetNeedsMovementCompletion(true);
    g.start();
    check(passenger.operations.IsDelayedDeath() && passenger.operations.location == center &&
          !passenger.operations.GetNeedsMovementCompletion() && g.moving(*g.actor).remaining_q8 == 0,
          "ordinary capture still finishes ship moves");
    g.unchanged_rng();
}

void capture_branches(const GameCore::AI::MayhemTracker& tracker) {
    Fixture f;
    auto& victim = f.add();
    const auto at = f.site.location;
    auto& capture = f.capture;
    auto attempt = [&] { return capture.TryCaptureUnit(&victim, f.actor, at); };
    victim.religion.ChangeInitiationYieldPopulation(3, 4);
    f.moving(victim).religion = 7;
    capture.AssignReligion(*f.actor, victim);
    victim.religion.ChangeInitiationYieldPopulation(3, 1);
    check(f.actor->religion.GetInitiationYieldPopulation(3) == 4 &&
          f.moving(*f.actor).religion == 7, "religion assignment copies vector and type");
    check(!capture.TryCaptureUnit(nullptr, f.actor, at) && !capture.TryCaptureUnit(&victim, nullptr, at) &&
          !capture.TryCaptureUnit(&victim, f.actor, init::invalid), "missing capture arguments");
    f.grants.types[civilian].spy = true;
    check(!attempt(), "spy rejection");
    f.grants.types[civilian].spy = false;
    auto& formation = f.grants.State(0).movement.formations.at(*f.moving(*f.actor).formation);
    formation.members.push_back(88);
    check(!attempt(), "multi-unit formation requires ability to add the remote unit");
    formation.members.pop_back();
    capture.retreat_types.insert(civilian);
    capture.best_retreat = [](Unit&, WorkerCityID) { return init::invalid; };
    check(!attempt(), "missing retreat");
    const PlotCoord retreat{3, 3};
    capture.best_retreat = [&](Unit& old, WorkerCityID city) {
        check(&old == &victim && city == WorkerCityID{1, 42}, "retreat inputs");
        return retreat;
    };
    auto context = f.context;
    context.owner = victim.owner;
    context.unit_id = victim.id;
    GameCore::Unit::Operations::Manager orders{f.moving(victim), victim.operations, nullptr, context, f};
    capture.operations = [&](Unit&) -> GameCore::Unit::Operations::Manager& { return orders; };
    capture.retreated = [&](Unit& old) {
        check(old.operations.location == retreat && f.moving(old).remaining_q8 == 0, "retreat signal");
        f.trace += "retreat ";
    };
    check(capture.TryCaptureUnit(&victim, f.actor, at, -1, false, {1, 42}) == 2 &&
          f.trace == "retreat " && !victim.operations.IsDelayedDeath(), "retreat result");
    f.unchanged_rng();

    Fixture rejected;
    auto& target = rejected.add();
    rejected.capture.become.clear();
    check(!rejected.capture.TryCaptureUnit(&target, rejected.actor, at), "no conversion");
    rejected.start();
    check(target.operations.IsDelayedDeath() && target.health.damage == target.health.max_damage &&
          !rejected.tile.pillaged && rejected.score.tiles_pillaged == 0, "failed civilian killed");
    rejected.unchanged_rng();

    check(tracker.GetMayhem() == 0.0f, "retreat and failed conversions do not count as captures");
    Fixture invalid;
    auto& lost = invalid.add();
    auto noInitialization = invalid.game.GetSignals().unit_initialized.SubscribeHandle([](auto*, auto*) {
        throw std::runtime_error("invalid placement emitted unit initialization");
    });
    invalid.capture.become[civilian] = ship;
    check(invalid.capture.TryCaptureUnit(&lost, invalid.actor, at) == 1 &&
          lost.operations.IsDelayedDeath() && invalid.grants.State(0).units.rbegin()->second.operations.IsDelayedDeath(),
          "invalid placement kills new unit but returns success");
    check(tracker.GetMayhem() == 1.0f, "placement failure cannot roll back the capture");
    invalid.unchanged_rng();
}

void combat_capture(const GameCore::AI::MayhemTracker& tracker) {
    Fixture f;
    f.grants.types[ship].domain = 2;
    f.moving(*f.actor).domain = 2;
    auto& enemy = *f.grants.InitUnit(1, ship, f.site.location);
    auto& rules = f.capture;
    auto chance = [&] { return rules.GetCaptureChance(enemy, *f.actor); };
    check(chance() == 50, "same combat strength");
    f.moving(*f.actor).ranged_combat = 21;
    check(chance() == 52, "fixed-point division before multiplication");
    f.moving(*f.actor).bombard_combat = 67;
    check(chance() == 100, "bombard and upper clamp");
    enemy.health.combat = 68;
    check(chance() == 47, "floor negative fraction");
    rules.base_difference = 0;
    check(chance() == 0, "zero divisor");
    rules.base_difference = 20;
    enemy.health.combat = 100;
    check(chance() == 0, "lower clamp");
    check(!rules.TryCaptureUnit(&enemy, f.actor, f.site.location), "no capture ability");
    f.unchanged_rng();
    f.modifiers().capture_combat = true;
    check(!rules.TryCaptureUnit(&enemy, f.actor, f.site.location) && !enemy.operations.IsDelayedDeath() &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u && !enemy.health.damage, "roll rejects");
    check(tracker.GetMayhem() == 0.0f, "combat refusal and failed roll leave mayhem untouched");
    f.gameplay.Initialize(0);
    f.modifiers().capture_combat = false;
    auto& player = f.game.players[0];
    if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
    std::vector<unsigned> captured;
    f.actor->SetAiController(UINT32_MAX);
    auto acquired = player.GetSignals().unit_event.SubscribeHandle([&](GameCore::AI::AiEvent event, const auto* analysis) {
        check(event == GameCore::AI::AiEvent{2} && analysis, "combat capture dispatches the stock event");
        captured = analysis->UnitList;
    });
    check(rules.TryCaptureUnit(&enemy, f.actor, f.site.location, -1, true) == 1 &&
          enemy.health.damage == 75 && f.gameplay.calls == 1 && f.gameplay.seed == 12345 &&
          f.grants.State(0).units.rbegin()->second.health.damage == 75 &&
          captured == std::vector<unsigned>{f.grants.State(0).units.rbegin()->second.GetID(), f.actor->GetID()},
          "zero roll succeeds on equality and the free attacker follows the converted unit");

    Fixture g;
    g.grants.types[ship].domain = g.moving(*g.actor).domain = 2;
    auto& barbarian = *g.grants.InitUnit(2, ship, g.site.location);
    check(!g.capture.TryCaptureUnit(&barbarian, g.actor, g.site.location, -1, true), "barbarian immune");
    check(tracker.GetMayhem() == 1.0f, "eligible combat conversion counts once and immunity adds nothing");
    g.unchanged_rng();
    auto& rival = *g.grants.InitUnit(1, ship, g.site.location);
    g.moving(*g.actor).ranged_combat = 40;
    rival.health.damage = 35;
    check(g.capture.TryCaptureUnit(&rival, g.actor, g.site.location, civilian, true) == 1 &&
          g.grants.State(0).units.rbegin()->second.type == civilian && !rival.health.damage &&
          g.gameplay.calls == 1, "noncombat override clears damage");
}

void capture_mayhem() {
    using GameCore::Context::Globals;
    GameCore::AI::GlobalAi ai;
    auto* priorContext = Globals::GetContext();
    auto context = std::make_unique<Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& events = const_cast<GameCore::Definition::AiEventCollection&>(
        context->context.m_pkDefinitions->GetAiEventDefinitions());
    for (const char* name : {"AI_EVENT_GAIN_TECH", "AI_EVENT_GAIN_CIVIC", "AI_EVENT_UNIT_CAPTURED"}) {
        auto row = std::make_unique<GameCore::Definition::AiEvent>();
        row->SetCollectionIndex(events.GetCount());
        row->SetEventType(name);
        events.push_back(std::move(row));
    }
    GameCore::Game::Instance game;
    game.global_ai = &ai;
    struct Restore {
        GameCore::Game::Instance* game;
        const GameCore::Game::GlobalParameters* parameters;
        GameCore::Context::Instance* context;
        ~Restore() {
            Globals::ms_pkCurrentContext = context;
            Globals::ms_pkParameters = parameters;
            Globals::ms_pkCurrentGame = game;
        }
    } restore{std::exchange(Globals::ms_pkCurrentGame, &game),
              std::exchange(Globals::ms_pkParameters, &game.parameters), priorContext};
    GameCore::AI::InitializeIndices();

    auto& fields = ai.m_syncArchive.variables;
    check(fields.size() >= 2 && fields.back().name == "m_controlFactory", "global archive fields");
    auto& field = *std::prev(fields.end(), 2);
    check(&game.EditGlobalAi() == &ai && field.name == "m_mayhemTracker" && !field.dirty,
          "tracker registered immediately before the control factory");
    auto& tracker = game.EditGlobalAi().GetMayhemTracker();
    check(field.dirty && field.value == &tracker && !fields.back().dirty && tracker.GetMayhem() == 0.0f,
          "edit dirties the game's own zero-initialized tracker");
    {
        Fixture f;
        auto& victim = f.add();
        auto& raider = *f.grants.InitUnit(owner_tests::barbarians, ship, center);
        raider.barbarian_tribe = 5;
        raider.SetAiController(77);
        auto& player = f.game.players[raider.owner];
        if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
        Unit* initialized = nullptr;
        auto onInit = f.game.GetSignals().unit_initialized.SubscribeHandle([&](Unit* unit, const auto* city) {
            check(unit->processed_turn && !city && f.moving(*unit).remaining_q8 == 0, "initialized after move exhaustion");
            initialized = unit;
            raider.SetAiController(78);
        });
        bool assigned = false;
        auto onCapture = player.GetSignals().unit_event.SubscribeHandle([&](GameCore::AI::AiEvent event, const auto* analysis) {
            check(initialized && event == GameCore::AI::AiEvent{2} && analysis &&
                  analysis->UnitList == std::vector<unsigned>{initialized->GetID(), raider.GetID()},
                  "a controlled barbarian escorts its captive after initialization");
            assigned = true;
        });
        field.dirty = false;
        bool observed = false;
        f.game.GetSignals().unit_destroyed.Subscribe([&](const Unit* dead) {
            check(dead == &victim && field.dirty && tracker.GetMayhem() == 1.0f,
                  "barbarian capture updates mayhem before delayed death");
            observed = true;
        });
        check(f.capture.TryCaptureUnit(&victim, &raider, f.site.location) == 1 && observed && assigned &&
              f.grants.State(raider.owner).units.rbegin()->second.GetBarbarianTribeIndex() == 5,
              "the replacement belongs to the capturing tribe");
        tracker.LogCapture(&raider, &victim);
        check(tracker.GetMayhem() == 2.0f, "capture increments accumulate");
        f.unchanged_rng();
    }
    tracker.Reset(ai);
    capture_branches(tracker);
    tracker.Reset(ai);
    combat_capture(tracker);
    check(tracker.GetMayhem() == 2.0f, "both combat conversion types use the civilian parameter");
    tracker.Reset(ai);
    civilian_capture();
    check(tracker.GetMayhem() == 2.0f, "each coastal raid records one capture");
}

// Selected roster fields and RNG from linux-civilian-capture, phases 1 and 4.
// Reproduce only the common capture call with externally supplied positions.
void archived_capture() {
    owner_tests::Fixture f;
    f.map = Simulation::Map::LiveCityMap{44, 26, true, false};
    f.cities.plots.resize(f.map.GetPlotCount());
    auto& grants = f.grants;
    grants.types.resize(22);
    grants.types[0] = {.hash = GameCore::Utilities::MakeHash("UNIT_SETTLER"), .base_moves = 2};
    grants.types[21] = {.hash = GameCore::Utilities::MakeHash("UNIT_WARRIOR"), .base_moves = 2, .combat = 20};
    for (Id owner : {0, 1}) {
        grants.InitUnit(owner, 0, {10 + owner, 10});
        grants.InitUnit(owner, 21, {17 + owner, 11});
    }
    const PlotCoord location{18, 12};
    auto* victim = grants.InitUnit(1, 0, location);
    auto& attacker = grants.State(0).units.at(131073);
    f.gameplay.Initialize(3017048674u);
    f.gameplay.SetSynchronous(true);
    f.gameplay.calls = 601;
    const auto compare = [&](Id owner, std::size_t count) {
        auto& state = grants.State(owner);
        check(state.units.size() == count, "archived roster size");
        constexpr Hash ids[]{65536, 131073, 196610};
        std::size_t i = 0;
        for (auto&& [id, unit] : state.units) {
            const auto& moving = f.moving(unit);
            check(id == ids[i] && unit.owner == owner && unit.type == (i == 1 ? 21 : 0) &&
                  moving.domain == 2 && moving.formation == ids[i], "archived unit and formation");
            ++i;
        }
    };
    compare(0, 2);
    compare(1, 3);
    Capture capture{f.lifetime, f, f};
    capture.become[0] = 0;
    check(capture.TryCaptureUnit(victim, &attacker, location) == 1, "settler capture");
    compare(0, 3);
    compare(1, 3);
    check(f.gameplay.GetSeed() == 3017048674u && f.gameplay.GetCallCount() == 601, "archived RNG");
}
} // namespace

int main() {
    try {
        effects();
        requests();
        eligibility();
        occupants();
        base_raid();
        rewards();
        activation();
        structures();
        capture_mayhem();
        archived_capture();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
