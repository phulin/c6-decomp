#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "ConstructionFixture.hpp"

#include <array>
#include <iostream>
#include <sstream>

namespace {
using namespace Simulation;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    std::array<ZoningDefinition, 2> types{};
    GameCore::Player::Districts player{types, {1, 20}};
    GameCore::City::Districts districts{player, yields, {}, yields.cities.front().center};
    DistrictConstruction::World sites{world, types};
    DistrictConstruction::Construction build{sites, city};
    GameCore::Rules::Cities::Instance instance{sites};
    PlotYield::DistrictState center{0, true};

    Fixture() {
        types[1].canal = true;
        world.shallow_terrains.insert(1);
        world.definitions[0].canal = true;
        build.Bind(districts);
    }
    void land(int d) {
        other(d).terrain = 0;
        other(d).owner = 0;
        other(d).city_id = 42;
    }
    const GameCore::Map::IInstance::Plot* beyond(int d, int turn = 0) const {
        return map.GetAdjacentPlot(neighbor(d)->location, (d + turn + 6) % 6);
    }
    void axis(int d) {
        land(d);
        yields.plots.at(beyond(d)->index).terrain = 1;
        other(d + 3).terrain = 1;
    }
    int direction() const { return instance.GetCanalWonderDirection(*p); }
};

void lifecycle() {
    Fixture f;
    auto& signals = f.game.GetSignals();
    auto empty = [&] {
        return signals.plot_city_ownership_changed.Empty() && signals.plot_submerged_state_changed.Empty();
    };
    GameCore::Rules::Manager owner;
    owner.world.sites = &f.sites;
    owner.Register("CITIES", {});
    check(!GameCore::Rules::Cities::Get(owner), "no city rule until creation");
    owner.CreateRules();
    auto* rules = GameCore::Rules::Cities::Get(owner);
    check(rules && rules == owner.entries.front().GetInstance() && rules->last_read_version == 0 && empty(), "initial city rule state");
    constexpr auto id = 0xd65a8912u;
    check(rules->GetID() == id && rules->IsKindOf(id) && rules->IsKindOf(0) &&
          !rules->IsKindOf(1) && rules->IsFinalKindOf(id) && !rules->IsFinalKindOf(0) &&
          !rules->IsFinalKindOf(1), "city rule type and base");
    std::istringstream input("\x12\x34\x56\x87!");
    rules->Read(input);
    rules->InitializePostLoad();
    std::ostringstream output;
    rules->Write(output);
    check(rules->last_read_version == 0x87563412 && input.get() == '!' && output.str().empty() &&
          empty(), "read one unsigned version, no write payload or post-load effects");
    owner.CreateRules();
    check(GameCore::Rules::Cities::Create(owner.entries.front().slot, f.sites) == rules &&
          rules->last_read_version == 0x87563412 && empty(), "repeat city creation keeps state without subscriptions");
    owner.InitializeRules();
    check(!rules->last_read_version && !signals.plot_city_ownership_changed.Empty() &&
          !signals.plot_submerged_state_changed.Empty(), "initialize resets version and subscribes twice");
    rules->UnsubscribeFromSignals();
    rules->UnsubscribeFromSignals();
    check(empty(), "remove both handles once");
    rules->last_read_version = 7;
    rules->SubscribeToSignals();
    check(!empty() && rules->last_read_version == 7, "direct subscription preserves version");
    rules->Uninitialize();
    check(empty() && !GameCore::Rules::Cities::Get(owner), "uninitialize releases game owner");
    f.instance.Uninitialize();
    check(empty(), "uninitialize without registered game instance");
    {
        GameCore::Rules::Cities::Instance temporary{f.sites};
        temporary.Initialize();
        temporary.SubscribeToSignals();
        temporary.UnsubscribeFromSignals();
        check(!signals.plot_city_ownership_changed.Empty() && !signals.plot_submerged_state_changed.Empty(),
              "replaced handles leave the first pair subscribed");
    }
    check(empty(), "destroyed receiver has no live callbacks");
    Fixture other;
    auto slot = std::make_shared<Components::RuleSlot>();
    auto* detached = GameCore::Rules::Cities::Create(slot, other.sites);
    detached->Initialize();
    owner.Initialize();
    owner.InitializePostLoad();
    check(!empty() && !other.game.GetSignals().plot_city_ownership_changed.Empty(), "independent city listeners");
    owner.Uninitialize();
    check(empty() && !other.game.GetSignals().plot_city_ownership_changed.Empty(), "release only this game");
    slot.reset();
    check(other.game.GetSignals().plot_city_ownership_changed.Empty() &&
          other.game.GetSignals().plot_submerged_state_changed.Empty(), "deleting destructor disconnects both live handles");
}

