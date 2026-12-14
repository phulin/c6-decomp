#include "c6/city_requirements.hpp"
#include "c6/requirements/game_effects_requirements_player_district_threshold.hpp"
#include "c6/requirements/game_effects_requirements_player_type_matches.hpp"
#include "requirement_fixture.hpp"
#include "c6/player_requirements.hpp"
#include "c6/district_placement.hpp"
#include "c6/eras.hpp"
#include "c6/congress.hpp"
#include "construction_fixture.hpp"
#include "c6/policies.hpp"
#include "c6/production.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
namespace init = c6::initialization;
using Int = std::int32_t;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Game>
Game tree() {
    Game game;
    game.definitions = {{10}, {20}, {30}, {40}, {50}};
    game.nodes = {{0}, {1}, {2}, {3}, {4}};
    game.definitions[1].prerequisites = {0};
    game.definitions[2].prerequisites = {0};
    game.definitions[3].prerequisites = {1, 2, 1};
    game.nodes[3].prerequisites = {4}; // Randomized live tree differs from definitions.
    return game;
}

struct Fixture : init::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map;
    init::Initializer game{config, processor, gameplay, map, *this};
    great_people::GreatPeople people;
    research::GameTechs techs = tree<research::GameTechs>();
    civics::GameCulture culture = tree<civics::GameCulture>();
    score::Eras scores;
    eras::GameEras world{game, people, techs, culture, scores};
    init::Player a, b, other;
    research::PlayerTechs science_a{techs}, science_b{techs};
    civics::PlayerCulture civics_a{culture}, civics_b{culture};
    ProjectStats projects{{0, 0}};
    policies::Rules rules;
    policies::PlayerPolicies policy_a{rules}, policy_b{rules};
    PlayerView context{a, &science_a, &civics_a, nullptr, &policy_a};
    PlayerView subject{b, &science_b, &civics_b, &projects, &policy_b};
    PlayerView unrelated{other};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries queries{signals,
        [](const Object& o) -> std::optional<Int> {
            if (!o) return std::nullopt;
            return o->instance_id;
        },
        [this](Int id) -> const PlayerView* {
            if (id == 0) return &context;
            return id == 1 ? &subject : nullptr;
        }, &techs, &culture, &config,
        [this](const Object& o) { return o == params.context ? &world : nullptr; }};

    Fixture() { a.id = 0; b.id = 1; other.id = 2; }
    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, std::uint32_t) override {}
};

void constants() {
    Fixture f;
    auto& a = f.config.slots[0];
    auto& b = f.config.slots[1];
    a.level = init::free_cities;
    b.level = init::major;
    PlayerIsMinor minor(f.queries);
    check(minor.GetTypeName() == "REQUIREMENT_PLAYER_IS_MINOR" && minor.Initialize(f.params) &&
          minor.GetState() == NeverMet, "major subject takes precedence");
    b.level = init::barbarian;
    check(minor.Initialize(f.params) && !minor.IsMet(), "barbarian excluded");
    b.level = init::free_cities;
    check(minor.Initialize(f.params) && minor.IsMet(), "non-major non-barbarian accepted");
    b.level = init::major;
    check(minor.IsMet(), "initialization is a snapshot");
    auto p = f.params;
    p.subject = std::make_shared<ModifierObject>(2);
    check(minor.Initialize(p) && !minor.IsMet(), "unresolved subject interface prevents fallback");
    p.subject.reset();
    check(minor.Initialize(p) && minor.IsMet(), "missing subject interface falls back to context");
    p.context.reset();
    check(minor.Initialize(p) && !minor.IsMet(), "missing both");
    PlayerIsTeamMember member(f.queries, [&](const Object& o) -> std::optional<Int> {
        if (o == f.params.context) return 3;
        return {};
    });
    b.team = 3;
    check(member.GetTypeName() == "REQUIREMENT_PLAYER_IS_TEAM_MEMBER" &&
          member.Initialize(f.params) && member.IsMet(), "configured team match");
    b.team = 4;
    check(member.Initialize(f.params) && !member.IsMet(), "different team");
    p = f.params;
    p.context = p.subject;
    check(member.Initialize(p) && !member.IsMet(), "missing team interface");
    PlayerOwnsObject owner(f.queries);
    check(owner.GetTypeName() == "REQUIREMENT_PLAYER_OWNS_OBJECT" && owner.Initialize(f.params) &&
          !owner.IsMet(), "different player IDs");
    p.context = std::make_shared<ModifierObject>(1);
    check(owner.Initialize(p) && owner.IsMet(), "different wrappers for same player");
    p.subject.reset();
    check(owner.Initialize(p) && !owner.IsMet(), "missing object");
    congress::Emergency event;
    event.target = 2;
    PlayerIsEmergencyTarget target(f.queries, [&](const Object& o) {
        return o == f.params.context ? &event : nullptr;
    });
    check(target.GetTypeName() == "REQUIREMENT_PLAYER_IS_EMERGENCY_TARGET" &&
          target.Initialize(f.params) && !target.IsMet(), "target differs");
    p = f.params;
    p.subject = std::make_shared<ModifierObject>(2);
    check(target.Initialize(p) && target.IsMet(), "target compares interface ID without live player");
    p.context.reset();
    check(target.Initialize(p) && !target.IsMet(), "missing emergency");
}

