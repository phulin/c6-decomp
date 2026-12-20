#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "PlotRows.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using owner_tests::apostle;
using owner_tests::barbarians;
using owner_tests::center;
using owner_tests::check;
using owner_tests::warrior;
using Unit = GameCore::Unit::Instance;
using Initialization::Id;
using Initialization::Hash;
using Initialization::invalid;
namespace ops = SkipTurn;

struct Fixture : owner_tests::Fixture {
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, defs};
    GameCore::Rules::Placement::Instance rules{lifetime, *this, plots};
    std::vector<Simulation::Movement::Event> reports;
    std::function<void()> on_charge{};
    Fixture() {
        rules.Bind();
        defs.features = PlotRows::features({{17, true}});
    }
    void Send(Simulation::Movement::Event event) override { reports.push_back(event); }
    void Send(Id owner, Hash unit, ops::Event event) override {
        owner_tests::Fixture::Send(owner, unit, event);
        if (Hash(event.type) == 0xb2176dc4 && on_charge) on_charge();
    }
    GameCore::City::Instance& city(Id owner, Hash id, PlotCoord p) {
        auto& record = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
                                                                grants.State(owner).religion).first->second;
        record.identity.location = p;
        auto& tile = cities.plots.at(map.GetPlotIndex(p));
        tile.city = true;
        tile.owner = owner;
        tile.purchased = record.key;
        return record;
    }
};

