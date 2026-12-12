#include "c6/discovery.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace init = c6::initialization;
using init::Id;
using init::Hash;
using visibility::State;
constexpr PlotCoord site{1, 1};
constexpr Id index = 5;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{4, 3, false, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants units{game, techs, culture, policies, faith, *this, *this};
    plot_yield::Definitions defs{};
    plot_yield::Rules tiles{map, defs};
    visibility::Manager sight{game};
    visibility::Discovery rules{units, tiles, 2};

    Fixture() {
        defs.features = {{1}, {2, true}};
        defs.improvements = {{5}, {6, {}, {}, {}, 0, 0, true, true}};
        units.types = {{.hash = 0x3000}, {.hash = 0x4000}, {.hash = 0x5000}};
        game.grants = &units;
        game.visibility = &sight;
        sight.discovery = &rules;
        game.InitializePlayerManager();
        for (Id id : {3, 0, 1}) {
            config.slots[id] = init::Slot{1, 2, 3, id == 3 ? init::barbarian : init::major};
            game.ManagerInitializePlayer(id, 0);
            units.State(id);
        }
        sight.Initialize(4, 3, false, false);
    }

    NotificationTarget add(Id owner, Hash type, Id layer) {
        auto& unit = *units.Create(owner, type);
        unit.operations.location = site;
        units.occupants.AddUnit({owner, unit.id}, site, layer, map);
        return {static_cast<std::int16_t>(owner), 0, unit.id};
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
};

void memory() {
    Fixture f;
    auto& p = f.game.players[0];
    p.SetHasFoundContinent(1, true);
    p.SetHasFoundContinent(2, true);
    p.SetRevealedFeature(0, true);
    p.SetRevealedFeature(-2, true);
    p.SetHasEncountered(2, true);
    p.SetHasCircumnavigatedWorld(true);
    check(p.HasFoundContinent(1) && !p.HasFoundContinent(2) && !p.HasFoundContinent(-1) &&
          p.GetRevealedFeature(0) && !p.GetRevealedFeature(-2) && !p.GetRevealedFeature(2) &&
          p.HasEncountered(2) && !p.HasEncountered(1) && p.HasCircumnavigatedWorld(),
          "definition-sized discovery flags");
    p.SetHasFoundContinent(1, false);
    p.SetRevealedFeature(0, false);
    p.SetHasEncountered(2, false);
    p.SetHasCircumnavigatedWorld(false);
    check(!p.HasFoundContinent(1) && !p.GetRevealedFeature(0) && !p.HasEncountered(2) &&
          !p.HasCircumnavigatedWorld(), "clear independent discoveries");
    auto& tile = f.tiles.plots[index];
    tile.continent = 1;
    check(tile.GetContinentType() == 1 && !tile.IsGoodyNotify(f.defs), "no improvement");
    tile.improvement = 1;
    check(tile.IsGoodyNotify(f.defs), "notifiable village");
    f.defs.improvements[1].goody = false;
    check(!tile.IsGoodyNotify(f.defs), "notification flag alone is insufficient");
    f.defs.improvements[1].goody = true;
    f.defs.improvements[1].goody_notify = false;
    check(!tile.IsGoodyNotify(f.defs), "silent village");
}

void units() {
    Fixture f;
    auto& grid = f.units.occupants;
    auto a = f.add(1, 0x3000, 17);
    auto b = f.add(3, 0x4000, 2);
    check(grid.GetLayerCount() == 2 && grid.GetUnitsByIndex(site, 0).front().owner == 1 &&
          grid.GetUnitsByIndex(1, 1, 1).front().owner == 3 && grid.GetUnitsByIndex(site, 17).empty() &&
          grid.GetUnitsByIndex(0, 1, 0).empty() && grid.GetUnitsByIndex(site, -1).empty(),
          "layers use insertion order, independent of layer ID");
    check(!visibility::no_source.IsValid() && !NotificationTarget{0, 1, UINT32_MAX}.IsValid() &&
          a.IsValid() && !f.rules.GetUnit({2, 0, a.id}) && !f.rules.GetUnit({1, 0, 5}),
          "source validation and lookup");
    auto unit = f.rules.GetUnit(a);
    check(unit && unit->location == site && unit->health.id == a.id, "resolved unit");
    std::string trace;
    f.rules.encountered = [&](Id id, Id type) {
        check(f.game.players[id].HasEncountered(type), "set before signal");
        trace += 'E';
    };
    f.rules.clans_active = true;
    f.rules.clan_sighting = [&](const TurnUnit& u, const Map::Plot& plot) {
        check(u.health.owner == 1 && plot.index == 7, "clan location uses origin");
        trace += 'C';
    };
    f.rules.ViewUnit(-1, *unit);
    f.rules.ViewUnit(0, *unit);
    f.rules.ViewUnit(0, *unit, 7, false);
    f.rules.ViewUnit(3, *unit, -1, true);
    f.rules.ViewUnit(3, *unit, 7, false);
    f.rules.ViewUnit(3, *f.rules.GetUnit(b), 7, true);
    check(trace == "EECE", "encounter once per type and player, repeat clan sighting");
}

void contents() {
    Fixture f;
    auto& p = f.game.players[0];
    auto& tile = f.tiles.plots[index];
    auto& rules = f.rules;
    auto& faith = f.units.State(0).religion;
    faith.natural_wonder_relic = 3;
    p.capital = PlotCoord{2, 0};
    tile.feature = tile.improvement = tile.continent = 1;
    const auto source = f.add(0, 0x3000, 8);
    f.add(1, 0x5000, 8);
    f.units.occupants.AddUnit({1, 77}, site, 8, f.map);
    f.add(3, 0x4000, 1);
    std::string trace;
    rules.view_plot = [&](Id, const Map::Plot*, Id, bool, State, NotificationTarget) { trace += 'P'; };
    rules.view_unit = [&](Id, const TurnUnit* unit, const Map::Plot*, Id origin, bool, NotificationTarget) {
        check(origin == 7, "unit revealed by origin");
        trace += char('0' + unit->type);
    };
    rules.encountered = [&](Id, Id) { trace += 'E'; };
    rules.found_continent = [&](Id, Id id) {
        check(p.HasFoundContinent(id), "continent visible during signal");
        trace += 'C';
    };
    rules.unit_continent = [&](const TurnUnit& u, Id id) {
        check(u.health.id == source.id && id == 1, "source and continent");
        trace += 'c';
    };
    rules.notify = [&](Id, Hash hash, PlotCoord) {
        if (hash == 0x342afde6) trace += 'N';
        else if (hash == 0xe5cc5a74) trace += 'G';
        else if (hash == 0xb1c06f51) trace += 'W';
        else throw std::runtime_error("unexpected notification");
    };
    rules.found_wonder = [&](Id, Id feature, PlotCoord plot) {
        check(p.GetRevealedFeature(feature) && plot == site, "wonder visible during signal");
        trace += 'F';
    };
    rules.unit_wonder = [&](const TurnUnit&, Id, PlotCoord) { trace += 'f'; };
    rules.create_relic = [&](Id, PlotCoord location, Hash reason) {
        check(location == *p.capital && reason == 0x28c7ddf5, "relic at capital");
        trace += 'R';
        faith.natural_wonder_relic = 2;
    };
    f.sight.ViewPlotContents(0, index, 7, true, State::unknown, source);
    check(trace == "P", "unknown plot reaches diplomacy alone");
    trace.clear();
    f.sight.ChangeVisibilityCount(0, index, 0, -1, false, false, 7, 1, source);
    check(trace == "PGFfWRR" && !p.HasFoundContinent(1) && faith.GetNaturalWonderRelic() == 2,
          "zero-delta revelation discovers wonder, reads changing relic award");
    trace.clear();
    f.sight.ChangeVisibilityCount(0, index, 1, -1, false, false, 7, 1, source);
    check(trace == "P2E1ECcN" && !p.HasEncountered(0), "foreign units precede continent");
    trace.clear();
    f.sight.ViewPlotContents(0, index, 7, true, State::visible, source);
    check(trace == "P21G" && !f.gameplay.calls, "repeat sightings skip discovered types");
}

void columns() {
    Fixture f;
    auto& p = f.game.players[0];
    int awards = 0;
    f.rules.circumnavigated = [&](Id viewer, PlotCoord plot) {
        check(viewer == 0 && p.HasCircumnavigatedWorld() && plot == PlotCoord{3, 1},
              "award follows flag change");
        ++awards;
    };
    for (Id plot : {0, 5, 10}) f.sight.ChangeVisibilityCount(0, plot, 1);
    check(!p.HasCircumnavigatedWorld(), "last column missing");
    f.sight.ChangeVisibilityCount(0, 3, 0);
    f.sight.ChangeVisibilityCount(0, 3, 1);
    check(!awards, "requires a new visible discovery");
    f.sight.ChangeVisibilityCount(0, 7, 1);
    f.sight.ChangeVisibilityCount(0, 11, 1);
    check(awards == 1, "each column revealed on a non-wrapping map");
}

} // namespace

int main() {
    try {
        memory();
        units();
        contents();
        columns();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