void progress() {
    Fixture f;
    PlayerHasCivic civic(f.queries, 3);
    PlayerHasTechnology tech(f.queries, 3);
    check(tech.Initialize(f.params) && civic.Initialize(f.params) &&
          tech.Test() == NotMet && civic.Test() == NotMet, "new research");
    f.science_b.progress_q8 = {255, 257, 511, 767, 12000};
    f.civics_b.progress_q8 = {256, 511, 512, 768, 12500};
    f.culture.nodes[1].cost_q8 = 30 * 256;
    Int current = 0, total = 0;
    check(tech.GetProgress(current, total) && current == 4 && total == 100,
          "tech diamond, per-node rounding, ignore shuffled edge");
    check(civic.GetProgress(current, total) && current == 7 && total == 110,
          "civic diamond, adjusted cost");
    f.techs.definitions[0].prerequisites = {3};
    f.culture.definitions[0].prerequisites = {3};
    check(tech.GetProgress(current, total) && current == 4 && total == 100 &&
          civic.GetProgress(current, total) && current == 7 && total == 110, "cycle");
    f.science_b.acquired[3] = f.civics_b.acquired[3] = true;
    f.signals.civic.Emit(&f.context, 3);
    f.signals.technology.Emit(&f.context, 3);
    civic.OnCivicCompleted(f.subject, 2);
    tech.OnTechnologyResearched(f.subject, 2);
    check(!tech.IsMet() && !civic.IsMet(), "unrelated player or prerequisite");
    f.signals.civic.Emit(&f.subject, 3);
    f.signals.technology.Emit(&f.subject, 3);
    check(tech.GetState() == AlwaysMet && civic.GetState() == AlwaysMet, "acquired");
    PlayerHasCivic invalid(f.queries, -1);
    PlayerHasTechnology unknown(f.queries, -1);
    current = 47;
    total = 76;
    check(invalid.Initialize(f.params) && unknown.Initialize(f.params) &&
          !invalid.GetProgress(current, total) && !unknown.GetProgress(current, total) &&
          current == 47 && total == 76 && invalid.Test() == NotMet && unknown.Test() == NotMet,
          "missing definition leaves outputs untouched");
    f.params.subject = std::make_shared<ModifierObject>(8);
    check(civic.Initialize(f.params) && civic.Test() == NotMet && !tech.Initialize(f.params),
          "civic only needs interface");
    f.params.subject.reset();
    check(!civic.Initialize(f.params) && !tech.Initialize(f.params), "missing interface");
}

