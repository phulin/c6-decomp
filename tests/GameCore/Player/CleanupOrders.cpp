#include "GameCore/City/Citizens.hpp"
#include "RequirementFixture.hpp"
#include "GameCore/Player/CleanupOrders.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>

namespace {
using namespace owner_tests;
using CleanupOrders::Property;
namespace uo = UnitOperations;
constexpr Hash clear_hash = 0x9582ab1e, retrain_hash = 0x41df0e9f, permission = 0x457dea47;
constexpr auto location = ops::EventType(0xb6b48d9c);
constexpr auto visible_action = ops::EventType(0x981a9186);
constexpr auto charges = ops::EventType(0xb2176dc4);
constexpr auto consumed = ops::EventType(0xc1300ee7);
constexpr PlotCoord other{1, 4};

struct Game : Fixture {
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    PlotYield::Player player;
    GameCore::Map::Improvement::Builder build{cities, yields};
    GameCore::Game::Fallout::Manager fallout{map};
    GameCore::Map::Player::Visibility::Instance local;
    CleanupOrders::World cleanup{build, fallout, local};
    uo::Definitions definitions{{{retrain_hash}, {clear_hash}}};
    uo::Registry registry{definitions};
    const Id index = map.GetPlotIndex(center);
    const Id next = map.GetPlotIndex(other);
    Unit& unit = *grants.InitUnit(0, warrior, center);
    ops::Context context{0, unit.id, 0, -1, 1, -1, -1, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::MoveServices moves{grants.State(0).movement, *this};
    ops::FormationState formation{moves.player.formations.at(*moving(unit).formation), center,
        [this](Hash id) { return unit.id == id ? &manager : nullptr; }};
    GameCore::Unit::Operations::Manager manager{moving(unit), unit.operations, &cache, context, *this, &formation, &moves};

    Game() {
        local.Initialize(nullptr, 0, 12, 9, true, false);
        game.local_observer = 0;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        yields.players.slots[0] = {0, &player};
        defs.yields = {{PlotYield::food}};
        defs.terrains = {{100}};
        defs.terrain_changes = {{100, {PlotYield::food, 1}}};
        for (auto& plot : yields.plots) plot.terrain = 0;
        unit.build_charges = 2;
        manager.unit.combat = 0;
        fallout.OnMapInitialized();
        cleanup.BindBuilder();
        registry.Initialize();
        registry.RegisterAvailable({.cleanup = &cleanup});
        registry.Bind(context);
        events.clear();
        trace.clear();
    }
};

void registration() {
    Game f;
    GameCore::Unit::Operations::ClearContamination clear(f.cleanup);
    GameCore::Unit::Operations::Retrain retrain;
    check(GameCore::Unit::Operations::ClearContamination::GetOperationHash() == clear_hash && GameCore::Unit::Operations::Retrain::GetOperationHash() == retrain_hash &&
          clear.GetHash() == clear_hash && retrain.GetHash() == retrain_hash, "constructor hashes");
    auto handler = GameCore::Unit::Operations::ClearContamination::Create(f.cleanup);
    check(&handler->world == &f.cleanup && handler->GetHash() == clear_hash &&
          GameCore::Unit::Operations::Retrain::Create()->GetHash() == retrain_hash, "factories");
    check(GameCore::Unit::Operations::ClearContamination::GetOperationType(f.context) == 1 && GameCore::Unit::Operations::Retrain::GetOperationType(f.context) == 0,
          "definition indices");
    const auto request = GameCore::Unit::Operations::ClearContamination::MakeRequest(f.context);
    check(request.runtime_id == 1 && !request.parameters && request.directive == -1 &&
          !request.flags && !request.append && !request.from_user, "plain cleanup request");
    ops::Request parsed;
    check(f.registry.MakeRequest(clear_hash, {}, parsed) && parsed == request &&
          f.registry.MakeRequest(retrain_hash, {}, parsed) && parsed.runtime_id == 0, "registered requests");
    uo::Definitions none{{}};
    uo::Registry empty{none};
    check(!GameCore::Unit::Operations::ClearContamination::Register(empty, f.cleanup) && !GameCore::Unit::Operations::Retrain::Register(empty), "absent definitions");
    empty.Bind(f.context);
    check(GameCore::Unit::Operations::ClearContamination::MakeRequest(f.context).runtime_id == -1 && GameCore::Unit::Operations::Retrain::GetOperationType(f.context) == -1,
          "missing handler IDs");
}

void properties() {
    Game f;
    const Property array{5, 1, 0x20000001};
    check(array.HasFlag(0x11) && !array.HasFlag(2) && array.IsArray() &&
          !Property{1, 0, 0x10000000}.IsArray() && array.GetType() == Data::VariantValueType::dvt_char8, "property flags and type");
    check(!Property{1, 256} && Property{5, 1} && !Property{2, 1ull << 32} && Property{3, 1u << 31} &&
          Property{20, 1ull << 32} && Property{21, 1ull << 63} && !Property{20, 0} &&
          !array && !Property{4, 1}, "native boolean widths, arrays and unsupported types");
    auto& rules = f.cleanup;
    check(!rules.FindDefaultProperty(permission), "missing default");
    rules.defaults[permission] = {3, 0};
    check(rules.FindDefaultProperty(permission) == &rules.defaults.at(permission) &&
          rules.FindProperty(-1, permission) == rules.FindDefaultProperty(permission) &&
          !rules.FindProperty(0, permission), "only invalid players use defaults");
    f.game.players[0].EditDynamicProperties()[permission] = {2, 1};
    check(rules.FindProperty(0, permission) == &f.game.players[0].GetDynamicProperties().at(permission) &&
          !rules.FindProperty(0, 123), "player map");
    constexpr Hash section = 44, missing = 124;
    auto& defaults = rules.EditDefaultProperties();
    auto* base = defaults.SetVariant(section, 0);
    check(!rules.FindDefaultProperty(section, permission), "scalar cannot be a section");
    *base = {.type = 10, .entries = std::make_shared<Data::TypedVariantMap>()};
    auto* fallback = base->entries->SetVariant(permission, 42);
    check(rules.FindDefaultProperty(section, permission) == fallback &&
          &rules.GetDefaultProperty(section, permission) == fallback &&
          &rules.GetDefaultProperty(permission) == &rules.defaults.at(permission) &&
          &rules.GetProperty(0, permission) == rules.FindProperty(0, permission) &&
          rules.FindProperty(-1, section, permission) == fallback &&
          rules.FindProperty(0, section, permission) == fallback, "invalid player or absent section");
    auto& local = f.game.players[0].EditDynamicProperties()[section];
    local.Set(0);
    check(rules.FindProperty(0, section, permission) == fallback, "non-container uses default section");
    local = {.type = 22, .entries = std::make_shared<Data::TypedVariantMap>()};
    const auto& empty = rules.GetDefaultProperty(missing);
    check(!rules.FindProperty(0, section, permission) &&
          &rules.GetProperty(0, section, permission) == &empty &&
          &rules.GetProperty(0, missing) == &empty &&
          &rules.GetDefaultProperty(missing, permission) == &empty && !empty.type,
          "valid section shadows defaults even for absent key, all misses share empty value");
    auto* active = local.entries->SetVariant(permission, 9);
    check(&rules.GetProperty(0, section, permission) == active, "live keyed section");
    check(rules.ObserverCanSeePlayer(0) && !rules.ObserverCanSeePlayer(1), "local observer");
    f.game.local_observer = 1000;
    check(rules.ObserverCanSeePlayer(1), "all-player observer");
}

void eligibility() {
    Game f;
    GameCore::Unit::Operations::ClearContamination clear(f.cleanup);
    auto& m = f.manager;
    const auto request = clear.MakeRequest(f.context);
    check(!clear.CanStart(m, request, center, true) && !clear.CanStart(m, request, {}, false), "no fallout");
    f.fallout.AddFallout(f.next, 8);
    f.fallout.SetFalloutPreventsWork(f.next, false);
    check(clear.CanStart(m, request, other, true) && !m.CanStart(request) && m.CanStart(request, other),
          "supplied plot and work prevention independent of unit location");
    f.fallout.AddFallout(f.index, 3);
    f.game.players[0].EditDynamicProperties()[permission] = {1, 0};
    check(!clear.CanStart(m, request, center, true) && !m.CanStart(request), "owner veto even in preview");
    f.game.players[0].EditDynamicProperties()[permission] = {3, 256};
    check(m.CanStart(request), "owner permission");
    f.unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 0);
    check(!clear.CanStart(m, request, other, false), "great person");
    f.unit.EditGreatPerson().Set(f.unit.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(-1), 0);
    const auto before = m.unit.remaining_q8;
    m.unit.remaining_q8 = 0;
    check(!clear.CanStart(m, request, center, true), "spent movement");
    m.unit.remaining_q8 = before;
    for (Id n : {0, -1}) {
        f.unit.build_charges = n;
        check(!clear.CanStart(m, request, center, false), "nonpositive charges");
    }
    f.unit.build_charges = 2;
    uo::Disabled disabled{f.definitions, {false, true}};
    f.context.disabled_operations = &disabled;
    check(!m.CanStart(request) && m.Execute(request) == ops::Result::rejected_removed &&
          m.GetQueue().empty() && f.unit.build_charges == 2 && m.unit.remaining_q8 == before &&
          f.fallout.GetFalloutTurnsRemaining(f.index) == 3, "disabled cleanup rejected at activation");
    disabled.SetOperationDisabled(1, false);
    check(m.CanStart(request) && m.Execute(request) == ops::Result::continued && m.GetQueue().empty() &&
          !m.unit.CanMove() && !f.fallout.HasFallout(f.index) && f.unit.build_charges == 1,
          "queued cleanup completes through base handler");
    f.unchanged_rng();
}

void clear_tile() {
    Game f;
    GameCore::Unit::Operations::ClearContamination clear(f.cleanup);
    f.fallout.AddFallout(f.next, 3);
    f.local.SetGroupVisibilityCount(Visibility::combined, f.index, 1);
    ops::StartData data;
    clear.Start(f.manager, {}, data);
    check(!data.action && !data.remove && f.manager.unit.CanMove() && f.unit.build_charges == 2 &&
          f.events == std::vector<ops::Event>{{location, 0, center.x, center.y}, {ops::EventType::started, clear_hash, 0}},
          "stale start only reports");
    f.events.clear();
    f.trace.clear();
    f.fallout.AddFallout(f.index, 11);
    f.fallout.signal = [&](PlotCoord p, Id turns, bool prevents) {
        check(p == center && turns == 0 && prevents && !f.build.HasFallout(f.index) &&
              f.events.size() == 2 && f.unit.build_charges == 2, "world changes before visible effects");
        f.trace += "signal ";
    };
    f.fallout.report_change = [&](PlotCoord, Id, bool) { f.trace += "report "; };
    f.cleanup.cleared = [&](Unit& unit, const GameCore::Map::IInstance::Plot& plot, Id owner) {
        check(&unit == &f.unit && plot.index == f.index && owner == 0 && f.unit.build_charges == 2 &&
              f.manager.unit.CanMove() && f.events.size() == 3, "visible signal before charge debit");
        f.trace += "cleared ";
    };
    clear.Start(f.manager, {}, data);
    check(data.action && !data.remove && f.unit.build_charges == 1 && !f.manager.unit.CanMove() &&
          !f.formation.formation.CanMove() && !f.unit.operations.delayed_death, "remaining charge finishes movement");
    check(f.events == std::vector<ops::Event>{{location, 0, center.x, center.y},
          {ops::EventType::started, clear_hash, 0}, {visible_action, 0x4250ab4f}, {charges, 0, 1, 2}} &&
          f.trace == "event event signal report event cleared event ", "cleanup event order");
    check(f.fallout.GetFalloutTurnsRemaining(f.next) == 3 && !f.fallout.HasFallout(f.index) &&
          f.fallout.plots[f.index].prevents_work, "only current tile timer changes");
    f.unchanged_rng();
}

void last_charge() {
    for (bool combat : {false, true}) {
        Game f;
        f.game.local_observer = 1;
        f.fallout.AddFallout(f.index, 3);
        f.unit.build_charges = 1;
        f.manager.unit.combat = combat;
        const auto before = f.manager.unit.remaining_q8;
        f.cleanup.cleared = [](auto&, auto&, Id) { throw std::runtime_error("hidden cleanup signal"); };
        ops::StartData data;
        GameCore::Unit::Operations::ClearContamination(f.cleanup).Start(f.manager, {}, data);
        std::vector<ops::Event> expected{{ops::EventType::started, clear_hash, 0}, {charges, 0, 0, 1}};
        if (!combat) expected.push_back({consumed, 0, 0});
        check(data.action && !data.remove && f.events == expected && f.unit.build_charges == 0 &&
              f.manager.unit.remaining_q8 == before && !f.fallout.HasFallout(f.index), "hidden last charge");
        check(f.unit.health.delayed_death == !combat && f.unit.operations.delayed_death == !combat &&
              f.unit.operations.location.IsValid() == combat &&
              f.grants.occupants.IsUnitAt({GameCore::PlayerTypes(0), f.unit.id, GameCore::Player::ComponentID::UNIT}, center.x, center.y, 0) == combat,
              "last charge only removes noncombatant from map");
        f.unchanged_rng();
    }
}

void work() {
    Game f;
    auto& rules = f.cleanup;
    auto& tile = f.yields.plots.at(f.index);
    tile.owner = -1;
    f.fallout.AddFallout(f.index, 1);
    check(!rules.IsAllowedToWorkFallout(-1, f.index) && rules.IsAllowedToWorkFallout(0, f.index),
          "work requires a valid player on a blocking tile");
    f.game.players[0].EditDynamicProperties()[0xb88c66f5] = {1, 1};
    check(rules.IsAllowedToWorkFallout(0, f.index), "missing improvement leaves result true");
    f.defs.improvements.resize(1);
    tile.improvement = 0;
    check(rules.IsAllowedToWorkFallout(0, f.index), "improved plot leaves result true");
    f.game.players[0].EditDynamicProperties()[0x231d1d4e] = {1, 1};
    check(rules.IsAllowedToWorkFallout(0, f.index), "first property bypass");
    f.fallout.SetFalloutPreventsWork(f.index, false);
    check(rules.IsAllowedToWorkFallout(-1, f.index), "nonblocking fallout bypasses player validity");
    f.fallout.SetFalloutPreventsWork(f.index, true);
    f.build.definitions.resize(1);
    f.build.definitions[0].removable = true;
    f.cities.plots.at(f.index).improvement_owner = 0;
    GameCore::Unit::Operations::XP2::BuildImprovement improve(f.build);
    GameCore::Unit::Operations::XP2::RemoveImprovement remove(f.build);
    WorkerPlot plots[2]{{.location = other}, {.location = center}};
    WorkerYield yields[]{{0}};
    WorkerInputs workers{{0, 77}, plots, yields};
    workers.yield_rules = &f.yields;
    rules.RefreshWorker(plots[1]);
    check(!improve.CanStart(f.manager, {}, center, true) && !remove.CanStart(f.manager, {}, center, false) &&
          !GameCore::City::Citizens::CanWork(1, workers), "live fallout overrides clean snapshots");
    f.build.tiles.at(f.index).fallout = true;
    auto& helper = *f.grants.InitUnit(0, warrior, other);
    auto context = f.context;
    context.unit_id = helper.id;
    GameCore::Unit::Operations::Manager second{f.moving(helper), helper.operations, nullptr, context, f};
    ops::StartData data;
    GameCore::Unit::Operations::ClearContamination(rules).Start(f.manager, {}, data);
    rules.RefreshWorker(plots[1]);
    check(improve.CanStart(second, {}, center, true) && remove.CanStart(second, {}, center, false) &&
          GameCore::City::Citizens::CanWork(1, workers), "cleanup restores access despite stale contaminated snapshot");
    f.fallout.AddFallout(f.index, 1);
    check(!f.build.CanWorkFallout(-1, f.index), "later contamination");
    f.fallout.UpdateFallout();
    check(!f.build.HasFallout(f.index) && f.build.CanWorkFallout(-1, f.index), "natural recovery");
    f.unchanged_rng();
}

void requirement() {
    namespace req = Requirements;
    Game f;
    GameEffects::Requirements::PlotHasFallout::Moved moved;
    const auto context = std::make_shared<req::ModifierObject>(1);
    const auto subject = std::make_shared<req::ModifierObject>(2);
    const req::Parameters parameters{std::make_shared<GameEffects::SimpleRequirementDefinition>(), context, subject};
    const GameCore::Map::IInstance::Plot* current = nullptr;
    const GameCore::Game::Fallout::Manager* game = nullptr;
    unsigned tests = 0;
    std::string subscriptions;
    std::vector<GameEffects::RequirementState> states;
    {
        GameEffects::Requirements::PlotHasFallout leaf;
        Simulation::Test::CheckFreshRequirement(leaf);
        leaf.plot = [&](const req::Object& object) {
            check(object == subject, "read plot from subject");
            return current;
        };
        leaf.game = [&](const req::Object& object) {
            check(object == context, "read game from context");
            ++tests;
            return game;
        };
        leaf.unit = [&](const req::Object&) { return GameCore::Player::ComponentID{GameCore::PlayerTypes(0), f.unit.id, GameCore::Player::ComponentID::UNIT}; };
        leaf.subscribe_changed = [&](GameEffects::Requirements::PlotHasFallout::Changed callback) {
            subscriptions += "+c";
            f.fallout.signal = callback;
            return [&] { subscriptions += "-c"; f.fallout.signal = {}; };
        };
        leaf.subscribe_moved = [&](GameEffects::Requirements::PlotHasFallout::Moved callback) {
            subscriptions += "+m";
            moved = callback;
            return [&] { subscriptions += "-m"; moved = {}; };
        };
        {
            GameEffects::Requirements::PlotHasFallout direct;
            direct.subscribe_changed = leaf.subscribe_changed;
            direct.subscribe_moved = leaf.subscribe_moved;
            check(direct.OnInitialize(parameters) && subscriptions == "+c+m", "subscribe in order");
        }
        check(leaf.Initialize(parameters) && !leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::NotMet && !tests,
              "missing plot skips context");
        leaf.GetOnStateChanged().Subscribe([&](auto*, auto, auto after) { states.push_back(after); });
        current = f.map.GetPlot(center);
        check(leaf.Test() == GameEffects::RequirementState::NotMet, "missing game");
        game = &f.fallout;
        tests = 0;
        leaf.OnFalloutChanged(other, 8, 0);
        check(!tests, "unrelated fallout");
        leaf.OnFalloutChanged(center, 12, 0);
        check(tests == 1 && !leaf.IsMet(), "change rechecks live state regardless of supplied timer");
        f.fallout.AddFallout(f.index, 5);
        check(leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met, "active fallout");
        ops::StartData data;
        GameCore::Unit::Operations::ClearContamination(f.cleanup).Start(f.manager, {}, data);
        check(!leaf.IsMet(), "manual cleanup invalidates requirement");
        f.fallout.AddFallout(f.next, 1);
        current = f.map.GetPlot(other);
        tests = 0;
        const Unit foreign{1, 0, f.unit.id};
        leaf.OnUnitMoved(foreign, center, other);
        check(!tests && !leaf.IsMet(), "owner participates in unit identity");
        leaf.OnUnitMoved(f.unit, center, other);
        check(tests == 2 && leaf.IsMet(), "both unit interfaces invalidate independently");
        moved(f.unit, other, center);
        check(tests == 4, "movement subscription");
        f.fallout.UpdateFallout();
        check(!leaf.IsMet() && states == std::vector<GameEffects::RequirementState>{GameEffects::RequirementState::Met, GameEffects::RequirementState::NotMet, GameEffects::RequirementState::Met, GameEffects::RequirementState::NotMet},
              "expiry and unchanged state notifications");
    }
    check(!f.fallout.signal && !moved && subscriptions == "+c+m-c-m+c+m-c-m", "release both signal handles");
    f.unchanged_rng();
}

void disabled_retrain() {
    Game f;
    GameCore::Unit::Operations::Retrain handler;
    auto& m = f.manager;
    ops::Request request;
    check(f.registry.MakeRequest(retrain_hash, {}, request), "construct Retrain request");
    const auto before = m.unit.remaining_q8;
    check(!handler.CanStart(m, request, {}, true) && !handler.CanStart(m, request, center, false) &&
          !m.CanStart(request) && m.Execute(request) == ops::Result::rejected_removed &&
          m.GetQueue().empty() && m.unit.remaining_q8 == before, "Retrain always rejected");
    f.events.clear();
    ops::StartData data;
    handler.Start(m, {}, data);
    check(data.action && data.remove && !m.unit.CanMove() && !f.formation.formation.CanMove() &&
          f.events == std::vector<ops::Event>{{ops::EventType::started, retrain_hash, 0}} &&
          f.unit.build_charges == 2, "forced start reports, finishes movement and sets both flags");
    f.unchanged_rng();
}
} // namespace

int main() try {
    registration();
    properties();
    eligibility();
    clear_tile();
    last_charge();
    work();
    requirement();
    disabled_retrain();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
