#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Game.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/RequirementParameters.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{game, people, techs, culture, scores};
    PlayerSignals signals;
    PlayerView a{game.players[0]}, b{game.players[1]};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    GameArguments args{0};
    bool context_game = true, subject_game = true;
    PlayerQueries queries{signals,
        [](const Object& o) -> std::optional<int> { if (!o) return {}; return o->GetInstanceId(); },
        [&](int id) { return id == 0 ? &a : id == 1 ? &b : nullptr; },
        &techs, &culture, &config, [&](const Object& o) {
            return (o == params.context ? context_game : subject_game) ? &eras : nullptr;
        }};
    GameConditions data{queries, eras, yields};
    PlotYield::Player other_player;

    Fixture() {
        data.climate_level = [] { return 0; };
        game.players[0].id = 0;
        game.players[1].id = 1;
        game.lists.majors = {0, 1};
        yields.players.slots[1] = {1, &other_player};
        people.eras = {{1, 0}, {0, 0}, {2, 0}, {1, 0}};
        config.eras = {{100, 1}, {101, 0}, {102, 2}, {103, 1}};
        data.arguments = [&](const Parameters&) { return args; };
        eras.effects.era_changed = [&](int previous, int next) { data.era_changed.Emit(previous, next); };
    }

    template<class T> void registration(std::string_view name) {
        GameEffects::RequirementSystem system;
        check(name == T::GetTypeName() && data.Register(system, 17, name), "registered name");
        auto leaf = system.leaf_types.at(17).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed factory");
    }
};

void thresholds() {
    Fixture f;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    f.params.definition = def;
    def->arguments = {{"MinGameTurn", "3.75"}, {"AdjustForGameSpeed", "true"}, {"Amount", "2"}};
    f.config.turn_from_date = [](auto...) { return 10; };
    f.eras.rules.speed.cost_percent = 200;
    f.game.processor.turn = 15;
    int level = 1;
    f.data.climate_level = [&] { return level; };
    {
        GameEffects::Requirements::GameTurnAtLeast turn(f.data);
        check(turn.Initialize(f.params) && turn.Test() == GameEffects::RequirementState::NotMet, "scaled turn relative to start");
        f.game.processor.turn = 16;
        f.data.turn_incremented.Emit();
        check(turn.GetState() == GameEffects::RequirementState::AlwaysMet && turn.IsTurnAtLeast(), "turn reached");
        f.subject_game = false;
        check(!turn.IsTurnAtLeast(), "missing game");
        f.subject_game = true;
        GameEffects::Requirements::GameClimateLevelAtLeast climate(f.data);
        check(climate.Initialize(f.params) && climate.Test() == GameEffects::RequirementState::NotMet, "below climate level");
        f.data.turn_started.Emit();
        level = 2;
        f.data.turn_started.Emit();
        check(climate.GetState() == GameEffects::RequirementState::AlwaysMet, "climate threshold crossed");
        def->arguments.clear();
        GameEffects::Requirements::GameClimateLevelAtLeast fallback(f.data);
        level = 0;
        check(fallback.Initialize(f.params) && fallback.Test() == GameEffects::RequirementState::AlwaysMet, "Q8 fallback wraps");
        GameEffects::Requirements::GameEraAtLeast era(f.data);
        f.game.turn_state(0).valid = f.game.turn_state(1).valid = true;
        f.game.players[0].era = 1;
        f.game.players[1].era = -1;
        check(era.Initialize(f.params) && era.Test() == GameEffects::RequirementState::NotMet, "no major reached era");
        f.game.players[1].era = 2;
        f.data.player_era_changed.Emit(1, 1, 1);
        check(era.GetState() == GameEffects::RequirementState::NotMet, "earlier era ignores signal");
        f.data.player_era_changed.Emit(1, 1, 2);
        check(era.GetState() == GameEffects::RequirementState::AlwaysMet && era.IsEraReached(), "any major meets chronology");
        f.game.lists.majors = {0};
        check(!era.IsEraReached(), "exclude eliminated player");
        f.args.era = -1;
        GameEffects::Requirements::GameEraAtLeast invalid(f.data);
        check(!invalid.Initialize(f.params), "invalid era");
    }
    check(f.data.turn_started.Empty() && f.data.turn_incremented.Empty() &&
          f.data.player_era_changed.Empty(), "release turn and era subscriptions");
}

void registration() {
    Fixture f;
    f.registration<GameEffects::Requirements::GameEraAtLeast>("REQUIREMENT_GAME_ERA_ATLEAST");
    f.registration<GameEffects::Requirements::GameTurnAtLeast>("REQUIREMENT_GAME_TURN_ATLEAST");
    f.registration<GameEffects::Requirements::GameClimateLevelAtLeast>("REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST");
    f.registration<GameEffects::Requirements::CivilizationLevel>("REQUIREMENT_CIVILIZATION_LEVEL");
    f.registration<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>("REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT");
    f.registration<GameEffects::Requirements::GameEraAtLeastExpansion>("REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION");
    f.registration<GameEffects::Requirements::GameEraAtMostExpansion>("REQUIREMENT_GAME_ERA_ATMOST_EXPANSION");
    f.registration<GameEffects::Requirements::GameEraIs>("REQUIREMENT_GAME_ERA_IS");
    f.registration<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>("REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT");
    f.registration<GameEffects::Requirements::PlayerIsSameSex>("REQUIREMENT_PLAYER_IS_SAME_SEX");
    check(f.data.era_changed.Empty(), "era handlers released");
}

