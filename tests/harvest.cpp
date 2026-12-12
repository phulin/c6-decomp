#include "c6/harvest.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::harvest;
namespace init = c6::initialization;
namespace ops = c6::skip_turn;
namespace py = c6::plot_yield;

constexpr Hash actor = 196610, capital = 65536;
constexpr Id forest = 0, mining = 0, copper = 0;
constexpr PlotCoord site{19, 11};
constexpr Id chop = 28, harvest_id = 27;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects,
                 movement::Reporter, ops::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{types};
    py::Rules yields{map, defs};
    py::Player viewer;
    builder::World build{cities, yields};
    visibility::Manager sight{game};
    World w{build, sight};
    HarvestResource harvest{w};
    RemoveFeature remove{w};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    std::vector<ops::Event> events;
    std::vector<Id> faith_changes;
    const Plot& p = *map.GetPlot(site);
    py::Plot& plot = yields.plots.at(p.index);

    Fixture() {
        config.slots[0] = init::Slot{3, 1, 2, init::major};
        game.grants = &grants;
        game.allocation = {0};
        game.processor.players[0].valid = game.processor.players[0].alive = true;
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(44, 26, true, false);
        sight.SetGroupRevealed(visibility::own, 0, p.index, true);
        techs.definitions.resize(77);
        techs.nodes = {{mining}};
        techs.iteration = {mining};
        culture.definitions.resize(61);
        culture.nodes = {{0}, {1}};
        culture.iteration = {0, 1};
        grants.types.resize(1);
        auto& def = grants.types.front();
        def.hash = init::MakeHash("UNIT_BUILDER");
        def.formation_class = init::MakeHash("FORMATION_CLASS_CIVILIAN");
        def.base_moves = 2;
        def.build_charges = 3;
        auto& state = grants.State(0);
        state.techs.acquired[mining] = true;
        state.units.emplace(actor, StartingUnit{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = site;
        state.formation_locations.at(*moving().formation) = site;
        grants.occupants.AddUnit({0, actor}, site, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        add_city(capital, {18, 11});
        context.handlers = {{chop, &remove}, {harvest_id, &harvest}};
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        defs.terrains = {{100}};
        defs.features = {{200}, {201, true}};
        defs.resources = {{300, 301, "bonus"}};
        defs.districts = {{py::city_center}};
        viewer.unlocked.resize(1);
        yields.players.slots[0] = {0, &viewer};
        plot.owner = 0;
        plot.city_id = capital;
        plot.terrain = 0;
        cities.plots[p.index].owner = 0;
        cities.plots[p.index].feature = plot.feature = forest;
        cities.features[forest].removable = true;
        w.features[forest] = {mining, {{types.production, 20}}};
        w.resources[copper] = {{py::gold, 40, mining}};
        w.resource_count = w.land_resource_count = {0};
        gameplay.Initialize(3017048674u);
        gameplay.SetSynchronous(true);
        gameplay.calls = 601;
        events.clear();
    }

    Record& add_city(Hash id, PlotCoord location) {
        auto& result = cities.players[0].cities.try_emplace(id, WorkerCityID{0, id}, roster().religion).first->second;
        result.identity.location = location;
        result.city.ChangePopulation(1);
        return result;
    }
    Record& city() { return cities.players.at(0).cities.at(capital); }
    init::GrantPlayer& roster() { return grants.players.at(0); }
    StartingUnit& unit() { return roster().units.at(actor); }
    movement::Unit& moving() { return roster().movement.units.at(actor); }
    ops::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }
    ops::Result execute(Id id) {
        auto m = manager();
        ops::FormationState group{roster().movement.formations.at(*moving().formation), site,
                                  [&](Hash member) { return member == actor ? &m : nullptr; }};
        m.formation = &group;
        return m.Execute(ops::Request{{id}});
    }
    void Send(movement::Event) override {}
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
    void BalanceSignal(Id, Id amount) override { faith_changes.push_back(amount); }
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
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void eligibility() {
    Fixture f;
    auto m = f.manager();
    auto& w = f.w;
    auto& unit = f.unit();
    auto& player = w.players[0];
    const auto* p = &f.p;
    check(f.harvest.hash == 0xf4027acc && f.harvest.GetOperationHash() == f.harvest.hash &&
          f.remove.hash == 0xd1fde2e6 && f.remove.GetOperationHash() == f.remove.hash, "registered hashes");
    check(NameToFormationClassType(init::MakeHash("FORMATION_CLASS_LAND_COMBAT")) == 0 &&
          NameToFormationClassType(init::MakeHash("FORMATION_CLASS_SUPPORT")) == 1 &&
          NameToFormationClassType(init::MakeHash("FORMATION_CLASS_CIVILIAN")) == 2 &&
          NameToFormationClassType(init::MakeHash("FORMATION_CLASS_NAVAL")) == 3 &&
          NameToFormationClassType(init::MakeHash("FORMATION_CLASS_AIR")) == 4 &&
          NameToFormationClassType(1) == -1 && GetFormationClass(f.grants, unit) == 2, "formation classes");
    unit.type = -1;
    check(GetFormationClass(f.grants, unit) == -1, "missing unit row");
    unit.type = 0;
    check(!w.CanUnitHarvestResource(p, nullptr, true) && !w.CanUnitRemoveFeature(nullptr, &unit, false) &&
          !w.CanPlayerRemoveFeature(nullptr, 0, true) && !w.CanPlayerHarvestResource(nullptr, 0, true, false),
          "missing plot and actor");
    check(!f.harvest.CanStart(m, {}, site, true) && f.remove.CanStart(m, {}, site, false),
          "raw resource absent");
    f.plot.resource = copper;
    check(f.harvest.CanStart(m, {}, site, false), "civilian on deposit");
    for (Id i = 0; i < 4; ++i) {
        unit.build_charges = i == 0 ? 0 : 3;
        f.moving().remaining_q8 = i == 1 ? 0 : 512;
        unit.great_person_class = unit.great_person_individual = i == 2 ? 1 : -1;
        f.plot.owner = i == 3 ? 1 : 0;
        check(!f.harvest.CanStart(m, {}, site, true) && !f.remove.CanStart(m, {}, site, true),
              "charges, movement, great person and plot owner");
    }
    f.plot.owner = 0;
    f.grants.types[0].formation_class = init::MakeHash("FORMATION_CLASS_SUPPORT");
    check(!m.CanStart(ops::Operation{harvest_id}) && m.CanStart(ops::Operation{chop}), "only harvest checks formation class");
    f.grants.types[0].formation_class = init::MakeHash("FORMATION_CLASS_CIVILIAN");
    const py::DistrictState center{0};
    f.plot.district = &center;
    check(!w.CanUnitRemoveFeature(p, &unit, true) && f.remove.CanStart(m, {}, site, true) &&
          !f.harvest.CanStart(m, {}, site, true), "city center and district gates");
    auto& other = f.yields.plots.at(p->index + 1);
    other.owner = 0;
    other.resource = copper;
    check(!f.harvest.CanStart(m, {}, PlotCoord{20, 11}, false), "city check uses actor plot");
    f.plot.district = nullptr;
    f.plot.improvement = 0;
    check(!w.CanUnitHarvestResource(p, &unit, true) && !w.CanUnitRemoveFeature(p, &unit, false) &&
          w.CanPlayerHarvestResource(p, 0, false, true), "improvement gate");
    f.plot.improvement = -1;
    auto& tile = f.build.tiles[p->index];
    tile.national_park = true;
    check(!w.CanPlayerHarvestResource(p, 0, true, false) && !w.CanPlayerRemoveFeature(p, 0, false),
          "national park");
    tile.national_park = false;
    tile.fallout = true;
    bool allowed = false;
    f.build.can_work_fallout = [&](Id owner, Id index) { return owner == 0 && index == p->index && allowed; };
    check(!w.CanPlayerRemoveFeature(p, 0, true) && !w.CanUnitHarvestResource(p, &unit, true), "fallout");
    allowed = true;
    player.prevent_harvest = 1;
    player.behavior = {{0, false, types.gold, 4}, {0, true, types.gold, 2}};
    Preview banned;
    check(player.IsPreventHarvestResource() && player.IsChopBanned(0) && !player.IsChopBanned(1) &&
          player.GetChopExtraYield(0, types.gold) == 4 && player.GetChopExtraYield(0, 5) == 0 &&
          !w.CanPlayerRemoveFeature(p, 0, false, &banned) && banned.banned &&
          !w.CanUnitHarvestResource(p, &unit, true), "first match for yield, any match for ban");
    player.prevent_harvest = -1;
    player.behavior.clear();
    f.roster().techs.acquired[mining] = false;
    Preview a, b;
    check(!w.CanUnitHarvestResource(p, &unit, false, &a) && a.missing_tech == mining &&
          a.yields.size() == 1 && a.yields[0].amount == 40 &&
          !w.CanUnitRemoveFeature(p, &unit, true, &b) && b.missing_tech == mining && b.yields.empty() &&
          w.CanUnitHarvestResource(p, &unit, true) && f.remove.CanStart(m, {}, site, true),
          "technology checks bracket preview at different points");
    check(f.execute(chop) == ops::Result::rejected_removed &&
          f.execute(harvest_id) == ops::Result::rejected_removed && unit.operations.queue.empty() &&
          f.plot.feature == forest && f.plot.resource == copper && unit.build_charges == 3 &&
          f.moving().remaining_q8 == 512 && f.gameplay.calls == 601, "rejection preserves gameplay state");
}

void capture() {
    Fixture f;
    auto& unit = f.unit();
    auto& queue = f.city().queue;
    check(f.moving().remaining_q8 == 512 && unit.build_charges == 3 && !unit.operations.delayed_death &&
          queue.overflow_q8 == 0 && f.manager().CanStart(ops::Operation{chop}), "native chop setup");
    std::vector<Id> signals;
    f.w.feature_changed = [&](const Plot& p, Id type) {
        check(type == -1 && f.plot.feature == -1 && f.cities.plots[p.index].feature == -1,
              "both map views updated");
        signals.push_back(type);
    };
    f.w.feature_removed = [&](const Plot&, Id type) {
        check(!queue.overflow_q8 && unit.build_charges == 3, "signals before yield and spending");
        signals.push_back(type);
    };
    Preview preview;
    check(f.w.CanPlayerRemoveFeature(&f.p, 0, false, &preview) && preview.feature == forest &&
          preview.yields.size() == 1 && preview.yields.front().amount == 21, "forest preview");
    check(f.execute(chop) == ops::Result::continued && unit.operations.queue.empty(), "queue completed");
    check(signals == std::vector<Id>{-1, forest, forest} && f.plot.feature == -1 &&
          queue.overflow_q8 == 21 * 256 && unit.build_charges == 2 && f.moving().remaining_q8 == 0 &&
          !unit.operations.delayed_death && unit.operations.location == site, "recorded forest chop");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.gameplay.resets &&
          !f.gameplay.locks && f.gameplay.sync == 1, "recorded gameplay RNG");
}

void closest_and_scaling() {
    Fixture f;
    auto& w = f.w;
    auto& close = f.add_city(131073, {20, 11});
    auto& far = f.city();
    far.identity.location = {12, 9};
    check(w.Find(0, 0x40000) == &far && !w.Find(0, init::none) && !w.Find(1, capital) &&
          w.FindClosest(0, f.p, true, 0) == &far && w.FindClosest(0, f.p, true, 1) == &close &&
          w.FindClosest(0, f.p, false, 0) == &close, "slot lookup and owning city preference");
    far.identity.location = {18, 11};
    f.plot.city_id = init::none;
    check(w.FindClosest(0, f.p, true, 0) == &far && !w.FindClosest(1, f.p, true, 0), "first slot wins tie");
    w.players[0].city_bonus[capital] = 50;
    check(w.CalculateHarvestYield(20, 0, f.p) == 21, "resource bonus requires owning city");
    f.plot.city_id = capital;
    f.plot.improvement = 0;
    f.grants.economic = Economic{67};
    check(w.CalculateHarvestYield(20, 0, f.p) == 9, "21 to 10 to 6 to 9");
    f.plot.pillaged = true;
    check(w.CalculateHarvestYield(20, 0, f.p) == 3, "pillaged adds degradation");
    f.plot.improvement = -1;
    f.roster().culture.acquired[0] = f.roster().culture.acquired[1] = true;
    check(w.CalculateHarvestYield(20, 0, f.p) == 24, "civic percent wins, 25 to 16 to 24");
}

void obtain_yield() {
    Fixture f;
    auto& q = f.city().queue;
    q.units_q8.resize(1);
    q.entries = {{{ProductionKind::unit, 0}}};
    q.effects.rules_for = [](const auto&) { return ProductionRules{100}; };
    auto& rows = f.w.features[forest].yields;
    rows = {{-1, 46}, {types.production, 20}, {types.food, 10}, {types.gold, 6},
            {types.science, 5}, {types.culture, 4}, {types.faith, 2}, {types.gold, -1}, {42, 3}};
    check(f.remove.ObtainYield(0, forest, f.unit()) == 50 && q.GetCurrentBuildProgress() == 21 * 256 &&
          f.city().city.growth.food_q8 == 10 * 256 && f.roster().treasury.GetGoldBalance() == 5 * 256 &&
          f.roster().techs.overflow_q8 == 5 * 256 && f.roster().culture.overflow_q8 == 4 * 256 &&
          f.faith.players[0].GetFaithBalance() == 2 * 256, "ordered grants and signed total");
    f.cities.players[0].cities.clear();
    rows = {{types.food, 10}, {types.production, 10}, {types.gold, 4}};
    check(f.remove.ObtainYield(0, forest, f.unit()) == 24 &&
          f.roster().treasury.GetGoldBalance() == 9 * 256, "no city still totals rows and grants player yields");
}

void map_changes() {
    Fixture f;
    auto& w = f.w;
    auto& tile = f.build.tiles[f.p.index];
    tile.area = 3;
    w.area_resources[3] = {0};
    std::vector<Id> signals;
    w.resource_removed = [&](const Plot& p, Id old) {
        check(old == copper && f.plot.resource == -1 && tile.resource_count == 0 &&
              f.sight.GetRevealedResourceType(0, p.index) == copper, "removal before visibility");
        signals.push_back(9);
    };
    w.reveal.resource_revealed = [&](Id owner, Id raw) {
        check(owner == 0 && raw == f.sight.GetRevealedResourceType(owner, f.p.index), "reveal signal");
        signals.push_back(raw);
    };
    f.sight.effects.propagate = [&](Id, Id, visibility::State, Hash mask, bool, Id, Id, auto) {
        check(mask == 4, "resource refresh mask");
        signals.push_back(8);
    };
    check(!w.SetResourceCount(f.p, 3) && w.SetResourceType(f.p, copper, 2) &&
          w.resource_count[0] == 1 && w.land_resource_count[0] == 1 && w.area_resources[3][0] == 1 &&
          f.sight.GetRevealedResourceType(1000, f.p.index) == copper, "deposit counts and observer");
    check(!w.SetResourceType(f.p, copper, 2) && w.SetResourceCount(f.p, 65537) &&
          tile.resource_count == 1 && signals == std::vector<Id>{0, 8}, "low word and unchanged deposit");
    check(w.SetResourceType(f.p, -1, 0) && !w.resource_count[0] && !w.land_resource_count[0] &&
          !w.area_resources[3][0] && signals == std::vector<Id>{0, 8, 9, -1, 8} &&
          f.yields.ReadRevealedResource(0, f.p.index) == -1, "depletion signal order and live layer");
    f.plot.resource = copper;
    check(!w.reveal.UpdateRevealedAt(&f.p, -1) && !w.reveal.UpdateRevealedAt(&f.p, 1) &&
          !w.reveal.UpdateRevealedAt(f.map.GetPlot(0), 0) && w.reveal.UpdateRevealedAt(&f.p, 0) &&
          !w.reveal.UpdateRevealedAt(&f.p, 0), "dead, unknown, changed and unchanged visibility");
    f.game.visibility_disabled = true;
    f.plot.resource = -1;
    check(!w.reveal.UpdateRevealedAt(&f.p, 0) && f.sight.GetRevealedResourceType(0, f.p.index) == -1,
          "disabled messages still update layer");

    f.game.visibility_disabled = false;
    f.plot.impassable = f.cities.plots[f.p.index].impassable = true;
    w.OnTerrainOrFeatureChanged(f.p);
    check(!f.plot.impassable && !f.cities.plots[f.p.index].impassable, "restored passability");
    int transitions = 0;
    w.impassable_features.insert(forest);
    w.became_impassable = [&](const Plot&) { ++transitions; };
    w.OnTerrainOrFeatureChanged(f.p);
    w.OnTerrainOrFeatureChanged(f.p);
    check(transitions == 1 && f.plot.impassable, "impassable cleanup boundary");
    w.feature_plots[f.p.index] = {true, 0, 4};
    Id appeals = 0;
    w.update_appeal = [&](const Plot&) { ++appeals; };
    f.build.definitions.resize(1);
    f.build.definitions[0].features = {{forest}};
    f.plot.improvement = 0;
    check(w.ClearFeature(f.p) && w.ClearFeature(f.p) && !f.plot.impassable && f.plot.improvement == -1 &&
          w.feature_plots[f.p.index].added && !w.feature_plots[f.p.index].direction && appeals == 1,
          "feature clearance, compatible improvement removal and persistent added flag");
    const auto other = f.p.index + 1;
    f.plot.feature = f.yields.plots[other].feature = 1;
    w.feature_plots[f.p.index].layout = w.feature_plots[other].layout = 7;
    w.layouts[7] = {std::uint16_t(f.p.index), std::uint16_t(other)};
    w.area_wonders[3] = w.natural_wonders = 1;
    w.RemoveFeature(f.p, 0);
    check(f.plot.feature == -1 && f.yields.plots[other].feature == -1 && w.layouts.empty() &&
          !w.feature_plots[other].layout && !w.natural_wonders && !w.area_wonders[3] && appeals == 3,
          "layout removed in order with a single wonder decrement");
}

void remove_start() {
    Fixture f;
    auto m = f.manager();
    ops::StartData data;
    auto& player = f.w.players[0];
    player.faith_percent = 33;
    player.behavior = {{forest, false, types.gold, 7}};
    f.w.features[forest].yields = {{types.production, 10}, {types.food, 10}};
    f.remove.Start(m, {}, data);
    check(data.action && !data.remove && f.moving().remaining_q8 == 0 && f.unit().build_charges == 2 &&
          f.faith_changes == std::vector<Id>{20 * 84} && f.roster().treasury.GetGoldBalance() == 20 * 256 &&
          f.city().city.growth.food_q8 == 10 * 256 && f.city().queue.overflow_q8 == 10 * 256,
          "one faith credit and matching gold for the combined chop");
    check(f.events.size() == 2 && f.events[0].type == ops::EventType::started &&
          f.events[0].subtype == f.remove.hash && f.events[1].first == 2 && f.events[1].second == 3,
          "start then charge report");
    ops::StartData stale;
    f.remove.Start(m, {}, stale);
    check(!stale.action && !stale.remove && f.events.size() == 2, "empty feature skips start report");
    f.plot.feature = forest;
    auto& tile = f.w.feature_plots[f.p.index];
    tile.added = true;
    Preview preview;
    check(f.w.CanPlayerRemoveFeature(&f.p, 0, false, &preview) && preview.added && preview.yields.empty(),
          "planted forest preview");
    tile.added = false;
    Id count = 0;
    f.w.feature_removed = [&](const Plot&, Id) { tile.added = ++count == 2; };
    f.unit().build_charges = 1;
    f.moving().combat = 10;
    f.moving().remaining_q8 = 256;
    f.moving().embarked = true;
    f.remove.Start(m, {}, stale);
    check(stale.action && f.unit().build_charges == 0 && !f.unit().operations.delayed_death &&
          !f.moving().remaining_q8 && f.faith_changes.size() == 1 && f.city().queue.overflow_q8 == 10 * 256,
          "added flag after second listener, combat unit kept on last charge");
    f.plot.feature = forest;
    f.moving().combat = 0;
    f.unit().build_charges = 1;
    f.remove.Start(m, {}, stale);
    check(f.unit().operations.IsDelayedDeath() && !f.unit().operations.location.IsValid(),
          "civilian last charge enters delayed death");
}

void harvest_start() {
    Fixture f;
    auto m = f.manager();
    ops::StartData data;
    f.harvest.Start(m, {}, data);
    check(!data.action && !data.remove && f.events.size() == 1 &&
          f.events.front().type == ops::EventType::started && f.events.front().subtype == f.harvest.hash,
          "empty deposit still sends start report");
    f.w.SetResourceType(f.p, copper, 4);
    f.w.players[0].faith_percent = 33;
    f.w.players[0].city_bonus[capital] = 50;
    f.w.resources[copper] = {{py::production, 20, mining}, {py::food, 10, 4},
                             {py::gold, 40}, {py::gold, -4}, {py::culture, 0}};
    check(f.manager().CanStart(ops::Operation{harvest_id}), "only first tech tested");
    check(f.execute(harvest_id) == ops::Result::continued && f.plot.resource == -1 &&
          f.unit().operations.queue.empty() && !f.moving().remaining_q8 && f.unit().build_charges == 2 &&
          f.city().queue.overflow_q8 == 31 * 256 && f.city().city.GetPopulation() == 2 &&
          f.roster().treasury.GetGoldBalance() == 64 * 256 &&
          f.faith_changes == std::vector<Id>{31 * 84, 46 * 84, 110 * 84} && f.gameplay.calls == 601,
          "per-row faith and live growth, queue and treasury");
    f.w.SetResourceType(f.p, copper, 1);
    f.build.definitions.resize(1);
    f.plot.improvement = 0;
    f.unit().build_charges = 1;
    f.moving().combat = 5;
    f.cities.players[0].cities.clear();
    f.harvest.Start(m, {}, data);
    check(f.plot.improvement == -1 && data.action && !data.remove && f.unit().operations.IsDelayedDeath() &&
          f.roster().treasury.GetGoldBalance() == 64 * 256 && f.faith_changes.size() == 3,
          "missing city skips every resource grant, final charge destroys even combat unit");
}

} // namespace

int main() {
    try {
        eligibility();
        capture();
        closest_and_scaling();
        obtain_yield();
        map_changes();
        remove_start();
        harvest_start();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
