#include "c6/history_cities.hpp"

#include "c6/capabilities.hpp"
#include "c6/city_transfer.hpp"
#include "c6/contact.hpp"
#include "c6/eras.hpp"
#include "c6/player_events.hpp"
#include "c6/random_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/visibility.hpp"
#include "c6/volcano.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::history;
namespace init = c6::initialization;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : test::ConstructionFixture {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    capabilities::Manager caps;
    TrainingDistricts districts{map, {}};
    teleport_operations::World lookup{world, districts};
    diplomacy::DiplomaticRelations relations{5};
    diplomacy::PlayerDiplomacy players[5];
    requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    Manager history{ages, lookup, queries};
    const std::vector<Moment>& list = history.GetMomentList();
    init::GameSignals& signals = game.GetSignals();
    plot_yield::DistrictState center{0, true};

    Fixture() {
        config.eras = {{1001, 0}};
        config.start_era = 1001;
        game.allocation = {2, 1, 0, 3, 4};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            game.players[id].ever_alive = true;
            config.slots[id].level = id == 4 ? init::free_cities : id == 3 ? contact::minor : init::major;
            processor.players[id].valid = processor.players[id].alive = true;
            players[id].player = id;
            relations.players[id] = &players[id];
        }
        game.InitializeLists();
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(1717);
        map_rng.Initialize(9191);
        city.name = "North";
        bind(city);
    }
    void bind(found_city::Record& record) {
        record.districts.Initialize(record, cities);
        auto& tile = yields.plots.at(map.GetPlotIndex(record.GetLocation()));
        tile.owner = record.GetOwner();
        tile.city_id = record.GetID();
        tile.district = &center;
    }
    found_city::Record& add(Id owner, Hash id, PlotCoord location) {
        auto& record = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            grants.State(owner).religion).first->second;
        record.identity.location = location;
        record.identity.original_owner = owner;
        bind(record);
        return record;
    }
    void verify_rng() const {
        check(gameplay.calls == 0 && gameplay.seed == 1717 && map_rng.calls == 0 &&
              map_rng.seed == 9191, "city history consumed randomness");
    }
    void define(std::initializer_list<Hash> types) {
        for (auto type : types) history.definitions[type].era_score = 1;
    }
};

void population() {
    Fixture f;
    CityPopulationChangedMomentDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.city_population_changed.Empty(), "detached population");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.city_population_changed.Empty(), "population subscribed");
    auto& other = f.add(1, 11, {2, 3});
    other.name = "East";
    dispatch.OnSignal(nullptr, 2);
    f.city.city.population = 11;
    f.define({0xe9831509});
    dispatch.OnSignal(&f.city, 1);
    dispatch.OnSignal(&f.city, -4);
    dispatch.OnSignal(&f.city, 0);
    check(f.list.empty(), "no upward crossing");
    struct Row { Id size; Hash first, later; };
    constexpr Row rows[] = {
        {25, 0x8f851c6d, 0xe508e5a9}, {20, 0x39c745d4, 0x25f1ce6c},
        {15, 0x69376be4, 0x02c108a0}, {10, 0xe9831509, 0x5f7c39de}
    };
    for (auto [size, first, later] : rows) {
        f.define({first, later});
        const auto before = f.list.size();
        f.city.city.population = size;
        dispatch.OnSignal(&f.city, 1);
        dispatch.OnSignal(&f.city, size - 1);
        check(f.list.size() == before + 1 && f.list.back().type == first &&
              f.list.back().actor == 0 && f.list.back().location == init::invalid &&
              f.list.back().city_name == "North", "highest crossing only and no duplicate world first");
        other.city.population = 8;
        other.city.ChangePopulation(size - 7);
        dispatch.OnSignal(&other, 2);
        check(f.list.size() == before + 2 && f.list.back().type == later &&
              f.list.back().actor == 1 && f.list.back().city_name == "East",
              "live population change and one later award per player");
    }
    f.history.UnsubscribeFromSignals();
    check(f.signals.city_population_changed.Empty() && f.scores.GetPlayerCurrentScore(0) == 4 &&
          f.scores.GetPlayerCurrentScore(1) == 4, "population unsubscribe and scores");
    f.verify_rng();
}