void differential() {
    Fixture f;
    f.civics_a.repeated = f.science_b.repeated = 20;
    PlayerFinishedResearch tied(f.queries), ahead(f.queries, 511), behind(f.queries, -1);
    check(tied.Initialize(f.params) && ahead.Initialize(f.params) && behind.Initialize(f.params) &&
          tied.Test() == NotMet && ahead.Test() == NotMet && behind.Test() == NotMet, "empty trees");
    f.science_b.acquired[1] = true;
    f.signals.technology.Emit(nullptr, 1);
    f.signals.technology.Emit(&f.unrelated, 1);
    check(!ahead.IsMet(), "foreign signal");
    f.signals.technology.Emit(&f.subject, 1);
    check(ahead.IsMet() && !tied.IsMet() && !behind.IsMet(), "subject ahead");
    f.civics_a.acquired[1] = true;
    f.signals.civic.Emit(nullptr, 1);
    f.signals.civic.Emit(&f.unrelated, 1);
    check(!tied.IsMet(), "foreign civic");
    f.signals.civic.Emit(&f.context, 1);
    check(!ahead.IsMet() && tied.IsMet() && !behind.IsMet(), "nonzero tie");
    f.science_a.acquired[0] = true;
    behind.OnTechnologyResearched(f.context, 0);
    check(behind.IsMet() && tied.Test() == Met, "negative threshold");
    f.civics_b.acquired[2] = true;
    behind.OnCivicCulturevated(f.subject, 2);
    check(!behind.IsMet(), "subject catches up");
}

void projects() {
    Fixture f;
    PlayerHasCompletedProject first(f.queries, 1), two(f.queries, 1, 767), missing(f.queries, -1);
    c6::test::CheckFreshRequirement(first);
    check(first.Initialize(f.params) && two.Initialize(f.params) && missing.Initialize(f.params) &&
          first.Test() == NotMet && missing.Test() == NeverMet, "project definition");
    WorkerCityID own{1, 45}, foreign{0, 13};
    f.projects.ProjectAdvanced(1);
    f.signals.project.Emit(nullptr, 1);
    f.signals.project.Emit(&foreign, 1);
    f.signals.project.Emit(&own, 0);
    check(!first.IsMet(), "wrong project or owner");
    f.signals.project.Emit(&own, 1);
    check(first.GetState() == AlwaysMet && two.GetState() == NotMet, "minimum completions");
    f.projects.ProjectAdvanced(1);
    two.OnProjectAdvanced(1, 1);
    check(two.GetState() == AlwaysMet, "second completion");
    f.params.subject.reset();
    check(!first.Initialize(f.params), "project missing interface");
}

void configuration() {
    Fixture f;
    f.a.difficulty = 3;
    f.b.difficulty = 5;
    PlayerHandicapAtOrAbove equal(f.queries, 3), higher(f.queries, 4), absent(f.queries, -1);
    check(equal.Initialize(f.params) && higher.Initialize(f.params) && absent.Initialize(f.params) &&
          f.context.GetHandicap() == 3 && equal.Test() == AlwaysMet && higher.Test() == NeverMet &&
          absent.Test() == NeverMet, "handicap uses context");
    PlayerIsHuman human(f.queries);
    const SimpleRequirement& leaf = human;
    f.config.slots[1].SetAsAI();
    check(leaf.IsEphemeral() && human.Initialize(f.params) && human.Test() == NotMet, "ephemeral");
    f.config.slots[1].SetAsHuman();
    f.signals.connected.Emit(0);
    check(!human.IsMet() && f.subject.IsHuman(f.config), "other connection");
    f.signals.connected.Emit(1);
    check(human.IsMet(), "subject connected");
    f.config.slots[1].SetAsAI();
    f.signals.disconnected.Emit(0);
    check(human.IsMet(), "other disconnection");
    f.signals.disconnected.Emit(1);
    check(!human.IsMet(), "subject disconnected");
    f.config.fallback.SetAsHuman();
    f.b.id = 64;
    check(f.subject.IsHuman(f.config), "configuration fallback");
    f.params.subject.reset();
    check(human.Initialize(f.params) && human.Test() == NotMet, "no player interface");
}

void governments() {
    Fixture f;
    PlayerHasSameGovernment same(f.queries);
    check(same.Initialize(f.params) && same.Test() == Met, "two unset governments");
    f.policy_a.current = 7;
    f.signals.government.Emit(&f.unrelated, 7);
    check(same.IsMet(), "foreign government");
    f.signals.government.Emit(&f.context, -1);
    check(!same.IsMet(), "context changed, ignore payload");
    f.policy_b.current = 7;
    same.OnGovernmentChanged(f.subject, 0);
    check(same.IsMet(), "subject changed");
    f.params.context.reset();
    check(same.Initialize(f.params) && same.Test() == NotMet, "no context");
}

