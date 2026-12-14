#include "c6/requirements/game_effects_requirements_player_era_at_least.hpp"
#include "requirement_fixture.hpp"
#include "c6/game_requirements.hpp"

#include "c6/eras.hpp"
#include "c6/requirement_system.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras eras{game, people, techs, culture, scores};
    PlayerSignals signals;
    PlayerView a{game.players[0]}, b{game.players[1]};
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    GameArguments args{0, 1};
    bool context_game = true, subject_game = true;
    PlayerQueries queries{signals,
        [](const Object& o) -> std::optional<int> { if (!o) return {}; return o->instance_id; },
        [&](int id) { return id == 0 ? &a : id == 1 ? &b : nullptr; },
        &techs, &culture, &config, [&](const Object& o) {
            return (o == params.context ? context_game : subject_game) ? &eras : nullptr;
        }};
    GameConditions data{queries, eras, yields};
    plot_yield::Player other_player;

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
        modifiers::RequirementSystem system;
        check(name == T::GetTypeName() && data.Register(system, 17, name), "registered name");
        auto leaf = system.leaf_types.at(17).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed factory");
    }
};

void thresholds() {
    Fixture f;
    auto def = std::make_shared<Definition>();
    f.params.definition = def;
    def->arguments = {{"MinGameTurn", "3.75"}, {"AdjustForGameSpeed", "true"}, {"Amount", "2"}};
    f.config.turn_from_date = [](auto...) { return 10; };
    f.eras.rules.speed.cost_percent = 200;
    f.game.processor.turn = 15;
    int level = 1;
    f.data.climate_level = [&] { return level; };
    {
        GameTurnAtLeast turn(f.data);
        check(turn.Initialize(f.params) && turn.Test() == NotMet, "scaled turn relative to start");
        f.game.processor.turn = 16;
        f.data.turn_incremented.Emit();
        check(turn.GetState() == AlwaysMet && turn.IsTurnAtLeast(), "turn reached");
        f.subject_game = false;
        check(!turn.IsTurnAtLeast(), "missing game");
        f.subject_game = true;
        GameClimateLevelAtLeast climate(f.data);
        check(climate.Initialize(f.params) && climate.Test() == NotMet, "below climate level");
        f.data.turn_started.Emit();
        level = 2;
        f.data.turn_started.Emit();
        check(climate.GetState() == AlwaysMet, "climate threshold crossed");
        def->arguments.clear();
        GameClimateLevelAtLeast fallback(f.data);
        level = 0;
        check(fallback.Initialize(f.params) && fallback.Test() == AlwaysMet, "Q8 fallback wraps");
        GameEraAtLeast era(f.data);
        f.game.turn_state(0).valid = f.game.turn_state(1).valid = true;
        f.game.players[0].era = 1;
        f.game.players[1].era = -1;
        check(era.Initialize(f.params) && era.Test() == NotMet, "no major reached era");
        f.game.players[1].era = 2;
        f.data.player_era_changed.Emit(1, 1, 1);
        check(era.GetState() == NotMet, "earlier era ignores signal");
        f.data.player_era_changed.Emit(1, 1, 2);
        check(era.GetState() == AlwaysMet && era.IsEraReached(), "any major meets chronology");
        f.game.lists.majors = {0};
        check(!era.IsEraReached(), "exclude eliminated player");
        f.args.era = -1;
        GameEraAtLeast invalid(f.data);
        check(!invalid.Initialize(f.params), "invalid era");
    }
    check(f.data.turn_started.Empty() && f.data.turn_incremented.Empty() &&
          f.data.player_era_changed.Empty(), "release turn and era subscriptions");
}

