#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Score/Player.hpp"
#include "ThresholdFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Player/ProjectStats.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
namespace init = Simulation::Initialization;
using Int = std::int32_t;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Game>
void connect(Game& game, Int owner, Int target) {
    auto& link = game.prerequisite_rows.emplace_back();
    if constexpr (std::is_same_v<Game, GameCore::Game::Techs>) {
        link = std::make_unique<GameCore::Definition::TechnologyPrereq>();
        link->SetPrereqTechReference(&game.definitions[target]);
    } else {
        link = std::make_unique<GameCore::Definition::CivicPrereq>();
        link->SetPrereqCivicReference(&game.definitions[target]);
    }
    game.definitions[owner].prerequisites.push_back(link.get());
}

template<class Game>
void initialize_tree(Game& game) {
    game.definitions = {{10}, {20}, {30}, {40}, {50}};
    Simulation::Test::SetResearchNodes(game, {{0}, {1}, {2}, {3}, {4}});
    for (unsigned i = 0; i < game.definitions.size(); ++i) game.definitions[i].SetCollectionIndex(i);
    connect(game, 1, 0);
    connect(game, 2, 0);
    for (auto id : {1, 2, 1}) connect(game, 3, id);
    using Type = typename decltype(game.iteration)::value_type;
    game.nodes[3].m_vPrereqs = {Type{4}}; // Randomized live tree differs from definitions.
}

struct ResearchTrees {
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;

    ResearchTrees() {
        initialize_tree(techs);
        initialize_tree(culture);
    }
};