void ages() {
    Fixture f;
    f.world.golden = {true, false};
    f.world.dark = {false, true};
    PlayerHasDarkAge dark(f.queries);
    PlayerHasGoldenAge golden(f.queries);
    check(dark.Initialize(f.params) && golden.Initialize(f.params) &&
          dark.Test() == Met && golden.Test() == NotMet, "subject ages");
    f.world.golden[1] = true;
    f.world.dark[1] = false;
    f.signals.golden.Emit(2, true);
    f.signals.dark.Emit(2, false);
    check(!golden.IsMet() && dark.IsMet(), "other age");
    f.signals.golden.Emit(0, false);
    f.signals.dark.Emit(0, true);
    check(golden.IsMet() && !dark.IsMet(), "context age refresh reads live subject");
    f.world.golden[1] = false;
    f.world.dark[1] = true;
    golden.OnPlayerGoldenAgeChanged(1, true);
    dark.OnPlayerDarkAgeChanged(1, false);
    check(!golden.IsMet() && dark.IsMet(), "subject age refresh");
    f.queries.game = {};
    PlayerHasDarkAge no_game(f.queries);
    check(no_game.Initialize(f.params) && no_game.Test() == NotMet, "missing game");
}
void city_count() {
    Fixture f;
    City city{1, 0};
    CityBuildings buildings;
    score::CityView cities[]{{city, buildings}};
    score::Player stats;
    f.context.stats = &stats;
    WorkerCityID a{0, 99}, b{1, 52}, c{2, 41};
    PlayerHasAtLeastNumCities one(f.queries, 511), zero(f.queries);
    check(one.Initialize(f.params) && !one.IsMet() && zero.Initialize(f.params) && zero.IsMet(),
          "city count and default threshold");
    stats.cities = cities;
    f.signals.built.Emit(&b, true);
    check(!one.IsMet(), "subject built a city");
    f.signals.built.Emit(&a, false);
    check(one.IsMet(), "context built a city");
    stats.cities = {};
    f.signals.destroyed.Emit(&a);
    check(one.IsMet(), "context city destroyed");
    f.signals.destroyed.Emit(&b);
    check(!one.IsMet(), "subject city destroyed");
    stats.cities = cities;
    f.signals.occupied.Emit(1, &a);
    f.signals.occupied.Emit(0, &c);
    check(!one.IsMet(), "occupation requires context and subject");
    f.signals.occupied.Emit(0, &b);
    check(one.IsMet(), "occupation refresh");
    stats.cities = {};
    f.signals.last_occupied.Emit(0, &b);
    check(!one.IsMet(), "last occupation refresh");
    f.params.subject = f.params.context;
    check(one.Initialize(f.params), "same player on both sides");
    stats.cities = cities;
    one.OnCityOccupied(0, &c);
    check(one.IsMet(), "subject is previous owner");
}

void construction() {
    Fixture f;
    test::ConstructionFixture city;
    f.params.subject = f.params.context;
    BuildingCompletion completion{city.city.buildings, 0};
    BuildingDefinition definition{.completion = &completion};
    BuildingProduction catalog{{&definition, 1}};
    city.queue.effects.buildings = &catalog;
    PlayerBuildingProduction buildings;
    CityBuildQueue* queues[] = {&city.queue};
    buildings.cities = queues;
    f.context.buildings = &buildings;
    PlayerHasBuilding building(f.queries, 0), invalid(f.queries, -1);
    city.city.buildings.entries[0].location = -1;
    check(building.Initialize(f.params) && !building.IsMet() &&
          invalid.Initialize(f.params) && !invalid.IsMet(), "absent building");
    city.city.buildings.entries[0].location = 17;
    WorkerCityID other{1, 42};
    f.signals.building.Emit(nullptr, 0, 1, true);
    f.signals.building.Emit(&other, 0, 1, true);
    f.signals.building.Emit(&city.city.key, 0, 256, true);
    check(!building.IsMet() && building.Test() == AlwaysMet, "building event tests low byte");
    f.signals.building.Emit(&city.city.key, 5, 257, false);
    check(building.GetState() == AlwaysMet && invalid.Test() == NotMet,
          "any qualifying building event for this owner");
    std::array<ZoningDefinition, 2> types{};
    PlayerDistrictProduction player{types, {1, 1}};
    plot_yield::DistrictState state{1};
    DistrictWork entry{state, 10};
    DistrictProduction work{player, city.yields, {&entry}};
    district_placement::World world{city.world, types};
    city.queue.effects.districts = &work;
    f.context.districts = &world;
    PlayerHasDistrict district(f.queries, 1), unknown(f.queries, -1);
    check(district.Initialize(f.params) && !district.IsMet() &&
          unknown.Initialize(f.params) && !unknown.IsMet(), "unfinished district");
    state.complete = state.pillaged = true;
    check(district.Test() == NotMet, "pillaged district");
    state.pillaged = false;
    f.signals.district.Emit(1, true);
    check(!district.IsMet(), "different district owner");
    f.signals.district.Emit(0, false);
    check(district.GetState() == AlwaysMet && !unknown.IsMet(), "complete district");
}

