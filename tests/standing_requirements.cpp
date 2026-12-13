#include "c6/standing_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/tourism.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Side {
    initialization::Player player;
    score::Player score;
    PlayerView view{.player = player, .stats = &score};
    congress::Player congress;
    Treasury treasury;
    stats::Stats stats{treasury, congress};
    visibility::Instance visibility;
    Int tourism = 0;

    explicit Side(Int id) : treasury(id) {
        player.id = score.id = congress.id = id;
        visibility.Initialize(nullptr, id, 12, 2, false, false);
    }
};

struct Fixture {
    Side context{0}, subject{1};
    diplomacy::DiplomaticRelations relations{2};
    Int turn = 0;
    RelationQueries world{relations, turn, {}, [](Int) { return true; }};
    PlayerSignals signals;
    Parameters parameters{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                          std::make_shared<ModifierObject>(1)};
    Side& side(Int id) { return id == 0 ? context : subject; }
    PlayerQueries players{signals,
        [](const Object& obj) -> std::optional<Int> {
            if (!obj) return std::nullopt;
            return obj->instance_id;
        },
        [this](Int id) { return &side(id).view; }};
    StandingQueries data{world,
        [this](Int id) -> const stats::Stats& { return side(id).stats; },
        [this](Int id) -> visibility::Instance& { return side(id).visibility; },
        [this](Int id) { return side(id).tourism; }};

    void refresh() { world.started.Emit(&context.view); }
};

void standings() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    PlayerDiploVPLead victory(f.players, f.data);
    PlayerFavorLead favor(f.players, f.data);
    PlayerPillageLead pillage(f.players, f.data);
    PlayerTourismLead tourism(f.players, f.data);
    PlayerExplorationLead exploration(f.players, f.data, {.ratio_q8 = 512});
    for (SimpleRequirement* rule : std::array<SimpleRequirement*, 5>{
             &victory, &favor, &pillage, &tourism, &exploration}) {
        check(rule->Initialize(f.parameters) && !rule->IsMet(), "zero standings");
    }
    a.congress.victory_points_q8 = 2 * 256 + 255;
    b.congress.victory_points_q8 = 3 * 256;
    a.congress.favor = 1000;
    b.congress.favor = 1297;
    a.score.tiles_pillaged = 20;
    b.score.tiles_pillaged = 26;
    a.tourism = 300 * 256 + 255;
    b.tourism = 400 * 256;
    for (unsigned i = 0; i < 10; ++i) {
        if (i < 5) a.visibility.SetGroupRevealed(visibility::combined, i, true);
        b.visibility.SetGroupRevealed(visibility::combined, i, true);
    }
    f.world.started.Emit(&b.view);
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "subject turn ignored");
    f.refresh();
    check(favor.IsMet() && pillage.IsMet() && victory.IsMet() && tourism.IsMet() &&
          exploration.IsMet(), "context turn refreshes signed and unsigned measurements");
    b.congress.favor = 1296;
    b.score.tiles_pillaged = 25;
    b.congress.victory_points_q8--;
    b.tourism--;
    b.visibility.SetGroupRevealed(visibility::combined, 9, false);
    f.refresh();
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "Q8 defaults and integer thresholds");
    PlayerPillageLead reversed(f.players, f.data, {.ratio_q8 = -512});
    a.score.tiles_pillaged = 50;
    check(reversed.Initialize(f.parameters) && reversed.IsMet(), "negative ratio swaps sides");
    a.score.tiles_pillaged = -10;
    b.score.tiles_pillaged = 0;
    check(reversed.Test() == NotMet, "neither count is positive");
    PlayerTourismLead ratio(f.players, f.data, {.ratio_q8 = 512});
    a.tourism = 150 * 256 + 1;
    b.tourism = 300 * 256;
    check(ratio.Initialize(f.parameters) && !ratio.IsMet(), "tourism ratio retains fractions");
    b.tourism += 2;
    check(ratio.Test() == Met, "tourism ratio equality");
}