void lifecycle() {
    Fixture f;
    Components::Context context;
    Components::Game game(context, {});
    auto& registry = *game.rules;
    auto*& current = GameCore::Context::Globals::ms_pkCurrentGame;
    auto* previous = std::exchange(current, &game);
    bool missing = false;
    try { (void)GameCore::Rules::Placement::GetInstance(); }
    catch (const std::logic_error&) { missing = true; }
    check(missing, "no implicit placement construction");
    std::vector<int> released;
    {
        GameCore::Rules::Placement::ExpelOptions options;
        auto track = [&](int n) {
            return std::shared_ptr<int>(new int(n), [&](int* value) {
                released.push_back(*value);
                delete value;
            });
        };
        options.failure = [keep = track(1)](auto*, auto, auto*) { return 1; };
        options.check = [keep = track(2)](auto*, auto*, auto*, auto*) { return false; };
        check(released.empty(), "expulsion options own both callbacks");
    }
    check(released == std::vector<int>{2, 1}, "destroy check before failure");
    registry.world = {.units = &f.lifetime, .reports = &f, .plots = &f.plots};
    registry.Register("PLACEMENT", {});
    check(!GameCore::Rules::Placement::Instance::Get(registry), "no placement singleton before creation");
    registry.Register("MOVEMENT", {});
    check(!GameCore::Rules::Movement::Instance::Get(registry), "no movement rule before creation");
    registry.CreateRules();
    auto* placement = GameCore::Rules::Placement::Instance::Get(registry);
    check(&GameCore::Rules::Placement::GetInstance() == placement, "active game's placement slot");
    current = previous;
    check(placement && placement == registry.entries.front().GetInstance() &&
          &placement->lifetime == &f.lifetime, "get the live placement rules from this game");
    auto* instance = GameCore::Rules::Movement::Instance::Get(registry);
    check(instance && instance == registry.GetRules(GameCore::Utilities::MakeHash("MOVEMENT")),
          "live movement rule");
    Fixture other;
    auto slot = std::make_shared<Components::RuleSlot>();
    auto* direct = GameCore::Rules::Placement::Create(slot, other.lifetime, other, other.plots);
    check(direct != placement && direct == GameCore::Rules::Placement::Create(slot, f.lifetime, f, f.plots) &&
          placement->GetID() == 0xf3e6941e && placement->IsKindOf(0) && !placement->IsFinalKindOf(0) &&
          placement->IsKindOf(direct->GetID()) && placement->IsFinalKindOf(direct->GetID()) &&
          !placement->IsKindOf(1) && !placement->IsFinalKindOf(1), "placement identity and independent worlds");
    placement->last_read_version = 42;
    registry.CreateRules();
    check(GameCore::Rules::Placement::Instance::Get(registry) == placement && placement->last_read_version == 42 &&
          &placement->reports == &f && &placement->plots == &f.plots, "repeat placement creation keeps world and state");
    placement->Uninitialize();
    check(!GameCore::Rules::Placement::Instance::Get(registry) && GameCore::Rules::Movement::Instance::Get(registry) == instance,
          "placement releases only its own rule slot");
    auto& movement = *instance;
    movement.last_read_version = 9;
    movement.InitializePostLoad();
    check(movement.last_read_version == 9, "post-load preserves movement version");
    movement.Initialize();
    check(!movement.last_read_version, "movement initialization");
    check(!f.grants.placement.rule_60 && !f.grants.placement.rule_68 && !f.cities.expel &&
          other.grants.placement.rule_60 && other.cities.expel, "only released placement hooks removed");
    direct->Uninitialize();
    auto empty = std::make_shared<Components::RuleSlot>();
    try {
        GameCore::Rules::Placement::Create(empty, f.lifetime, f, other.plots);
        check(false, "foreign map accepted");
    } catch (const std::invalid_argument&) {}
    check(!empty->instance && !f.cities.expel, "failed map binding publishes nothing");
    registry.CreateRules();
    auto& rules = *GameCore::Rules::Placement::Instance::Get(registry);
    auto& g = f.grants;
    rules.InitializePostLoad();
    check(!g.occupants.GetLayerCount() && !rules.GetDefaultMapLayer(g, nullptr) &&
          !rules.GetDefaultMapLayer(g, Hash(9999)), "empty placement state");
    auto& first = *g.InitUnit(0, apostle, center);
    auto& second = *g.InitUnit(0, apostle, center);
    auto& land = *g.InitUnit(0, warrior, center);
    const auto index = f.map.GetPlotIndex(center);
    auto& def = g.types.at(apostle);
    def.religious_all = true;
    def.hash = 0xe2be9ece;
    check(rules.GetDefaultMapLayer(g, &first) == 1, "trader before tag");
    def.hash = 0x2373daa6;
    check(rules.GetDefaultMapLayer(g, Hash(apostle)) == 2, "second special hash");
    def.hash = 0x10001;
    check(rules.GetDefaultMapLayer(g, def.hash) == 3 && !rules.GetDefaultMapLayer(g, &land),
          "loaded religious tag and ordinary definition");
    g.occupants.AddUnit({PlayerTypes(1), 100, ComponentID::UNIT}, center, 0, f.map);
    ++g.layer_zero_counts[index];
    rules.last_read_version = 1;
    rules.InitializePostLoad();
    check(!first.GetLocationLayer(g.occupants) && g.layer_zero_counts[index] == 4, "current save version");
    registry.InitializeRules();
    registry.InitializePostLoad();
    check(!rules.last_read_version && first.GetLocationLayer(g.occupants) == 3 &&
          second.GetLocationLayer(g.occupants) == 3 && f.moving(second).layer == 3 && first.layer == 3 &&
          g.occupants.GetUnitCount(center, 0) == 2 && g.layer_zero_counts[index] == 2 &&
          g.occupants.GetUnits(center, 3)[0].GetID() == first.id, "migrate layer zero snapshot in order");
    check(rules.ChangeUnitLayer({PlayerTypes(0), first.id, ComponentID::UNIT}, center, 3, 0) &&
          !first.GetLocationLayer(g.occupants) && g.layer_zero_counts[index] == 3, "return to zero");
    check(g.InitUnit(1, apostle, center)->layer == 3, "new placement uses the same rule");
    f.unchanged_rng();
}

void overstacked() {
    Fixture f;
    auto& grants = f.grants;
    auto& owner = grants.State(0);
    auto& first = *grants.InitUnit(0, warrior, center);
    auto& second = *grants.InitUnit(0, warrior, center);
    auto& other = *grants.InitUnit(1, warrior, center);
    auto& group = owner.movement.formations.at(*f.moving(first).formation);
    GameCore::Rules::Players::Shared::Instance rules{f.map, group, owner.movement.units, 0, 0};
    rules.occupants = [](PlotCoord, Id) -> Simulation::Movement::Occupants {
        throw std::runtime_error("constant sharing gate must precede the stack count");
    };
    const auto run = [&] { f.processor.DoOverstackedCheck(0, f.lifetime, rules); };
    grants.occupants.AddUnit({PlayerTypes(1), 0x1234, ComponentID::UNIT}, center, 0, f.map);
    first.operations.fortify_turns = 1;
    second.operations.fortify_turns = 2;
    auto& dead = *grants.InitUnit(0, warrior, {1, 4});
    auto& last = *grants.InitUnit(0, warrior, {2, 4});
    const auto dead_id = dead.id;
    const auto last_id = last.id;
    f.lifetime.Kill(&dead, true, -1);
    f.lifetime.Kill(&last, true, -1);
    f.reports.clear();
    f.events.clear();
    f.trace.clear();
    f.processor.players[0].human = true;
    run();
    check(owner.GetCount() == 4 && owner.FindByID(dead_id) && owner.FindByID(last_id) &&
          f.events.empty() && f.reports.empty() && f.trace.empty(), "human skips cleanup");
    f.processor.players[0].human = false;
    f.config.slots[0].status = 1;
    run();
    check(owner.GetCount() == 2 && !owner.FindByID(dead_id) && !owner.FindByID(last_id) &&
          !owner.movement.formations.contains(dead_id) && !owner.movement.formations.contains(last_id) &&
          owner.units.Slots().FreeIndices() == std::vector<unsigned>{3, 2, 4, 5, 6, 7},
          "all delayed deaths resolved in snapshot order despite adjacent erases");
    check(first.GetLocation() == center && second.GetLocation() == center && other.GetLocation() == center &&
          first.operations.fortify_turns == 1 && second.operations.fortify_turns == 2 &&
          grants.occupants.GetUnitCount(center, 0) == 4, "no relocation even above the unit limit");
    run();
    check(f.events.empty() && f.reports.empty() && f.trace.empty(), "no placement or repeat death signals");
    f.unchanged_rng();
}