void maya() {
    Fixture f;
    auto def = std::make_shared<Definition>();
    def->arguments = {{"CivilizationType", "CIVILIZATION_MAYA"}};
    f.params.definition = def;
    auto& subject = f.config.slots[1];
    subject.civilization = init::MakeHash("CIVILIZATION_MAYA");
    f.config.civilizations[subject.civilization] = 4;
    const auto leader = init::MakeHash("LEADER_LADY_SIX_SKY");
    f.config.leaders[leader] = 1;
    PlayerTypeMatches leaf(f.queries);
    check(leaf.Initialize(f.params) && leaf.GetState() == AlwaysMet, "Maya subject");
    subject.civilization = 0;
    check(leaf.IsMet() && leaf.OnInitialize(f.params) && leaf.GetState() == NeverMet,
          "snapshot changes only when initialized");
    subject.civilization = init::MakeHash("CIVILIZATION_MAYA");
    def->arguments.emplace_back("LeaderType", "LEADER_LADY_SIX_SKY");
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "require both filters");
    subject.leader = leader;
    check(leaf.Initialize(f.params) && leaf.IsMet(), "both match");
    def->arguments = {{"LeaderType", "UNKNOWN"}};
    check(leaf.Initialize(f.params) && leaf.IsMet(), "unresolved definition yields wildcard");
    f.params.subject = std::make_shared<ModifierObject>(2);
    check(leaf.Initialize(f.params) && leaf.GetState() == NeverMet, "interface without live player");
    f.params.subject.reset();
    check(!leaf.Initialize(f.params) && leaf.GetState() == NeverMet, "no subject interface leaves state alone");
}

