#include "c6/unit_lifetime.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::unit_lifetime;
namespace init = c6::initialization;
using init::Hash;
using found_city::Step;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

constexpr PlotCoord center{7, 6};
constexpr Hash first = 65536, second = 131073, third = 196610;

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects,
                 movement::Reporter, combat::HealthEffects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{16, 14, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules rules;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, rules, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    Manager manager{cities};
    std::vector<movement::Event> events{};
    std::vector<Hash> deaths{};
    Id damage_events = 0;

    Fixture() {
        config.slots[0].status = 3;
        grants.types.resize(2);
        grants.types[0].base_moves = 2;
        grants.types[0].combat = 20;
        grants.types[1].layer = 1;
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
        cities.plots.resize(map.GetPlotCount());
        cities.dispatch = [&](Step step, auto*, StartingUnit* unit, Id) {
            if (step == Step::delayed_death) {
                check(unit->operations.IsDelayedDeath() && unit->health.delayed_death, "flags before signal");
                deaths.push_back(unit->id);
            }
        };
        gameplay.Initialize(34);
    }

    StartingUnit& add(Id owner, PlotCoord location = center, Id type = 0) {
        auto* unit = grants.Create(owner, type);
        if (location.IsValid()) grants.Set(*unit, location, false);
        return *unit;
    }

    void Send(movement::Event event) override { events.push_back(event); }
    void Kill(combat::MeleeUnit& u, bool delay, Id player) override { manager.Kill(u, delay, player); }
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override { ++damage_events; }
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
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
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
};

void test_create_at_plot() {
    Fixture f;
    auto& player = f.grants.State(0);
    check(!f.manager.Create(0, 700, center.x, center.y) && !player.unit_slots.serial &&
          f.deaths.empty(), "unknown type never reaches placement or destruction");
    std::vector<Id> origins;
    f.grants.dispatch = [&](init::GrantStep step, Id, StartingUnit* unit, Id value) {
        if (step != init::GrantStep::game_unit) return;
        check(unit && !unit->operations.location.IsValid(), "creation precedes placement");
        origins.push_back(value);
    };
    f.grants.plot = [](const auto&, const auto& plot) {
        return init::PlacementPlot{.impassable = plot.location == center, .revealed = true};
    };
    check(!f.manager.Create(0, 0, center.x, center.y, 42) && player.units.empty() &&
          player.movement.units.empty() && player.movement.formations.empty() &&
          player.formation_locations.empty() && player.peak_units == 1 && f.grants.occupants.layers.empty() &&
          f.deaths == std::vector<Hash>{first}, "failed placement destroys the freshly allocated unit");
    const auto* unit = f.manager.Create(0, 0, 8, 6);
    check(unit && unit->id == 0x20000 && unit->operations.location == PlotCoord{8, 6} &&
          player.formation_locations.at(0x20000) == PlotCoord{8, 6} &&
          f.grants.occupants.GetUnitCount(8, 6, 0) == 1 && f.deaths.size() == 1 &&
          origins == std::vector<Id>{42, -1} && !f.gameplay.calls,
          "success recycles both slots with new serials and preserves the city argument");

    f.gameplay.Initialize(591941);
    player.names = {{true, false}};
    player.name_counts = {0};
    f.grants.types[1].spy = true;
    check(!f.manager.Create(0, 1, 8, 7) && player.units.size() == 1 && player.peak_units == 2 &&
          player.name_counts[0] == 1 && f.gameplay.calls == 1 && f.gameplay.seed == 2931538842u &&
          !f.map_random.calls && f.deaths == std::vector<Hash>{first, 0x30001},
          "rejection on a non-district leaves the spy's citizen name draw consumed");
}