void transferred() {
    using namespace city_transfer;
    Fixture f;
    f.define({0x7b80ed95, 0x3f73a78b, 0x0d747809});
    CityTransferredMomentDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.city_transferred.Empty(), "detached transfer");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.city_transferred.Empty(), "transfer subscribed");
    f.city.original_capital = true;
    f.city.identity.original_owner = 0;
    dispatch.OnSignal(nullptr, 1, city_transfer::combat);
    dispatch.OnSignal(&f.city, -1, city_transfer::combat);
    dispatch.OnSignal(&f.city, 4, cultural);
    check(f.list.empty(), "missing recipient, null city or Free Cities recipient");
    dispatch.OnSignal(&f.city, 1, city_transfer::combat);
    check(f.list.size() == 1 && f.list[0].type == 0x0d747809 && f.list[0].actor == 1 &&
          f.list[0].GetExtraData(other_player) == 0 && f.list[0].city_name == "North",
          "last city takes priority over original capital");
    auto& second = f.add(0, 43, {6, 3});
    dispatch.OnSignal(&second, 1, city_transfer::combat);
    f.signals.city_transferred.Emit(&f.city, 2, cultural);
    check(f.list.size() == 2 && f.list[1].type == 0x3f73a78b && f.list[1].actor == 2 &&
          f.list[1].GetExtraData(other_player) == 0, "cultural transfer still checks original capital");
    f.city.identity.original_owner = 1;
    dispatch.OnSignal(&f.city, 1, cultural);
    dispatch.OnSignal(&f.city, 2, city_transfer::combat);
    check(f.list.size() == 2, "foreign capital and cultural reclamation defer the award");
    f.cities.players[0].cities.erase(43);
    dispatch.OnSignal(&f.city, 1, liberation);
    dispatch.OnSignal(&f.city, 1, liberation);
    check(f.list.size() == 5 && f.list[2].type == 0x7b80ed95 && f.list[2].extra.empty() &&
          f.list[3].type == 0x0d747809 && f.list[4].type == 0x0d747809,
          "reclamation once per actor and plot precedes last city");
    auto& free = f.add(4, 5, {9, 7});
    free.identity.original_owner = 1;
    dispatch.OnSignal(&free, 1, city_transfer::combat);
    check(f.list.size() == 6 && f.list[5].type == 0x7b80ed95 &&
          f.list[5].location == free.GetLocation(), "Free Cities source only permits reclamation");
    f.history.UnsubscribeFromSignals();
    check(f.signals.city_transferred.Empty(), "transfer unsubscribe");
    f.verify_rng();
}

void kept() {
    Fixture f;
    f.define({0x7b80ed95, 0x6c173686});
    DisloyalCityKeptMomentDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.disloyal_city_kept.Empty(), "detached Keep");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.disloyal_city_kept.Empty(), "Keep subscribed");
    dispatch.OnSignal(0, nullptr);
    dispatch.OnSignal(4, &f.city);
    check(f.list.empty(), "null city or Free Cities actor");
    f.city.identity.original_owner = 1;
    dispatch.OnSignal(0, &f.city);
    check(f.list.size() == 1 && f.list[0].type == 0x6c173686 && f.list[0].actor == 0,
          "Keep with a different founder");
    f.city.identity.original_owner = 0;
    dispatch.OnSignal(0, &f.city);
    check(f.list.size() == 3 && f.list[1].type == 0x7b80ed95 &&
          f.list[2].type == 0x6c173686 && f.list[2].location == f.city.GetLocation(),
          "reclamation precedes Keep");
    city_transfer::World transfer{f.cities};
    transfer.RefreshViews();
    city_transfer::SetLastTransferType(f.city, city_transfer::cultural);
    city_transfer::Destroy{transfer}.Start(f.city, {0, 2});
    check(f.list.size() == 4 && f.list[3].type == 0x6c173686 && f.list[3].city_name == "North",
          "Keep command for a previously reclaimed plot");
    auto& free = f.add(4, 7, {1, 3});
    free.identity.original_owner = 0;
    CityTransferredMomentDispatcher{{f.history}}.OnSignal(&free, 0, city_transfer::combat);
    dispatch.OnSignal(0, &free);
    check(f.list.size() == 6 && f.list[4].type == 0x7b80ed95 && f.list[5].type == 0x6c173686,
          "both dispatchers share reclamation history");
    f.history.UnsubscribeFromSignals();
    check(f.signals.disloyal_city_kept.Empty(), "Keep unsubscribe");
    f.verify_rng();
}