void district_threshold() {
    Fixture f;
    CitySignals cities;
    score::DistrictDefinition types[]{{true}, {false}};
    score::District districts[]{{0, true, true}, {0, true, false}, {0, true, false},
                                {1, true, false}, {0, false, false}};
    score::Player stats;
    stats.district_definitions = types;
    stats.districts = districts;
    f.subject.stats = &stats;
    auto def = std::make_shared<Definition>();
    f.params.definition = def;
    def->arguments = {{"DistrictPercentThreshold", "60"}, {"MinDistrictsNeeded", "3"},
                      {"AboveThreshold", "false"}};
    test::ConstructionFixture game;
    district_placement::World world{game.world, {}};
    PlayerDistrictProduction player{};
    DistrictProduction work{player, game.yields, {}};
    auto& town = game.cities.players[1].cities.try_emplace(
        4, WorkerCityID{1, 4}, game.grants.State(1).religion).first->second;
    CityView own{4, town.identity}, foreign{42, game.city.identity};
    town.queue.effects.districts = &work;
    f.subject.districts = &world;
    town.city.population = 15;
    auto leaf = std::make_shared<PlayerDistrictThreshold>(f.queries, cities);
    check(leaf->Initialize(f.params) && leaf->OnInitialize(f.params) && leaf->Test() == NotMet,
          "three completed specialty districts, equality fails below");
    town.city.population = 16;
    cities.city_built.Emit(&foreign, true);
    cities.city_destroyed.Emit(&foreign);
    cities.population.Emit(&foreign, 1);
    f.signals.district.Emit(0, true);
    cities.population.Emit(nullptr, -1);
    cities.city_destroyed.Emit(nullptr);
    check(!leaf->IsMet(), "foreign cities and null signals ignored");
    cities.city_built.Emit(&own, false);
    check(leaf->IsMet(), "new city increases potential");
    town.city.population = 6;
    cities.city_destroyed.Emit(&own);
    check(!leaf->IsMet(), "lost city");
    town.city.population = 18;
    cities.population.Emit(&own, 0);
    check(leaf->IsMet(), "recount even with zero population delta");
    districts[4].complete = true;
    f.signals.district.Emit(1, false);
    check(!leaf->IsMet(), "completed district");
    districts[4].complete = false;
    leaf->OnCityBuilt(own);
    check(leaf->IsMet(), "direct build");
    town.city.population = 15;
    leaf->OnCityDestroyed(own);
    check(!leaf->IsMet(), "direct destruction");
    town.city.population = 18;
    leaf->OnCityPopulationChanged(own, -1);
    check(leaf->IsMet(), "direct population");
    town.city.population = 15;
    leaf->OnDistrictConstructed(1);
    check(!leaf->IsMet(), "direct district");
    def->arguments = {{"DistrictPercentThreshold", "60.75"}};
    check(leaf->Initialize(f.params) && !leaf->IsMet(), "equality fails above");
    town.city.population = 12;
    check(leaf->Test() == Met, "strictly above");
    town.city.population = 6;
    check(leaf->Test() == NotMet, "minimum possible defaults to three");
    town.city.population = 21;
    def->arguments = {{"DistrictPercentThreshold", "42"}};
    check(leaf->Initialize(f.params) && !leaf->IsMet(), "integer percentage truncation");
    work.extra_districts = -8;
    def->arguments = {{"MinDistrictsNeeded", "1.5"}};
    check(leaf->Initialize(f.params) && leaf->IsMet(), "clamp before minimum and default threshold zero");
    leaf.reset();
    check(cities.city_built.Empty() && cities.city_destroyed.Empty() &&
          cities.population.Empty() && f.signals.district.Empty(), "release weak subscriptions");
}

void test_constructors() {
    Fixture f;
    CitySignals cities;
    c6::test::CheckFreshRequirement(PlayerDistrictThreshold(f.queries, cities));
    check(PlayerDistrictThreshold::GetTypeName() == "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD", "requirement type");
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(PlayerFinishedResearch(f.queries));
    CheckFreshRequirement(PlayerHasCivic(f.queries, 1));
    CheckFreshRequirement(PlayerHasSameGovernment(f.queries));
    CheckFreshRequirement(PlayerHasTechnology(f.queries, 1));
    CheckFreshRequirement(PlayerIsHuman(f.queries));
    CheckFreshRequirement(PlayerHasAtLeastNumCities(f.queries));
    CheckFreshRequirement(PlayerHasBuilding(f.queries, 1));
    CheckFreshRequirement(PlayerHasDarkAge(f.queries));
    CheckFreshRequirement(PlayerHasDistrict(f.queries, 1));
    CheckFreshRequirement(PlayerHasGoldenAge(f.queries));
}

} // namespace