void submergence() {
    Fixture f;
    const auto calls = f.gameplay.GetCallCount();
    ResourceClimate resources;
    resources.roster = &f.game;
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    climate.BindTerrain(coastManager);
    f.world.climate = &climate;
    coastManager.EditCoastalLowlands().EditList() = {{0, f.p->index}};
    std::array<BuildingDefinition, 5> definitions{};
    for (int i : {0, 1, 3, 4}) definitions[i].blocks_coastal_flooding = true;
    f.game.GetSignals().buildings = definitions;
    f.queue.construction_plots = {-2, 15, 16, -1, 18};
    std::vector<int> reported;
    climate.effects.report_coastal = [&](BuildingEvent event, WorkerCityID key, int building,
                                         PlotCoord site, PlotCoord tile, int percent) {
        check(event == BuildingEvent::coastal_removed && key == f.city.key && tile == f.p->location &&
              site == f.map.GetPlotXY(building == 1 ? 15 : 18) && !percent, "coastal removal payload");
        reported.push_back(building);
    };
    auto& rules = f.instance;
    rules.OnPlotSubmergedStateChanged({0, -1}, true);
    f.plot.city_id = 43;
    rules.OnPlotSubmergedStateChanged(f.p->location, false);
    f.plot.city_id = 42;
    f.yields.players.slots[0].mapping = -1;
    rules.OnPlotSubmergedStateChanged(f.p->location, true);
    f.yields.players.slots[0].mapping = 0;
    f.world.shutting_down = true;
    rules.OnPlotSubmergedStateChanged(f.p->location, true);
    check(reported.empty(), "invalid location, absent city and shutdown skip reports");
    f.world.shutting_down = false;
    rules.OnPlotSubmergedStateChanged(f.p->location, false);
    check(reported == std::vector{1, 4}, "both state values inspect all placed barriers in definition order");
    reported.clear();
    BuildingProduction production{definitions};
    f.queue.effects.buildings = &production;
    f.game.GetSignals().buildings = {};
    rules.Initialize();
    auto stop = f.game.GetSignals().plot_submerged_state_changed.Subscribe([&](PlotCoord tile, bool state) {
        check(state && tile == f.p->location && f.plot.terrain == 15 && reported == std::vector{1, 4},
              "post-submergence signal carries true after terrain replacement and city reports");
    });
    climate.effects.submerge_signal = [&](int plot, bool before) {
        check(plot == f.p->index && (before ? reported.empty() : reported == std::vector{1, 4}),
              "city callback runs only at post-submergence");
    };
    climate.SubmergeTile(f.p->index);
    check(coastManager.IsSubmerged(f.p->index) && f.plot.terrain == 15 && reported == std::vector{1, 4} &&
          f.queue.GetConstructionPlot(1) == 15 && f.queue.GetConstructionPlot(4) == 18,
          "live post-submergence report leaves construction sites intact");
    stop();
    rules.UnsubscribeFromSignals();
    f.game.GetSignals().plot_submerged_state_changed.Emit(f.p->location, true);
    check(reported.size() == 2 && calls == f.gameplay.GetCallCount(), "unsubscribed and no gameplay draws");
}

void nearest() {
    Fixture f;
    const GameCore::Rules::Cities::Shared::Instance shared;
    const auto nearest = [&](int owner, int radius) {
        return shared.GetNearestPlayerCity(f.sites, owner, f.p->location, radius);
    };
    check(!nearest(-1, 2) && !nearest(1, 2) && !nearest(0, 0) && !nearest(0, -1) &&
          !nearest(0, INT32_MAX) && nearest(0, 1) == &f.city, "player validation and wrapping radius + 1");
    auto& cities = f.cities.players.at(0).cities;
    const WorkerCityID key{0, 65539};
    auto& first = cities.try_emplace(key.id, key, f.grants.State(0).religion).first->second;
    first.identity.location = {7, 6};
    check(nearest(0, 1) == &first, "equal distances retain first recycled slot");
    GameCore::Barbarian::Instance tribe;
    tribe.camp = f.p->location;
    const auto remembered = [&](int owner, int limit) {
        return tribe.GetNearestPlayerCity(limit, GameCore::PlayerTypes(owner), f.sites);
    };
    check(remembered(0, 1) == &first, "no tribal memory uses the nearest city in roster order");
    tribe.scouted = {{0, UINT32_MAX}, {0, 42}};
    tribe.raided = {{0, key.id}};
    check(remembered(-1, 1) == &f.city && !remembered(1, 1) && !remembered(0, 0),
          "scouted city wins a tie after owner, stale ID and radius checks");
    std::swap(tribe.scouted, tribe.raided);
    first.identity.location = {9, 6};
    check(remembered(0, 4) == &f.city, "a closer raided city supersedes a scouted city");
    tribe.raided.clear();
    check(remembered(0, 3) == &first && remembered(0, 2) == &f.city,
          "remembered target takes precedence within the inclusive radius");
    check(nearest(0, 4) == &f.city, "strict improvement replaces earlier city");
    cities.clear();
    check(!nearest(0, 3), "empty player city list");
}

