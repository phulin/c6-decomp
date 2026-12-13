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

void registration() {
    Fixture f;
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
} // namespace

int main() try {
    registration();
    era_thresholds();
    levels();
    traits();
    feature();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