void test_pairings() {
    Pairings pairs;
    const Component a{0, 1, first}, b{1, 1, first}, c{0, 2, first};
    std::vector<Pairings::Event> events;
    pairs.report = [&](auto event, auto parent, auto child) {
        events.push_back(event);
        check(pairs.GetParent(child) == (event == Pairings::Event::added ? parent : empty),
              "reverse mapping updated before report");
    };
    check(!pairs.AddChild(empty, b) && !pairs.AddChild(a, empty) &&
          !pairs.RemoveChild(empty, b) && !pairs.RemoveChild(a, empty) &&
          pairs.GetParent(empty) == empty && pairs.GetChildren(empty).empty() &&
          pairs.GetNumChildren(empty) == 0 && events.empty(), "empty components");
    check(pairs.AddChild(a, b) && !pairs.AddChild(a, b) && pairs.AddChild(a, c) &&
          pairs.GetNumChildren(a) == 2 && pairs.GetChildren(a) == std::vector{b, c} &&
          pairs.GetParent(b) == a && pairs.GetParent(c) == a, "type, player and insertion order");
    check(!pairs.MoveChild(a, b) && !pairs.RemoveChild(a, a) && !pairs.RemoveChild(b, c) &&
          pairs.MoveChild(c, b) && pairs.GetParent(b) == c &&
          pairs.GetChildren(a) == std::vector{c}, "move removes old link first");
    check(pairs.RemoveChild(a, c) && pairs.GetParent(c) == empty &&
          !pairs.MoveChild(empty, b) && pairs.GetParent(b) == empty &&
          pairs.GetNumChildren(c) == 0, "move to empty detaches even though add fails");
    using enum Pairings::Event;
    check(events == std::vector{added, added, removed, added, removed, removed}, "pair reports");
    check(pairs.AddChild(a, b) && pairs.AddChild(c, b) && pairs.GetParent(b) == c &&
          pairs.GetNumChildren(a) == 1 && pairs.RemoveChild(a, b) &&
          pairs.GetParent(b) == empty && pairs.GetNumChildren(c) == 1,
          "direct add to another parent leaves original forward link");
}

void test_promotions() {
    const Component a{0, 1, first}, b{0, 1, second}, c{1, 1, first};
    PromoteUnit notice{a, {a, a, b, c}};
    RemovePromotableUnit(notice, empty);
    RemovePromotableUnit(notice, {0, 2, first});
    check(notice.units.size() == 4, "missing targets");
    RemovePromotableUnit(notice, a);
    check(notice.units == std::vector{b, c} && notice.target == b, "erase matches and retarget");
    RemovePromotableUnit(notice, c);
    RemovePromotableUnit(notice, b);
    check(notice.units.empty() && notice.target == b, "empty list keeps previous target");

    Fixture f;
    auto& unit = f.add(0);
    f.add(0, {8, 7});
    auto& opponent = f.add(1);
    const StartingUnit loaded{1, 2, third};
    check(GetComponentID(opponent) == c && GetComponentID(unit) == a &&
          loaded.health.owner == 1 && loaded.health.id == third, "component identity");
    notice = {a, {a, b}};
    Id lookups = 0;
    f.cities.find_promotion = [&](Id owner) {
        ++lookups;
        auto& p = f.grants.players.at(owner);
        check(owner == 0 && p.units.contains(first) && !p.movement.formations.contains(first),
              "lookup after formation teardown and before unit erase");
        return &notice;
    };
    f.cities.Destroy(&opponent);
    f.cities.DelayedDestroy(&unit);
    check(!lookups && notice.target == a, "AI and delayed destruction skip human lookup");
    f.cities.Destroy(&unit);
    check(lookups == 1 && notice.units == std::vector{b} && notice.target == b, "human promotion removal");
}

