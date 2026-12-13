#include "c6/placement_rules.hpp"
#include "c6/coastal_raid.hpp"
#include "c6/diplomacy.hpp"
#include "c6/upkeep.hpp"
#include "unit_owner_fixture.hpp"

#include <iostream>

namespace {
using namespace c6;
using components::MovementRules;
using components::PlacementRules;
using found_city::ExpelOptions;
using owner_tests::apostle;
using owner_tests::barbarians;
using owner_tests::center;
using owner_tests::check;
using owner_tests::warrior;
using Unit = initialization::StartingUnit;
using initialization::Id;
using initialization::Hash;
using initialization::invalid;
namespace ops = skip_turn;

struct Fixture : owner_tests::Fixture {
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules plots{map, defs};
    PlacementRules rules{lifetime, *this, plots};
    std::vector<movement::Event> reports;
    std::function<void()> on_charge{};
    Fixture() {
        rules.Bind();
        defs.features = {{17, true}};
    }
    void Send(movement::Event event) override { reports.push_back(event); }
    void Send(Id owner, Hash unit, ops::Event event) override {
        owner_tests::Fixture::Send(owner, unit, event);
        if (Hash(event.type) == 0xb2176dc4 && on_charge) on_charge();
    }
    found_city::Record& city(Id owner, Hash id, PlotCoord p) {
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
    MovementRules movement;
    movement.last_read_version = 9;
    movement.InitializePostLoad();
    check(movement.last_read_version == 9, "post-load preserves movement version");
    movement.Initialize();
    check(!movement.last_read_version, "movement initialization");
    auto& rules = f.rules;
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
    g.occupants.AddUnit({1, 100}, center, 0, f.map);
    ++g.layer_zero_counts[index];
    rules.last_read_version = 1;
    rules.InitializePostLoad();
    check(!first.GetLocationLayer(g.occupants) && g.layer_zero_counts[index] == 4, "current save version");
    rules.Initialize();
    rules.InitializePostLoad();
    check(!rules.last_read_version && first.GetLocationLayer(g.occupants) == 3 &&
          second.GetLocationLayer(g.occupants) == 3 && f.moving(second).layer == 3 && first.layer == 3 &&
          g.occupants.GetUnitCount(center, 0) == 2 && g.layer_zero_counts[index] == 2 &&
          g.occupants.GetUnits(center, 3)[0].id == first.id, "migrate layer zero snapshot in order");
    check(rules.ChangeUnitLayer({0, first.id}, center, 3, 0) &&
          !first.GetLocationLayer(g.occupants) && g.layer_zero_counts[index] == 3, "return to zero");
    check(g.InitUnit(1, apostle, center)->layer == 3, "new placement uses the same rule");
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
    PlacementRules::EmbarkedStateChange(player, u.id, true, false, f);
    check(unit.remaining_q8 == 512 && formation.remaining_q8 == 512 && f.reports.size() == 2 &&
          f.reports.front().value == 512, "fractional excess and formation sync");
    unit.remaining_q8 = 5;
    PlacementRules::EmbarkedStateChange(player, u.id, false, true, f);
    unit.remaining_q8 = INT32_MIN;
    unit.base_moves = 1 << 23;
    PlacementRules::EmbarkedStateChange(player, u.id, false, false, f);
    check(unit.remaining_q8 == INT32_MIN && f.reports.size() == 2, "no refund and wrapping Q8");
    unit.base_moves = 2;
    unit.remaining_q8 = 700;
    unit.can_embark = true;
    unit.modifiers.embarked_base = 2;
    f.grants.plot = [](auto&, auto&) { return initialization::PlacementPlot{.water = true}; };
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
    auto find = [&](WorkerCityID skip) { return MovementRules::GetBestRetreatLocation(f.cities, &u, skip); };
    check(!MovementRules::GetBestRetreatLocation(f.cities, nullptr, none).IsValid() && !find(none).IsValid(),
          "no unit or candidates");
    PlayerDistrictProduction list{{}, {}};
    f.game.players.at(0).districts = &list;
    plot_yield::DistrictState state{0};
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
    f.grants.plot = [](auto&, const Map::Plot& p) {
        return initialization::PlacementPlot{.impassable = p.location.x == 10, .city_domain_valid = true};
    };
    check(find(none) == PlotCoord{1,4}, "sea domain also considers non-city districts");
    f.moving(u).domain = 2;
    check(find(none) == PlotCoord{2,4}, "invalid placement filtered");
    f.game.map = nullptr;
    check(!find(none).IsValid(), "no map");
    f.game.map = &f.map;
    coastal_raid::Capture capture{f.lifetime, f, f};
    capture.retreat_types.insert(warrior);
    ops::Context context{};
    context.unit_id = u.id;
    ops::Manager manager{f.moving(u), u.operations, nullptr, context, f};
    capture.operations = [&](auto&) -> ops::Manager& { return manager; };
    check(capture.TryCaptureUnit(&u, &other, center) == 2 && u.GetLocation() == PlotCoord{2,4} &&
          f.moving(u).remaining_q8 == 0, "capture takes live retreat and finishes moves");
    f.unchanged_rng();
}

void entry_block() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    auto& host = f.grants.State(1);
    influence::PlayerInfluence influence;
    PlayerResources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, host.techs, host.treasury, f.culture, host.culture, influence, resources};
    diplomacy::PlayerDiplomacy diplomacy;
    diplomacy.blocked_entry = {false, true};
    upkeep.diplomacy = &diplomacy;
    f.game.players.at(1).upkeep = &upkeep;
    f.grants.plot = [](auto&, auto&) { return initialization::PlacementPlot{.owner = 1}; };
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
    ExpelOptions o;
    check(!o.mode && o.filter == -1 && !o.reason && !o.check && !o.failure &&
          o.expeller.IsInvalid() && o.expelled.IsInvalid(), "new expulsion options");
    o.mode = 1;
    o.filter = 3;
    o.reason = 7;
    o.expeller = {0,2,5};
    o.expelled = {1,1,u.id};
    r.GetExpelFailedFunction(&o);
    r.GetExpelCityTerritoryCheckFunction(&o);
    check(o.check && o.failure, "install handlers");
    o.Clear();
    check(!o.mode && o.filter == -1 && !o.reason && !o.check && !o.failure &&
          o.expeller.IsInvalid() && o.expelled.IsInvalid() && o.expeller.type == 2 &&
          o.expelled.type == 1, "clear preserves component types");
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
    PlacementRules::ExpelFilter reject{&o};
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
    o.expelled.owner = 2;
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
    r.ChangeUnitLayer({other.owner, other.id}, center, 0, 3);
    f.moving(air).domain = 1;
    const auto host = unit_lifetime::GetComponentID(u);
    f.lifetime.pairings.AddChild(host, unit_lifetime::GetComponentID(child));
    f.lifetime.pairings.AddChild(host, unit_lifetime::GetComponentID(air));
    const PlotCoord target{1,4};
    auto& player = g.State(u.owner).movement;
    auto& mover = f.moving(u);
    ops::Context context{};
    context.map = &f.map;
    context.owner = u.owner;
    context.unit_id = u.id;
    context.skip_id = 17;
    context.move_to_id = 8;
    ops::PathCache cache;
    ops::MoveServices services{player, f};
    ops::FormationState group{player.formations.at(*mover.formation), center, {}};
    ops::Manager actor{mover, u.operations, &cache, context, f, &group, &services};
    group.find = [&](auto id) { return id == u.id ? &actor : nullptr; };
    services.ordinary.grants = &g;
    services.validate = [&](auto&, auto p, auto flags, auto* out, auto range, auto) {
        return g.IsValidLocation(u, p, flags, out, range);
    };
    mover.activity = ops::sleep;
    u.operations.queue.emplace_back(ops::SkipTurn::MakeRequest(context));
    g.plot = [&](const auto& subject, const auto& p) {
        return initialization::PlacementPlot{.impassable = &subject != &u || p.location != target,
                                             .revealed = true};
    };
    ExpelOptions o;
    o.filter = 0;
    std::vector<Unit*> failed;
    o.failure = [&](Unit* subject, PlotCoord, ExpelOptions*) { failed.push_back(subject); return 0; };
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
    ops::Manager air_actor{plane, air.operations, &cache, air_context, f, &air_group, &air_services};
    air_group.find = [&](auto) { return &air_actor; };
    air_services.placement = [&](auto&, PlotCoord destination, Hash options, Hash flags) {
        check(destination == target && options == 1 && flags == 0, "air follows current unit parent");
        return g.Set(air, destination, 0);
    };
    r.operations = [&](Unit& subject) -> ops::Manager& {
        check(&subject == &u || &subject == &air, "moved child skipped in second pass");
        return &subject == &u ? actor : air_actor;
    };
    r.ExpelFromPlot(invalid, &o);
    f.cities.expel(center, o);
    check(u.GetLocation() == target && air.GetLocation() == target && child.GetLocation() == target &&
          mover.activity == ops::awake && u.operations.queue.empty() && plane.activity == ops::awake &&
          other.GetLocation() == center && failed.empty(), "formation set, wake and stale snapshot checks");
    f.lifetime.pairings.RemoveChild(host, unit_lifetime::GetComponentID(air));
    int tries = 0;
    r.try_rebase = [&](Unit& subject, auto* plot, bool notify) {
        check(&subject == &air && plot->location == target && notify, "rebase fallback");
        return ++tries == 1;
    };
    o.failure = [&](Unit* subject, PlotCoord at, ExpelOptions* options) {
        check(at == target && options == &o, "failure location and options");
        failed.push_back(subject);
        return subject == &air;
    };
    r.ExpelFromPlot(target, nullptr);
    check(tries == 1 && failed.empty(), "null options still try rebase");
    r.ExpelFromPlot(target, &o);
    check(tries == 2 && failed == std::vector<Unit*>{&child, &air} && air.operations.IsDelayedDeath() &&
          !child.operations.IsDelayedDeath(), "paired failure, then failed air rebase and delayed removal");
    f.unchanged_rng();
}

void expel_city() {
    Fixture f;
    auto& city = f.city(0, 57, center);
    const PlotCoord second{1,4};
    auto& a = *f.grants.InitUnit(1, warrior, center);
    auto& b = *f.grants.InitUnit(1, warrior, second);
    f.cities.plots[f.map.GetPlotIndex(second)].purchased = city.key;
    f.grants.plot = [](auto&, const auto&) { return initialization::PlacementPlot{}; };
    auto& r = f.rules;
    r.teams_friendly = [](Id, Id) { return false; };
    ExpelOptions o;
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