void registration() {
    Fixture f;
    f.registration<GameEraAtLeast>("REQUIREMENT_GAME_ERA_ATLEAST");
    f.registration<GameTurnAtLeast>("REQUIREMENT_GAME_TURN_ATLEAST");
    f.registration<GameClimateLevelAtLeast>("REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST");
    f.registration<CivilizationLevel>("REQUIREMENT_CIVILIZATION_LEVEL");
    f.registration<MapHasFeature>("REQUIREMENT_MAP_HAS_FEATURE");
    f.registration<PlayerHasCivilizationOrLeaderTrait>("REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT");
    f.registration<GameEraAtLeastExpansion>("REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION");
    f.registration<GameEraAtMostExpansion>("REQUIREMENT_GAME_ERA_ATMOST_EXPANSION");
    f.registration<GameEraIs>("REQUIREMENT_GAME_ERA_IS");
    f.registration<GameHasCivilizationOrLeaderTrait>("REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT");
    f.registration<PlayerIsSameSex>("REQUIREMENT_PLAYER_IS_SAME_SEX");
    check(f.data.era_changed.Empty(), "era handlers released");
}

void era_thresholds() {
    Fixture f;
    GameEraAtLeastExpansion least(f.data);
    GameEraAtMostExpansion most(f.data);
    GameEraIs equal(f.data);
    f.args.era = -1;
    check(!least.Initialize(f.params) && !most.Initialize(f.params) && !equal.Initialize(f.params),
          "missing argument");
    f.args.era = 0;
    f.people.current_era = -1;
    check(least.Initialize(f.params) && most.Initialize(f.params) && equal.Initialize(f.params) &&
          !least.IsMet() && !most.IsMet() && !equal.IsMet(), "no current era");
    f.eras.SetCurrentEra(1, 0);
    check(!least.IsMet() && most.GetState() == AlwaysMet && !equal.IsMet(), "chronology before threshold");
    f.eras.SetCurrentEra(3, 5);
    check(least.GetState() == AlwaysMet && most.GetState() == AlwaysMet && equal.GetState() == AlwaysMet,
          "different era with equal chronology");
    f.eras.SetCurrentEra(2, 10);
    check(least.Test() == AlwaysMet && most.Test() == NotMet && equal.Test() == NotMet &&
          most.IsMet() && equal.IsMet(), "callbacks only refresh qualifying transitions");
    most.ForceState(NotMet);
    equal.ForceState(NotMet);
    least.ForceState(NotMet);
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
    CivilizationLevel level(f.data);
    PlayerIsSameSex same(f.data);
    f.config.slots[0].level = initialization::MakeHash("ONE");
    f.config.slots[1].level = initialization::MakeHash("TWO");
    check(level.Initialize(f.params) && level.Test() == AlwaysMet, "empty hashes are wildcards");
    f.args.owner_level = "ONE";
    f.args.opponent_level = "TWO";
    check(level.Initialize(f.params) && level.IsMet(), "ordered levels");
    f.args.owner_level = "TWO";
    check(level.Initialize(f.params) && level.GetState() == NeverMet, "owner mismatch");
    f.args.owner_level.clear();
    f.args.opponent_level = "ONE";
    check(level.Initialize(f.params) && level.GetState() == NeverMet, "opponent mismatch");
    f.config.slots[0].leader = 100;
    f.config.slots[1].leader = 200;
    f.data.leader_sex[100] = "Female";
    check(same.Initialize(f.params) && same.Test() == NeverMet, "missing leader");
    f.data.leader_sex[200] = "female";
    check(same.Test() == NeverMet, "case-sensitive sex string");
    f.data.leader_sex[200] = "Female";
    check(same.Test() == AlwaysMet, "same leader field");
    f.params.context.reset();
    check(same.Initialize(f.params) && same.Test() == NeverMet, "missing player");
}

void traits() {
    Fixture f;
    GameHasCivilizationOrLeaderTrait game(f.data);
    PlayerHasCivilizationOrLeaderTrait player(f.data);
    f.args.trait = "TRAIT_FOUNDER";
    f.data.trait_indices[initialization::MakeHash(f.args.trait.c_str())] = 7;
    f.other_player.civilization_traits = std::vector<int>{7};
    check(game.Initialize(f.params) && player.Initialize(f.params) && game.Test() == Met &&
          player.Test() == NotMet, "player path discards a positive civilization lookup");
    f.other_player.civilization_traits.reset();
    f.other_player.leader_traits = std::vector<int>{2, 7};
    check(game.Test() == Met && player.Test() == NotMet, "leader-only match");
    f.game.lists.majors = {0};
    check(game.Test() == NotMet, "only living majors");
    f.viewer.civilization_traits = std::vector<int>{7};
    f.subject_game = false;
    check(game.Test() == NotMet, "missing game interface");
    f.subject_game = true;
    f.data.trait_indices.clear();
    check(game.Test() == NotMet, "unknown trait definition");
}

