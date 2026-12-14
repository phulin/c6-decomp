#include "requirement_fixture.hpp"
#include "c6/victory/team_victory.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/quests/upkeep.hpp"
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
    c6::test::CheckFreshRequirement(zero);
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
    c6::test::CheckFreshRequirement(empty);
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

// XP2 test 0x22172a0 ScoringLineItem::SetCategory
// XP2 test 0x22172c0 ScoringLineItem::SetLineItemType
// XP2 test 0x2217300 ScoringLineItem::SetName
// XP2 test 0x226de60 ScoringLineItem::ScoringLineItem
// XP2 test 0x226dee0 ScoringLineItem::SetDatabaseRowId
// XP2 test 0x226def0 ScoringLineItem::SetIsBuildings
// XP2 test 0x226df00 ScoringLineItem::SetIsCities
// XP2 test 0x226df10 ScoringLineItem::SetIsCivics
// XP2 test 0x226df20 ScoringLineItem::SetIsConverted
// XP2 test 0x226df30 ScoringLineItem::SetIsDistricts
// XP2 test 0x226df40 ScoringLineItem::SetIsEraScore
// XP2 test 0x226df50 ScoringLineItem::SetIsGoldPerTurn
// XP2 test 0x226df60 ScoringLineItem::SetIsGreatPeople
// XP2 test 0x226df80 ScoringLineItem::SetMultiplier
// XP2 test 0x226df90 ScoringLineItem::SetIsPillage
// XP2 test 0x226dfb0 ScoringLineItem::SetIsPopulation
// XP2 test 0x226dfd0 ScoringLineItem::SetIsReligion
// XP2 test 0x226dff0 ScoringLineItem::SetIsScaleByCost
// XP2 test 0x226e010 ScoringLineItem::SetIsScoringScenario1
// XP2 test 0x226e030 ScoringLineItem::SetIsScoringScenario2
// XP2 test 0x226e050 ScoringLineItem::SetIsScoringScenario3
// XP2 test 0x226e070 ScoringLineItem::SetIsTechs
// XP2 test 0x226e090 ScoringLineItem::SetTieBreakerPriority
// XP2 test 0x226e0a0 ScoringLineItem::SetIsTrade
// XP2 test 0x226e0c0 ScoringLineItem::SetIsWonders
// XP2 test 0x22802c0 ScoringLineItem::~ScoringLineItem
// XP2 test 0x2280300 ScoringLineItem::~ScoringLineItem
// XP2 test 0x2303420 ScoringLineItem::SetCollectionIndex
// XP2 test 0x2303950 ScoringLineItem::GetTypeHash
// XP2 test 0x231e2b0 ScoringLineItem::ResolveProperties
// XP2 test 0x231e2e0 ScoringLineItem::GetTypeName
// XP2 test 0x2320be0 ScoringLineItem::GetDatabaseRowId
// XP2 test 0x2320f30 ScoringLineItem::SetCategoryReference

// XP2 test 0x23c9040 TeamDominationVictory::GetTypeName
// XP2 test 0x23c9050 TeamDominationVictory::GetTypeInfo
// XP2 test 0x23c95d0 TeamDominationVictory::~TeamDominationVictory

// XP2 test 0x23932b0 TeamHasHighestScore::GetTypeName
// XP2 test 0x23932c0 TeamHasHighestScore::GetTypeInfo
// XP2 test 0x2393520 TeamHasHighestScore::~TeamHasHighestScore