struct MapFixture : Fixture {
    visibility::Manager sight{game};
    harvest::World harvest{builder, sight};
    terrain::Builder terrain{harvest, world};
    ResourceClimate resources{};
    climate::Manager climate{resources, &yields};
    random_events::Manager events{climate};
    world::RandomEvents disasters;
    map_turn::RiverManager rivers{yields};
    map_turn::VolcanoManager volcanoes{terrain, disasters, events, rivers};
    CityBuiltMomentDispatcher dispatch{{history}};

    MapFixture() {
        game.visibility = &sight;
        sight.Initialize(16, 12, true, false);
        volcanoes.Initialize(&map);
        history.volcanoes = &volcanoes;
        history.rivers = &rivers;
    }
    void reveal(const Map::Plot* point) {
        sight.EditVisibility(0).SetGroupRevealed(visibility::own, point->index, true);
    }
};

void neighbors() {
    MapFixture f;
    auto& d = f.dispatch;
    Id wonder = -1, river = -1, volcano = -1;
    d.VisitWonder(nullptr, wonder);
    d.VisitWonder(f.p, wonder);
    d.VisitRiver(nullptr, river);
    d.VisitRiver(f.p, river);
    d.VisitVolcano(nullptr, volcano);
    d.VisitVolcano(f.p, volcano);
    check(wonder == -1 && river == -1 && volcano == -1, "no special plots");
    f.plot.feature = 1;
    d.VisitWonder(f.p, wonder);
    check(wonder == 1, "natural wonder feature");
    f.defs.features[2].natural_wonder = true;
    f.other(0).feature = 2;
    d.VisitWonder(f.neighbor(0), wonder);
    check(wonder == 2, "last natural wonder");
    plot_yield::River first{7, {f.p->index}}, second{8, {f.neighbor(0)->index}};
    f.rivers.rivers = {&first, &second};
    d.VisitRiver(f.p, river);
    check(river == 7, "first floodplain");
    d.VisitRiver(f.neighbor(0), river);
    check(river == 8, "last floodplain");
    f.disasters.volcanoes.normal.push_back({22, f.p->index});
    f.terrain.volcano_by_plot[f.p->index] = {false, 0};
    d.VisitVolcano(f.p, volcano);
    check(volcano == 22, "named volcano");
    f.disasters.volcanoes.wonders.push_back({2, {f.neighbor(0)->index}});
    f.terrain.volcano_by_plot[f.neighbor(0)->index] = {true, 0};
    d.VisitVolcano(f.neighbor(0), volcano);
    check(volcano == -1, "later natural wonder volcano overwrites the named volcano");
    auto& a = f.add(1, 11, {6, 8});
    auto& b = f.add(2, 12, {6, 9});
    auto& free = f.add(4, 13, {6, 10});
    const auto* one = a.GetPlot(f.map);
    const auto* two = b.GetPlot(f.map);
    f.reveal(free.GetPlot(f.map));
    f.relations.SetHasMet(4, 0, 5);
    NotificationTarget nearby;
    d.VisitCity(nullptr, 0, nearby);
    d.VisitCity(f.p, 0, nearby);
    d.VisitCity(f.city.GetPlot(f.map), 0, nearby);
    d.VisitCity(free.GetPlot(f.map), 0, nearby);
    f.reveal(one);
    d.VisitCity(one, 0, nearby);
    f.relations.SetHasMet(2, 0, 5);
    d.VisitCity(two, 0, nearby);
    check(nearby.IsInvalid(), "own, Free Cities, unmet and unrevealed cities excluded");
    f.relations.SetHasMet(1, 0, 5);
    f.reveal(two);
    d.VisitCity(one, 0, nearby);
    d.VisitCity(two, 0, nearby);
    check(nearby == a.GetComponentID(), "first revealed city of a known major");
    f.verify_rng();
}