struct Fixture : init::Effects, ResearchTrees {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map;
    init::Initializer game{config, processor, gameplay, map, *this};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras world{game, people, techs, culture, scores};
    GameCore::Player::Instance a, b, other;
    GameCore::Player::Techs science_a{techs}, science_b{techs};
    GameCore::Player::Culture civics_a{culture}, civics_b{culture};
    ProjectStats projects{{0, 0}};
    Policies::Rules rules;
    Policies::PlayerPolicies policy_a{rules}, policy_b{rules};
    PlayerView context{a, &science_a, &civics_a, nullptr, &policy_a};
    PlayerView subject{b, &science_b, &civics_b, &projects, &policy_b};
    PlayerView unrelated{other};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries queries{signals,
        [](const Object& o) -> std::optional<Int> {
            if (!o) return std::nullopt;
            return o->GetInstanceId();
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

struct NativeFixture : Test::ConstructionFixture {
    Test::DefinitionContext catalog{game};
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameEffects::Instance effects{objects.pool};
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> def =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();
    GameEffects::RequirementParameters params{effects, def, {}, {}};

    NativeFixture() {
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        for (int id : {0, 1, 2}) {
            game.player_to_index[id] = game.players[id].id = id;
            processor.players[id].valid = id != 2;
        }
        params.Context = objects.MakeObject(&game.players[0]);
        params.Subject = objects.MakeObject(&game.players[1]);
    }
    template<class T>
    void registered(const char* name) {
        Test::CheckFreshRequirement(T{});
        auto& system = effects.GetRequirementSystem();
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>(name, GameCore::Utilities::MakeHash(name));
        system.AddRequirementDefinition(row);
        const auto context = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(params.Context);
        const auto subject = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(params.Subject);
        const auto leaf = system.GetRequirement(context, subject, name);
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->GetDefinition() == row &&
              system.GetRequirement(context, subject, name) == leaf, "native player factory and cache");
    }
};

void constants() {
    NativeFixture f;
    using namespace GameEffects::Requirements;
    f.registered<PlayerIsMinor>("REQUIREMENT_PLAYER_IS_MINOR");
    f.registered<PlayerIsTeamMember>("REQUIREMENT_PLAYER_IS_TEAM_MEMBER");
    f.registered<PlayerIsEmergencyTarget>("REQUIREMENT_PLAYER_IS_EMERGENCY_TARGET");
    f.registered<PlayerOwnsObject>("REQUIREMENT_PLAYER_OWNS_OBJECT");
    f.registered<PlayerTypeMatches>("REQUIREMENT_PLAYER_TYPE_MATCHES");
    f.registered<PlayerHandicapAtOrAbove>("REQUIREMENT_PLAYER_HANDICAP_AT_OR_ABOVE");
    auto& p = f.params;
    auto& a = f.config.slots[0];
    auto& b = f.config.slots[1];
    a.level = init::free_cities;
    b.level = init::major;
    PlayerIsMinor minor;
    check(minor.Initialize(p) && !minor.IsMet(), "major subject takes precedence");
    b.level = init::barbarian;
    check(minor.Initialize(p) && !minor.IsMet(), "barbarian excluded");
    b.level = init::free_cities;
    check(minor.Initialize(p) && minor.IsMet(), "non-major non-barbarian accepted");
    b.level = init::major;
    check(minor.IsMet(), "initialization is a snapshot");
    p.Subject = f.objects.MakeObject(&f.game.players[2]);
    check(minor.Initialize(p) && !minor.IsMet(), "unresolved subject interface prevents fallback");
    p.Subject.reset();
    check(minor.Initialize(p) && minor.IsMet(), "missing subject interface falls back to context");
    p.Context.reset();
    check(minor.Initialize(p) && !minor.IsMet(), "missing both");
    PlayerIsTeamMember member;
    p.Context = std::make_shared<GameEffects::Objects::Team>(f.objects, 3);
    p.Subject = f.objects.MakeObject(&f.game.players[1]);
    b.team = 3;
    check(member.Initialize(p) && member.IsMet(), "configured team match");
    b.team = 4;
    check(member.Initialize(p) && !member.IsMet(), "different team");
    p.Context = std::make_shared<ModifierObject>();
    check(member.Initialize(p) && !member.IsMet(), "missing team interface");
    PlayerOwnsObject owner;
    p.Context = f.objects.MakeObject(&f.game.players[0]);
    check(owner.Initialize(p) && !owner.IsMet(), "different player IDs");
    p.Context = f.objects.MakeObject(&f.game.players[1], 2, 42);
    check(owner.Initialize(p) && owner.IsMet(), "different wrappers for same player");
    p.Subject.reset();
    check(owner.Initialize(p) && !owner.IsMet(), "missing object");
    GameCore::Map::Instance live{f.map, f.world};
    Congress::EmergencyStore store;
    store.entries.emplace_back(2, 7, 5);
    p.Context = std::make_shared<GameEffects::Objects::Emergency>(f.objects, store,
        GameCore::City::CManager{live}, Congress::EmergencyStore::Key{2, 7, 5});
    p.Subject = f.objects.MakeObject(&f.game.players[1]);
    PlayerIsEmergencyTarget target;
    check(target.Initialize(p) && !target.IsMet(), "target differs");
    p.Subject = f.objects.MakeObject(&f.game.players[2]);
    check(target.Initialize(p) && target.IsMet(), "target compares interface ID without live player");
    p.Context.reset();
    check(target.Initialize(p) && !target.IsMet(), "missing emergency");
}

void progress() {
    Fixture f;
    GameEffects::Requirements::PlayerHasCivic civic(f.queries, 3);
    GameEffects::Requirements::PlayerHasTechnology tech(f.queries, 3);
    check(tech.Initialize(f.params) && civic.Initialize(f.params) &&
          tech.Test() == GameEffects::RequirementState::NotMet && civic.Test() == GameEffects::RequirementState::NotMet, "new research");
    f.science_b.progress_q8 = {255, 257, 511, 767, 12000};
    f.civics_b.progress_q8 = {256, 511, 512, 768, 12500};
    f.culture.nodes[1].m_xCost = 30;
    Int current = 0, total = 0;
    check(tech.GetProgress(current, total) && current == 4 && total == 100,
          "tech diamond, per-node rounding, ignore shuffled edge");
    check(civic.GetProgress(current, total) && current == 7 && total == 110,
          "civic diamond, adjusted cost");
    connect(f.techs, 0, 3);
    connect(f.culture, 0, 3);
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
    check(tech.GetState() == GameEffects::RequirementState::AlwaysMet && civic.GetState() == GameEffects::RequirementState::AlwaysMet, "acquired");
    GameEffects::Requirements::PlayerHasCivic invalid(f.queries, -1);
    GameEffects::Requirements::PlayerHasTechnology unknown(f.queries, -1);
    current = 47;
    total = 76;
    check(invalid.Initialize(f.params) && unknown.Initialize(f.params) &&
          !invalid.GetProgress(current, total) && !unknown.GetProgress(current, total) &&
          current == 47 && total == 76 && invalid.Test() == GameEffects::RequirementState::NotMet && unknown.Test() == GameEffects::RequirementState::NotMet,
          "missing definition leaves outputs untouched");
    f.params.subject = std::make_shared<ModifierObject>(8);
    check(civic.Initialize(f.params) && civic.Test() == GameEffects::RequirementState::NotMet && !tech.Initialize(f.params),
          "civic only needs interface");
    f.params.subject.reset();
    check(!civic.Initialize(f.params) && !tech.Initialize(f.params), "missing interface");
}

void differential() {
    Fixture f;
    f.civics_a.repeated = f.science_b.repeated = 20;
    GameEffects::Requirements::PlayerFinishedResearch tied(f.queries), ahead(f.queries, 511), behind(f.queries, -1);
    check(tied.Initialize(f.params) && ahead.Initialize(f.params) && behind.Initialize(f.params) &&
          tied.Test() == GameEffects::RequirementState::NotMet && ahead.Test() == GameEffects::RequirementState::NotMet && behind.Test() == GameEffects::RequirementState::NotMet, "empty trees");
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
    check(behind.IsMet() && tied.Test() == GameEffects::RequirementState::Met, "negative threshold");
    f.civics_b.acquired[2] = true;
    behind.OnCivicCulturevated(f.subject, 2);
    check(!behind.IsMet(), "subject catches up");
}

void projects() {
    Fixture f;
    GameEffects::Requirements::PlayerHasCompletedProject first(f.queries, 1), two(f.queries, 1, 767), missing(f.queries, -1);
    Simulation::Test::CheckFreshRequirement(first);
    check(first.Initialize(f.params) && two.Initialize(f.params) && missing.Initialize(f.params) &&
          first.Test() == GameEffects::RequirementState::NotMet && missing.Test() == GameEffects::RequirementState::NeverMet, "project definition");
    WorkerCityID own{1, 45}, foreign{0, 13};
    f.projects.ProjectAdvanced(1);
    f.signals.project.Emit(nullptr, 1);
    f.signals.project.Emit(&foreign, 1);
    f.signals.project.Emit(&own, 0);
    check(!first.IsMet(), "wrong project or owner");
    f.signals.project.Emit(&own, 1);
    check(first.GetState() == GameEffects::RequirementState::AlwaysMet && two.GetState() == GameEffects::RequirementState::NotMet, "minimum completions");
    f.projects.ProjectAdvanced(1);
    two.OnProjectAdvanced(1, 1);
    check(two.GetState() == GameEffects::RequirementState::AlwaysMet, "second completion");
    f.params.subject.reset();
    check(!first.Initialize(f.params), "project missing interface");
}

void configuration() {
    Fixture f;
    NativeFixture live;
    live.game.players[0].difficulty = 3;
    live.game.players[1].difficulty = 5;
    auto& difficulties = const_cast<GameCore::Definition::DifficultyCollection&>(
        GameCore::Definitions::GetDifficultyDefinitions());
    for (int index : {3, 4}) {
        auto row = std::make_unique<GameCore::Definition::Difficulty>();
        row->SetDifficultyType(index == 3 ? "PRINCE" : "KING");
        row->SetCollectionIndex(index);
        difficulties.push_back(std::move(row));
    }
    GameEffects::Requirements::PlayerHandicapAtOrAbove threshold;
    live.def->arguments = {{"Handicap", "PRINCE"}};
    check(threshold.Initialize(live.params) && threshold.Test() == GameEffects::AlwaysMet, "inclusive handicap");
    live.def->arguments = {{"Handicap", "KING"}};
    check(threshold.Initialize(live.params) && threshold.Test() == GameEffects::NeverMet, "handicap uses context");
    live.def->arguments.clear();
    check(threshold.Initialize(live.params) && threshold.Test() == GameEffects::NeverMet, "unresolved handicap");
    GameEffects::Requirements::PlayerIsHuman human(f.queries);
    const GameEffects::Requirements::SimpleRequirement& leaf = human;
    f.config.slots[1].SetAsAI();
    check(leaf.IsEphemeral() && human.Initialize(f.params) && human.Test() == GameEffects::RequirementState::NotMet, "ephemeral");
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
    check(human.Initialize(f.params) && human.Test() == GameEffects::RequirementState::NotMet, "no player interface");
}

void governments() {
    Fixture f;
    GameEffects::Requirements::PlayerHasSameGovernment same(f.queries);
    check(same.Initialize(f.params) && same.Test() == GameEffects::RequirementState::Met, "two unset governments");
    f.policy_a.current = 7;
    f.signals.government.Emit(&f.unrelated, 7);
    check(same.IsMet(), "foreign government");
    f.signals.government.Emit(&f.context, -1);
    check(!same.IsMet(), "context changed, ignore payload");
    f.policy_b.current = 7;
    same.OnGovernmentChanged(f.subject, 0);
    check(same.IsMet(), "subject changed");
    f.params.context.reset();
    check(same.Initialize(f.params) && same.Test() == GameEffects::RequirementState::NotMet, "no context");
}

void ages() {
    Fixture f;
    f.world.golden = {true, false};
    f.world.dark = {false, true};
    GameEffects::Requirements::PlayerHasDarkAge dark(f.queries);
    GameEffects::Requirements::PlayerHasGoldenAge golden(f.queries);
    check(dark.Initialize(f.params) && golden.Initialize(f.params) &&
          dark.Test() == GameEffects::RequirementState::Met && golden.Test() == GameEffects::RequirementState::NotMet, "subject ages");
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
    GameEffects::Requirements::PlayerHasDarkAge no_game(f.queries);
    check(no_game.Initialize(f.params) && no_game.Test() == GameEffects::RequirementState::NotMet, "missing game");
}
void city_count() {
    Fixture f;
    City city{1, 0};
    GameCore::City::Buildings buildings;
    Score::CityView cities[]{{city, buildings}};
    Score::Player stats;
    f.context.stats = &stats;
    WorkerCityID a{0, 99}, b{1, 52}, c{2, 41};
    GameEffects::Requirements::PlayerHasAtLeastNumCities one(f.queries, 511), zero(f.queries);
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
    Test::ConstructionFixture city;
    f.params.subject = f.params.context;
    BuildingCompletion completion{city.city.buildings, 0};
    BuildingDefinition definition{.completion = &completion};
    BuildingProduction catalog{{&definition, 1}};
    city.queue.effects.buildings = &catalog;
    PlayerBuildingProduction buildings;
    GameCore::City::BuildQueue* queues[] = {&city.queue};
    buildings.cities = queues;
    f.context.buildings = &buildings;
    GameEffects::Requirements::PlayerHasBuilding building(f.queries, 0), invalid(f.queries, -1);
    city.city.buildings.entries[0].location = -1;
    check(building.Initialize(f.params) && !building.IsMet() &&
          invalid.Initialize(f.params) && !invalid.IsMet(), "absent building");
    city.city.buildings.entries[0].location = 17;
    WorkerCityID other{1, 42};
    f.signals.building.Emit(nullptr, 0, 1, true);
    f.signals.building.Emit(&other, 0, 1, true);
    f.signals.building.Emit(&city.city.key, 0, 256, true);
    check(!building.IsMet() && building.Test() == GameEffects::RequirementState::AlwaysMet, "building event tests low byte");
    f.signals.building.Emit(&city.city.key, 5, 257, false);
    check(building.GetState() == GameEffects::RequirementState::AlwaysMet && invalid.Test() == GameEffects::RequirementState::NotMet,
          "any qualifying building event for this owner");
    std::array<ZoningDefinition, 2> types{};
    GameCore::Player::Districts player{types, {1, 1}};
    PlotYield::DistrictState state{1};
    DistrictWork entry{state, 10};
    GameCore::City::Districts work{player, city.yields, {&entry}};
    DistrictConstruction::World world{city.world, types};
    city.queue.effects.districts = &work;
    f.context.districts = &world;
    GameEffects::Requirements::PlayerHasDistrict district(f.queries, 1), unknown(f.queries, -1);
    check(district.Initialize(f.params) && !district.IsMet() &&
          unknown.Initialize(f.params) && !unknown.IsMet(), "unfinished district");
    state.complete = state.pillaged = true;
    check(district.Test() == GameEffects::RequirementState::NotMet, "pillaged district");
    state.pillaged = false;
    f.signals.district.Emit(1, true);
    check(!district.IsMet(), "different district owner");
    f.signals.district.Emit(0, false);
    check(district.GetState() == GameEffects::RequirementState::AlwaysMet && !unknown.IsMet(), "complete district");
}

void maya() {
    NativeFixture f;
    auto def = f.def;
    def->arguments = {{"CivilizationType", "CIVILIZATION_MAYA"}};
    auto civ = std::make_unique<GameCore::Definition::Civilization>();
    civ->SetCivilizationType("CIVILIZATION_MAYA");
    const_cast<GameCore::Definition::CivilizationCollection&>(
        GameCore::Definitions::GetCivilizationDefinitions()).push_back(std::move(civ));
    auto row = std::make_unique<GameCore::Definition::Leader>();
    row->SetLeaderType("LEADER_LADY_SIX_SKY");
    const_cast<GameCore::Definition::LeaderCollection&>(
        GameCore::Definitions::GetLeaderDefinitions()).push_back(std::move(row));
    auto& subject = f.config.slots[1];
    subject.civilization = GameCore::Utilities::MakeHash("CIVILIZATION_MAYA");
    const auto leader = GameCore::Utilities::MakeHash("LEADER_LADY_SIX_SKY");
    GameEffects::Requirements::PlayerTypeMatches leaf;
    check(leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::AlwaysMet, "Maya subject");
    subject.civilization = 0;
    check(leaf.IsMet() && leaf.OnInitialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NeverMet,
          "snapshot changes only when initialized");
    subject.civilization = GameCore::Utilities::MakeHash("CIVILIZATION_MAYA");
    def->arguments.emplace_back("LeaderType", "LEADER_LADY_SIX_SKY");
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "require both filters");
    subject.leader = leader;
    check(leaf.Initialize(f.params) && leaf.IsMet(), "both match");
    def->arguments = {{"LeaderType", "UNKNOWN"}};
    check(leaf.Initialize(f.params) && leaf.IsMet(), "unresolved definition yields wildcard");
    f.params.Subject = f.objects.MakeObject(&f.game.players[2]);
    check(leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NeverMet, "interface without live player");
    f.params.Subject.reset();
    check(!leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NeverMet, "no subject interface leaves state alone");
}

void district_threshold() {
    Fixture f;
    Score::DistrictDefinition types[]{{true}, {false}};
    Score::District districts[]{{0, true, true}, {0, true, false}, {0, true, false},
                                {1, true, false}, {0, false, false}};
    Score::Player stats;
    stats.district_definitions = types;
    stats.districts = districts;
    f.subject.stats = &stats;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"DistrictPercentThreshold", "60"}, {"MinDistrictsNeeded", "3"},
                      {"AboveThreshold", "false"}};
    auto fixture = std::make_unique<Test::ThresholdFixture>();
    auto& game = *fixture;
    auto& signals = game.game.GetSignals();
    GameEffects::RequirementParameters params(game.effects, def,
        std::make_shared<ModifierObject>(0), std::make_shared<ModifierObject>(1));
    DistrictConstruction::World world{game.world, {}};
    GameCore::Player::Districts player{};
    GameCore::City::Districts work{player, game.yields, {}};
    auto& town = game.cities.players[1].cities.try_emplace(
        4, WorkerCityID{1, 4}, game.grants.State(1).religion).first->second;
    PlotYield::DistrictState state{0};
    DistrictWork district{state, game.p->index};
    district.SetCity(game.city);
    town.queue.effects.districts = &work;
    f.subject.districts = &world;
    town.city.population = 15;
    auto leaf = std::make_shared<GameEffects::Requirements::PlayerDistrictThreshold>(f.queries);
    check(leaf->Initialize(params) && leaf->OnInitialize(params) && leaf->Test() == GameEffects::RequirementState::NotMet,
          "three completed specialty districts, equality fails below");
    town.city.population = 16;
    signals.city_built.Emit(&game.city, true);
    signals.city_destroyed.Emit(&game.city);
    signals.city_population_changed.Emit(&game.city, 1);
    signals.district_constructed.Emit(&district, true);
    signals.city_population_changed.Emit(nullptr, -1);
    signals.city_destroyed.Emit(nullptr);
    check(!leaf->IsMet(), "foreign cities and null signals ignored");
    signals.city_built.Emit(&town, false);
    check(leaf->IsMet(), "new city increases potential");
    town.city.population = 6;
    signals.city_destroyed.Emit(&town);
    check(!leaf->IsMet(), "lost city");
    town.city.population = 18;
    signals.city_population_changed.Emit(&town, 0);
    check(leaf->IsMet(), "recount even with zero population delta");
    districts[4].complete = true;
    game.plot.owner = 1;
    signals.district_constructed.Emit(&district, true);
    check(leaf->IsMet(), "unresolved city does not invalidate");
    district.SetCity(town);
    signals.district_constructed.Emit(&district, false);
    check(!leaf->IsMet(), "completed district");
    districts[4].complete = false;
    leaf->OnCityBuilt(&town);
    check(leaf->IsMet(), "direct build");
    town.city.population = 15;
    leaf->OnCityDestroyed(&town);
    check(!leaf->IsMet(), "direct destruction");
    town.city.population = 18;
    leaf->OnCityPopulationChanged(&town, -1);
    check(leaf->IsMet(), "direct population");
    town.city.population = 15;
    leaf->OnDistrictConstructed(&district);
    check(!leaf->IsMet(), "direct district");
    def->arguments = {{"DistrictPercentThreshold", "60.75"}};
    check(leaf->Initialize(params) && !leaf->IsMet(), "equality fails above");
    town.city.population = 12;
    check(leaf->Test() == GameEffects::RequirementState::Met, "strictly above");
    town.city.population = 6;
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "minimum possible defaults to three");
    town.city.population = 21;
    def->arguments = {{"DistrictPercentThreshold", "42"}};
    check(leaf->Initialize(params) && !leaf->IsMet(), "integer percentage truncation");
    work.extra_districts = -8;
    def->arguments = {{"MinDistrictsNeeded", "1.5"}};
    check(leaf->Initialize(params) && leaf->IsMet(), "clamp before minimum and default threshold zero");
    std::weak_ptr observer = leaf;
    leaf.reset();
    check(observer.expired(), "district callbacks do not own requirement");
    check(signals.city_built.Empty() && signals.city_destroyed.Empty() &&
          signals.city_population_changed.Empty() && signals.district_constructed.Empty(), "release weak subscriptions");
}

void test_constructors() {
    Fixture f;
    Simulation::Test::CheckFreshRequirement(GameEffects::Requirements::PlayerDistrictThreshold(f.queries));
    check(GameEffects::Requirements::PlayerDistrictThreshold::GetTypeName() == "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD", "requirement type");
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlayerFinishedResearch(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasCivic(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasSameGovernment(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasTechnology(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsHuman(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasAtLeastNumCities(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasBuilding(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasDarkAge(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasDistrict(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasGoldenAge(f.queries));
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

// XP2 test 0x237ff70 PlayerHasCivic::PushTextArguments

// XP2 test 0x2385670 PlayerHasTechnology::PushTextArguments
