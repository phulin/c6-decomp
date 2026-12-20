#include "Simulation/DistrictYields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "GameCore/City/Growth.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/Game/NationalParks.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/City/Culture.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using Simulation::Test::CultureRows::Location;
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    GameCore::XP2::Context::Instance context;
    GameCore::XP2::Game::Instance registry{context, [&](Components::Group, std::string_view) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(1),
                      std::make_shared<ModifierObject>(2)};
    PlotUnit unit{0, 1, 0x10003}, subject{1, 1, 0x10003};
    PlotArguments args{};
    PlotConditions conditions{terrain, {}};

    Fixture() {
        registry.resolve_game = [this](std::string_view name) -> GameCore::Game::CreateComponentFunc {
            if (name == "GameNationalParks")
                return [this] { return GameCore::Game::NationalParks::CreateComponent(builder).release(); };
            return Test::GameFactory(name);
        };
        registry.RegisterComponents();
        check(!GameCore::Game::NationalParks::Get(registry) && !GameCore::Game::NationalParks::Edit(registry), "no manager before creation");
        registry.resolve_map = Simulation::Test::MapFactory;
        registry.CreateComponents();
        game.components = &registry;
        unit.operations.location = {6, 5};
        subject.operations.location = {1, 1};
        conditions.unit = [&](const Object& o) { return o == params.context ? &unit : &subject; };
        conditions.arguments = [&](const Parameters&) { return args; };
        for (auto& item : yields.plots) {
            item.terrain = 0;
            item.owner = 0;
            item.city_id = city.key.id;
            item.appeal = 2;
        }
        gameplay.Initialize(77);
    }

    GameCore::Game::NationalParks& parks() {
        auto* manager = GameCore::Game::NationalParks::Edit(registry);
        check(manager && GameCore::Game::NationalParks::Get(registry) == manager, "registered park read and write views");
        return *manager;
    }
};

void park_data() {
    using GameCore::Game::ParkData;
    using GameCore::PlayerTypes;
    Fixture f;
    auto* previous = GameCore::Context::Globals::GetContext();
    Test::DefinitionContext context(f.game);
    f.game.SetCurrentGameTurn(27);
    ParkData first(PlayerTypes{1}, f.p->location);
    f.game.SetCurrentGameTurn(28);
    ParkData second(PlayerTypes{0}, {-1, -1});
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
    check(first.founder == PlayerTypes{1} && first.turn == 27 && first.plots.empty() && first.GetName() == "" &&
          first.GetID() == GameCore::Player::ComponentID{GameCore::PlayerTypes(1), 0, GameCore::Player::ComponentID::GAME_NATIONALPARKS} && second.turn == 28 && second.plots.empty(),
          "capture the live turn without interpreting either base coordinate");
    first.plots = {7, 22, 23, 39};
    first.name = "Pine";
    second.name = "Old";
    second.plots = {5};
    check(&(second = first) == &second, "copy assignment returns the destination");
    auto name = second.GetName();
    second.name = "Lake";
    second.plots.front() = 8;
    check(name == "Pine" && first.name == "Pine" && first.plots.front() == 7, "owned name and independent plot list");
    check(second.toString() == "m_eFounder = 1, m_iTurnFounded = 27, m_szName = Lake",
          "archive text has the founder, turn and name only");
    ParkData moved;
    check(moved.toString() == "m_eFounder = -1, m_iTurnFounded = -1, m_szName = ", "signed empty archive fields");
    check(&(moved = std::move(second)) == &moved && moved.turn == 27 && moved.name == "Lake" &&
          moved.plots.size() == 4 && moved.GetID() == GameCore::Player::ComponentID{GameCore::PlayerTypes(1), 8, GameCore::Player::ComponentID::GAME_NATIONALPARKS},
          "move assignment transfers park identity, turn, plots and name");
}