void test_lifetime() {
    Fixture f;
    auto& m = f.manager;
    auto& u = f.add(0);
    auto& survivor = f.add(0, {11, 10});
    auto& p = f.grants.players.at(0);
    check(!m.DestroyUnit(nullptr, true) && !m.Kill(nullptr, false, 3) && !m.DoDelayedDeath(u) &&
          !m.EditUnit({-1, first}) && !m.EditUnit({0, UINT32_MAX}) && !m.EditUnit({1, first}) &&
          !m.EditUnit({0, third}) && m.EditUnit({0, first}) == &u && f.grants.players.size() == 1,
          "null, invalid player, missing unit and live component");
    check(u.health.id == first && u.health.owner == 0 && u.health.combat == 20, "health binding");
    combat::ChangeDamage(u.health, 99, 7, f);
    check(!u.health.IsDead() && !u.operations.IsDelayedDeath() && f.deaths.empty(), "nonlethal damage");
    combat::ChangeDamage(u.health, 1, 7, f);
    check(u.health.IsDead() && u.health.delayed_death && u.operations.IsDelayedDeath() &&
          u.operations.location == init::invalid && f.grants.occupants.GetUnits(center, 0).empty() &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 0 &&
          p.movement.formations.contains(first) && p.formation_locations.at(first) == center &&
          p.units.size() == 2 && f.damage_events == 2, "lethal manager damage detaches only");
    const Component parent{0, 2, third};
    m.pairings.AddChild(parent, GetComponentID(u));
    check(m.Kill(&u, true, 8) && m.pairings.GetNumChildren(parent) == 0 &&
          f.deaths == std::vector{first}, "repeat delayed kill still removes pairing");
    u.health.damage = 0;
    check(m.DoDelayedDeath(u) && !p.FindByID(first) && !p.movement.units.contains(first) &&
          !p.movement.formations.contains(first) && !p.formation_locations.contains(first) &&
          p.FindByID(second) == &survivor && p.peak_units == 2 && f.deaths.size() == 1,
          "final cleanup tests only delayed flag");
    auto& replacement = f.add(0);
    check(replacement.id == 0x30000 && p.movement.units.at(replacement.id).formation == replacement.id &&
          p.units.begin()->first == replacement.id && p.Find(0) == &replacement &&
          p.FindByID(first) == &replacement && !p.FindByID(UINT32_MAX),
          "reuse increments serial, slot lookup ignores high word, iteration uses slot order");
    check(m.Kill(&replacement, false, 7) && m.DestroyUnit(&survivor, false) &&
          p.units.empty() && p.movement.units.empty() && p.movement.formations.empty() &&
          p.formation_locations.empty() && f.deaths == std::vector<Hash>{first, 0x30000, second},
          "immediate removal of live units");
    check(f.add(0).id == 0x40001 && f.add(0).id == 0x50000 && f.add(0).id == 0x60002 &&
          f.gameplay.seed == 34 && !f.gameplay.calls, "last freed first, then unused slots, no draws");
}

void test_children() {
    Fixture f;
    auto& m = f.manager;
    auto& dying = f.add(0);
    auto& a = f.add(0);
    auto& b = f.add(0);
    auto& other = f.add(1);
    const auto root = GetComponentID(dying);
    const auto key_a = GetComponentID(a);
    const auto key_b = GetComponentID(b);
    const Component ancestor{0, 2, first}, missing{0, 1, 81};
    auto& pairs = m.pairings;
    pairs.AddChild(ancestor, root);
    pairs.AddChild(root, key_a);
    pairs.AddChild(root, missing);
    pairs.AddChild(root, key_b);
    std::vector<Component> removed;
    pairs.report = [&](auto, auto, auto child) { removed.push_back(child); };
    check(m.DestroyUnit(&dying, false) && f.deaths == std::vector{second, third, first} &&
          removed == std::vector{key_a, key_b, root} && pairs.GetChildren(root) == std::vector{missing},
          "child snapshot survives unlinking, missing lookup ignored, parent last");
    check(a.health.delayed_death && b.health.delayed_death && !other.health.delayed_death &&
          f.grants.players.at(0).units.size() == 2, "children always delayed");
    check(m.DoDelayedDeath(a) && combat::DoDelayedDeath(b.health, m), "child disposal");

    Fixture g;
    auto& parent = g.add(0);
    auto& local = g.add(0);
    g.add(1);
    auto& foreign = g.add(1);
    g.manager.pairings.AddChild(GetComponentID(parent), GetComponentID(foreign));
    check(g.manager.Kill(&parent, true, 9) && local.health.delayed_death &&
          !foreign.health.delayed_death, "child ID lookup through parent owner");
}