struct Activation : ActivationEffects {
    Unit& subject;
    Hash group;
    std::vector<PlotCoord> visits;

    Activation(Unit& unit, Hash formation) : subject(unit), group(formation) {}
    void Run(ActivationStep step) override {
        check(step != ActivationStep::forced_unit_rebase && step != ActivationStep::improvement_captures,
              "bound activation uses placement rules");
    }
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Hash> CityOrder() const override { return {}; }
    ActivationCity* FindCity(Hash) override { return nullptr; }
    void ActivateCity(Hash) override {}
    void TransferCityByCulturalIdentity(Hash, std::int32_t) override {}
    std::span<const Hash> UnitOrder() const override { return {&subject.id, 1}; }
    void TurnStartCheck(Hash) override { visits.push_back(subject.GetLocation()); }
    void CheckPromoteNotification(Hash) override {}
    bool& ProcessedTurn(Hash) override { return subject.processed_turn; }
    void ReportAttacksRemaining(Hash, std::int32_t) override {}
    void ReportProcessedTurn(Hash) override {}
    std::span<const Hash> FormationOrder() const override { return {&group, 1}; }
    void Send(Simulation::Movement::Event) override {}
};

void activation() {
    Fixture f;
    auto& grants = f.grants;
    grants.types[apostle].domain = 1;
    auto& child = *grants.InitUnit(0, apostle, center);
    auto& moving = f.moving(child);
    auto& owner = grants.State(0);
    auto& player = owner.movement;
    auto& enemy = *grants.InitUnit(1, warrior, center);
    const PlotCoord target{1, 4};
    const auto from = f.map.GetPlotIndex(center);
    const auto to = f.map.GetPlotIndex(target);
    const auto child_key = UnitLifetime::GetComponentID(child);
    const ComponentID district{PlayerTypes(0), 7, ComponentID::DISTRICT};
    auto& pairs = f.lifetime.GetPairings();
    pairs.AddChild(district, child_key);
    ImprovementCapture capture{0, true, f.map, pairs};
    capture.BindUnits(f.lifetime);
    capture.at_war = [](Id owner) { return owner == 1; };
    capture.districts.push_back({district, from, 1});
    capture.improvement_plots = {to};
    capture.definitions[7].air_slots = 1;
    auto& site = capture.plots[to];
    site.type = 7;
    site.improvement_owner = 0;
    const auto field = site.GetImprovementID(to);
    auto& group = player.formations.at(*moving.formation);
    ops::FormationState formation{group, center, {}};
    ops::MoveServices services{player, f};
    GameCore::Pathfinder::ResultNodeArray path;
    ops::Context ctx{};
    ctx.owner = 0;
    ctx.unit_id = child.id;
    ctx.map = &f.map;
    ctx.visible_to_owner = [](const auto&) { return true; };
    GameCore::Unit::Operations::Manager orders{moving, child.operations, &path, ctx, f, &formation, &services};
    formation.find = [&](Hash id) { return id == child.id ? &orders : nullptr; };
    TurnUnit view{moving, child.health, child.operations};
    view.location = child.GetLocation();
    Rebase rebase{capture, grants.occupants, grants.layer_zero_counts, {{view, &orders}}};
    rebase.BindCapture();
    rebase.BindChildren(services);
    rebase.BindAirPlacement(services);
    services.edge = [](PlotCoord a, PlotCoord b) {
        GameCore::Rules::Movement::Instance step{{1, 2, 2, 2}, {12, 9, true, false}, {}, {}, {}, false, false, false, {}};
        step.from.location = a;
        step.to.location = b;
        step.to.terrain_cost = 1;
        return step;
    };
    services.in_zoc = [](auto) { return false; };
    std::vector<PlotCoord> notices;
    std::vector<Hash> placements;
    capture.notify = [&](Id owner, Hash type, PlotCoord at) {
        check(owner == 0 && type == 0xf9daff70 && !view.IsDelayedDeath(), "notice before death");
        notices.push_back(at);
        f.trace += "notice ";
    };
    grants.placement.report = [&](const auto&, auto report) { placements.push_back(report.event); };
    grants.plot = [&](const auto&, const GameCore::Map::IInstance::Plot& plot) {
        return Initialization::PlacementPlot{.terrain = plot.index == to ? 3 : 2, .revealed = true};
    };
    Initialization::StartingGrants::SetInvalidTerrain(moving, 3);
    f.events.clear();
    f.reports.clear();
    check(!rebase.PlaceUnit(rebase.units.front(), invalid) &&
          !rebase.SetAirUnit(rebase.units.front(), target, 1, 0) &&
          moving.GetInvalidTerrains() == std::vector<Id>{3, 16} &&
          child.GetLocation() == center && group.GetLocation() == center && view.location == center &&
          f.events.empty() && f.reports.empty() && notices.empty() && placements.empty() &&
          pairs.GetParent(child_key) == district && grants.occupants.GetUnits(target).empty(),
          "invalid terrain reaches live validation without movement or reporting");
    f.unchanged_rng();
    moving.RemoveInvalidTerrain(3);
    Activation effects{child, *moving.formation};
    GameCore::Player::TurnManager manager{player, effects};
    manager.improvements = &capture;
    f.rules.ChangeUnitLayer({PlayerTypes(1), enemy.id, ComponentID::UNIT}, center, 0, 3);
    check(!capture.IsOccupiedByEnemy(from, true), "non-ground occupant excluded");
    f.rules.ChangeUnitLayer({PlayerTypes(1), enemy.id, ComponentID::UNIT}, center, 3, 0);
    check(capture.IsOccupiedByEnemy(from, true), "live opponent with no synthetic plot roster");
    manager.DoTurnActivate(false);
    check(notices.empty() && placements.empty() && effects.visits.empty() && child.GetLocation() == center,
          "repeat activation does not inspect occupied bases");
    manager.DoTurnActivate(true);
    check(child.GetLocation() == target && view.location == target && group.GetLocation() == target &&
          pairs.GetParent(child_key) == field && !pairs.GetNumChildren(district) &&
          grants.occupants.IsUnitAt({PlayerTypes(0), child.id, ComponentID::UNIT}, target.x, target.y, 0) &&
          site.layer_zero.empty() && capture.GetOccupyingPlayer(to) == 0 && notices == std::vector{center} &&
          effects.visits == std::vector{target} && placements == std::vector<Hash>{0xbe121408},
          "forced rebase changes live pairing, map and unit before turn start");
    capture.districts.front().pillaged = true;
    site.pillaged = true;
    f.trace.clear();
    manager.DoTurnActivate(true);
    check(notices == std::vector{center, target} && f.trace == "notice death sight " &&
          view.IsDelayedDeath() && child.operations.IsDelayedDeath() && !view.location.IsValid() &&
          pairs.GetParent(child_key) == GameCore::ObjectPairing::Manager::invalid && grants.occupants.GetUnits(target).empty() &&
          capture.GetOccupyingPlayer(to) == -1 && owner.FindByID(child.id) == &child &&
          effects.visits == std::vector{target, invalid},
          "failed rebase detaches the live unit and defers roster destruction");
    f.unchanged_rng();
}