void live_tourism() {
    Fixture f;
    test::ConstructionFixture cities;
    cities.cities.BindPlotYields(cities.yields);
    tourism::Rules rules{cities.cities};
    auto& record = cities.cities.players[1].cities.try_emplace(45, WorkerCityID{1, 45},
        cities.grants.State(1).religion).first->second;
    tourism::City city{record, rules};
    record.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    record.turn.power.free_q8 = 100 * 256;
    tourism::Player home{0}, away{1, {&city, 1}};
    f.data.tourism = {&home, &away};
    PlayerTourismLead lead(f.players, f.data);
    check(lead.Initialize(f.parameters) && lead.IsMet(), "live green power reaches tourism threshold");
    record.queue.effects.delayed_death = true;
    f.refresh();
    check(!lead.IsMet(), "delayed city death removes tourism before next comparison");
}

void economy() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    PlayerIncomeLead income(f.players, f.data, {.ratio_q8 = 512});
    PlayerYieldLead yield(f.players, f.data, {.ratio_q8 = 512, .type = 2});
    PlayerMilitaryStrengthLead military(f.players, f.data, {.ratio_q8 = -384, .type = 1});
    check(income.Initialize(f.parameters) && yield.Initialize(f.parameters) &&
          military.Initialize(f.parameters) && !income.IsMet() && !yield.IsMet() &&
          !military.IsMet(), "empty economy");
    a.stats.history.strength[1] = 15;
    b.stats.history.strength[1] = 10;
    a.stats.yields_q8[2] = 4 * 256;
    b.stats.yields_q8[2] = 8 * 256 + 1;
    (void)a.treasury.DoTaxForGold({.tokens_q8 = 5 * 256});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256});
    f.world.started.Emit(nullptr);
    f.world.started.Emit(&b.view);
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "unrelated start");
    f.refresh();
    check(income.IsMet() && military.IsMet() && yield.IsMet(),
          "arithmetic shift of negative yield difference precedes abs");
    b.stats.yields_q8[2]--;
    a.stats.history.strength[1]--;
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256 - 1});
    f.refresh();
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "thresholds fail by one");
    PlayerIncomeLead zero(f.players, f.data);
    PlayerIncomeLead reversed(f.players, f.data, {.ratio_q8 = -512});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = -256});
    check(zero.Initialize(f.parameters) && !zero.IsMet() &&
          reversed.Initialize(f.parameters) && reversed.IsMet(), "negative income opposite a gain");
    a.stats.history.military = 35;
    a.stats.history.gold_strength = 10;
    b.stats.history.military = 30;
    PlayerMilitaryStrengthLead total(f.players, f.data, {.ratio_q8 = 307});
    check(total.Initialize(f.parameters) && total.IsMet(), "total military excludes gold strength");
    PlayerYieldLead bad(f.players, f.data);
    check(bad.Initialize(f.parameters) && !bad.IsMet(), "missing yield row");
}