void built() {
    MapFixture f;
    auto& d = f.dispatch;
    f.game.game_attached = false;
    check(d.Initialize() && f.signals.city_built.Empty(), "detached construction");
    f.game.game_attached = true;
    check(d.Initialize() && !f.signals.city_built.Empty(), "construction subscribed");
    f.define({0x23dc6db5, 0x4ff93421, 0xf01373a2, 0xc76a2ec5, 0x9598d6ba, 0x93f514e1,
              0xf24cd299, 0xb28f2afd, 0x5f16461e});
    const auto* home = f.city.GetPlot(f.map);
    auto& center = f.yields.plots[home->index];
    center.continent = 4;
    d.OnSignal(&f.city, false);
    check(f.list.empty(), "first city on a continent");
    f.add(0, 43, {1, 6});
    f.add(0, 44, {0, 8});
    auto& other = f.add(1, 73, {10, 6});
    other.name = "East";
    f.yields.players.slots[1] = {1, &f.viewer};
    f.add(2, 36, {13, 6});
    f.add(4, 38, {13, 3});
    f.add(4, 39, {14, 3});
    f.reveal(other.GetPlot(f.map));
    f.relations.SetHasMet(1, 0, 8);
    f.plot.feature = 1;
    plot_yield::River river{18, {f.map.GetPlotIndex({7, 6})}};
    f.rivers.rivers.push_back(&river);
    f.disasters.volcanoes.normal.push_back({22, f.p->index});
    f.terrain.volcano_by_plot[f.p->index] = {false, 0};
    center.terrain = 7;
    d.OnSignal(nullptr, false);
    d.OnSignal(&f.city, true);
    f.game.game_attached = false;
    d.OnSignal(&f.city, false);
    f.game.game_attached = true;
    f.game.map = nullptr;
    d.OnSignal(&f.city, false);
    check(f.list.empty(), "null, transfer, detached or no map and short of three-city lead");
    f.add(0, 45, {1, 9});
    d.OnSignal(&f.city, false);
    check(f.list.size() == 1 && f.list[0].type == 0x23dc6db5 &&
          f.list[0].GetExtraData(other_player) == 2,
          "city lead precedes map check, first tied major wins and Free Cities excluded");
    f.game.map = &f.map;
    f.signals.city_built.Emit(&f.city, false);
    check(f.list.size() == 7 &&
          f.list[1].type == 0x4ff93421 && f.list[1].GetExtraData(0x536178f1) == 1 &&
          f.list[2].type == 0xf01373a2 && f.list[2].GetExtraData(other_player) == 1 &&
          f.list[2].city_name == "North" && f.list[2].other_city_name == "East" &&
          f.list[3].type == 0xc76a2ec5 && f.list[3].GetExtraData(0x26009007) == 18 &&
          f.list[4].type == 0x9598d6ba && f.list[4].GetExtraData(0x049a17d1) == 22 &&
          f.list[5].type == 0x93f514e1 && f.list[5].GetExtraData(0xc345363f) == 4 &&
          f.list[6].type == 0xf24cd299, "ordered founding moments and exact radius boundaries");
    for (const auto& moment : f.list)
        check(moment.actor == 0 && moment.location == home->location && moment.city_name == "North",
              "all founding awards refer to the new city");
    f.yields.plots[f.map.GetPlotIndex({1, 6})].continent = 4;
    f.yields.players.slots[1].player = nullptr;
    center.terrain = 12;
    d.OnSignal(&f.city, false);
    check(f.list.size() == 9 && f.list[7].type == 0xf01373a2 && f.list[7].other_city_name.empty() &&
          f.list[8].type == 0xb28f2afd, "missing foreign record, duplicate awards and prior continent");
    f.sight.EditVisibility(0).SetGroupRevealed(visibility::own, other.GetPlot(f.map)->index, false);
    f.defs.features[2].natural_wonder = true;
    f.plot.feature = 2;
    center.terrain = 10;
    d.OnSignal(&f.city, false);
    check(f.list.size() == 11 && f.list[9].type == 0x4ff93421 &&
          f.list[9].GetExtraData(0x536178f1) == 2 && f.list[10].type == 0x5f16461e,
          "different wonder, unrevealed city and terrain");
    for (auto [terrain, type] : std::initializer_list<std::pair<Id, Hash>>{
            {6, 0xf24cd299}, {13, 0xb28f2afd}, {9, 0x5f16461e}}) {
        center.terrain = terrain;
        d.OnSignal(&f.city, false);
        check(f.list.back().type == type, "alternate terrain indices");
    }
    f.history.UnsubscribeFromSignals();
    check(f.signals.city_built.Empty() && f.scores.GetPlayerCurrentScore(0) == 14,
          "construction unsubscribe and scores");
    f.verify_rng();
}