int main() try {
    district_threshold();
    maya();
    test_constructors();
    constants();
    progress();
    differential();
    projects();
    configuration();
    governments();
    ages();
    city_count();
    construction();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFinishedResearch
// XP2 test 0x237ec80
void test_0x237ec80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ec80";
}
// XP2 test 0x237ed00
void test_0x237ed00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ed00";
}
// XP2 test 0x237eaa0
void test_0x237eaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237eaa0";
}
// XP2 test 0x237eab0
void test_0x237eab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237eab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHandicapAtOrAbove
// XP2 test 0x2435220
void test_0x2435220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435220";
}
// XP2 test 0x251e450
void test_0x251e450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x251e450";
}
// XP2 test 0x237f450
void test_0x237f450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f450";
}
// XP2 test 0x237f460
void test_0x237f460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumCities
// XP2 test 0x23bc2e0
void test_0x23bc2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc2e0";
}
// XP2 test 0x23bc3b0
void test_0x23bc3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc3b0";
}
// XP2 test 0x23bc000
void test_0x23bc000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc000";
}
// XP2 test 0x23bc010
void test_0x23bc010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasBuilding
// XP2 test 0x23bc6c0
void test_0x23bc6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc6c0";
}
// XP2 test 0x23bc720
void test_0x23bc720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc720";
}
// XP2 test 0x23bc590
void test_0x23bc590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc590";
}
// XP2 test 0x23bc5a0
void test_0x23bc5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bc5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivic
// XP2 test 0x2380150
void test_0x2380150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2380150";
}
// XP2 test 0x23801b0
void test_0x23801b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23801b0";
}
// XP2 test 0x237fc90
void test_0x237fc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237fc90";
}
// XP2 test 0x237fca0
void test_0x237fca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237fca0";
}
// XP2 test 0x237ff70
void test_0x237ff70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ff70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCompletedProject
// XP2 test 0x2381090
void test_0x2381090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2381090";
}
// XP2 test 0x23810f0
void test_0x23810f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23810f0";
}
// XP2 test 0x2380ec0
void test_0x2380ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2380ec0";
}
// XP2 test 0x2380ed0
void test_0x2380ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2380ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDarkAge
// XP2 test 0x23bcbc0
void test_0x23bcbc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcbc0";
}
// XP2 test 0x23bcc20
void test_0x23bcc20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcc20";
}
// XP2 test 0x23bcaf0
void test_0x23bcaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcaf0";
}
// XP2 test 0x23bcb00
void test_0x23bcb00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDistrict
// XP2 test 0x23bce80
void test_0x23bce80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bce80";
}
// XP2 test 0x23bcee0
void test_0x23bcee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcee0";
}
// XP2 test 0x23bcd50
void test_0x23bcd50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcd50";
}
// XP2 test 0x23bcd60
void test_0x23bcd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bcd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGoldenAge
// XP2 test 0x23bd610
void test_0x23bd610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd610";
}
// XP2 test 0x23bd670
void test_0x23bd670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd670";
}
// XP2 test 0x23bd540
void test_0x23bd540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd540";
}
// XP2 test 0x23bd550
void test_0x23bd550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasSameGovernment
// XP2 test 0x23851f0
void test_0x23851f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23851f0";
}
// XP2 test 0x2385250
void test_0x2385250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385250";
}
// XP2 test 0x2385120
void test_0x2385120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385120";
}
// XP2 test 0x2385130
void test_0x2385130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasTechnology
// XP2 test 0x2385850
void test_0x2385850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385850";
}
// XP2 test 0x23858b0
void test_0x23858b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23858b0";
}
// XP2 test 0x2385370
void test_0x2385370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385370";
}
// XP2 test 0x2385380
void test_0x2385380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385380";
}
// XP2 test 0x2385670
void test_0x2385670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyTarget
// XP2 test 0x2437150
void test_0x2437150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437150";
}
// XP2 test 0x25c9e30
void test_0x25c9e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c9e30";
}
// XP2 test 0x23bf640
void test_0x23bf640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsHuman
// XP2 test 0x2386280
void test_0x2386280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386280";
}
// XP2 test 0x2386300
void test_0x2386300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386300";
}
// XP2 test 0x2386120
void test_0x2386120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386120";
}
// XP2 test 0x2386130
void test_0x2386130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsMinor
// XP2 test 0x24352a0
void test_0x24352a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24352a0";
}
// XP2 test 0x252ed20
void test_0x252ed20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252ed20";
}
// XP2 test 0x2386490
void test_0x2386490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsTeamMember
// XP2 test 0x24352e0
void test_0x24352e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24352e0";
}
// XP2 test 0x2531750
void test_0x2531750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2531750";
}
// XP2 test 0x2386fc0
void test_0x2386fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOwnsObject
// XP2 test 0x2435340
void test_0x2435340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435340";
}
// XP2 test 0x25357a0
void test_0x25357a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25357a0";
}
// XP2 test 0x23886c0
void test_0x23886c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23886c0";
}
#endif // XP2 scaffold
