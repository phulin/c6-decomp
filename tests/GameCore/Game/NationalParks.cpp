#include "GameCore/Game/NationalParks.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/City/Culture.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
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
    GameCore::XP2::Game::Instance registry{context, [&](Components::Group group, std::string_view name) -> Components::Factory {
        if (group == Components::Group::game && name == "GameNationalParks")
            return [this] { return GameCore::Game::NationalParks::CreateComponent(builder); };
        return [] { return std::make_unique<Components::Component>(); };
    }};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(1),
                      std::make_shared<ModifierObject>(2)};
    PlotUnit unit{0, 1, 0x10003}, subject{1, 1, 0x10003};
    PlotArguments args{};
    PlotConditions conditions{terrain, {}};

    Fixture() {
        registry.RegisterComponents();
        check(!GameCore::Game::NationalParks::Get(registry) && !GameCore::Game::NationalParks::Edit(registry), "no manager before creation");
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

void lifecycle() {
    Fixture f;
    GameCore::Game::NationalParks separate{f.builder};
    check(!separate.game && separate.parks.empty(), "fresh manager");
    auto& parks = f.parks();
    check(&parks.world == &f.builder && !parks.game && !parks.GetCount(), "created component");
    parks.ChangeTourismNationalParksModifier(0, 100);
    int removals = 0;
    parks.removed = [&](int, PlotCoord) { ++removals; };
    const auto verify_clear = [&] {
        check(!parks.GetCount() && !f.tile.national_park && !removals &&
              parks.game == &f.game && parks.GetTourismNationalParksModifier(0) == 512,
              "lifecycle clears just the park list and its mirror");
    };
    parks.DesignatePark(0, f.p->location);
    parks.Initialize();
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
    check(parks.CloserCity(base, west.key, east.key) && !parks.CloserCity(base, east.key, west.key),
          "distance wraps horizontally");
    east.identity.location = {1, 6};
    check(!parks.CloserCity(base, west.key, east.key) && !parks.CloserCity(base, east.key, west.key),
          "live distance ties");
    parks.nearby_cities = 1;
    parks.ApplyNationalParkAmenityToNearbyCities(0, base, f.city);
    check(west.growth.amenities.national_parks == 1 && !east.growth.amenities.national_parks,
          "small equal-distance group retains recycled slot order");
    for (unsigned i = 3; i <= 29; ++i) add_city(i, {1, 6});
    parks.DesignatePark(0, base.location);
    parks.ComputeParkAmenitiesForPlayer(0);
    check(!west.growth.amenities.national_parks && f.cities.players.at(0).cities.at(29).growth.amenities.national_parks == 1,
          "29 tied cities partition before final sort");
}

void park_tourism() {
    Fixture f;
    auto& parks = f.parks();
    parks.DesignatePark(0, f.p->location);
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
    check(culture.locations == std::vector<Simulation::Civics::TourismLocation>{{f.neighbor(1)->index, 7}, {f.p->index, 16}},
          "player records live city output before live parks");
    f.harvest.impassable_terrain.insert(0);
    f.harvest.OnTerrainOrFeatureChanged(*f.p);
    check(!parks.GetCount() && !f.tile.national_park && city.GetNonreligiousTourism() == 7,
          "impassable terrain clears registered park and city tourism");
    culture.locations.clear();
    culture.RecordTourism(world);
    check(culture.locations == std::vector<Simulation::Civics::TourismLocation>{{f.neighbor(1)->index, 7}}, "only live district tourism remains");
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
