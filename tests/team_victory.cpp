#include "c6/team_victory.hpp"
#include "c6/city_transfer.hpp"
#include "c6/player_events.hpp"
#include "c6/upkeep.hpp"
#include "construction_fixture.hpp"

#include <iostream>

namespace {
using namespace c6;
using namespace c6::victory;
using namespace c6::requirements;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    city_transfer::World transfers{cities};
    TeamWorld world{game, transfers};
    Parameters params{std::make_shared<Definition>()};

    Fixture() {
        game.lists.alive = {0, 1, 2, 3};
        game.lists.majors = {0, 1, 2};
        game.lists.ever_majors = {0, 1, 2, 4};
        for (auto p : game.lists.alive) {
            config.slots[p].team = p == 2 ? 0 : p;
            config.slots[p].level = p == 3 ? initialization::none : initialization::major;
            processor.players[p].valid = processor.players[p].alive = true;
            cities.players[p].peak = 1;
        }
        city.original_capital = true;
        city.identity.original_owner = 0;
    }
};

void score_filter() {
    std::vector<TeamScore> rows;
    TeamHasHighestScore::FilterByHighestScore(rows);
    check(rows.empty() && !TeamHasHighestScore::ContainsTeam(rows, 0), "empty scores");
    rows = {{1, -90}, {4, -5}, {3, -7}, {2, -5}};
    TeamHasHighestScore::FilterByHighestScore(rows);
    check(rows == std::vector<TeamScore>{{4, -5}, {2, -5}} &&
          TeamHasHighestScore::ContainsTeam(rows, 2) &&
          !TeamHasHighestScore::ContainsTeam(rows, 1), "stable maximum and membership");
}

void team_scores() {
    Fixture f;
    score::Player a, b, c;
    a.scenario1 = 1;
    b.scenario1 = 100;
    c.scenario1 = 3;
    score::Scoring first(a), second(b), third(c);
    first.cached_turn = second.cached_turn = third.cached_turn = f.processor.turn;
    first.cached_score = 20;
    second.cached_score = 40;
    third.cached_score = 21;
    auto& w = f.world;
    influence::PlayerInfluence influence;
    PlayerResources resources{Economic{100}, {}};
    std::array<std::optional<PlayerUpkeep>, 3> upkeep;
    const std::array components{&first, &second, &third};
    for (Id id : {0, 1, 2}) {
        auto& state = f.grants.State(id);
        auto& live = upkeep[id].emplace(f.techs, state.techs, state.treasury, f.culture, state.culture,
                                       influence, resources);
        live.scoring = components[id];
        f.game.players[id].upkeep = &live;
    }
    auto& signals = f.game.GetSignals();
    const TieBreaker items[] = {{{score::scenario2}, 1}, {{score::scenario1}, 5}};
    w.tie_breakers = items;
    TieBreaker item{{score::cities}, -42};
    check(item.GetTieBreakerPriority() == -42 && items[1].GetTieBreakerPriority() == 5,
          "line priority is a signed definition field");
    bool rejected = false;
    try { (void)w.GetScoring(3); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected, "a missing scoring component cannot silently supply zero");
    check(&w.GetScoring(1) == &second && w.GetScore(0) == 20, "current-turn scoring component");
    TeamHasHighestScore zero(w, 0), one(w, 1), minor(w, 3), invalid(w, none), absent(w, 0, false);
    check(zero.Initialize(f.params) && one.Initialize(f.params) && zero.IsMet() && !one.IsMet(),
          "sum living majors by team");
    check(zero.OnInitialize(f.params) && !signals.player_turn_start.Empty() &&
          !signals.turn_started.Empty() && !signals.turn_ended.Empty(), "rebind all three turn signals");
    check(minor.Test() == NotMet && invalid.Test() == NotMet && absent.Test() == NotMet,
          "no major, no team or no game interface");
    second.cached_score = 41;
    signals.turn_started.Emit(6);
    check(zero.IsMet() && !one.IsMet(), "subject subtotal repeated, lowest ID wins tie");
    second.cached_score = 42;
    signals.turn_ended.Emit(7);
    check(one.IsMet() && !zero.IsMet(), "turn end refresh");
    second.cached_score = 40;
    signals.player_turn_start.Emit(3);
    check(zero.IsMet() && !one.IsMet(), "any player start refresh");
    f.game.lists.majors = {0, 1};
    zero.OnGameTurnIncremented();
    check(!zero.IsMet(), "eliminated teammate drops from total");
    first.cached_score = 1 << 23;
    second.cached_score = -1;
    check(one.Test() == Met, "Q8 accumulation wraps at bit 31");
    {
        TeamHasHighestScore transient(w, 0);
        check(transient.Initialize(f.params), "temporary score requirement");
    }
    signals.turn_started.Emit(8);
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "score queries preserve both streams");
}