void lifecycle() {
    Fixture f;
    GameCore::Game::NationalParks separate{f.builder};
    check(!separate.parent && separate.parks.empty(), "fresh manager");
    auto& parks = f.parks();
    check(&parks.world == &f.builder && !parks.parent && !parks.GetCount(), "created component");
    parks.ChangeTourismNationalParksModifier(0, 100);
    int removals = 0;
    parks.removed = [&](int, PlotCoord) { ++removals; };
    const auto verify_clear = [&] {
        check(!parks.GetCount() && !f.tile.national_park && !removals &&
              parks.parent == &f.registry && parks.GetTourismNationalParksModifier(0) == 512,
              "lifecycle clears just the park list and its mirror");
    };
    parks.DesignatePark(0, f.p->location);
    parks.Initialize(&f.registry);
    verify_clear();
    parks.DesignatePark(0, f.p->location);
    parks.DoTurn();
    check(parks.GetCount() == 1 && f.tile.national_park && !f.city.growth.amenities.national_parks,
          "empty turn does not recompute amenities");
    parks.Reset();
    verify_clear();
    parks.DesignatePark(0, f.p->location);
    parks.Uninitialize();
    verify_clear();
    parks.DesignatePark(0, f.p->location);
    f.game.InitializeBaseComponents();
    verify_clear();
    parks.DesignatePark(0, f.p->location);
    f.registry.UninitializeComponents();
    verify_clear();
    check(!f.gameplay.calls && f.gameplay.seed == 77, "park lifecycle consumes no gameplay draws");
}

void ranking() {
    check(GameCore::Game::NationalParks::HigherAppeal({1, 2}, {0, -2}) && !GameCore::Game::NationalParks::HigherAppeal({1, -2}, {0, 2})
          && !GameCore::Game::NationalParks::HigherAppeal({1, 2}, {0, 2}), "strict descending signed appeal");
    Fixture f;
    auto& parks = f.parks();
    const auto add_city = [&](unsigned id, PlotCoord location) -> GameCore::City::Instance& {
        auto& list = f.cities.players.at(0).cities;
        auto& city = list.try_emplace(id, WorkerCityID{0, id}, f.grants.State(0).religion).first->second;
        city.identity.location = location;
        return city;
    };
    auto& west = add_city(0x30001, {15, 6});
    auto& east = add_city(0x10002, {3, 6});
    const auto& base = *f.map.GetPlot(0, 6);
    check(parks.CloserCity(base, west.GetComponentID(), east.GetComponentID()) && !parks.CloserCity(base, east.GetComponentID(), west.GetComponentID()),
          "distance wraps horizontally");
    const GameCore::Map::Plot::Instance plot{f.terrain, base};
    ::Types::Vector<GameCore::City::Instance*, ::Types::LinearAlloc::Default<1, 0>> selected;
    const auto query = [&] {
        parks.GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes{0}, &plot, &f.city, selected);
    };
    selected.push_back(&f.city);
    query();
    check(selected.size() == 2 && selected.capacity() >= 4 && selected.front() == &west && selected.back() == &east &&
          !west.growth.amenities.national_parks && !east.growth.amenities.national_parks,
          "replace stale output with the other cities ranked by wrapped distance without granting amenities");
    parks.nearby_cities = 0;
    query();
    check(selected.size() == 1 && selected.front() == &west, "XP2 checks the cap after the first successful append");
    east.identity.location = {1, 6};
    check(!parks.CloserCity(base, west.GetComponentID(), east.GetComponentID()) && !parks.CloserCity(base, east.GetComponentID(), west.GetComponentID()),
          "live distance ties");
    parks.nearby_cities = 1;
    query();
    check(selected.size() == 1 && selected.front() == &west, "small ties use recycled slots before city serials");
    parks.ApplyNationalParkAmenityToNearbyCities(0, base, f.city);
    check(west.growth.amenities.national_parks == 1 && !east.growth.amenities.national_parks,
          "small equal-distance group retains recycled slot order");
    for (unsigned i = 3; i <= 29; ++i) add_city(i, {1, 6});
    query();
    check(selected.size() == 1 && selected.front() == &f.cities.players.at(0).cities.at(29),
          "query partitions 29 tied cities just like the growth update");
    parks.DesignatePark(0, base.location);
    parks.ComputeParkAmenitiesForPlayer(0);
    check(!west.growth.amenities.national_parks && f.cities.players.at(0).cities.at(29).growth.amenities.national_parks == 1,
          "29 tied cities partition before final sort");
}