void era_thresholds() {
    Fixture f;
    GameEffects::Requirements::GameEraAtLeastExpansion least(f.data);
    GameEffects::Requirements::GameEraAtMostExpansion most(f.data);
    GameEffects::Requirements::GameEraIs equal(f.data);
    f.args.era = -1;
    check(!least.Initialize(f.params) && !most.Initialize(f.params) && !equal.Initialize(f.params),
          "missing argument");
    f.args.era = 0;
    f.people.current_era = -1;
    check(least.Initialize(f.params) && most.Initialize(f.params) && equal.Initialize(f.params) &&
          !least.IsMet() && !most.IsMet() && !equal.IsMet(), "no current era");
    f.eras.SetCurrentEra(1, 0);
    check(!least.IsMet() && most.GetState() == GameEffects::RequirementState::AlwaysMet && !equal.IsMet(), "chronology before threshold");
    f.eras.SetCurrentEra(3, 5);
    check(least.GetState() == GameEffects::RequirementState::AlwaysMet && most.GetState() == GameEffects::RequirementState::AlwaysMet && equal.GetState() == GameEffects::RequirementState::AlwaysMet,
          "different era with equal chronology");
    f.eras.SetCurrentEra(2, 10);
    check(least.Test() == GameEffects::RequirementState::AlwaysMet && most.Test() == GameEffects::RequirementState::NotMet && equal.Test() == GameEffects::RequirementState::NotMet &&
          most.IsMet() && equal.IsMet(), "callbacks only refresh qualifying transitions");
    most.ForceState(GameEffects::RequirementState::NotMet);
    equal.ForceState(GameEffects::RequirementState::NotMet);
    least.ForceState(GameEffects::RequirementState::NotMet);
    f.people.current_era = 0;
    most.OnGameEraChanged(2, 9);
    equal.OnGameEraChanged(2, -1);
    least.OnGameEraChanged(2, 1);
    check(!most.IsMet() && !equal.IsMet() && !least.IsMet(), "ignore absent or nonqualifying destinations");
    f.data.era_changed.Emit(2, 0);
    check(most.IsMet() && equal.IsMet() && least.IsMet(), "signal rechecks live era");
}

void levels() {
    Fixture f;
    GameEffects::Requirements::CivilizationLevel level(f.data);
    GameEffects::Requirements::PlayerIsSameSex same(f.data);
    f.config.slots[0].level = GameCore::Utilities::MakeHash("ONE");
    f.config.slots[1].level = GameCore::Utilities::MakeHash("TWO");
    check(level.Initialize(f.params) && level.Test() == GameEffects::RequirementState::AlwaysMet, "empty hashes are wildcards");
    f.args.owner_level = "ONE";
    f.args.opponent_level = "TWO";
    check(level.Initialize(f.params) && level.IsMet(), "ordered levels");
    f.args.owner_level = "TWO";
    check(level.Initialize(f.params) && level.GetState() == GameEffects::RequirementState::NeverMet, "owner mismatch");
    f.args.owner_level.clear();
    f.args.opponent_level = "ONE";
    check(level.Initialize(f.params) && level.GetState() == GameEffects::RequirementState::NeverMet, "opponent mismatch");
    f.config.slots[0].leader = 100;
    f.config.slots[1].leader = 200;
    f.data.leader_sex[100] = "Female";
    check(same.Initialize(f.params) && same.Test() == GameEffects::RequirementState::NeverMet, "missing leader");
    f.data.leader_sex[200] = "female";
    check(same.Test() == GameEffects::RequirementState::NeverMet, "case-sensitive sex string");
    f.data.leader_sex[200] = "Female";
    check(same.Test() == GameEffects::RequirementState::AlwaysMet, "same leader field");
    f.params.context.reset();
    check(same.Initialize(f.params) && same.Test() == GameEffects::RequirementState::NeverMet, "missing player");
}

void traits() {
    Fixture f;
    GameEffects::Requirements::GameHasCivilizationOrLeaderTrait game(f.data);
    GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait player(f.data);
    f.args.trait = "TRAIT_FOUNDER";
    f.data.trait_indices[GameCore::Utilities::MakeHash(f.args.trait.c_str())] = 7;
    f.other_player.civilization_traits = std::vector<int>{7};
    check(game.Initialize(f.params) && player.Initialize(f.params) && game.Test() == GameEffects::RequirementState::Met &&
          player.Test() == GameEffects::RequirementState::NotMet, "player path discards a positive civilization lookup");
    f.other_player.civilization_traits.reset();
    f.other_player.leader_traits = std::vector<int>{2, 7};
    check(game.Test() == GameEffects::RequirementState::Met && player.Test() == GameEffects::RequirementState::NotMet, "leader-only match");
    f.game.lists.majors = {0};
    check(game.Test() == GameEffects::RequirementState::NotMet, "only living majors");
    f.viewer.civilization_traits = std::vector<int>{7};
    f.subject_game = false;
    check(game.Test() == GameEffects::RequirementState::NotMet, "missing game interface");
    f.subject_game = true;
    f.data.trait_indices.clear();
    check(game.Test() == GameEffects::RequirementState::NotMet, "unknown trait definition");
}