void directions() {
    for (int d = 0; d < 3; ++d) {
        Fixture f;
        f.axis(d);
        check(f.direction() == d, "land then shallow water");
        check(f.world.CanHaveWonder(f.p, 0, 0, {}, &f.city), "wonder uses bound district sites");
        f.other(d).owner = 1;
        check(f.direction() == -1, "foreign land endpoint");
        f.other(d).terrain = 1;
        check(f.direction() == -1, "two water endpoints");
        f.land(d + 3);
        f.yields.plots.at(f.beyond(d + 3)->index).terrain = 1;
        check(f.direction() == d, "foreign shallow water then land");
        f.other(d).terrain = 2;
        check(f.direction() == -1, "deep water does not qualify");
    }
    Fixture f;
    f.axis(0);
    f.axis(1);
    check(f.direction() == 0, "first valid axis wins");
    f.other(0).owner = -1;
    check(f.direction() == 1, "skip rejected axis");
}

void precreation() {
    Fixture f;
    f.types[1].cost = 20;
    f.queue.zoning_plots.assign(2, -1);
    f.queue.districts_q8.assign(2, 0);
    f.queue.district_multipliers_q8.assign(2, 256);
    Wonders::Construction construction{f.world, f.city};
    BuildingProduction production{{}};
    production.wonders = &construction;
    f.queue.effects.buildings = &production;
    for (int d : {2, 5}) {
        f.land(d);
        f.yields.plots.at(f.beyond(d)->index).terrain = 1;
    }
    check(f.direction() == 2 && construction.OnPreCreateWonder(0, *f.p), "create both canal ends");
    check(f.districts.districts.size() == 2 &&
          f.districts.districts[0]->plot == f.neighbor(2)->index &&
          f.districts.districts[1]->plot == f.neighbor(5)->index, "create chosen end before opposite end");
    check(f.direction() == -1 && !f.gameplay.GetCallCount(), "new canal blocks repeated site without RNG");
}

void rejection() {
    Fixture f;
    f.axis(0);
    f.plot.owner = -1;
    check(f.direction() == -1, "unclaimed site");
    f.plot.owner = 0;
    f.types[1].canal = false;
    check(f.direction() == -1, "no canal definition");
    f.types[1].canal = true;
    f.plot.terrain = 1;
    check(f.direction() == -1, "water site");
    f.plot.terrain = 0;
    f.sites.hill_terrains.insert(0);
    check(f.direction() == -1, "hill site");
    f.sites.hill_terrains.clear();
    PlotYield::DistrictState canal{1, false};
    f.land(2);
    f.other(2).district = &canal;
    check(f.direction() == 0, "district type without city instance");
    DistrictWork work{canal, f.neighbor(2)->index};
    f.districts.districts.push_back(&work);
    check(f.direction() == -1, "adjacent unfinished canal in city roster");
    f.other(2).city_id = 99;
    check(f.direction() == 0, "missing owning city");
    f.other(2).city_id = 42;
    canal.type = 2;
    check(f.direction() == 0, "adjacent non-canal district");
}

void flanks() {
    for (int side : {1, 4}) {
        Fixture f;
        f.axis(2);
        const int a = (2 + side) % 6;
        const int b = (a + 1) % 6;
        f.other(a).terrain = 1;
        check(f.direction() == 2, "one shallow flank");
        f.other(b).district = &f.center;
        check(f.direction() == -1, "city and shallow water block the flank");
        f.other(b).district = nullptr;
        f.other(b).terrain = 1;
        check(f.direction() == -1, "two shallow flank plots");
    }
}

void outlets() {
    for (int d = 0; d < 6; ++d) {
        for (int turn : {-1, 0, 1}) {
            Fixture f;
            f.land(d);
            const int opposite = (d + 3) % 6;
            f.land(opposite);
            f.other(opposite).district = &f.center;
            const auto index = f.beyond(d, turn)->index;
            f.yields.plots.at(index).district = &f.center;
            check(f.direction() == -1, "inland cities cannot supply an outlet");
            f.cities.plots.at(index).valid_domains = 2;
            check(f.direction() == -1, "wrong domain mask");
            f.cities.plots.at(index).valid_domains = 3;
            check(f.direction() == d % 3, "outer navigable city");
            f.cities.plots.at(index).valid_domains = 0;
            f.cities.plots.at(f.neighbor(opposite)->index).valid_domains = 1;
            check(f.direction() == d % 3, "navigable city endpoint");
            f.other(opposite).owner = 1;
            check(f.direction() == -1, "foreign city endpoint");
        }
    }
    Fixture f;
    f.land(0);
    f.land(3);
    f.yields.plots.at(f.beyond(0)->index).terrain = 1;
    f.yields.plots.at(f.beyond(3)->index).terrain = 1;
    check(f.direction() == 0, "two district connections with outer water");
    f.other(3).district = &f.center;
    f.other(0).district = &f.center;
    check(f.direction() == -1, "two city endpoints");
}
} // namespace

int main() try {
    lifecycle();
    submergence();
    nearest();
    directions();
    precreation();
    rejection();
    flanks();
    outlets();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