void construction() {
    Fixture f;
    VariantKeys keys;
    f.define({0xe9831509, 0xf24cd299});
    f.history.Initialize(keys);
    f.cities.center_district = 0;
    f.cities.workers = [](found_city::Record& record) {
        WorkerInputs inputs{record.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    f.cities.eras[0].capital_population = 10;
    const PlotCoord site{11, 6};
    f.yields.plots[f.map.GetPlotIndex(site)].terrain = 6;
    auto* city = f.cities.Create(1, {1, false, false, init::none, 1, "Harbor"}, site, false);
    check(city && f.list.size() == 2 && f.list[0].type == 0xe9831509 &&
          f.list[0].city_name == "Harbor" && f.list[1].type == 0xf24cd299 && f.list[1].actor == 1,
          "founding sends population before the city built signal");
    f.define({0x7b80ed95, 0x6c173686, 0x0d747809});
    std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{4, f.yields, units};
    FreeCitiesManager free{&npc};
    city_transfer::World transfer{f.cities};
    transfer.free_cities = &free;
    transfer.RefreshViews();
    auto* rebel = transfer.Transfer(*city, 4, city_transfer::cultural);
    check(rebel && free.cities.size() == 1 && free.cities[0].alive && f.list.size() == 2,
          "transfer to Free Cities updates the roster without a major award");
    auto* returned = transfer.Transfer(*rebel, 1, city_transfer::cultural);
    check(returned && !free.cities[0].alive && f.list.size() == 2,
          "cultural return defers the reclamation until Keep");
    city_transfer::Destroy{transfer}.Start(*returned, {0, 2});
    check(f.list.size() == 4 && f.list[2].type == 0x7b80ed95 && f.list[3].type == 0x6c173686 &&
          f.list[2].actor == 1 && f.list[3].actor == 1 && f.list[3].location == site,
          "major keeps its original city after a round trip through Free Cities");
    f.history.Uninitialize();
    check(f.signals.city_built.Empty() && f.signals.city_transferred.Empty() &&
          f.signals.city_population_changed.Empty() && f.signals.disloyal_city_kept.Empty(),
          "manager clears city dispatchers");
    f.verify_rng();
}

} // namespace

int main() {
    try {
        population();
        transferred();
        kept();
        neighbors();
        built();
        construction();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::History::CityBuiltMomentDispatcher
// XP2 test 0x29ef810
void test_0x29ef810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ef810";
}
// XP2 test 0x29ed5d0
void test_0x29ed5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityPopulationChangedMomentDispatcher
// XP2 test 0x29f01e0
void test_0x29f01e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f01e0";
}
// XP2 test 0x29ed610
void test_0x29ed610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityTransferredMomentDispatcher
// XP2 test 0x29f07b0
void test_0x29f07b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f07b0";
}
// XP2 test 0x29ed650
void test_0x29ed650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::DisloyalCityKeptMomentDispatcher
// XP2 test 0x29f1510
void test_0x29f1510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f1510";
}
// XP2 test 0x29ed6f0
void test_0x29ed6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed6f0";
}
#endif // XP2 scaffold