void park_tourism() {
    Fixture f;
    auto& parks = f.parks();
    const GameCore::Map::Plot::Instance plot{f.terrain, *f.p};
    ::Types::Vector<GameCore::City::Instance*, ::Types::LinearAlloc::Default<1, 0>> selected;
    selected.push_back(&f.city);
    auto& foreign = f.cities.players[1].cities.try_emplace(3, WorkerCityID{1, 3}, f.grants.State(1).religion).first->second;
    foreign.identity.location = f.p->location;
    parks.GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes{0}, &plot, &f.city, selected);
    check(selected.empty(), "exclude both the park city and foreign cities");
    auto& other = f.cities.players.at(0).cities.try_emplace(17, WorkerCityID{0, 17}, f.grants.State(0).religion).first->second;
    other.identity.location = {8, 6};
    const auto amenities = [](const GameCore::City::Instance& city) {
        return GameCore::City::Growth::GetAmenities(city.GetGrowth().sources, Economic{100});
    };
    const int original = amenities(f.city);
    const int nearby = amenities(other);
    auto& player = f.game.players[0];
    player.game = &f.game;
    player.id = 0;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlotYield::Player viewer;
    resources.Initialize(player, viewer);
    ResourceEffects effects;
    int beforeUpdate = -1;
    effects.allocate_luxuries = [&] { beforeUpdate = amenities(f.city); };
    effects.compute_park_amenities = [] { throw std::runtime_error("bound parks use the game manager"); };
    parks.DesignatePark(0, f.p->location);
    resources.DoTurnActivate({}, effects);
    check(beforeUpdate == original, "allocate luxuries before awarding park amenities");
    check(amenities(f.city) == original + 2 && amenities(other) == nearby + 1 &&
          !foreign.growth.amenities.national_parks, "park changes the owning and nearby cities' total amenities");
    parks.ChangeTourismNationalParksModifier(0, 100);
    Simulation::Tourism::Rules rules{f.cities};
    PlotYield::DistrictState district_state{1, true};
    DistrictYields district_yields{f.yields, district_state, *f.neighbor(1)};
    Simulation::Tourism::District district{district_yields, 7};
    const Simulation::Tourism::District* districts[]{&district};
    Simulation::Tourism::City city{f.city, rules, nullptr, districts};
    city.ChangeNationalParkTourismModifier(50);
    check(city.GetNonreligiousTourism() == 31, "city tourism adds the local rate after the founder bonus");
    auto& culture = f.grants.State(0).culture;
    Simulation::Civics::Major major{0, 0, culture};
    Simulation::Civics::TourismWorld world{major, {}, 1};
    world.parks = &parks;
    std::array<Simulation::Civics::TourismCity, 1> cities{Simulation::Civics::TourismCity{.live = &city}};
    world.cities = cities;
    culture.RecordTourism(world);
    check(culture.locations == decltype(culture.locations){Location(f.neighbor(1)->index, 7), Location(f.p->index, 16)},
          "player records live city output before live parks");
    f.harvest.impassable_terrain.insert(0);
    f.harvest.OnTerrainOrFeatureChanged(*f.p);
    resources.DoTurnActivate({}, effects);
    check(beforeUpdate == original + 2, "luxury allocation still sees the previous park bonus after removal");
    check(amenities(f.city) == original && amenities(other) == nearby && !f.gameplay.calls,
          "recomputation removes both park bonuses without a gameplay draw");
    check(!parks.GetCount() && !f.tile.national_park && city.GetNonreligiousTourism() == 7,
          "impassable terrain clears registered park and city tourism");
    culture.locations.clear();
    culture.RecordTourism(world);
    check(culture.locations == decltype(culture.locations){Location(f.neighbor(1)->index, 7)},
          "only live district tourism remains");
}

void registration() {
    Fixture f;
    auto& parks = f.parks();
    GameEffects::RequirementSystem system;
    constexpr auto name = "REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK";
    check(GameEffects::Requirements::UnitPlotHasNationalPark::GetTypeName() == name && f.conditions.Register(system, 345, name),
          "stock requirement registered through plot conditions");
    {
        auto leaf = system.leaf_types.at(345).create();
        check(std::dynamic_pointer_cast<GameEffects::Requirements::UnitPlotHasNationalPark>(leaf) && parks.park_constructed.Empty() &&
              parks.park_removed.Empty() && f.conditions.unit_moved.Empty(), "constructor has empty handles");
        check(leaf->Initialize(f.params) && !leaf->IsMet() && !parks.park_constructed.Empty() &&
              !parks.park_removed.Empty() && !f.conditions.unit_moved.Empty(), "all three subscriptions");
        parks.DesignatePark(0, f.p->location);
        check(leaf->IsMet(), "live construction updates active leaf");
        parks.RemovePark(f.p->index);
        check(!leaf->IsMet(), "live removal updates active leaf");
    }
    check(parks.park_constructed.Empty() && parks.park_removed.Empty() && f.conditions.unit_moved.Empty(),
          "destructor detaches all handlers");
}