struct Town {
    Map map{8, 6, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules rules{map, defs};
    City city{1, 0};
    CityCitizens citizens;
    CityBuildings buildings{{{0}}};
    CityBuildQueue queue;
    plot_yield::CityState state{{1, 9}, 0, &buildings};
    CityYields yields{city, citizens, queue, rules, state};
    score::CityView view{city, buildings};
    const CityYields* ptr = &yields;

    void bind(Side& side) {
        side.score.cities = {&view, 1};
        side.stats.cities = {&ptr, 1};
    }
};

void achievements() {
    Fixture f;
    Town a, b;
    a.bind(f.context);
    b.bind(f.subject);
    score::BuildingDefinition defs[]{{true}, {true}, {false}};
    f.context.score.building_definitions = f.subject.score.building_definitions = defs;
    a.buildings.entries = {{0}, {}, {2}};
    b.buildings.entries = {{0}, {}, {2}};
    PlayerBuiltWonder wonder(f.players, f.data, {.ratio_q8 = 512});
    PlayerBuiltWonder reversed(f.players, f.data, {.ratio_q8 = -256});
    check(wonder.GetTypeName() == "REQUIREMENT_PLAYER_BUILT_WONDER" &&
          wonder.Initialize(f.parameters) && !wonder.IsMet() &&
          reversed.Initialize(f.parameters) && reversed.IsMet(), "wonder ratio directions");
    WorkerCityID own{1, 3}, other{2, 3};
    b.buildings.entries[1].location = 1;
    f.signals.building.Emit(nullptr, 1, 1, true);
    f.signals.building.Emit(&own, 1, 256, true);
    f.signals.building.Emit(&own, 2, 1, true);
    f.signals.building.Emit(&other, 1, 1, true);
    check(!wonder.IsMet() && wonder.Test() == Met, "owner, wonder and low count byte");
    f.signals.building.Emit(&own, 1, 1, false);
    check(wonder.IsMet() && !reversed.IsMet(), "exact double");
    a.buildings.entries.clear();
    b.buildings.entries.clear();
    wonder.OnBuildingCompleted(own);
    check(!wonder.IsMet(), "neither side has a wonder");

    great_people::GreatPeople game;
    game.classes.resize(1);
    game.individuals = {{-1, 2}, {0, 2}};
    game.present = {{0, -1, 1, 2, 17}};
    great_people::Player owner{.id = 0, .alive = true, .can_earn_great_people = true,
        .has_spawn_location = [](Int) { return true; }};
    great_people::GreatPeoplePoints points(game, &owner);
    f.data.people = &game;
    f.data.points[0] = &points;
    PlayerCanEverEarnGreatPersonClass eligible(f.players, f.data, {.type = 0});
    PlayerGotGreatPerson count(f.players, f.data, {.minimum_q8 = 511, .ratio_q8 = 512});
    PlayerGotGreatPerson negative(f.players, f.data, {.ratio_q8 = -256});
    f.context.score.great_people = f.subject.score.great_people = &game.past;
    check(eligible.GetTypeName() == "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS" &&
          count.GetTypeName() == "REQUIREMENT_PLAYER_GOT_GREAT_PERSON" &&
          eligible.Initialize(f.parameters) && eligible.IsMet() &&
          count.Initialize(f.parameters) && !count.IsMet() &&
          negative.Initialize(f.parameters) && !negative.IsMet(), "availability and empty timeline");
    game.past.timeline = {{0, 0}, {0, 1}};
    check(negative.Test() == NotMet, "default minimum delta one");
    game.past.timeline.push_back({0, 1});
    owner.has_spawn_location = [](Int) { return false; };
    StandingUnit foreign{2, false, 0}, unit{1, false, 1};
    f.data.great_person.Emit(nullptr, 0, 0, 0);
    check(eligible.IsMet() && !count.IsMet(), "null creation");
    f.data.great_person.Emit(&unit, 0, 0, 0);
    check(eligible.IsMet() && eligible.Test() == NotMet && count.IsMet(), "class from unit, count from history");
    game.past.timeline = {{0, 0}, {0, 0}, {0, 1}};
    f.data.great_person.Emit(&foreign, 0, 0, 0);
    check(!eligible.IsMet() && count.IsMet() && !negative.IsMet(), "any owner triggers class availability only");
    count.OnGreatPersonGained(unit);
    negative.OnGreatPersonGained(unit);
    check(!count.IsMet() && negative.IsMet(), "negative ratio");
    owner.has_spawn_location = [](Int) { return true; };
    eligible.OnGreatPersonCreated(&foreign);
    check(eligible.IsMet(), "spawn restored");

    PlayerHasAtLeastNumMilitaryUnits troops(f.players, f.data, {.minimum_q8 = 511});
    check(troops.GetTypeName() == "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS" &&
          troops.Initialize(f.parameters) && !troops.IsMet(), "military threshold");
    combat::MeleeUnit melee;
    stats::Unit roster[]{{melee, 0, 2, 5}};
    f.context.stats.units = roster;
    StandingUnit military{0, true}, civilian{0, false}, opponent{1, true};
    f.data.created.Emit(nullptr, nullptr);
    f.data.created.Emit(&civilian, nullptr);
    f.data.created.Emit(&opponent, &own);
    check(!troops.IsMet() && troops.Test() == Met, "combat and context owner filters");
    f.data.created.Emit(&military, nullptr);
    check(troops.IsMet(), "ranged unit counted");
    melee.delayed_death = true;
    f.data.destroyed.Emit(&military);
    check(!troops.IsMet(), "delayed death removed");
    melee.delayed_death = false;
    troops.OnUnitCreatedOrDestroyed(&military);
    check(troops.IsMet(), "direct refresh");
}

void walls() {
    Fixture f;
    Town town;
    town.bind(f.subject);
    town.buildings.entries = {{0, 0, true}, {}, {0}, {0}};
    research::GameTechs techs;
    civics::GameCulture civics;
    techs.definitions = {{1}};
    civics.definitions = {{1}};
    techs.nodes = {{0}};
    civics.nodes = {{0}};
    research::PlayerTechs tech(techs);
    civics::PlayerCulture culture(civics);
    tech.acquired = {true};
    culture.acquired = {false};
    f.context.view.techs = &tech;
    f.context.view.culture = &culture;
    f.players.technologies = &techs;
    f.players.civics = &civics;
    WallDefinition defs[]{{0, 100}, {1, 50, 0, 0}, {2, 0}, {3, {}}};
    auto high = std::make_shared<PlayerWallThreshold>(f.players, f.data, 384);
    auto low = std::make_shared<PlayerWallThreshold>(f.players, f.data, 384, false);
    auto equal = std::make_shared<PlayerWallThreshold>(f.players, f.data, 512);
    auto below = std::make_shared<PlayerWallThreshold>(f.players, f.data, 512, false);
    check(high->GetTypeName() == "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD" &&
          high->Initialize(f.parameters) && !high->IsMet() && low->Initialize(f.parameters) &&
          !low->IsMet(), "empty definitions");
    f.data.walls = defs;
    WorkerCityID subject{1, 1}, context{0, 1};
    f.signals.built.Emit(&context, true);
    check(!high->IsMet() && high->Test() == Met, "context city does not invalidate");
    f.signals.built.Emit(&subject, false);
    check(high->IsMet() && !low->IsMet() && equal->Initialize(f.parameters) && !equal->IsMet() &&
          below->Initialize(f.parameters) && !below->IsMet(), "one unlocked type, strict equality");
    culture.acquired[0] = true;
    f.data.building_pillaged.Emit(&subject, 0, true);
    check(!high->IsMet() && low->IsMet(), "pillaged building counts, both prerequisites met");
    tech.acquired[0] = false;
    f.signals.destroyed.Emit(nullptr);
    f.signals.building.Emit(nullptr, 0, 0, true);
    f.data.building_destroyed.Emit(nullptr, 0, 0, true);
    f.data.building_pillaged.Emit(nullptr, 0, true);
    check(!high->IsMet(), "missing event cities ignored");
    f.signals.building.Emit(&subject, 2, 0, false);
    check(high->IsMet(), "tech prerequisite checked, any building triggers");
    town.buildings.entries[1].location = 1;
    f.signals.building.Emit(&subject, 1, 1, true);
    check(equal->IsMet(), "locked types still count in the numerator");
    town.buildings.entries[0].location = -1;
    f.data.building_destroyed.Emit(&subject, 0, -1, true);
    check(!equal->IsMet() && high->IsMet(), "removal recount");
    defs[0].hit_points = -1;
    high->OnBuildingPillageChanged(&subject, 1, false);
    check(!high->IsMet() && low->Test() == NotMet, "no available type");
    defs[0].hit_points = 100;
    high->OnBuildingConstructed(&subject, 0, 1, true);
    check(high->IsMet(), "direct construction");
    f.subject.score.cities = {};
    f.signals.destroyed.Emit(&subject);
    check(!high->IsMet() && !low->IsMet(), "no cities");
    town.bind(f.subject);
    high->OnCityBuilt(&subject);
    check(high->IsMet(), "direct foundation");
    town.buildings.entries.clear();
    high->OnBuildingDestroyed(&subject, 1, 1, false);
    low->OnCityDestroyed(&subject);
    check(!high->IsMet() && low->IsMet(), "zero built");
    high.reset();
    f.signals.built.Emit(&subject, true);
}

void cities() {
    Fixture f;
    Town a, b;
    WorkerCityID own{0, 11}, other{1, 23}, foreign{2, 9};
    PlayerHappinessLead happiness(f.players, f.data, {.ratio_q8 = 384});
    PlayerPopulationLead population(f.players, f.data, {.ratio_q8 = -512});
    check(happiness.Initialize(f.parameters) && population.Initialize(f.parameters) &&
          !happiness.IsMet() && !population.IsMet(), "unsettled players");
    a.bind(f.context);
    b.bind(f.subject);
    a.city.population = 10;
    b.city.population = 5;
    f.signals.built.Emit(nullptr, true);
    check(!population.IsMet(), "null city ignored");
    f.signals.built.Emit(&foreign, false);
    check(population.IsMet(), "any new city refreshes population");
    a.city.population = 9;
    f.data.population.Emit(&other, -1);
    check(!population.IsMet(), "population changed");
    a.yields.happiness = Happiness::Content;
    b.yields.happiness = Happiness::Ecstatic;
    f.signals.building.Emit(&foreign, 0, 0, false);
    check(!happiness.IsMet(), "third party building ignored");
    f.signals.building.Emit(&own, 0, 0, false);
    check(happiness.IsMet(), "context construction");
    b.yields.happiness = Happiness::Happy;
    f.data.building_destroyed.Emit(&other, 0, 0, false);
    check(!happiness.IsMet(), "subject destruction");
    b.yields.happiness = Happiness::Ecstatic;
    f.data.building_pillaged.Emit(&other, 0, true);
    check(happiness.IsMet(), "pillage");
    f.subject.score.cities = {};
    f.data.district_constructed.Emit(&own, false);
    check(!happiness.IsMet(), "district refresh after losing final city");
    b.bind(f.subject);
    f.data.district_destroyed.Emit(&other);
    check(happiness.IsMet(), "district destruction");
    std::array views{b.view, b.view};
    f.subject.score.cities = views;
    check(happiness.Test() == NotMet, "happiness uses per-city averages");
}
}