void embarkation() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    auto& player = f.grants.State(0).movement;
    auto& unit = f.moving(u);
    auto& formation = player.formations.at(*unit.formation);
    formation.remaining_q8 = unit.remaining_q8 = 555;
    f.reports.clear();
    GameCore::Rules::Placement::Instance::EmbarkedStateChange(player, u.id, true, false, f);
    check(unit.remaining_q8 == 512 && formation.remaining_q8 == 512 && f.reports.size() == 2 &&
          f.reports.front().value == 512, "fractional excess and formation sync");
    unit.remaining_q8 = 5;
    GameCore::Rules::Placement::Instance::EmbarkedStateChange(player, u.id, false, true, f);
    unit.remaining_q8 = INT32_MIN;
    unit.base_moves = 1 << 23;
    GameCore::Rules::Placement::Instance::EmbarkedStateChange(player, u.id, false, false, f);
    check(unit.remaining_q8 == INT32_MIN && f.reports.size() == 2, "no refund and wrapping Q8");
    unit.base_moves = 2;
    unit.remaining_q8 = 700;
    unit.can_embark = true;
    unit.modifiers.embarked_base = 2;
    f.grants.plot = [](auto&, auto&) { return Initialization::PlacementPlot{.water = true}; };
    f.grants.embark_changed = [&](auto&, bool embarked, bool placed) {
        check(embarked && placed && unit.remaining_q8 == 700, "subscriber before clamp");
        unit.modifiers.embarked_base = 1;
    };
    check(f.grants.Set(u, {1,4}, 0) && unit.remaining_q8 == 256 && formation.remaining_q8 == 256,
          "placement reads new maximum after subscriber");
    f.unchanged_rng();
}