void feature() {
    Fixture f;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto feature = std::make_unique<GameCore::Definition::Feature>();
    feature->SetFeatureType("FEATURE_DEAD_SEA");
    feature->SetCollectionIndex(1);
    const_cast<GameCore::Definition::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions())
        .push_back(std::move(feature));
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    GameCore::Map::Instance map{f.map, terrain};
    f.game.map_instance = &map;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = std::make_shared<GameEffects::Objects::Game>(objects, 0, 0);
    using Leaf = GameEffects::Requirements::MapHasFeature;
    const auto type = GameCore::Utilities::MakeHash("REQUIREMENT_MAP_HAS_FEATURE");
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>("has sea", type);
    def->arguments = {{"FeatureType", "FEATURE_DEAD_SEA"}};
    GameEffects::RequirementParameters params{effects, def, subject, subject};
    auto* factory = effects.GetRequirementSystem().library.GetRequirementFactoryByType(type);
    check(factory != nullptr, "map feature factory");
    auto leaf = std::dynamic_pointer_cast<Leaf>(factory->Create(params));
    check(leaf && leaf->GetState() == GameEffects::RequirementState::NeverMet, "feature missing");
    f.yields.plots.back().feature = 1;
    check(!leaf->IsMet() && leaf->Initialize(params) && leaf->GetState() == GameEffects::RequirementState::AlwaysMet,
          "last plot at initialization");
    params.Subject = std::make_shared<GameEffects::Objects::ModifierObject>(3);
    check(leaf->Initialize(params) && !leaf->IsMet(), "subject must expose game");
    params.Subject = subject;
    def->arguments.clear();
    check(leaf->Initialize(params) && !leaf->IsMet(), "missing definition cannot match empty plot");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void player_era() {
    Fixture f;
    f.registration<GameEffects::Requirements::PlayerEraAtLeast>("REQUIREMENT_PLAYER_ERA_AT_LEAST");
    f.args.era = 0; // Resolved ERA_INDUSTRIAL has chronology 1.
    f.game.players[0].era = 1;
    f.game.players[1].era = 2;
    {
        GameEffects::Requirements::PlayerEraAtLeast leaf(f.data);
        check(leaf.Initialize(f.params) && leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet,
              "use context chronology, not subject or raw index");
        f.game.players[0].era = 3;
        f.data.player_era_changed.Emit(1, 1, 3);
        check(!leaf.IsMet(), "unrelated player");
        f.data.player_era_changed.Emit(0, 1, 1);
        check(leaf.GetState() == GameEffects::RequirementState::Met, "equal chronology from live player");
        f.game.players[0].era = 2;
        check(leaf.Test() == GameEffects::RequirementState::Met, "later era");
        f.game.players[0].era = -1;
        leaf.OnPlayerChangeEra(0, 2, 3);
        check(!leaf.IsMet(), "unresolved player era");
        f.args.era = -1;
        f.game.players[0].era = 1;
        check(leaf.Initialize(f.params) && leaf.IsMet(), "missing argument retains signed minus one");
        f.args.era = 12;
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "unresolved bound retains collection index");
        f.params.context.reset();
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing interface");
        f.params.context = std::make_shared<ModifierObject>(3);
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing player");
    }
    check(f.data.player_era_changed.Empty(), "disconnect era handler");
}

void test_constructors() {
    Fixture f;
    Simulation::Test::CheckFreshRequirement(GameEffects::Requirements::PlayerEraAtLeast(f.data));
    check(GameEffects::Requirements::PlayerEraAtLeast::GetTypeName() == "REQUIREMENT_PLAYER_ERA_AT_LEAST", "requirement type");
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::GameEraAtLeastExpansion(f.data));
    CheckFreshRequirement(GameEffects::Requirements::GameEraAtMostExpansion(f.data));
    CheckFreshRequirement(GameEffects::Requirements::GameEraIs(f.data));
}

} // namespace

int main() try {
    player_era();
    test_constructors();
    thresholds();
    registration();
    era_thresholds();
    levels();
    traits();
    feature();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x2506140 CivilizationLevel::CivilizationLevel

// XP2 test 0x23b5570 GameHasCivilizationOrLeaderTrait::PushTextArguments
// XP2 test 0x25b3d50 GameHasCivilizationOrLeaderTrait::GameHasCivilizationOrLeaderTrait

// XP2 test 0x25210d0 PlayerHasCivilizationOrLeaderTrait::PlayerHasCivilizationOrLeaderTrait

// XP2 test 0x25cb650 PlayerIsSameSex::PlayerIsSameSex