void distances() {
    Fixture f;
    auto& parks = f.parks();
    const auto* center = f.map.GetPlot(f.unit.GetLocation());
    parks.DesignatePark(1, f.p->location);
    f.plot.owner = 1;
    f.conditions.arguments = {};
    f.conditions.subject.plot = [&](const Object&) { return f.map.GetPlot(1, 1); };
    GameEffects::Requirements::UnitPlotHasNationalPark leaf(f.conditions);
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::Met, "default distance one includes foreign parks");
    bool found = false;
    leaf.VisitParkPlot(f.unit, *center, *center, found);
    check(!found, "outside park");
    leaf.VisitParkPlot(f.unit, *center, *f.map.GetPlot(6, 8), found);
    check(!found, "outer corner beyond maximum");
    leaf.VisitParkPlot(f.unit, *center, *f.p, found);
    leaf.VisitParkPlot(f.unit, *center, *center, found);
    check(found, "later non-match does not reset success");
    f.conditions.arguments = [&](const Parameters&) { return f.args; };
    f.args.same_owner = true;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "same owner checks only in-range corners");
    f.plot.owner = 0;
    check(leaf.Test() == GameEffects::RequirementState::Met, "current plot owner can differ from founder");
    f.args.min_range_q8 = 2 * 256 + 128;
    f.args.max_range_q8 = 2 * 256 + 255;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::Met, "inclusive second ring and fractional bounds");
    found = false;
    leaf.VisitParkPlot(f.unit, *center, *f.p, found);
    check(!found, "below minimum");
    f.args.min_range_q8 = 258 * 256;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "full signed bounds");
    f.unit.operations.location = f.p->location;
    f.args.min_range_q8 = -1;
    f.args.max_range_q8 = 0;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::Met, "zero-radius neighborhood includes center");
    f.args.max_range_q8 = -1;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "reject negative maximum before unsigned iteration");
    f.args.max_range_q8 = 0;
    check(leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::Met, "restore zero radius");
    f.game.game_attached = false;
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "unbound game");
    f.game.game_attached = true;
    f.unit.operations.location = PlotCoord::Default();
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "unit off map");
    f.conditions.unit = {};
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "missing context unit");
}

void unit_movement() {
    Fixture f;
    auto& parks = f.parks();
    f.harvest.parks = &parks;
    f.game.components = nullptr;
    GameEffects::Requirements::UnitPlotHasNationalPark leaf(f.conditions);
    check(leaf.Initialize(f.params), "direct manager binding");
    parks.DesignatePark(0, f.p->location);
    check(leaf.IsMet(), "park present");
    auto& coord = f.unit.operations.location;
    coord = {0, 0};
    leaf.OnUnitMoved(PlotUnit{0, 1, 0x20003}, {}, {});
    leaf.OnUnitMoved(PlotUnit{2, 1, 0x10003}, {}, {});
    check(leaf.IsMet(), "ignore wrong serial and owner");
    leaf.OnUnitMoved(f.subject, {}, {});
    check(!leaf.IsMet(), "subject movement retests context");
    coord = {6, 5};
    f.conditions.unit_moved.Emit(PlotUnit{0, 9, f.unit.id}, {}, {});
    check(leaf.IsMet(), "matching component ID is sufficient");
    coord = {1, 1};
    leaf.OnNationalParkBuiltOrDestroyed(7, {0, 11});
    check(!leaf.IsMet(), "park invalidation ignores owner and location");
    coord = {6, 5};
    f.params.subject = f.params.context;
    auto triggered = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    triggered->triggered = true;
    f.params.definition = triggered;
    check(leaf.Initialize(f.params), "replace subscriptions");
    int notifications = 0;
    leaf.GetOnStateChanged().Subscribe([&](const auto*, GameEffects::RequirementState, GameEffects::RequirementState next) {
        check(next == GameEffects::RequirementState::MetOnce, "trigger state");
        ++notifications;
    });
    f.conditions.unit_moved.Emit(f.unit, {}, {});
    check(notifications == 2, "context and subject each invalidate even for the same unit");
    parks.park_removed.Emit(7, {0, 11});
    parks.park_constructed.Emit(7, {0, 11});
    check(notifications == 4 && !f.gameplay.calls && f.gameplay.seed == 77,
          "one callback per park signal and no gameplay draws");
}

} // namespace

int main() {
    try {
        park_data();
        lifecycle();
        ranking();
        park_tourism();
        registration();
        distances();
        unit_movement();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