void bonuses() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, apostle, center);
    auto& religion = unit.religion;
    religion.ChangeNWDeferredCharges(2);
    f.plots.plots.at(f.map.GetPlotIndex(center)).feature = 0;
    f.rules.AwardPostMoveBonuses(unit, center);
    check(religion.GetNWDeferredCharges() == 2 && f.events.empty(), "center excluded");
    const PlotCoord destination{1, 4};
    f.plots.plots.at(f.map.GetPlotIndex(2, 4)).feature = 0;
    f.on_charge = [&] {
        if (f.events.size() == 1) {
            check(religion.GetNWDeferredCharges() == 2, "spread reported before deferred subtraction");
            religion.ChangeNWDeferredCharges(1);
        }
    };
    check(f.grants.Set(unit, destination, 1) && religion.GetSpreadCharges() == 6 &&
          !religion.GetNWDeferredCharges() && f.events.size() == 2 && f.events[0].first == 5 &&
          f.events[0].second == 3 && f.events[1].first == 6, "second wonder uses refreshed charge count");
    religion.ChangeNWDeferredCharges(-1);
    f.rules.AwardPostMoveBonuses(unit, destination);
    check(f.events.size() == 2 && religion.GetNWDeferredCharges() == -1, "negative charges ignored");
    f.unchanged_rng();
}

void approach() {
    Fixture f;
    auto& a = f.city(0, 1, {10,4});
    auto& b = f.city(1, 2, {1,4});
    auto& far = f.city(1, 3, {3,4});
    auto& absent = f.city(barbarians, 4, center);
    f.game.lists.alive = {1, 0};
    f.processor.turn = 4;
    auto& ordinary = *f.grants.InitUnit(0, warrior, center);
    auto& scout = *f.grants.InitUnit(barbarians, warrior, {6,4});
    check(a.GetLastBarbarianInvasionTurn() == -1, "ordinary and distant approaches ignored");
    b.SetLastBarbarianInvasionTurn(1);
    std::vector<Hash> notices;
    f.rules.notify = [&](Hash hash, const auto& city, PlotCoord where) {
        check(hash == 0x2a43004b && where == center && city.GetLastBarbarianInvasionTurn() == f.processor.turn,
              "turn stored before notice");
        notices.push_back(city.key.id);
    };
    f.rules.NotifyBarbarianApproach(ordinary, center);
    check(f.grants.Set(scout, center, 0) && notices == std::vector<Hash>{1}, "two tiles across seam");
    f.processor.turn = 13;
    f.rules.NotifyBarbarianApproach(scout, center);
    f.processor.turn = 23;
    f.rules.NotifyBarbarianApproach(scout, center);
    check(notices == std::vector<Hash>{1,2,2,1} && far.GetLastBarbarianInvasionTurn() == -1 &&
          absent.GetLastBarbarianInvasionTurn() == -1, "ten-turn threshold and alive order");
    f.unchanged_rng();
}