int main() {
    try {
        standings();
        live_tourism();
        economy();
        cities();
        achievements();
        walls();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerBuiltWonder
// XP2 test 0x2517500
void test_0x2517500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2517500";
}
// XP2 test 0x237c1a0
void test_0x237c1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c1a0";
}
// XP2 test 0x237c200
void test_0x237c200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c200";
}
// XP2 test 0x237c060
void test_0x237c060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass
// XP2 test 0x25bbba0
void test_0x25bbba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bbba0";
}
// XP2 test 0x23b8350
void test_0x23b8350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8350";
}
// XP2 test 0x23b83b0
void test_0x23b83b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b83b0";
}
// XP2 test 0x23b8230
void test_0x23b8230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDiploVPLead
// XP2 test 0x262eca0
void test_0x262eca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x262eca0";
}
// XP2 test 0x23f2910
void test_0x23f2910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2910";
}
// XP2 test 0x23f2970
void test_0x23f2970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2970";
}
// XP2 test 0x23f2760
void test_0x23f2760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2760";
}
// XP2 test 0x23f2770
void test_0x23f2770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerExplorationLead
// XP2 test 0x251be00
void test_0x251be00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x251be00";
}
// XP2 test 0x237e900
void test_0x237e900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237e900";
}
// XP2 test 0x237e960
void test_0x237e960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237e960";
}
// XP2 test 0x237e750
void test_0x237e750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237e750";
}
// XP2 test 0x237e760
void test_0x237e760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237e760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFavorLead
// XP2 test 0x262f4b0
void test_0x262f4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x262f4b0";
}
// XP2 test 0x23f2ca0
void test_0x23f2ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2ca0";
}
// XP2 test 0x23f2d00
void test_0x23f2d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2d00";
}
// XP2 test 0x23f2af0
void test_0x23f2af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2af0";
}
// XP2 test 0x23f2b00
void test_0x23f2b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotGreatPerson
// XP2 test 0x25bfe00
void test_0x25bfe00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bfe00";
}
// XP2 test 0x23bb240
void test_0x23bb240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb240";
}
// XP2 test 0x23bb2a0
void test_0x23bb2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb2a0";
}
// XP2 test 0x23bb0b0
void test_0x23bb0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHappinessLead
// XP2 test 0x25c0630
void test_0x25c0630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c0630";
}
// XP2 test 0x23bb7f0
void test_0x23bb7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb7f0";
}
// XP2 test 0x23bb8e0
void test_0x23bb8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb8e0";
}
// XP2 test 0x23bb420
void test_0x23bb420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb420";
}
// XP2 test 0x23bb430
void test_0x23bb430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits
// XP2 test 0x251f4b0
void test_0x251f4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x251f4b0";
}
// XP2 test 0x237fb40
void test_0x237fb40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237fb40";
}
// XP2 test 0x237fbc0
void test_0x237fbc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237fbc0";
}
// XP2 test 0x237f970
void test_0x237f970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIncomeLead
// XP2 test 0x252bd30
void test_0x252bd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252bd30";
}
// XP2 test 0x2385b20
void test_0x2385b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385b20";
}
// XP2 test 0x2385b80
void test_0x2385b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385b80";
}
// XP2 test 0x2385970
void test_0x2385970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385970";
}
// XP2 test 0x2385980
void test_0x2385980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMilitaryStrengthLead
// XP2 test 0x2534770
void test_0x2534770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2534770";
}
// XP2 test 0x23880e0
void test_0x23880e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23880e0";
}
// XP2 test 0x2388140
void test_0x2388140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388140";
}
// XP2 test 0x2387ed0
void test_0x2387ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387ed0";
}
// XP2 test 0x2387ee0
void test_0x2387ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPillageLead
// XP2 test 0x25d0120
void test_0x25d0120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d0120";
}
// XP2 test 0x23c2980
void test_0x23c2980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2980";
}
// XP2 test 0x23c29e0
void test_0x23c29e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c29e0";
}
// XP2 test 0x23c27d0
void test_0x23c27d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c27d0";
}
// XP2 test 0x23c27e0
void test_0x23c27e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c27e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPopulationLead
// XP2 test 0x25d0930
void test_0x25d0930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d0930";
}
// XP2 test 0x23c2d60
void test_0x23c2d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2d60";
}
// XP2 test 0x23c2de0
void test_0x23c2de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2de0";
}
// XP2 test 0x23c2b20
void test_0x23c2b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2b20";
}
// XP2 test 0x23c2b30
void test_0x23c2b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c2b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTourismLead
// XP2 test 0x25d19c0
void test_0x25d19c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d19c0";
}
// XP2 test 0x23c3650
void test_0x23c3650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c3650";
}
// XP2 test 0x23c36b0
void test_0x23c36b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c36b0";
}
// XP2 test 0x23c34a0
void test_0x23c34a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c34a0";
}
// XP2 test 0x23c34b0
void test_0x23c34b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c34b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWallThreshold
// XP2 test 0x25d21c0
void test_0x25d21c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d21c0";
}
// XP2 test 0x23c4240
void test_0x23c4240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4240";
}
// XP2 test 0x23c4330
void test_0x23c4330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4330";
}
// XP2 test 0x23c3830
void test_0x23c3830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c3830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerYieldLead
// XP2 test 0x2539250
void test_0x2539250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2539250";
}
// XP2 test 0x2389c10
void test_0x2389c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389c10";
}
// XP2 test 0x2389c70
void test_0x2389c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389c70";
}
// XP2 test 0x2389a30
void test_0x2389a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389a30";
}
// XP2 test 0x2389a40
void test_0x2389a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389a40";
}
#endif // XP2 scaffold
