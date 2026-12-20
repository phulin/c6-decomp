#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "PlotRows.hpp"
#include "GameCore/Unit/Commands/UnitRules.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "TourismEffectFixture.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/NationalParks/Candidates.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/RockBand.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using Simulation::Test::CultureRows::Location;

using namespace Simulation;
using namespace Simulation::CultureOperations;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

constexpr Hash actor_id = 0x10001, city_id = 0x10000, band_type = 0x10101, hall = 0x20202;
constexpr PlotCoord location{4, 4}, base{4, 2};
constexpr std::array<Id, 4> diamond{24, 33, 34, 44};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    GameCore::Map::IInstance map{10, 9, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Game::NationalParks parks{build};
    GameCore::Map::Player::Visibility::Manager sight{game};
    std::vector<Simulation::Civics::Major> majors;
    std::optional<Simulation::Civics::TourismWorld> roster;
    CultureOperations::Tourism tourism{parks, lifetime, [&](Id owner) -> const Simulation::Civics::TourismWorld& {
        check(owner == 0, "tourism belongs to performer");
        return *roster;
    }};
    GameCore::Unit::Operations::DesignatePark park{parks};
    GameCore::Unit::Operations::XP2::TourismBomb concert{tourism};
    ops::Context context{0, actor_id, 0, -1, 5, -1, -1, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::vector<Simulation::Movement::Event> moves;
    UnitOperations::Definitions rows{{{0x852ce4df}, {0x3d7d2377}}};
    Registry registry{rows};

    Fixture() {
        game.grants = &grants;
        processor.turn = 17;
        grants.types.resize(1);
        auto& type = grants.types[0];
        type.hash = band_type;
        type.base_moves = 2;
        type.park_charges = 1;
        type.formation_class = 0xc2510aa7;
        grants.plot = [&](const GameCore::Unit::Instance&, const Plot& p) {
            return init::PlacementPlot{0, 0, yields.plots.at(p.index).owner};
        };
        for (Id id = 0; id < 3; ++id) {
            config.slots[id] = {3, 1, 2, init::major};
            processor.players[id].valid = true;
            majors.push_back({id, id, grants.State(id).culture});
            majors.back().met.set();
            majors.back().culture.lifetime_culture_q8 = 2000 * 256;
            majors.back().culture.staycationers = 20;
        }
        game.visibility = &sight;
        game.allocation = game.lists.ever_alive = {0, 1, 2};
        sight.Initialize(10, 9, true, false);
        sight.effects.team_visibility = [](const TurnUnit&) { return false; };
        roster.emplace(Simulation::Civics::TourismWorld{majors.front(), majors, 3});
        auto& state = grants.State(0);
        state.units.emplace(actor_id, GameCore::Unit::Instance{0, 0, actor_id});
        state.movement.units.try_emplace(actor_id);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = location;
        unit().citizen_name = 0;
        grants.occupants.AddUnit({PlayerTypes(0), actor_id, ComponentID::UNIT}, location, 0, map);
        grants.layer_zero_counts[44] = 1;
        cities.plots.resize(map.GetPlotCount());
        defs.features = PlotRows::features({{0x5001, true}, {0x5002, true}});
        defs.districts = {{py::city_center}, {0x5003}};
        defs.buildings = {{hall}, {0x5004}};
        for (Id id = 0; id < 3; ++id) add_city(id, city_id, {2 + id, 3});
        for (Id index : diamond) tile(index, 0);
        tourism.units[band_type] = {true, 101};
        tourism.buildings[hall] = 50;
        tourism.wonder_value = 100;
        tourism.max_promotions = 3;
        tourism.max_level = 4;
        tourism.results = {{14, 25, 10}, {10}, {3, -50, 0, true}};
        band().tourism.improvements[3] = 10;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        registry.RegisterAvailable({.culture = &tourism});
        registry.Bind(context);
        gameplay.Initialize(1);
        moves.clear();
    }

    GameCore::City::Instance& add_city(Id player, Hash id, PlotCoord center) {
        auto& records = cities.players[player].cities;
        auto& record = records.try_emplace(id, WorkerCityID{player, id}, grants.State(player).religion).first->second;
        record.identity.location = record.view.location = center;
        record.city.ChangePopulation(1);
        record.faith.Initialize(record.view);
        record.buildings.entries.resize(2);
        yields.cities.push_back({record.key, map.GetPlotIndex(center), &record.buildings});
        return record;
    }

    GameCore::City::Instance& city(Id player) { return cities.players.at(player).cities.at(city_id); }
    GameCore::Unit::Instance& unit() { return grants.players.at(0).units.at(actor_id); }
    GameCore::Unit::RockBand& band() { return unit().EditRockBand(); }
    GameCore::Unit::Operations::Manager manager() {
        return {grants.players.at(0).movement.units.at(actor_id), unit().operations, &cache, context, *this};
    }
    py::Plot& tile(Id index, Id owner) {
        auto& plot = yields.plots.at(index);
        plot.owner = owner;
        plot.city_id = city_id;
        plot.appeal = 2;
        return plot;
    }
    py::Plot& venue() {
        auto& plot = tile(44, 1);
        plot.improvement = 3;
        return plot;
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
    void Send(Simulation::Movement::Event event) override { moves.push_back(event); }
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
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void registration() {
    GameCore::Unit::RockBand original, copy;
    original.parent = GameCore::Player::ComponentID{GameCore::PlayerTypes(2), 17, GameCore::Player::ComponentID::UNIT};
    original.sales = 145;
    original.max_level = true;
    original.levels.districts[4] = -2;
    original.tourism.improvements[9] = 3;
    original.yields[2] = 41;
    original.concerts = {5, 7};
    copy.yields[3] = 8;
    check(&(copy = original) == &copy && copy.yields == original.yields &&
          copy.concerts.data() != original.concerts.data(), "copy replaces old yields and owns concert storage");
    copy.concerts[1] = 11;
    copy.levels.districts[4] = 6;
    auto* storage = copy.concerts.data();
    GameCore::Unit::RockBand moved;
    check(&(moved = std::move(copy)) == &moved && moved.parent == original.parent &&
          moved.concerts.data() == storage && moved.sales == 145 && moved.max_level &&
          moved.tourism.improvements.at(9) == 3 && moved.yields.at(2) == 41 &&
          moved.levels.districts.at(4) == 6 && original.levels.districts.at(4) == -2 &&
          original.concerts[1] == 7, "move transfers the independent band state");
    moved = GameCore::Unit::RockBand{};
    check(moved.concerts.empty() && moved.yields.empty() && !moved.max_level &&
          moved.levels.districts.empty() && !moved.parent.IsValid(), "archive reset drops old band state");

    Fixture f;
    const auto park = GameCore::Unit::Operations::DesignatePark::Create(f.parks);
    const auto concert = GameCore::Unit::Operations::XP2::TourismBomb::Create(f.tourism);
    check(park->GetHash() == GameCore::Unit::Operations::DesignatePark::GetOperationHash() && park->GetHash() == 0x3d7d2377 &&
          concert->GetHash() == GameCore::Unit::Operations::XP2::TourismBomb::GetOperationHash() && concert->GetHash() == 0x852ce4df,
          "operation constructors and hashes");
    check(dynamic_cast<GameCore::SharedParameters::SingleLocation*>(park->MakeParameters().get()) &&
          dynamic_cast<GameCore::SharedParameters::SingleLocation*>(concert->MakeParameters().get()), "location parameters");
    Registry separate{f.rows};
    check(GameCore::Unit::Operations::DesignatePark::MakeRequest(separate, 1, 1).runtime_id == -1 &&
          !GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(separate, base).parameters, "missing handlers");
    check(GameCore::Unit::Operations::DesignatePark::Register(separate, f.parks) && GameCore::Unit::Operations::XP2::TourismBomb::Register(separate, f.tourism),
          "direct registration");
    check(GameCore::Unit::Operations::DesignatePark::GetOperationType(separate) == 1 && GameCore::Unit::Operations::XP2::TourismBomb::GetOperationType(separate) == 0,
          "operation IDs use definition order");
    const auto request = GameCore::Unit::Operations::DesignatePark::MakeRequest(f.registry, 3, 7);
    const auto bomb = GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(f.registry, location);
    check(request.runtime_id == 1 && request.parameters->target == PlotCoord{3, 7}
          && bomb.runtime_id == 0 && bomb.parameters->target == location, "requests");
    auto manager = f.manager();
    check(manager.CanStart(request) && !manager.CanStart(bomb), "registry binds both handlers");
    f.venue();
    check(manager.CanStart(bomb) && !manager.CanStart(request), "registry uses live owner");
    manager.operations.queue.emplace_back(bomb);
    check(manager.Activate() == ops::Result::started && manager.operations.queue.empty()
          && f.band().concerts == std::vector{44}, "queued performance removes the operation");
}

void candidate_storage() {
    using C = ParkCandidates;
    for (auto move : {C::MoveBackward, C::MoveBackwardGeneric, C::MoveBackwardChooser, C::MoveBackwardImpl}) {
        PotentialPark a[]{{1,10},{2,20},{3,30},{4,40}};
        move(a, a, a + 2);
        check(a[1].base == 2, "empty move");
        move(a, a + 3, a + 4);
        check(a[0].base == 1 && a[1].appeal == 10 && a[2].base == 2 && a[3].appeal == 30,
              "overlapping records copied backward");
    }
    for (auto move : {C::UninitializedMove, C::UninitializedMoveStart, C::UninitializedMoveImpl}) {
        PotentialPark a[]{{1,10},{2,20},{3,30}}, b[3]{};
        check(move(a, a, b) == b && move(a, a + 2, b) == b + 2 && b[0].appeal == 10 &&
              b[1].base == 2 && b[2].base == 0 && a[0].base == 1, "forward copy and one-past result");
    }
    check(C::GetNewCapacity(0) == 1 && C::GetNewCapacity(4) == 8 &&
          C::GetNewCapacity(0x80000000u) == 0, "unsigned growth");
    C values;
    values.PushBack({1,10});
    values.PushBack({2,20});
    values.DoInsertValue(0, values.Values()[1]);
    check(values.Values().size() == 3 && values.Values()[1].base == 1, "expand with aliased value");
    values.DoInsertValue(1, values.Values()[2]);
    check(values.Values()[1].base == 2 && values.Values()[2].base == 1 &&
          values.Values()[3].appeal == 20, "spare capacity insertion with alias");
    values.PushBack({5,50});
    values.PushBack({6,60});
    check(values.Values().size() == 6 && values.Values()[5].appeal == 60, "append with spare capacity");
}

void park_tiles() {
    Fixture f;
    auto& parks = f.parks;
    auto& tile = f.yields.plots[24];
    const auto* p = f.map.GetPlot(base);
    check(!parks.IsValidParkTile(nullptr, 0) && !parks.IsValidParkTile(p, 1) &&
          parks.IsValidParkTile(p, 0), "park ownership");
    tile.appeal = 1;
    check(!parks.IsValidParkTile(p, 0), "appeal below threshold");
    f.build.tiles[24].mountain = true;
    check(parks.IsValidParkTile(p, 0), "mountain bypasses threshold");
    f.build.tiles[24].mountain = false;
    tile.feature = 0;
    check(parks.IsValidParkTile(p, 0), "natural wonder bypasses threshold");
    tile.improvement = 1;
    check(!parks.IsValidParkTile(p, 0), "improvement blocks wonder");
    tile.improvement = -1;
    py::DistrictState district{1};
    tile.district = &district;
    check(!parks.IsValidParkTile(p, 0), "incomplete district blocks");
    tile.district = nullptr;
    for (Id index : diamond) f.yields.plots[index].impassable = true;
    check(!parks.HasPassableTile(-1) && !parks.HasPassableTile(84) && !parks.HasPassableTile(24)
          && parks.GetPossibleParks(0).empty(), "missing corner and fully impassable");
    f.yields.plots[44].impassable = false;
    check(parks.HasPassableTile(24), "one passable corner");
    tile.city_id++;
    check(parks.GetPossibleParks(0).empty(), "all four city IDs must match");
    tile.city_id--;
    check(parks.GetPossibleParks(0) == std::vector{24}
          && parks.GetPossibleParkTiles(0) == std::vector<Id>(diamond.begin(), diamond.end()),
          "base and ordered corners");
    for (Id index : diamond)
        check(parks.GetAssociatedBaseTile(*f.map.GetPlot(index), 0) == p, "resolve any corner");
    check(!parks.GetAssociatedBaseTile(*f.map.GetPlot(25), 0), "outside diamond");
    tile.appeal = 2;
    for (Id index : {25, 35, 45}) f.tile(index, 0);
    check(parks.GetPossibleParks(0) == std::vector{24}, "equal appeal preserves small input order");
    f.yields.plots[25].appeal = 10;
    check(parks.GetPossibleParks(0) == std::vector{25}, "higher appeal excludes adjacent base");
    for (Id index : {25, 35, 45}) f.tile(index, -1);
    for (Id index : {53, 54, 64}) f.tile(index, 0);
    f.yields.plots[64].appeal = 9;
    check(parks.GetPossibleParks(0) == std::vector{44}, "exclude vertical overlap at distance two");
    for (Id i : {20, 29, 30, 31, 38, 39, 40, 49}) f.tile(i, 0);
    f.yields.plots[20].appeal = 12;
    check(parks.GetPossibleParks(0) == std::vector{20, 44} && parks.GetPossibleParks(1).empty() &&
          !f.gameplay.calls && !f.map_rng.calls, "wrap overlap, multiple accepted parks and no draws");
}

void park_effects() {
    Fixture f;
    auto& parks = f.parks;
    parks.DesignatePark(0, {2, 8});
    check(parks.parks.empty(), "missing top tile");
    f.yields.plots[24].feature = 0;
    f.yields.plots[44].feature = 1;
    parks.park_name = [](Id feature, const GameCore::City::Instance* city) {
        check(feature == 1 && !city, "last natural wonder supplies the name");
        return "Wonder";
    };
    bool signal = false;
    parks.constructed = [&](Id owner, PlotCoord coord) {
        signal = owner == 0 && coord == base && parks.IsNationalPark(location);
    };
    parks.DesignatePark(0, base);
    const auto* park = parks.FindPark(location);
    check(signal && park && std::ranges::equal(park->plots, diamond) && park->turn == 17 && park->founder == GameCore::PlayerTypes{0}
          && park->GetName() == "Wonder", "park inserted before construction signal");
    check(!parks.FindPark(init::invalid) && !parks.FindPark({1, 1}) && !parks.FindPark({0, -1}),
          "park lookup misses");
    for (Id i : diamond)
        check(f.build.tiles[i].national_park && !parks.IsValidParkTile(f.map.GetPlot(i), 0),
              "existing park blocks reuse and construction");
    check(parks.GetTourismFromPark(*park) == 8 && parks.GetParkTourismForCity(f.city(1)) == 0,
          "tourism belongs to owning city");
    parks.ChangeTourismNationalParksModifier(0, 50);
    auto& culture = f.grants.State(0).culture;
    check(culture.national_park_tourism_modifier_q8 == 50 * 256 && parks.GetTourismFromParkAt(24) == 12,
          "plot query preserves fractional park factor on live culture");
    f.city(0).EditCulture().park_percent = 20;
    check(parks.GetTourismFromParkAt(24) == 13, "city truncation before Q8 player factor");
    f.city(0).EditCulture().park_percent = 0;
    f.yields.plots[24].owner = 1;
    check(parks.GetTourismFromParkAt(24) == 8, "park diamond uses current owner instead of founder");
    f.yields.plots[24].owner = 0;
    check(parks.GetTourismNationalParksModifier(0) == 384 && parks.GetTourismFromPark(*park) == 8,
          "truncate factor before multiplying");
    parks.ChangeTourismNationalParksModifier(0, 50);
    f.yields.plots[44].appeal = 3;
    check(parks.GetParkTourismForCity(f.city(0)) == 18, "live appeal and founder multiplier");
    auto& nearest = f.add_city(0, 0x30002, {5, 2});
    auto& far = f.add_city(0, 0x20001, {1, 2});
    far.growth.amenities.national_parks = 7;
    parks.nearby_cities = 1;
    parks.ApplyNationalParkAmenityToNearbyCities(0, *f.map.GetPlot(base), f.city(0));
    check(nearest.growth.amenities.national_parks == 1 && far.growth.amenities.national_parks == 7,
          "closest other city");
    parks.ComputeParkAmenitiesForPlayer(0);
    check(f.city(0).growth.amenities.national_parks == 2 && nearest.growth.amenities.national_parks == 1
          && !far.growth.amenities.national_parks, "clear stale park amenities first");
    f.yields.plots[24].owner = 1;
    parks.ComputeParkAmenitiesForPlayer(0);
    parks.RecordTourismFromParks(0);
    parks.RecordTourismFromParks(1);
    check(f.city(0).growth.amenities.national_parks == 0 && f.majors[0].culture.locations.empty()
          && f.majors[1].culture.locations == eastl::vector<GameCore::Player::TourismLocation>{Location(24, 18)},
          "current owner receives tourism using original founder modifier");
    parks.ChangeTourismNationalParksModifier(0, -200);
    check(parks.GetTourismNationalParksModifier(0) == 256, "ignore nonpositive percent");
}

void park_reports() {
    Fixture f;
    auto& parks = f.parks;
    GameCore::Game::ParkData source;
    source.founder = GameCore::PlayerTypes{3};
    source.turn = 8;
    source.plots = {4, 7, 8, 9};
    source.name = "National Park";
    GameCore::Game::ParkData copied(source);
    copied.plots[0] = 1;
    GameCore::Game::ParkData moved(std::move(copied));
    check(moved.founder == GameCore::PlayerTypes{3} && moved.turn == 8 && moved.name == source.name &&
          moved.plots.front() == 1 && source.plots.front() == 4, "park copy and move");
    GameCore::Game::ParkData empty;
    check(empty.founder == GameCore::PlayerTypes{-1} && empty.turn == -1 && empty.plots.empty() && !empty.name.GetLength() &&
          empty.GetID() == ComponentID{PlayerTypes(-1), 0, ComponentID::GAME_NATIONALPARKS}, "empty park identity");
    f.game.local_observer = 1;
    f.processor.local_player = 0;
    auto& view = f.sight.EditVisibility(1);
    view.SetGroupRevealed(Visibility::own, 33, true);
    view.SetGroupVisibilityCount(Visibility::combined, 44, 1);
    std::vector<ParkReport> reports;
    bool constructed = false;
    parks.report = [&](ParkReport event) {
        check(constructed, "signal before park reports");
        reports.push_back(event);
    };
    parks.park_name = [&](Id feature, const GameCore::City::Instance* source) {
        check(parks.GetCount() == 0 && feature == -1 && source == &f.city(0), "base city name");
        return "Park";
    };
    parks.constructed = [&](Id, PlotCoord) {
        constructed = parks.GetNationalParkName(location) == "Park";
    };
    check(parks.RestoreVisualState(nullptr) && parks.RestoreVisualState(&empty) &&
          parks.RestoreVisibility(nullptr) && reports.empty(), "absent park suppressed");
    parks.DesignatePark(0, base);
    const auto* park = parks.GetAtIndex(0);
    const ComponentID id{PlayerTypes(0), 24, ComponentID::GAME_NATIONALPARKS};
    check(park && park->GetID() == id && parks.GetCount() == 1 && !parks.GetAtIndex(1) &&
          parks.FindParkID(id) == park && parks.GetAtLocation(location) == park &&
          !parks.FindParkID({PlayerTypes(0), 24, ComponentID::UNDEFINED}) && !parks.FindParkID({PlayerTypes(-1), 24, ComponentID::GAME_NATIONALPARKS}) &&
          parks.GetNationalParkName({1, 1}).empty(), "base index and founder identify park");
    using Visibility::State;
    const std::vector<ParkReport> expected{
        {ParkEvent::created, base, id, 0},
        {ParkEvent::visibility, base, id, -1, State::unknown},
        {ParkEvent::visibility, {3, 3}, id, -1, State::revealed},
        {ParkEvent::visibility, {4, 3}, id, -1, State::unknown},
        {ParkEvent::visibility, location, id, -1, State::visible}};
    check(reports == expected, "base followed by four observer states");
    reports.clear();
    f.game.visibility_disabled = true;
    check(parks.RestoreVisualState(park) && parks.RestoreVisibility(park) && reports.empty(),
          "disabled reporting");
    f.game.visibility_disabled = false;
    check(parks.RestoreVisualState(park) && reports == expected, "full restoration");
    reports.clear();
    check(parks.RestoreVisibility(park) && std::ranges::equal(reports, std::span(expected).subspan(1)),
          "visibility only");
    parks.park_name = [](Id feature, const GameCore::City::Instance* city) {
        check(feature == 1 && !city, "last natural wonder overrides city name");
        return "Wonder";
    };
    parks.constructed = {};
    f.yields.plots[26].feature = 0;
    f.yields.plots[46].feature = 1;
    parks.DesignatePark(0, {6, 2});
    check(parks.GetNationalParkName({6, 3}) == "Wonder", "feature name stored on park");
}

void park_removal() {
    Fixture f;
    auto& parks = f.parks;
    parks.DesignatePark(0, base);
    for (Id i : {26, 35, 36, 46, 28, 37, 38, 48}) f.tile(i, 1);
    parks.DesignatePark(1, {6, 2});
    parks.DesignatePark(1, {8, 2});
    f.yields.plots[44].owner = 2;
    f.yields.plots[24].owner = 1;
    f.game.visibility_disabled = true;
    std::vector<ParkReport> reports;
    std::vector<PlotCoord> signals;
    parks.report = [&](ParkReport r) {
        check(parks.IsNationalPark(r.location) == (r.event == ParkEvent::removing),
              "all pre-removal reports before deletion");
        reports.push_back(r);
    };
    parks.removed = [&](Id player, PlotCoord where) {
        check(player == 1 && reports.back().event == ParkEvent::removed &&
              reports.back().location == where, "base owner signal follows report");
        signals.push_back(where);
    };
    parks.RemovePark(88);
    check(parks.GetCount() == 3 && reports.empty(), "absent plot");
    parks.RemovePark(44);
    check(reports == std::vector<ParkReport>{
              {ParkEvent::removing, location, {PlayerTypes(0), 24, ComponentID::GAME_NATIONALPARKS}, 2},
              {ParkEvent::removed, base, {PlayerTypes(0), 24, ComponentID::GAME_NATIONALPARKS}, 1}} &&
          parks.GetCount() == 2 && parks.GetAtIndex(0)->plots.front() == 26, "corner then base");
    for (Id index : diamond) check(!f.build.tiles[index].national_park, "builder unlocked");
    reports.clear();
    parks.RemoveParks(f.city(0));
    check(parks.GetCount() == 2 && reports.empty(), "matching city ID with wrong owner");
    parks.RemoveParks(f.city(1));
    check(reports == std::vector<ParkReport>{
              {ParkEvent::removing, {6, 2}, {PlayerTypes(1), 26, ComponentID::GAME_NATIONALPARKS}, 1},
              {ParkEvent::removing, {8, 2}, {PlayerTypes(1), 28, ComponentID::GAME_NATIONALPARKS}, 1},
              {ParkEvent::removed, {6, 2}, {PlayerTypes(1), 26, ComponentID::GAME_NATIONALPARKS}, 1},
              {ParkEvent::removed, {8, 2}, {PlayerTypes(1), 28, ComponentID::GAME_NATIONALPARKS}, 1}} &&
          signals == std::vector<PlotCoord>{base, {6, 2}, {8, 2}} &&
          !parks.GetCount() && !f.build.tiles[46].national_park, "two-pass city removal in park order");
}

void park_operation() {
    Fixture f;
    auto m = f.manager();
    auto& unit = f.unit();
    ops::StartData data;
    const auto request = GameCore::Unit::Operations::DesignatePark::MakeRequest(f.registry, 9, 8);
    ChangeParkCharges(unit, -4, f);
    ChangeParkCharges(unit, 0, f);
    check(unit.park_charges == 0 && f.events == std::vector<ops::Event>{{ops::EventType(0xb2176dc4), 0, 0, 1}}
          && !f.park.CanStart(m, request, location, true), "clamp charges and preview rejection");
    f.park.Start(m, request, data);
    check(f.parks.parks.empty() && m.unit.CanMove(), "recheck before starting");
    ChangeParkCharges(unit, 1, f);
    unit.operations.location = init::invalid;
    check(!f.park.CanStart(m, request, location, true), "unplaced unit");
    unit.operations.location = location;
    m.unit.remaining_q8 = 0;
    check(f.park.CanStart(m, request, {}, true) && !f.park.CanStart(m, request, location, false),
          "visibility skips movement");
    m.unit.remaining_q8 = 256;
    check(f.park.CanStart(m, request, PlotCoord{1, 1}, false), "park uses actual location");
    f.events.clear();
    f.parks.constructed = [&](Id, PlotCoord) {
        check(f.events.size() == 1 && unit.park_charges == 1, "construction precedes charge");
    };
    f.park.Start(m, request, data);
    check(!data.action && !data.remove && unit.operations.delayed_death && !unit.operations.location.IsValid()
          && unit.park_charges == 0 && f.gameplay.calls == 0 && f.events == std::vector<ops::Event>{
              {ops::EventType::started, 0x3d7d2377, 0}, {ops::EventType(0xb2176dc4), 0, 0, 1},
              {ops::EventType(0xc1300ee7), 0, 0}}, "civilian death and unchanged start flags");
    for (bool military : {false, true}) {
        Fixture other;
        auto manager = other.manager();
        if (military) other.grants.types[0].formation_class = 0x9ad485f8;
        else other.unit().park_charges = 2;
        other.park.Start(manager, {}, data);
        check(!manager.unit.CanMove() && !other.unit().operations.delayed_death
              && other.unit().park_charges == (military ? 0 : 1), "surviving park unit finishes moves");
    }
}

void admission() {
    Fixture f;
    auto m = f.manager();
    auto& rules = f.tourism;
    auto& unit = f.unit();
    const auto* p = f.map.GetPlot(location);
    auto& plot = f.venue();
    auto request = GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(f.registry, location);
    Requirement why;
    const auto legal = [&] { return rules.CanTourismBomb(p, &unit, why); };
    check(!rules.CanEverTourismBomb(nullptr) && !rules.CanTourismBomb(nullptr, &unit, why)
          && !rules.CanTourismBomb(p, nullptr, why), "null concert inputs");
    unit.type = -1;
    check(!rules.CanEverTourismBomb(&unit), "missing unit");
    unit.type = 0;
    rules.units.clear();
    check(!rules.CanEverTourismBomb(&unit), "missing XP2 row");
    rules.units[band_type] = {false, 101};
    check(!rules.CanEverTourismBomb(&unit) && !f.concert.CanStart(m, request, location, true)
          && !rules.GetTourismBombValue(p, &unit), "disabled performance");
    rules.units.at(band_type).possible = true;
    check(rules.CanEverTourismBomb(&unit) && legal() && why == Requirement::eligible,
          "enabled band and improvement");
    request.parameters->target = base;
    check(!f.concert.CanStart(m, request, location, true), "target mismatch");
    request.parameters->target = init::invalid;
    check(f.concert.CanStart(m, request, location, false), "unspecified location");
    m.unit.remaining_q8 = 0;
    check(!f.concert.CanStart(m, {}, location, true), "no movement hides concert");
    m.unit.remaining_q8 = 256;
    Preview preview{};
    f.concert.preview = &preview;
    unit.citizen_name = -1;
    check(!legal() && why == Requirement::unnamed && f.concert.CanStart(m, {}, location, true)
          && !f.concert.CanStart(m, {}, location, false), "name is a soft failure");
    check(preview.tourism == 111 && preview.death_percent == 37 && preview.result == Requirement::unnamed,
          "numeric preview precedes venue checks");
    rules.has_name = [](const auto&) { return true; };
    for (Id owner : {-1, 0, 3}) {
        plot.owner = owner;
        check(!legal() && why == Requirement::territory, "requires foreign major");
    }
    plot.owner = 1;
    plot.impassable = true;
    check(!legal() && why == Requirement::hidden && !f.concert.CanStart(m, {}, location, true),
          "impassable hides concert");
    plot.impassable = false;
    py::DistrictState district{0};
    plot.district = &district;
    check(!legal() && why == Requirement::hidden, "city center");
    plot.district = nullptr;
    m.unit.invalid_terrain[0] = true;
    check(!legal() && why == Requirement::hidden, "unit placement query");
    m.unit.invalid_terrain[0] = false;
    f.band().AddConcertPlot(44);
    check(!legal() && why == Requirement::played && f.concert.CanStart(m, {}, location, true),
          "repeated venue remains visible");
    check(f.gameplay.calls == 0 && f.events.empty(), "admission consumes no RNG or action");
}

void venues() {
    Fixture f;
    auto& rules = f.tourism;
    auto& band = f.band();
    const auto* p = f.map.GetPlot(location);
    auto& plot = f.venue();
    auto& buildings = f.city(1).buildings;
    Requirement why;
    const auto legal = [&] { return rules.CanTourismBomb(p, &f.unit(), why); };
    const auto value = [&] { return rules.GetTourismBombValue(p, &f.unit()); };
    check(!rules.GetTourismBombValue(nullptr, &f.unit()) && rules.GetTourismBombValueBuilding(0) == 50
          && rules.GetTourismBombValueBuilding(hall) == 50 && !rules.GetTourismBombValueBuilding(1)
          && !rules.GetTourismBombValueBuilding(-1) && rules.GetTourismBombValueWonders() == 100,
          "definition indices, hashes and missing rows");
    plot.city_id = 0;
    check(!legal() && why == Requirement::venue && value() == 101, "city absent keeps unit base");
    plot.city_id = city_id;
    check(legal() && value() == 111, "improvement");
    plot.pillaged = true;
    check(!legal() && value() == 101, "pillaged improvement");
    buildings.entries[0].location = 44;
    check(legal() && value() == 151, "building");
    buildings.entries[0].pillaged = true;
    check(!legal() && value() == 151, "pillaged building counts only for value");
    py::DistrictState district{1};
    plot.district = &district;
    band.tourism.districts[1] = 20;
    check(!legal() && value() == 151, "unfinished district");
    district.complete = true;
    check(legal() && value() == 171, "completed district");
    district.pillaged = true;
    check(!legal() && value() == 171, "pillaged district still adds value");
    plot.wonder = 1;
    buildings.entries[1].location = 44;
    check(!legal() && value() == 171, "district pillage suppresses wonder");
    district.pillaged = false;
    band.tourism.districts.clear();
    check(legal() && value() == 251, "completed wonder");
    plot.wonder = -1;
    plot.feature = 0;
    band.tourism.natural_wonder = 35;
    check(legal() && value() == 186, "natural wonder");
    band.tourism.natural_wonder = 0;
    f.parks.DesignatePark(1, base);
    band.tourism.national_park = 40;
    check(legal() && value() == 191, "national park");
    band.levels = {{{1, 1}}, {{3, 2}}, 3, 4};
    check(rules.CalculateLevel(f.unit(), location) == 11
          && rules.ComputeDieRollModifier(f.unit(), location) == 10, "all venue levels stack");
    f.unit().operations.location = init::invalid;
    check(!rules.ComputeDieRollModifier(f.unit(), location), "unplaced unit");
}

void band_modifiers() {
    GameCore::Unit::RockBand band;
    check(!band.parent.IsValid() && band.GetLevel() == 1 && !band.IsMaxLevel() && !band.IsMaxPromotions()
          && !band.sales && band.concerts.empty() && !band.GetModifiedRockbandLevelDistrict(1)
          && !band.GetModifiedTourismBombValueImprovement(1), "new band with no parent or venue bonuses");
    band.ChangeModifiedRockbandLevelDistrict(1, 4);
    band.ChangeModifiedRockbandLevelDistrict(1, -1);
    band.ChangeModifiedRockbandLevelImprovement(1, 5);
    band.ChangeModifiedRockbandLevelNationalPark(-6);
    band.ChangeModifiedRockbandLevelNaturalWonder(7);
    check(band.GetModifiedRockbandLevelDistrict(1) == 3 && !band.GetModifiedRockbandLevelDistrict(0)
          && band.GetModifiedRockbandLevelImprovement(1) == 5 && !band.GetModifiedRockbandLevelImprovement(0)
          && band.GetModifiedRockbandLevelNationaPark() == -6
          && band.GetModifiedRockbandLevelNaturalWonder() == 7, "independent signed venue levels");
    band.ChangeModifiedTourismBombValueDistrict(1, INT32_MAX);
    band.ChangeModifiedTourismBombValueDistrict(1, 1);
    band.ChangeModifiedTourismBombValueImprovement(1, 20);
    band.ChangeModifiedTourismBombValueNationalPark(30);
    band.ChangeModifiedTourismBombValueNaturalWonder(40);
    check(band.GetModifiedTourismBombValueDistrict(1) == INT32_MIN
          && !band.GetModifiedTourismBombValueDistrict(0)
          && band.GetModifiedTourismBombValueImprovement(1) == 20
          && !band.GetModifiedTourismBombValueImprovement(0)
          && band.GetModifiedTourismBombValueNationalPark() == 30
          && band.GetModifiedTourismBombValueNaturalWonder() == 40
          && band.GetModifiedRockbandLevelDistrict(1) == 3, "wrapped additions keep tourism separate");
    band.ChangeModifiedTourismBombValueTargetPeace(-7);
    band.ChangeModifiedTourismBombPlayerRange(8);
    band.ChangeModifiedTourismBombValueAtRange(-9);
    band.ChangePostTourismBombForeignLoyalty(-10);
    band.ChangeModifiedYieldPerTourismBomb(4, -11);
    band.ChangeModifiedYieldPerTourismBomb(4, 1);
    check(band.GetModifiedTourismBombValueTargetPeace() == -7 && band.GetModifiedTourismBombPlayerRange() == 8
          && band.GetModifiedTourismBombValueAtRange() == -9 && band.GetPostTourismBombForeignLoyalty() == -10
          && band.GetModifiedYieldPerTourismBomb(4) == -10 && !band.GetModifiedYieldPerTourismBomb(3),
          "signed concert rewards");
    band.RemoveTourismBombCityConvertCity();
    check(!band.IsTourismBombConvertCity() && band.convert == -1, "negative conversion count");
    band.AddTourismBombCityConvertCity();
    check(!band.IsTourismBombConvertCity() && !band.convert, "offsetting conversion");
    band.AddTourismBombCityConvertCity();
    check(band.IsTourismBombConvertCity(), "positive conversion");
}

void activation_plots() {
    Fixture f;
    auto& unit = f.unit();
    auto& rules = f.tourism;
    auto& sight = f.sight.EditVisibility(0);
    check(&unit.GetRockBand() == &f.band() && &unit.EditRockBand() == &f.band(),
          "read and write the same band");
    GameCore::Unit::Instance recycled{0, 0, actor_id + 0x10000};
    GameCore::Unit::Instance other{1, 0, actor_id};
    recycled.EditRockBand().ChangeLevel(2);
    other.EditRockBand().ChangeLevel(3);
    check(recycled.GetRockBand().GetLevel() == 3 && other.EditRockBand().GetLevel() == 4
          && unit.GetRockBand().GetLevel() == 1, "full unit ID and owner select the band");
    for (Id i : {22, 33, 34, 43, 44, 45, 54}) {
        f.tile(i, 1).improvement = 3;
        if (i != 34) sight.SetGroupRevealed(Visibility::combined, i, true);
    }
    f.sight.EditVisibility(1).SetGroupRevealed(Visibility::combined, 34, true);
    f.processor.local_player = 1;
    unit.EditRockBand().AddConcertPlot(33);
    f.yields.plots[45].pillaged = true;
    std::vector<ActivationPlot> found;
    rules.VisitActivationPlot(unit, sight, nullptr, found);
    rules.VisitActivationPlot(unit, sight, f.map.GetPlot(34), found);
    rules.VisitActivationPlot(unit, sight, f.map.GetPlot(33), found);
    rules.VisitActivationPlot(unit, sight, f.map.GetPlot(43), found);
    check(ActivationPlot{-7}.index == -7 && found == std::vector{ActivationPlot{43}},
          "only revealed and eligible plots are appended");
    rules.GetActivationPlots(unit, found, 0);
    check(found == std::vector{ActivationPlot{44}}, "radius zero replaces output with center");
    rules.GetActivationPlots(unit, found, 1);
    check(found == std::vector{ActivationPlot{44}, ActivationPlot{54}, ActivationPlot{43}},
          "owner revelation, center then ring, skipping played and pillaged venues");
    rules.GetActivationPlots(unit, found);
    check(found == std::vector{ActivationPlot{22}, ActivationPlot{43}, ActivationPlot{44}, ActivationPlot{54}}
          && !f.gameplay.calls && f.events.empty(), "full map order without draws or reports");
    unit.citizen_name = -1;
    rules.GetActivationPlots(unit, found);
    check(found.empty(), "full admission required even for revealed venues");
}

void rolls() {
    Fixture f;
    auto& rules = f.tourism;
    auto& unit = f.unit();
    check(CultureOperations::Tourism::GetNumRollsForResult(3, 18) == 216 && CultureOperations::Tourism::GetNumRollsForResult(10, 11) == 54
          && !CultureOperations::Tourism::GetNumRollsForResult(7, 6), "inclusive three-dice frequencies");
    check(rules.GetResultsArray(unit, location) == std::vector{35, 100, 81}
          && rules.GetProbabilityUnitDies(unit, location) == 37, "death preview truncates Q8");
    f.band().ChangeLevel(1);
    check(f.band().level == 2 && rules.GetResultsArray(unit, location) == std::vector{56, 104, 56}
          && rules.GetProbabilityUnitDies(unit, location) == 26, "level shifts thresholds");
    f.band().level = 99;
    check(rules.GetResultsArray(unit, location) == std::vector{212, 3, 1}, "reserve low results");
    f.band().level = 1;
    rules.results[0].base_probability = 25;
    rules.results[1].base_probability = 25;
    check(rules.GetResultsArray(unit, location) == std::vector{1, 3, 212} && !f.gameplay.calls,
          "reserve high results without draws");
    rules.results[0].base_probability = 14;
    rules.results[1].base_probability = 10;
    check(rules.GetConcertResult(unit) == 1 && f.gameplay.calls == 1 && f.gameplay.seed == 1103527590u,
          "one weighted draw with roll 55");
    check(CultureOperations::Tourism::CalculateTourismBonusYield(111, 25) == 138
          && CultureOperations::Tourism::CalculateTourismBonusYield(111, -150) == -55
          && CultureOperations::Tourism::CalculateTourismBonusYield(INT32_MAX, 0) == -1, "signed 32-bit percent product");
}

void band_naming() {
    Fixture f;
    const PromotionUnitType types[]{{7, 1}};
    const PromotionType promotions[]{{7}};
    PlayerPromotions player{f.gameplay, 5, types, promotions};
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{f.unit(), f.unit().health, player, ready, notify};
    f.grants.experience = [&](auto&) -> auto& { return xp; };
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> units;
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> commands;
    auto command = std::make_unique<GameCore::Definition::UnitCommand>();
    command->m_CommandTypeHash = UnitCommands::name_unit;
    commands.push_back(std::move(command));
    GameCore::Game::GlobalParameters parameters;
    GameCore::Game::Signals signals;
    UnitCommands::UnitRules rules{units, commands, parameters, signals, &f.tourism};
    GameCore::XP2::Unit::Commands::Manager manager;
    manager.worlds.unit_rules = &rules;
    manager.Initialize();
    auto operations = f.manager();
    UnitCommands::Actor actor{operations, f.unit()};
    GameCore::Unit::Commands::Request request;
    UnitCommands::Values values;
    values.strings[UnitCommands::name_key] = {"The Satellites"};
    check(manager.MakeRequest(UnitCommands::name_unit, values, request) && !manager.CanStart(actor, request),
          "existing citizen name blocks band naming");
    f.unit().citizen_name = -1;
    f.tourism.units[band_type].possible = false;
    check(!manager.CanStart(actor, request), "level one without tourism");
    f.tourism.units[band_type].possible = true;
    manager.Execute(actor, request);
    check(f.unit().veteran_name == "The Satellites" && !manager.CanStart(actor, request),
          "tourism eligibility bypasses level once");
}

void band_initialization() {
    Fixture f;
    const PromotionUnitType types[]{{7, 1}};
    const PromotionType promotions[]{{7}, {7}};
    PlayerPromotions player{f.gameplay, 5, types, promotions};
    player.ResetPromotionChoices(f.grants.State(0));
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{f.unit(), f.unit().health, player, ready, notify};
    auto& band = f.band();
    band.ChangeLevel(2);
    band.ChangeMaxPromotions(true);
    band.ChangeMaxLevel(true);
    check(band.GetLevel() == 3 && band.IsMaxLevel() && band.IsMaxPromotions(), "independent max flags");
    f.grants.experience = [&](auto&) -> auto& { return xp; };
    band.Initialize(&f.unit());
    check(band.parent == UnitLifetime::GetComponentID(f.unit()) && band.GetLevel() == 1 && !band.IsMaxLevel() &&
          !band.IsMaxPromotions(), "bind parent before band reset");
    band.levels = band.tourism = {{{1,3}}, {{2,4}}, 5, 6};
    band.sales = band.peace = band.loyalty = band.range = band.range_percent = band.convert = 1;
    band.yields = {{2, 3}};
    band.AddConcertPlot(22);
    band.Reset();
    check(band.parent == UnitLifetime::GetComponentID(f.unit()) && !band.sales && !band.peace && !band.loyalty && !band.range &&
          !band.range_percent && !band.convert && band.yields.empty() && band.concerts.empty() &&
          band.levels.districts.empty() && band.levels.improvements.empty() && !band.levels.natural_wonder &&
          !band.levels.national_park && band.tourism.districts.empty() && band.tourism.improvements.empty() &&
          !band.tourism.national_park && !band.tourism.natural_wonder, "all venue state cleared");
    player.AddUnlimitedPromotionChoiceUnitType(0);
    f.tourism.LevelUpRockBand(f.unit());
    check(ready && notify && xp.points == 15 && xp.GetLevel() == 1 && band.GetLevel() == 1 &&
          player.proposed.size() == 2 && !f.gameplay.calls && xp.GetPromotions().empty(),
          "unlimited band promotion awaits an external selection without draws");
}

void additional_effects() {
    Fixture f;
    auto& rules = f.tourism;
    auto& band = f.band();
    auto& unit = f.unit();
    f.venue();
    band.ChangeAlbumSales(12);
    f.grants.State(0).ChangeRockBandAlbumSalesModifier(4);
    check(band.GetAlbumSales(-1, f.grants) == 12 && band.GetAlbumSales(0, f.grants) == 16
          && band.GetAlbumSales(1, f.grants) == 12, "sales use only the live owner's modifier");
    band.AddConcertPlot(15);
    band.AddConcertPlot(15);
    check(band.GetRockBandPlayedAtPlot(15) && !band.GetRockBandPlayedAtPlot(44)
          && band.concerts.size() == 2, "append without deduplication");
    const PromotionUnitType types[]{{7, 1}};
    const PromotionType definitions[]{{7}, {7}};
    PlayerPromotions player{f.gameplay, 5, types, definitions, {}, {{0, 0}, {1, 0}}};
    bool ready = false, notify = false;
    GameCore::Unit::Experience experience{unit, unit.health, player, ready, notify};
    f.grants.experience = [&](auto&) -> auto& { return experience; };
    rules.LevelUpRockBand(unit);
    check(ready && notify && experience.points == 15 && player.proposed.size() == 1
          && f.gameplay.calls == 2, "promotion uses experience and gameplay draws");
    experience.level = rules.max_promotions;
    rules.LevelUpRockBand(unit);
    check(band.max_promotions, "promotion limit");
    band.ChangeMaxPromotions(false);
    band.ChangeMaxLevel(false);
    check(!band.max_level && !band.max_promotions && !band.IsTourismBombConvertCity(), "unset flags");
    rules.results[0].gains_level = rules.results[0].extra_promotion = true;
    band.level = rules.max_level;
    band.range = 2;
    band.range_percent = -50;
    band.loyalty = -20;
    band.convert = 1;
    check(band.IsTourismBombConvertCity(), "conversion enabled");
    f.add_city(2, 0x20002, {5, 4});
    f.religions.religions.Edit().push_back({1, 0, {2, 3}});
    Identity::Context identity{&f.map};
    f.cities.identities = &identity;
    auto& city = f.city(1);
    city.identity.always_loyal = 1;
    bool loyalty_signal = false;
    identity.signal = [&](const auto&) {
        loyalty_signal = band.sales == 22 && band.max_promotions && band.max_level
            && !f.majors[0].culture.GetTourismOn(2) && city.faith.GetMajorityReligion() == -1;
    };
    band.yields = {{0, 20}, {1, 20}, {2, -25}, {3, 25}, {4, -50}, {5, 50}};
    check(band.GetModifiedTourismBombPlayerRange() == 2 &&
          band.GetModifiedTourismBombValueAtRange() == -50 &&
          band.GetPostTourismBombForeignLoyalty() == -20 &&
          band.GetModifiedYieldPerTourismBomb(2) == -25 &&
          band.GetModifiedYieldPerTourismBomb(5) == 50, "signed concert modifiers");
    f.game.local_observer = 1000;
    f.processor.local_player = 1;
    f.sight.EditVisibility(1).SetGroupVisibilityCount(Visibility::combined, 44, 1);
    rules.ResolveAdditionalTourismBombEffects(-1, unit, location, 100, &f);
    check(band.sales == 12 && !band.max_level, "missing result has no effects");
    rules.ResolveAdditionalTourismBombEffects(0, unit, location, 100, &f);
    check(f.events == std::vector<ops::Event>{
              {ops::EventType(0x45b517d6), 0, -20, {}, location},
              {ops::EventType(0x45b517d6), 4, 50, {}, location},
              {ops::EventType(0x45b517d6), 5, 150, {}, location},
              {ops::EventType(0x45b517d6), 2, 75, {}, location},
              {ops::EventType(0x45b517d6), 3, 125, {}, location}},
          "visible loyalty then observer yields in grant order");
    const auto& owner = f.grants.players.at(0);
    check(loyalty_signal && city.identity.loyalty_q8 == 80 * 256 && city.faith.GetMajorityReligion() == 1,
          "band changes, loyalty and conversion");
    check(owner.culture.GetTourismOn(2) == 50 * 256 && !owner.culture.GetTourismOn(1)
          && !owner.culture.GetTourismOn(0), "one award per nearby third party");
    check(owner.culture.overflow_q8 == 50 * 256 && f.faith.players[0].faith_q8 == 150 * 256
          && owner.treasury.GetGoldBalance() == 75 * 256 && owner.techs.overflow_q8 == 125 * 256,
          "four live yield destinations");
    band.level = 1;
    band.range = 0;
    band.loyalty = 0;
    band.yields.clear();
    rules.results[0].sales = -5;
    rules.ResolveAdditionalTourismBombEffects(0, unit, location, 100);
    check(band.level == 2 && band.sales == 22 && f.gameplay.calls == 2, "level gain and no negative sales");
}

void concert_reports() {
    Fixture f;
    f.venue();
    f.game.local_observer = 0;
    check(&GetLocalPlayerVisibility(f.game, f.sight) == &f.sight.GetVisibility(0),
          "observer fallback when there is no local player");
    f.processor.local_player = 1;
    check(&GetLocalPlayerVisibility(f.game, f.sight) == &f.sight.GetVisibility(1),
          "local player takes precedence for unit visibility");
    auto& sight = f.sight.EditVisibility(1);
    sight.SetGroupVisibilityCount(Visibility::combined, 44, 1);
    f.band().yields = {{3, 10}, {4, -100}, {5, -150}};
    f.band().loyalty = 5;
    Identity::Context identity{&f.map};
    f.cities.identities = &identity;
    f.city(1).identity.always_loyal = 1;
    f.city(1).identity.loyalty_q8 = 60 * 256;
    auto manager = f.manager();
    ops::StartData data;
    bool signaled = false;
    f.tourism.performed = [&](GameCore::Unit::Instance&, PlotCoord, Id, Id) {
        signaled = f.events.size() == 8 && manager.unit.CanMove() && !data.action && !data.remove;
    };
    f.concert.Start(manager, {}, data);
    check(signaled && data.remove && data.action && f.gameplay.calls == 1 &&
          f.events == std::vector<ops::Event>{
              {ops::EventType(0xb6b48d9c), 0, 4, 4},
              {ops::EventType::started, 0x852ce4df, 0},
              {ops::EventType(0x981a9186), 0x47cab1cd},
              {ops::EventType(0xe9615c9b), 0, {}, {}, location},
              {ops::EventType(0x45b517d6), 0, 5, {}, location},
              {ops::EventType(0x45b517d6), 3, 122, {}, location},
              {ops::EventType(0x90cac3df), 0, 1, 111, location},
              {ops::EventType(0x45b517d6), 0, 111, {}, location}},
          "visible foreign concert and only positive bonuses reported before signal");
    f.events.clear();
    f.game.local_observer = 2;
    manager.unit.hidden_visibility = true;
    f.tourism.performed = {};
    f.gameplay.Initialize(1);
    f.concert.Start(manager, {}, data);
    check(f.events == std::vector<ops::Event>{
              {ops::EventType::started, 0x852ce4df, 0},
              {ops::EventType(0x45b517d6), 0, 5, {}, location}},
          "visible loyalty on a plot with an undetected unit, no owner reports");
    f.events.clear();
    f.processor.local_player = 0;
    f.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, 44, 1);
    f.band().loyalty = 0;
    f.game.game_attached = false;
    f.tourism.performed = [](GameCore::Unit::Instance&, PlotCoord, Id, Id) {
        throw std::runtime_error("detached game has no performance subscribers");
    };
    f.gameplay.Initialize(1);
    f.concert.Start(manager, {}, data);
    check(f.events.size() == 4 && f.events.back() ==
          ops::Event{ops::EventType(0x90cac3df), 0, 1, 111, location},
          "local performer suppresses extra tourism amount");
}

void modified_performance() {
    Fixture f;
    auto manager = f.manager();
    auto& unit = f.unit();
    auto& rules = f.tourism;
    auto& band = unit.EditRockBand();
    auto& owner = f.grants.State(0);
    f.venue();
    band.Reset();
    Preview preview{};
    f.concert.preview = &preview;
    auto legal = [&] { return f.concert.CanStart(manager, {}, location, false); };
    check(!legal() && preview.result == Requirement::venue && preview.tourism == 101
          && preview.death_percent == 37, "no improvement permission before effect");
    Test::GrantAmountFixture live{f};
    Test::YieldEffectFixture catalog;
    auto target = live.objects.MakeObject(&unit);
    Test::AddTourismRow(GameCore::Definitions::GetImprovementDefinitions(),
                        &GameCore::Definition::Improvement::SetImprovementType, "IMPROVEMENT_VENUE", 3);
    auto venue = Test::CreateTourismEffect<GameEffects::Effects::AdjustTourismBombValueImprovement>(
        live, {{"Amount", "10"}, {"ImprovementType", "IMPROVEMENT_VENUE"}});
    auto level = Test::CreateTourismEffect<GameEffects::Effects::AdjustRockBandLevelImprovement>(
        live, {{"Amount", "1"}, {"ImprovementType", "IMPROVEMENT_VENUE"}});
    check(venue->Apply(target, 1) && level->Apply(target, 1)
          && legal() && preview.tourism == 111 && preview.death_percent == 26,
          "live venue effects change admission and preview");
    check(venue->Remove(target, 1) && level->Remove(target, 1) && !legal() && preview.tourism == 101
          && preview.death_percent == 37 && !f.gameplay.calls, "removal restores preview before draw");
    auto sales = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales>(live, "5");
    auto peace = Test::CreateAmount<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>(live, "25");
    auto range = Test::CreateTourismEffect<GameEffects::Effects::AdjustTourismBombRange>(
        live, {{"Modifier", "-50"}, {"Range", "2"}});
    auto gold = Test::CreateTourismEffect<GameEffects::Effects::AdjustYieldPerTourismBomb>(
        live, {{"Amount", "-25"}, {"YieldType", "YIELD_GOLD"}});
    check(venue->Apply(target, 1) && level->Apply(target, 1)
          && sales->Apply(live.recipient, 0) && peace->Apply(target, 1)
          && range->Apply(target, 1) && gold->Apply(target, 1),
          "attach player and unit bonuses");
    rules.at_war_with_major = [](Id) { return false; };
    ops::StartData data;
    // Seed one draws 55, inside the improved top bucket of 56 outcomes.
    f.concert.Start(manager, {}, data);
    check(data.action && data.remove && f.gameplay.calls == 1 && f.gameplay.seed == 1103527590u
          && band.sales == 10 && band.GetAlbumSales(0, f.grants) == 15
          && owner.culture.GetTourismOn(1) == 180 * 256 && owner.culture.GetTourismOn(2) == 90 * 256
          && owner.treasury.GetGoldBalance() == 135 * 256, "live concert applies bonuses before earned sales");
    check(peace->Remove(target, 1) && !band.GetModifiedTourismBombValueTargetPeace()
          && sales->Remove(live.recipient, 0) && band.GetAlbumSales(0, f.grants) == 10
          && owner.culture.GetTourismOn(1) == 180 * 256 && !manager.unit.CanMove(),
          "removing player modifier leaves earned sales and awarded tourism intact");
}

void performance() {
    Fixture f;
    auto m = f.manager();
    auto& unit = f.unit();
    auto& rules = f.tourism;
    auto& plot = f.venue();
    ops::StartData data;
    rules.units.at(band_type).possible = false;
    f.concert.Start(m, {}, data);
    check(!data.action && data.remove && !f.gameplay.calls && f.events.empty(), "disabled start");
    data.action = true;
    data.remove = false;
    f.concert.Start(m, {}, data);
    check(data.action && data.remove && !f.gameplay.calls, "early exit preserves existing action flag");
    data.action = false;
    data.remove = false;
    rules.units.at(band_type).possible = true;
    plot.owner = -1;
    f.concert.Start(m, {}, data);
    check(!data.action && data.remove && !f.gameplay.calls && f.events.size() == 1
          && f.events[0] == ops::Event{ops::EventType::started, 0x852ce4df, 0}, "start precedes owner test");
    plot.owner = 1;
    f.gameplay.Initialize(0);
    f.band().sales = 10;
    f.grants.State(0).ChangeRockBandAlbumSalesModifier(5);
    f.band().peace = 25;
    check(f.band().GetModifiedTourismBombValueTargetPeace() == 25, "target peace bonus");
    data.remove = false;
    rules.at_war_with_major = [](Id player) { return player != 1; };
    f.culture.tourism_to_move_citizen = 50;
    bool signal = false;
    rules.performed = [&](GameCore::Unit::Instance& actor, PlotCoord place, Id amount, Id result) {
        signal = &actor == &unit && place == location && amount == 193 && result == 0
            && f.band().sales == 20 && f.band().GetRockBandPlayedAtPlot(44)
            && m.unit.CanMove() && !data.action && f.majors[0].culture.GetTouristsFrom(1) == 1;
    };
    f.concert.Start(m, GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(f.registry, base), data);
    check(signal && data.action && data.remove && !m.unit.CanMove() && !unit.operations.delayed_death
          && f.majors[0].culture.GetTourismOn(1) == 193 * 256 && f.majors[1].culture.staycationers == 19
          && f.gameplay.seed == 12345 && f.gameplay.calls == 1, "two truncations and live tourist changes");

    Fixture death;
    death.venue();
    auto other = death.manager();
    death.gameplay.Initialize(3);
    death.band().peace = 50;
    death.tourism.at_war_with_major = [](Id) { return true; };
    bool before_death = false, history_signal = false;
    death.game.GetSignals().unit_tourism_bomb.Subscribe(
        [&](GameCore::Unit::Instance* u, const PlotCoord& place, Id value, Id result) {
            history_signal = u == &death.unit() && place == location && value == 55 && result == 2 &&
                             !u->operations.delayed_death && death.gameplay.calls == 1;
        });
    death.tourism.performed = [&](GameCore::Unit::Instance& u, PlotCoord, Id value, Id result) {
        before_death = value == 55 && result == 2 && !u.operations.delayed_death;
    };
    ops::StartData fatal;
    death.concert.Start(other, {}, fatal);
    check(history_signal && before_death && fatal.action && fatal.remove && death.unit().operations.delayed_death
          && !death.unit().operations.location.IsValid() && death.majors[0].culture.GetTourismOn(1) == 55 * 256
          && death.gameplay.seed == 3310558080u && death.gameplay.calls == 1, "fatal performance still awards");

    Fixture missing;
    missing.venue();
    auto third = missing.manager();
    missing.tourism.results.clear();
    ops::StartData empty;
    missing.concert.Start(third, {}, empty);
    check(empty.action && empty.remove && third.unit.CanMove() && missing.gameplay.calls == 1
          && missing.band().concerts.empty(), "missing result consumes draw and removes operation");
}

} // namespace

int main() {
    try {
        registration();
        candidate_storage();
        park_tiles();
        park_effects();
        park_reports();
        park_removal();
        park_operation();
        admission();
        venues();
        band_modifiers();
        activation_plots();
        rolls();
        band_naming();
        band_initialization();
        additional_effects();
        concert_reports();
        modified_performance();
        performance();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2a06ff0 NationalParks::RestoreVisualState
// XP2 test 0x2a07040 NationalParks::RestoreVisibility


// XP2 test 0x2c454e0 RockBand::toString