void retreat() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    auto& other = *f.grants.InitUnit(1, warrior, center);
    const WorkerCityID none{-1, UINT32_MAX};
    auto find = [&](WorkerCityID skip) { return GameCore::Rules::Movement::Instance::GetBestRetreatLocation(f.cities, &u, skip); };
    check(!GameCore::Rules::Movement::Instance::GetBestRetreatLocation(f.cities, nullptr, none).IsValid() && !find(none).IsValid(),
          "no unit or candidates");
    GameCore::Player::Districts list{{}, {}};
    f.game.players.at(0).districts = &list;
    PlotYield::DistrictState state{0};
    std::deque<DistrictWork> districts;
    const auto add = [&](Hash id, Id x, bool city, Id owner = 0) {
        const auto index = f.map.GetPlotIndex(x,4);
        auto& d = districts.emplace_back(state, index);
        d.city_id = id;
        list.districts[id] = &d;
        auto& p = f.cities.plots.at(index);
        p.owner = owner;
        p.city = city;
    };
    add(0, 0, true);
    add(1, 1, false);
    add(2, 5, true);
    add(0x20003, 10, true);
    add(4, 2, true);
    add(5, 11, true, 1);
    check(find(none) == PlotCoord{10,4} && find({0,0x20003}) == PlotCoord{2,4} &&
          find({1,0x20003}) == PlotCoord{10,4}, "strict tie by slot, city pair and ownership");
    f.moving(u).domain = 0;
    f.grants.plot = [](auto&, const GameCore::Map::IInstance::Plot& p) {
        return Initialization::PlacementPlot{.impassable = p.location.x == 10, .city_domain_valid = true};
    };
    check(find(none) == PlotCoord{1,4}, "sea domain also considers non-city districts");
    f.moving(u).domain = 2;
    check(find(none) == PlotCoord{2,4}, "invalid placement filtered");
    f.game.map = nullptr;
    check(!find(none).IsValid(), "no map");
    f.game.map = &f.map;
    CoastalRaid::Capture capture{f.lifetime, f, f};
    capture.retreat_types.insert(warrior);
    ops::Context context{};
    context.unit_id = u.id;
    GameCore::Unit::Operations::Manager manager{f.moving(u), u.operations, nullptr, context, f};
    capture.operations = [&](auto&) -> GameCore::Unit::Operations::Manager& { return manager; };
    check(capture.TryCaptureUnit(&u, &other, center) == 2 && u.GetLocation() == PlotCoord{2,4} &&
          f.moving(u).remaining_q8 == 0, "capture takes live retreat and finishes moves");
    f.unchanged_rng();
}

void entry_block() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    auto& host = f.grants.State(1);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, host.techs, host.treasury, f.culture, host.culture, influence, resources};
    GameCore::Player::Diplomacy diplomacy;
    diplomacy.blocked_entry.push_back(false);
    diplomacy.blocked_entry.push_back(true);
    upkeep.diplomacy = &diplomacy;
    f.game.players.at(1).upkeep = &upkeep;
    f.grants.plot = [](auto&, auto&) { return Initialization::PlacementPlot{.owner = 1}; };
    check(!f.grants.Set(u, {1,4}, 1) && u.GetLocation() == center, "live entry block rejects placement");
    diplomacy.blocked_entry[warrior] = false;
    check(f.grants.Set(u, {1,4}, 1) && u.GetLocation() == PlotCoord{1,4}, "live removal allows entry");
    f.unchanged_rng();
}