void domination() {
    Fixture f;
    auto& w = f.world;
    auto& rival = f.cities.players[1];
    auto& foreign = rival.cities.try_emplace(50, WorkerCityID{1, 50},
                                            f.grants.State(1).religion).first->second;
    foreign.original_capital = true;
    foreign.identity.original_owner = 4;
    auto& minor = f.cities.players[3].cities.try_emplace(60, WorkerCityID{3, 60},
                                                       f.grants.State(3).religion).first->second;
    minor.original_capital = true;
    minor.identity.original_owner = 3;
    check(&w.GetWasEverAliveMajorIDs() == &f.game.lists.ever_majors && w.HasEverBuiltACity(2),
          "eliminated founders survive and peak outlives the final city");
    Id current = 7, total = 8;
    TeamDominationVictory empty(w, none);
    check(empty.Initialize(f.params) && empty.GetState() == NeverMet &&
          !empty.GetProgress(current, total) && current == 7 && total == 8, "missing team");
    TeamDominationVictory rule(w, 0);
    check(rule.Initialize(f.params) && rule.GetState() == NotMet &&
          rule.GetProgress(current, total) && current == 1 && total == 2,
          "major's original capital held by a rival counts even after elimination");
    auto& state = f.transfers.states[1][50];
    state.destroying = true;
    check(rule.Test() == NotMet, "destruction started before delayed death still counts");
    foreign.queue.effects.delayed_death = true;
    w.razed.Emit(1, nullptr);
    foreign.original_capital = false;
    w.razed.Emit(1, &foreign);
    check(!rule.IsMet(), "ignore null and non-capital razes");
    foreign.original_capital = true;
    w.razed.Emit(1, &foreign);
    check(rule.GetState() == AlwaysMet && rule.GetProgress(current, total) &&
          current == 1 && total == 1, "exclude a departing capital");
    state.transferring = true;
    w.built.Emit(&foreign, false);
    check(!rule.IsMet() && rule.GetProgress(current, total) && total == 2,
          "retain a transferring capital");
    f.config.slots[1].team = 0;
    w.destroyed.Emit(&foreign);
    check(rule.IsMet() && rule.GetProgress(current, total) && current == 2,
          "capital held by another team member");
    f.cities.players.erase(2);
    w.player_destroyed.Emit(2);
    check(rule.IsMet(), "same team removal ignored");
    w.player_destroyed.Emit(3);
    check(!rule.IsMet() && rule.GetProgress(current, total) && current == 2 && total == 3,
          "a living major without a first settlement increases the target");
    f.processor.players[3].alive = false;
    check(rule.Test() == AlwaysMet, "no living opponents bypasses city conditions");
    f.game.lists.alive.clear();
    check(rule.Test() == NeverMet && !rule.GetProgress(current, total) && current == 2 && total == 3,
          "empty manager roster preserves output arguments");
}
}