void feature() {
    Fixture f;
    MapHasFeature leaf(f.data);
    check(leaf.Initialize(f.params) && leaf.GetState() == NeverMet, "feature missing");
    f.yields.plots.back().feature = 1;
    check(!leaf.IsMet() && leaf.Initialize(f.params) && leaf.GetState() == AlwaysMet, "last plot at initialization");
    f.subject_game = false;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "subject must expose game");
    f.subject_game = true;
    f.args.feature = -1;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing definition cannot match empty plot");
}

void player_era() {
    Fixture f;
    f.registration<PlayerEraAtLeast>("REQUIREMENT_PLAYER_ERA_AT_LEAST");
    f.args.era = 0; // Resolved ERA_INDUSTRIAL has chronology 1.
    f.game.players[0].era = 1;
    f.game.players[1].era = 2;
    {
        PlayerEraAtLeast leaf(f.data);
        check(leaf.Initialize(f.params) && leaf.OnInitialize(f.params) && leaf.Test() == NotMet,
              "use context chronology, not subject or raw index");
        f.game.players[0].era = 3;
        f.data.player_era_changed.Emit(1, 1, 3);
        check(!leaf.IsMet(), "unrelated player");
        f.data.player_era_changed.Emit(0, 1, 1);
        check(leaf.GetState() == Met, "equal chronology from live player");
        f.game.players[0].era = 2;
        check(leaf.Test() == Met, "later era");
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
    c6::test::CheckFreshRequirement(PlayerEraAtLeast(f.data));
    check(PlayerEraAtLeast::GetTypeName() == "REQUIREMENT_PLAYER_ERA_AT_LEAST", "requirement type");
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(GameEraAtLeastExpansion(f.data));
    CheckFreshRequirement(GameEraAtMostExpansion(f.data));
    CheckFreshRequirement(GameEraIs(f.data));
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CivilizationLevel
// XP2 test 0x2435020
void test_0x2435020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435020";
}
// XP2 test 0x2506140
void test_0x2506140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2506140";
}
// XP2 test 0x2377b50
void test_0x2377b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2377b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeastExpansion
// XP2 test 0x23b4f30
void test_0x23b4f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4f30";
}
// XP2 test 0x23b4f90
void test_0x23b4f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4f90";
}
// XP2 test 0x23b4de0
void test_0x23b4de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtMostExpansion
// XP2 test 0x23b51b0
void test_0x23b51b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b51b0";
}
// XP2 test 0x23b5210
void test_0x23b5210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5210";
}
// XP2 test 0x23b5060
void test_0x23b5060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraIs
// XP2 test 0x23b5430
void test_0x23b5430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5430";
}
// XP2 test 0x23b5490
void test_0x23b5490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5490";
}
// XP2 test 0x23b52e0
void test_0x23b52e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b52e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameHasCivilizationOrLeaderTrait
// XP2 test 0x25b3d50
void test_0x25b3d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b3d50";
}
// XP2 test 0x23b5610
void test_0x23b5610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5610";
}
// XP2 test 0x23b5560
void test_0x23b5560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5560";
}
// XP2 test 0x23b5570
void test_0x23b5570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::MapHasFeature
// XP2 test 0x24350e0
void test_0x24350e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24350e0";
}
// XP2 test 0x2511de0
void test_0x2511de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2511de0";
}
// XP2 test 0x237ad30
void test_0x237ad30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ad30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait
// XP2 test 0x25210d0
void test_0x25210d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25210d0";
}
// XP2 test 0x2380320
void test_0x2380320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2380320";
}
// XP2 test 0x2380280
void test_0x2380280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2380280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameSex
// XP2 test 0x2437170
void test_0x2437170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437170";
}
// XP2 test 0x25cb650
void test_0x25cb650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25cb650";
}
// XP2 test 0x23bfd10
void test_0x23bfd10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bfd10";
}
#endif // XP2 scaffold