void options() {
    Fixture f;
    auto& r = f.rules;
    auto& u = *f.grants.InitUnit(1, warrior, center);
    auto& moving = f.moving(u);
    auto& type = f.grants.types[warrior];
    auto* p = f.map.GetPlot(center);
    auto& tile = f.cities.plots[p->index];
    GameCore::Rules::Placement::ExpelOptions o;
    check(!o.mode && o.filter == -1 && !o.reason && !o.check && !o.failure &&
          o.expeller.IsInvalid() && o.expelled.IsInvalid(), "new expulsion options");
    o.mode = 1;
    o.filter = 3;
    o.reason = 7;
    o.expeller = {GameCore::PlayerTypes(0), 5, GameCore::Player::ComponentID::CITY};
    o.expelled = {GameCore::PlayerTypes(1), u.id, GameCore::Player::ComponentID::UNIT};
    r.GetExpelFailedFunction(&o);
    r.GetExpelCityTerritoryCheckFunction(&o);
    check(o.check && o.failure, "install handlers");
    o.Clear();
    check(!o.mode && o.filter == -1 && !o.reason && !o.check && !o.failure &&
          o.expeller.IsInvalid() && o.expelled.IsInvalid() && o.expeller.GetType() == 2 &&
          o.expelled.GetType() == 1, "clear preserves component types");
    r.GetExpelFailedFunction(nullptr);
    r.GetExpelPlayerTerritoryCheckFunction(nullptr);
    r.GetExpelCityTerritoryCheckFunction(nullptr);
    r.InitializeToDefault(nullptr, 1);
    r.InitializeToDefault(&o, 7);
    check(o.reason == 7 && !o.check && o.failure && !r.ExpelFailed(&u, center, &o) &&
          r.GetExpelFailedFunction(0)(nullptr, center, nullptr) == 1, "failure uses mode or default kill");
    moving.domain = 1;
    int notices = 0;
    f.cities.notify = [&](Hash hash, const Unit& subject, PlotCoord at) {
        check(hash == 0xf9daff70 && &subject == &u && at == center, "failed rebase notice");
        ++notices;
        o.mode = 1;
    };
    check(o.failure(&u, center, &o) == 1 && notices == 1, "failure reads mode after notice");
    moving.domain = 2;
    for (int reason : {0,6}) {
        check(!r.GetExpelPlayerTerritoryCheckFunction(reason) &&
              !r.GetExpelCityTerritoryCheckFunction(reason), "unfiltered reasons");
    }
    auto& city = f.city(0, 7, center);
    o.expeller = city.GetComponentID();
    r.GetExpelPlayerTerritoryCheckFunction(&o);
    GameCore::Rules::Placement::Instance::ExpelFilter reject{&o};
    bool friendly = true;
    r.teams_friendly = [&](Id owner, Id other) {
        check(owner == 1 && other == 0, "direction of friendship query");
        return friendly;
    };
    check(!reject(p, &u, &type) && r.CheckPlayer(&o, p, &u, nullptr), "friendly or missing definition");
    friendly = false;
    check(reject(p, &u, &type), "foreign player");
    tile.owner = 1;
    check(!reject(p, &u, &type), "outside territory");
    tile.owner = 0;
    tile.purchased = WorkerCityID{0,8};
    r.GetExpelCityTerritoryCheckFunction(&o);
    check(!reject(p, &u, &type) && r.CheckCity(&o, p, &u, nullptr), "different city or no definition");
    tile.purchased = city.key;
    check(reject(p, &u, &type), "matching city");
    friendly = true;
    o.expelled.SetOwner(GameCore::PlayerTypes(2));
    check(r.CheckCity(&o, p, &u, &type) && r.CheckPlayer(&o, p, &u, &type),
          "mismatched expelled owner skips friendship");
    for (int exemption : {1, 2, 3}) {
        type.spy = exemption == 1;
        type.trader = exemption == 2;
        moving.enter_foreign = exemption == 3;
        check(!r.CheckCity(&o, p, &u, &type) && !r.CheckPlayer(&o, p, &u, &type),
              "exempt definition or ability");
    }
    f.unchanged_rng();
}