int main() {
    try {
        score_filter();
        team_scores();
        domination();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItem
// XP2 test 0x226de60
void test_0x226de60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226de60";
}
// XP2 test 0x22802c0
void test_0x22802c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22802c0";
}
// XP2 test 0x2280300
void test_0x2280300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280300";
}
// XP2 test 0x2320be0
void test_0x2320be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320be0";
}
// XP2 test 0x226dee0
void test_0x226dee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226dee0";
}
// XP2 test 0x2303420
void test_0x2303420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2303420";
}
// XP2 test 0x2303950
void test_0x2303950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2303950";
}
// XP2 test 0x231e2e0
void test_0x231e2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e2e0";
}
// XP2 test 0x2b7c6f0
void test_0x2b7c6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c6f0";
}
// XP2 test 0x226def0
void test_0x226def0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226def0";
}
// XP2 test 0x22172a0
void test_0x22172a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22172a0";
}
// XP2 test 0x2b7c5d0
void test_0x2b7c5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c5d0";
}
// XP2 test 0x226df00
void test_0x226df00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df00";
}
// XP2 test 0x2b7c5e0
void test_0x2b7c5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c5e0";
}
// XP2 test 0x226df10
void test_0x226df10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df10";
}
// XP2 test 0x2b7c700
void test_0x2b7c700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c700";
}
// XP2 test 0x226df20
void test_0x226df20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df20";
}
// XP2 test 0x2b7c5f0
void test_0x2b7c5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c5f0";
}
// XP2 test 0x226df30
void test_0x226df30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df30";
}
// XP2 test 0x2b7c6e0
void test_0x2b7c6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c6e0";
}
// XP2 test 0x226df40
void test_0x226df40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df40";
}
// XP2 test 0x2b7c670
void test_0x2b7c670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c670";
}
// XP2 test 0x226df50
void test_0x226df50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df50";
}
// XP2 test 0x2b7c600
void test_0x2b7c600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c600";
}
// XP2 test 0x226df60
void test_0x226df60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df60";
}
// XP2 test 0x22172c0
void test_0x22172c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22172c0";
}
// XP2 test 0x2b7c5c0
void test_0x2b7c5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c5c0";
}
// XP2 test 0x226df80
void test_0x226df80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df80";
}
// XP2 test 0x2217300
void test_0x2217300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2217300";
}
// XP2 test 0x2b7c660
void test_0x2b7c660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c660";
}
// XP2 test 0x226df90
void test_0x226df90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226df90";
}
// XP2 test 0x2b7c610
void test_0x2b7c610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c610";
}
// XP2 test 0x226dfb0
void test_0x226dfb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226dfb0";
}
// XP2 test 0x2b7c620
void test_0x2b7c620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c620";
}
// XP2 test 0x226dfd0
void test_0x226dfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226dfd0";
}
// XP2 test 0x226dff0
void test_0x226dff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226dff0";
}
// XP2 test 0x2b7c680
void test_0x2b7c680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c680";
}
// XP2 test 0x226e010
void test_0x226e010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e010";
}
// XP2 test 0x2b7c6a0
void test_0x2b7c6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c6a0";
}
// XP2 test 0x226e030
void test_0x226e030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e030";
}
// XP2 test 0x2b7c6c0
void test_0x2b7c6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c6c0";
}
// XP2 test 0x226e050
void test_0x226e050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e050";
}
// XP2 test 0x2b7c630
void test_0x2b7c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c630";
}
// XP2 test 0x226e070
void test_0x226e070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e070";
}
// XP2 test 0x226e090
void test_0x226e090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e090";
}
// XP2 test 0x2b7c650
void test_0x2b7c650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c650";
}
// XP2 test 0x226e0a0
void test_0x226e0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e0a0";
}
// XP2 test 0x2b7c640
void test_0x2b7c640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7c640";
}
// XP2 test 0x226e0c0
void test_0x226e0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226e0c0";
}
// XP2 test 0x2320f30
void test_0x2320f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320f30";
}
// XP2 test 0x231e2b0
void test_0x231e2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDominationVictory
// XP2 test 0x25dba50
void test_0x25dba50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25dba50";
}
// XP2 test 0x23c95d0
void test_0x23c95d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c95d0";
}
// XP2 test 0x23c9040
void test_0x23c9040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c9040";
}
// XP2 test 0x23c9050
void test_0x23c9050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c9050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasHighestScore
// XP2 test 0x2551950
void test_0x2551950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2551950";
}
// XP2 test 0x2393520
void test_0x2393520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2393520";
}
// XP2 test 0x23932b0
void test_0x23932b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23932b0";
}
// XP2 test 0x23932c0
void test_0x23932c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23932c0";
}
#endif // XP2 scaffold