void test_neighbors() {
    Fixture f;
    auto& m = f.manager;
    auto& victim = f.add(0);
    const auto near = f.map.GetAdjacentPlot(center, 0)->location;
    const auto far = f.map.GetAdjacentPlot(center, 5)->location;
    f.grants.occupants.AddUnit({1, 42}, near, 0, f.map);
    f.add(1, near);
    f.add(1, near, 1);
    f.add(1, far);
    f.add(1, far);
    auto& groups = f.grants.players.at(1).movement.formations;
    for (auto id : {first, second, third}) groups.at(id).moved_into_zoc = true;
    std::vector<Hash> checked;
    f.events.clear();
    m.in_zoc = [&](Id owner, Hash group, PlotCoord location) {
        check(owner == 1 && location == (group == first ? near : far) &&
              !victim.health.delayed_death, "formation checked before removal");
        checked.push_back(group);
        return group == third;
    };
    Id garrison = 0, outer = 0;
    TurnDistrict district{4, garrison, outer};
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(near));
    tile.owner = 1;
    tile.city = true;
    m.districts.emplace(f.map.GetPlotIndex(near), District{{1, 44}, district});
    const auto key = GetComponentID(victim);
    m.pairings.AddChild({0, 2, first}, key);
    m.best_defender = [&](Id, PlotCoord) {
        check(m.pairings.GetParent(key) == empty && !victim.health.delayed_death &&
              checked == std::vector{first, third}, "siege after formation and pairing checks");
        return true;
    };
    check(m.DestroyUnit(&victim, true) && district.besieged &&
          !groups.at(first).HasMovedIntoZOC() && groups.at(second).HasMovedIntoZOC() &&
          groups.at(third).HasMovedIntoZOC(), "same layer, flagged groups only");
    using enum movement::EventType;
    check(f.events == std::vector<movement::Event>{{formation_zoc, first, 0}, {formation_zoc, third, 1}},
          "direction order and unchanged true flag reported");
}

void test_siege() {
    Fixture f;
    auto& m = f.manager;
    Id garrison = 0, outer = 0;
    TurnDistrict state{9, garrison, outer};
    District district{{1, 17}, state, true};
    check(!m.IsBesieged(district, center), "city protection first");
    district.siege_protection = false;
    m.best_defender = [](Id, PlotCoord) { return true; };
    check(m.IsBesieged(district, center), "defender query");
    m.best_defender = [](Id, PlotCoord) { return false; };
    Id controls = 0;
    m.enemy_or_zoc = [&](Id, PlotCoord) { ++controls; return false; };
    const auto adjacent = f.map.GetAdjacentPlot(center, 5)->location;
    f.add(0, adjacent, 1);
    check(!m.IsBesieged(district, center) && controls == 6, "gap, inspect all passable surface neighbors");
    f.add(0, adjacent);
    m.auto_siege = [](const StartingUnit& u) { return u.layer == 0; };
    m.at_war = [](Id a, Id b) { return a == 1 && b == 0; };
    check(m.IsBesieged(district, center) && controls == 11, "auto siege despite earlier gap");
    m.at_war = [](Id, Id) { return false; };
    check(!m.IsBesieged(district, center), "auto siege needs war");
    f.cities.plots.at(f.map.GetPlotIndex(adjacent)).impassable = true;
    m.enemy_or_zoc = [&](Id, PlotCoord p) { return p != adjacent; };
    check(m.IsBesieged(district, center), "impassable gap excluded");
    std::vector<bool> reports;
    m.report_siege = [&](WorkerCityID key, bool value) {
        check(key == district.city && state.besieged == value, "siege stored before report");
        reports.push_back(value);
    };
    m.SetSiegeStatus(district, true);
    m.SetSiegeStatus(district, true);
    m.SetSiegeStatus(district, false);
    check(reports == std::vector<bool>{true, false}, "reports only on change");

    const auto& plot = *f.map.GetPlot(10, 6);
    auto& tile = f.cities.plots.at(plot.index);
    tile.city = true;
    tile.owner = 1;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged, "missing district");
    m.districts.emplace(plot.index, district);
    m.CheckSiegePlot({6, 6}, 0, plot);
    m.CheckSiegePlot(plot.location, 0, plot);
    m.CheckSiegePlot(center, 1, plot);
    tile.owner = -1;
    m.CheckSiegePlot(center, 0, plot);
    tile.owner = 1;
    tile.city = false;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged, "outside radius, center, own, unowned and non-city filters");
    tile.city = true;
    m.CheckForSiegeNear(center, 0);
    check(state.besieged && reports.size() == 3, "radius three included");
    m.districts.at(plot.index).siege_protection = true;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged && reports.size() == 4, "siege lifted");
}
} // namespace

int main() {
    try {
        test_create_at_plot();
        test_pairings();
        test_promotions();
        test_lifetime();
        test_children();
        test_neighbors();
        test_siege();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