void expel() {
    Fixture f;
    auto& u = *f.grants.InitUnit(1, warrior, center);
    auto& child = *f.grants.InitUnit(1, apostle, center);
    auto& air = *f.grants.InitUnit(0, warrior, center);
    auto& other = *f.grants.InitUnit(0, apostle, center);
    auto& g = f.grants;
    auto& r = f.rules;
    r.ChangeUnitLayer({PlayerTypes(other.owner), other.id, ComponentID::UNIT}, center, 0, 3);
    f.moving(air).domain = 1;
    const auto host = UnitLifetime::GetComponentID(u);
    f.lifetime.GetPairings().AddChild(host, UnitLifetime::GetComponentID(child));
    f.lifetime.GetPairings().AddChild(host, UnitLifetime::GetComponentID(air));
    const PlotCoord target{1,4};
    auto& player = g.State(u.owner).movement;
    auto& mover = f.moving(u);
    ops::Context context{};
    context.map = &f.map;
    context.owner = u.owner;
    context.unit_id = u.id;
    context.skip_id = 17;
    context.move_to_id = 8;
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::MoveServices services{player, f};
    ops::FormationState group{player.formations.at(*mover.formation), center, {}};
    GameCore::Unit::Operations::Manager actor{mover, u.operations, &cache, context, f, &group, &services};
    group.find = [&](auto id) { return id == u.id ? &actor : nullptr; };
    services.ordinary.grants = &g;
    services.validate = [&](auto&, auto p, auto flags, auto* out, auto range, auto) {
        return g.IsValidLocation(u, p, flags, out, range);
    };
    mover.activity = ops::sleep;
    u.operations.queue.emplace_back(GameCore::Unit::Operations::SkipTurn::MakeRequest(context));
    g.plot = [&](const auto& subject, const auto& p) {
        return Initialization::PlacementPlot{.impassable = &subject != &u || p.location != target,
                                             .revealed = true};
    };
    GameCore::Rules::Placement::ExpelOptions o;
    o.filter = 0;
    std::vector<Unit*> failed;
    o.failure = [&](Unit* subject, PlotCoord, GameCore::Rules::Placement::ExpelOptions*) { failed.push_back(subject); return 0; };
    // Let the newly arrived parent carry the child out of the original cell.
    g.placement.units = [&](Unit& subject, PlotCoord) {
        if (&subject == &u) g.Set(child, target, 0);
    };
    ops::Context air_context{};
    air_context.map = &f.map;
    air_context.owner = air.owner;
    air_context.unit_id = air.id;
    auto& plane = f.moving(air);
    auto& air_player = g.State(air.owner).movement;
    ops::MoveServices air_services{air_player, f};
    ops::FormationState air_group{air_player.formations.at(*plane.formation), center, {}};
    GameCore::Unit::Operations::Manager air_actor{plane, air.operations, &cache, air_context, f, &air_group, &air_services};
    air_group.find = [&](auto) { return &air_actor; };
    air_services.placement = [&](auto&, PlotCoord destination, Hash options, Hash flags) {
        check(destination == target && options == 1 && flags == 0, "air follows current unit parent");
        return g.Set(air, destination, 0);
    };
    r.operations = [&](Unit& subject) -> GameCore::Unit::Operations::Manager& {
        check(&subject == &u || &subject == &air, "moved child skipped in second pass");
        return &subject == &u ? actor : air_actor;
    };
    r.ExpelFromPlot(invalid, &o);
    f.cities.expel(center, o);
    check(u.GetLocation() == target && air.GetLocation() == target && child.GetLocation() == target &&
          mover.activity == ops::awake && u.operations.queue.empty() && plane.activity == ops::awake &&
          other.GetLocation() == center && failed.empty(), "formation set, wake and stale snapshot checks");
    f.lifetime.GetPairings().RemoveChild(host, UnitLifetime::GetComponentID(air));
    int tries = 0;
    r.try_rebase = [&](Unit& subject, auto* plot, bool notify) {
        check(&subject == &air && plot->location == target && notify, "rebase fallback");
        return ++tries == 1;
    };
    o.failure = [&](Unit* subject, PlotCoord at, GameCore::Rules::Placement::ExpelOptions* options) {
        check(at == target && options == &o, "failure location and options");
        failed.push_back(subject);
        return subject == &air;
    };
    r.ExpelFromPlot(target, nullptr);
    check(tries == 1 && failed.empty(), "null options still try rebase");
    r.ExpelFromPlot(target, &o);
    check(tries == 2 && failed == std::vector<Unit*>{&u, &child, &air} && air.operations.IsDelayedDeath() &&
          !u.operations.IsDelayedDeath() && !child.operations.IsDelayedDeath(),
          "foreign aircraft blocks the parent before deferred child failure and failed air rebase");
    f.unchanged_rng();
}

void expel_city() {
    Fixture f;
    auto& city = f.city(0, 57, center);
    const PlotCoord second{1,4};
    auto& a = *f.grants.InitUnit(1, warrior, center);
    auto& b = *f.grants.InitUnit(1, warrior, second);
    f.cities.plots[f.map.GetPlotIndex(second)].purchased = city.key;
    f.grants.plot = [](auto&, const auto&) { return Initialization::PlacementPlot{}; };
    auto& r = f.rules;
    r.teams_friendly = [](Id, Id) { return false; };
    GameCore::Rules::Placement::ExpelOptions o;
    r.ExpelFromCity(nullptr);
    r.ExpelFromCity(&o);
    check(!o.check, "invalid key skips handler installation");
    r.InitializeToDefault(&o, 7);
    o.expeller = city.GetComponentID();
    std::vector<Unit*> order;
    o.failure = [&](Unit* unit, auto, auto*) { order.push_back(unit); return 0; };
    r.ExpelFromCity(&o);
    check(o.check && order == std::vector<Unit*>{&b, &a} && a.GetLocation() == center,
          "reverse purchased plot order and nonlethal failure");
    r.ExpelFromCity(city.key, 7);
    check(a.operations.IsDelayedDeath() && b.operations.IsDelayedDeath() &&
          !a.GetLocation().IsValid() && !b.GetLocation().IsValid(), "city overload defaults to removal");
    f.unchanged_rng();
}
} // namespace

int main() try {
    lifecycle();
    overstacked();
    activation();
    embarkation();
    bonuses();
    approach();
    retreat();
    entry_block();
    options();
    expel();
    expel_city();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
