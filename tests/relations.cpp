#include "c6/relations.hpp"

#include "c6/city_transfer.hpp"
#include "c6/governors.hpp"
#include "c6/trade.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6::diplomacy;
using enum RelationSignal;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    DiplomaticRelations game{4};
    PlayerDiplomacy p[4];
    std::vector<std::tuple<RelationSignal, Int, Int, Int>> signals;
    std::vector<std::tuple<Id, Int, Int, Int>> reports;
    std::vector<std::tuple<Id, Int, Int>> notices;
    std::vector<std::tuple<Int, Int, bool>> visibility;
    Fixture() {
        for (Int i = 0; i < 4; ++i) {
            p[i].player = i;
            game.players[i] = &p[i];
        }
        game.level_two = 10;
        game.level_three = 25;
        game.effects.signal = [&](RelationSignal s, Int a, Int b, Int value) {
            signals.emplace_back(s, a, b, value);
        };
        game.effects.report = [&](Id id, Int a, Int b, Int value) {
            reports.emplace_back(id, a, b, value);
        };
        game.effects.notify = [&](Id id, Int recipient, Int other) {
            notices.emplace_back(id, recipient, other);
        };
        game.effects.visibility = [&](Int a, Int b, bool value) { visibility.emplace_back(a, b, value); };
    }
};

void TestRelationships() {
    Fixture f;
    auto& g = f.game;
    check(g.HasMet(0, 0) && !g.HasMet(0, 2) && g.GetMetTurn(1, 1) == -1, "self and new contact");
    g.SetHasMet(2, 0, 7);
    g.SetHasMet(0, 2, 8);
    check(g.GetMetTurn(2, 0) == 8 && g.HasMet(0, 2) && f.p[2].met[0] && f.p[0].met[2],
          "repeat contact writes turn and both player views");
    g.SetHasDeclaredFriendship(3, 1, true, 4);
    g.SetHasDeclaredFriendship(3, 1, true, 5);
    check(g.HasDeclaredFriendship(1, 3) && g.GetDeclaredFriendshipTurn(1, 3) == 5 &&
          !g.HasDeclaredFriendship(3, 3) && g.GetDeclaredFriendshipTurn(1, 4) == -1 &&
          f.signals.size() == 2 && f.reports.back() == std::tuple{0x8654469fu, 3, 1, 1},
          "friendship stamps and signals even a repeated declaration");
    g.SetIsInDefensivePact(3, 0, true, 2);
    check(g.IsInDefensivePact(0, 3) && !g.IsInDefensivePact(0, 0) && g.pairs[0].pact_turn == 2,
          "symmetric defensive pact");
    g.allies_share_visibility = true;
    g.SetPermanentAlliance(2, 3, 9);
    check(g.IsPermanentlyAllied(3, 2) && !g.IsAllied(2, 3) && g.HasDeclaredFriendship(2, 3) &&
          !g.IsInDefensivePact(2, 3) && f.signals.back() == std::tuple{alliance_started, 2, 3, -1} &&
          f.visibility == decltype(f.visibility){{2, 3, true}, {3, 2, true}}, "permanent grants");

    f.visibility.clear();
    f.p[1].shared_visibility = true;
    g.SetIsAllied(1, 3, 0, 6);
    const auto count = f.signals.size();
    g.SetIsAllied(3, 1, 0, 6);
    check(g.GetAllianceType(3, 1) == 0 && g.GetAllianceType(1, 1) == -1 &&
          g.IsInDefensivePact(3, 1) && f.signals.size() == count && f.visibility.size() == 2 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 1, 3, 0}, "enum zero and same-turn duplicate");
    g.SetIsAllied(1, 3, 0, 7);
    g.ResetAllianceDuration(3, 1, 8);
    check(g.GetDeclaredAllianceTurn(1, 3) == 8 && g.GetDeclaredAllianceTurn(-1, 1) == -1 &&
          f.signals.size() == count + 2 && f.visibility.size() == 2, "renew and reset");
    g.SetIsAllied(3, 1, -1, 10);
    g.ResetAllianceDuration(1, 3, 11);
    check(!g.IsInDefensivePact(1, 3) && g.GetDeclaredAllianceTurn(3, 1) == 10 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 3, 1, 1} &&
          f.reports[f.reports.size()-2] == std::tuple{0x068c17efu, 3, 1, 0} &&
          f.visibility.back() == std::tuple{1, 3, false}, "removal effects and ignored reset");
}

void TestPlayerAlliance() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.IndividualSetHasAllied(6, 0, g, 1);
    check(f.signals.empty(), "invalid player");
    c6::religion::PlayerReligion religion{0};
    c6::found_city::Player cities[2];
    for (Int i : {0, 1}) {
        cities[i].cities.try_emplace(3, c6::WorkerCityID{i, 3}, religion);
        g.sources[i].cities = &cities[i];
    }
    c6::initialization::Player roster;
    roster.city_order = {3, 1};
    cities[0].cities.try_emplace(1, c6::WorkerCityID{0, 1}, religion);
    g.sources[0].roster = &roster;
    std::vector<Int> order;
    g.effects.displace_spies = [&](c6::WorkerCityID key, Int other) {
        check(key.owner == 1 - other, "spy visitor");
        order.push_back(key.id == 1 ? 2 : key.owner);
    };
    g.effects.expel = [&](Int owner, Int) { order.push_back(10 + owner); };
    g.effects.recheck_visibility = [&](Int first, Int) { order.push_back(20 + first); };
    a.SetHasOpenBordersFrom(1, true, g, 1);
    a.SetHasAllied(1, 2, g, 2);
    b.IndividualSetHasAllied(0, 2, g, 3);
    check(a.allied[1] && b.allied[0] && a.open_borders_from[1] == 2 && b.open_borders_from[0] == 1 &&
          order == std::vector<Int>{0, 2, 1, 20}, "grant both borders and displace in city order once");
    a.IndividualSetHasAllied(1, 3, g, 4);
    check(a.open_borders_from[1] == 2 && order.size() == 8, "type switch keeps border count");
    order.clear();
    b.SetHasAllied(0, -1, g, 5);
    check(!a.allied[1] && !b.allied[0] && a.open_borders_from[1] == 1 && b.borders_closed_turn[0] == 5 &&
          order == std::vector<Int>{11, 1, 0, 2, 21}, "last border closes before spy checks");
    b.SetHasOpenBordersFrom(0, false, g, 6);
    check(b.open_borders_from[0] == 0 && b.borders_closed_turn[0] == 6 && order.back() == 11 &&
          f.signals.back() == std::tuple{borders, 1, 0, 0}, "already closed still expels");
    g.SetPermanentAlliance(0, 1, 6);
    a.SetHasAllied(1, 2, g, 7);
    check(a.open_borders_from[1] == 1 && !b.open_borders_from[0], "permanent skips border grants");
}

void TestPoints() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    a.alliance_points.resize(2);
    a.ChangeAlliancePointsWithPlayer(2, 8);
    a.ChangeAlliancePointsWithPlayer(-1, 8);
    check(!a.GetAlliancePointsWithPlayer(-1) && !a.GetAlliancePointsWithPlayer(2), "invalid indices");
    a.ChangeAlliancePointsWithPlayer(1, -1);
    check(!a.GetAllianceLevelWithPlayer(1, g), "negative points");
    g.speed.cost_percent = 150;
    a.ChangeAlliancePointsWithPlayer(1, 15);
    check(a.GetAllianceLevelWithPlayer(1, g) == 1 && a.GetAlliancePointsWithPlayer(1) == 14,
          "game speed threshold");
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAllianceLevelWithPlayer(1, g) == 2, "inclusive threshold");
    a.alliance_points[1] = std::numeric_limits<Int>::max();
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAlliancePointsWithPlayer(1) == std::numeric_limits<Int>::min(), "signed wrap");
    g.points_multiplier = 10;
    g.points_trade = 4;
    g.points_society = 7;
    a.trade_modifier = 2;
    f.p[1].trade_modifier = -1;
    a.common_enemy_modifier = 3;
    f.p[1].common_enemy_modifier = 2;
    a.alliance_modifier = -2;
    f.p[1].alliance_modifier = 3;
    g.effects.same_society = [](Int a, Int b) { return a == 0 && b == 1 ? 0 : -1; };
    for (Int enemy : {2, 3}) for (Int owner : {0, 1}) g.war_types[g.index(enemy, owner)] = 0;
    c6::Map map{44, 26, true, false};
    c6::trade::Manager trade{map};
    const c6::WorkerCityID one{0, 1}, two{0, 2}, three{1, 3};
    trade.cities = {{one}, {two}, {three}};
    auto route = [&](auto from, auto to) {
        trade.graph.AddPath(from, to, {1, 2});
        trade.graph.AddRoute(from, to, {});
    };
    route(one, three);
    route(two, three);
    g.trade = &trade;
    check(CountOutgoingRoutesTo(trade, 0, 1) == 2 && !CountOutgoingRoutesTo(trade, 1, 0) &&
          g.GetAlliancePointsPerTurn(0, 1, {}) == 23, "one bonus per direction independent of count");
    route(three, one);
    const Int living[]{3, 1, 2, 0};
    check(g.GetAlliancePointsPerTurn(0, 1, living) == 33, "two directions, one common enemy bonus");
}

void TestScores() {
    Fixture f;
    auto& g = f.game;
    auto& pair = g.pairs.at(g.index(1, 2));
    g.ChangeGrievanceAndTension(1, 2, -12, 4);
    check(g.GetGrievanceScore(2, 1) == 12 && g.GetGrievanceScore(1, 2) == -12 &&
          g.GetTensionScore(1, 2) == 12 && g.GetLastTensionIncreaseTurn(2, 1) == 4,
          "negative grievance assigns other holder and positive tension");
    g.ChangeGrievanceScore(1, 2, 15, 5);
    g.ChangeTensionScore(2, 1, -13, 5);
    check(pair.holder == 1 && pair.grievance == 3 && pair.grievance_turn == 5 &&
          !g.GetTensionScore(2, 1) && g.GetLastTensionIncreaseTurn(1, 2) == 4, "crossover and floor");
    g.ChangeGrievanceScore(2, 1, 3, 6);
    check(!g.GetGrievanceScore(1, 2) && pair.holder == 1, "exact cancellation retains holder");
    g.DecayGrievanceScore(1, 2, 7);
    check(pair.holder == -1 && pair.grievance_turn == 6 && !g.GetGrievanceScore(1, 2) &&
          !g.GetTensionScore(1, 1) && !g.GetGrievanceScore(1, 1) &&
          g.GetLastTensionIncreaseTurn(-1, 2) == -1, "decay clears holder without restamping");
    g.ChangeGrievanceAndTension(1, 2, 19, 7);
    g.grievance_decay_rate = 5;
    f.p[1].grievance_decay_disabled = true;
    f.p[1].grievance_decay_modifier = 50;
    check(g.ComputeGrievanceChangePerTurn(1, 2, 8) == -7 &&
          g.ComputeGrievanceChangePerTurn(2, 1, 8) == -7, "holder percent truncates toward zero");
    f.p[2].grievance_decay_disabled = true;
    check(!g.ComputeGrievanceChangePerTurn(1, 2, 8), "other player disables decay");
    f.p[2].grievance_decay_disabled = false;
    f.p[1].grievance_decay_modifier = -30;
    g.war_types[g.index(1, 2)] = 0;
    check(!g.ComputeGrievanceChangePerTurn(2, 1, 8), "wartime freeze");
    g.war_types[g.index(1, 2)] = -1;
    g.DecayGrievanceScore(2, 1, 9);
    check(g.GetGrievanceScore(1, 2) == 14 && g.GetTensionScore(2, 1) == 19,
          "negative modifier ignored, tension unaffected");
}

void TestOccupation() {
    Fixture f;
    auto& g = f.game;
    g.grievance_decay_rate = 6;
    g.possess_capital = 12;
    g.possess_city = 3;
    c6::city_transfer::Diplomacy occ[2];
    occ[0].occupying[1] = occ[1].occupying[0] = true;
    g.sources[0].occupation = &occ[0];
    g.sources[1].occupation = &occ[1];
    c6::religion::PlayerReligion religion{1};
    c6::found_city::Player cities;
    auto& city = cities.cities.try_emplace(7, c6::WorkerCityID{1, 7}, religion).first->second;
    city.original_capital = true;
    city.identity.original_owner = 0;
    g.sources[1].cities = &cities;
    check(g.sources[1].IsOccupyingOriginalCapital(0) && !g.sources[1].IsOccupyingOriginalCapital(1),
          "original capital checks original owner");
    g.DecayGrievanceScore(0, 1, 1);
    auto& pair = g.pairs[g.index(0, 1)];
    check(pair.grievance == 9 && pair.holder == -1 && g.GetGrievanceScore(0, 1) == 0,
          "occupation without a holder changes the raw amount only");
    g.ChangeGrievanceScore(0, 1, 1, 2);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 2) == 3 && g.ComputeGrievanceChangePerTurn(1, 0, 2) == 3,
          "occupation signs and capital precedence");
    c6::identity::Player player{.id=1};
    c6::identity::Context world{};
    c6::governors::Rules rules;
    c6::City capital{1, 0};
    c6::identity::CulturalIdentity host{capital, 0, {21, 12}};
    host.capital = true;
    c6::governors::Site site{7, host};
    c6::governors::Governors governors{player, world, rules, {&site, 1}};
    auto& governor = governors.instances[2];
    governor.id = 0x20002;
    governor.assigned = site.key();
    g.sources[1].governors = &governors;
    auto& m = g.sources[1].modifiers[governor.id];
    m = {5, {{7, 2}, {-1, 3}}};
    check(m.GetModifiedGrievancePointsCalculated(6) == 6 && !m.GetModifiedGrievancePointsCalculated(5),
          "governor intervals");
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "assignment alone has no effect");
    governor.established = true;
    check(g.ComputeGrievanceChangePerTurn(1, 0, 6) == -3 && g.GetAlliancePointsPerTurn(0, 1, {}) == 5,
          "established governor at holder capital");
    host.capital = false;
    m.alliance_points = -2;
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "non-capital and nonpositive governor points");
}

void TestTurn() {
    Fixture f;
    auto& g = f.game;
    const Int living[]{2, 0, 1};
    g.ever_alive_majors = {3, 1, 2, 0};
    g.points_multiplier = 5;
    g.friendship_limit = 10;
    g.alliance_limit = 20;
    g.speed.scaling = {{0xafc894aa, 100, {{10, 4}, {20, 3}}}};
    g.grievance_decay_rate = 4;
    g.SetHasMet(0, 3, 0);
    g.SetHasMet(1, 3, 0);
    g.war_types[g.index(1, 3)] = 0;
    for (Int i : {0, 1, 2}) g.ChangeGrievanceScore(i, 3, 9, 1);
    f.p[0].SetHasAllied(2, 1, g, 1);
    g.SetHasDeclaredFriendship(0, 2, true, 1);
    g.SetHasDeclaredFriendship(1, 2, true, 1);
    g.SetPermanentAlliance(0, 1, 1);
    f.p[0].SetHasAllied(1, 1, g, 0);
    f.p[2].alliance_points[0] = 9;
    f.signals.clear();
    g.DoTurn(4, living);
    check(f.notices.empty() && f.signals.empty() && g.IsAllied(1, 0) &&
          f.p[2].alliance_points[0] == 14 && f.p[0].alliance_points[2] == 5,
          "cutoff gate, lower ID level drives signal");
    check(g.GetGrievanceScore(0, 3) == 5 && g.GetGrievanceScore(1, 3) == 9 &&
          g.GetGrievanceScore(2, 3) == 9, "ever-alive decay skips wars and unmet");
    g.DoTurn(5, living);
    check(!g.IsAllied(0, 2) && !g.HasDeclaredFriendship(2, 0) && g.HasDeclaredFriendship(1, 2) &&
          g.HasDeclaredFriendship(1, 0) && !g.IsAllied(0, 1) && g.IsPermanentlyAllied(1, 0) &&
          g.GetDeclaredFriendshipTurn(0, 2) == 5 && g.GetGrievanceScore(0, 3) == 1,
          "expiry and permanent friendship exception");
    check(f.signals.at(0) == std::tuple{alliance_level, 0, 2, 2} &&
          f.signals.at(1) == std::tuple{alliance_level, 0, 1, 2} &&
          f.signals.at(2) == std::tuple{alliance_ended, 2, 0, 1},
          "points pass precedes roster-ordered expiration");
    check(f.notices == decltype(f.notices){{0x26f5feecu, 2, 0}, {0x26f5feecu, 0, 2},
          {0x26f5feecu, 1, 0}, {0x26f5feecu, 0, 1}, {0xff0932c7u, 0, 2},
          {0xff0932c7u, 2, 0}, {0xff0932c7u, 1, 0}, {0xff0932c7u, 0, 1}},
          "notifications second party first, once per pair");
    f.notices.clear();
    g.DoTurn(6, living);
    check(!g.HasDeclaredFriendship(1, 2) && !g.GetGrievanceScore(0, 3) &&
          f.notices == decltype(f.notices){{0x8090125au, 1, 2}, {0x8090125au, 2, 1}},
          "strictly older friendship expires");
}

void TestResearch() {
    Fixture f;
    auto& g = f.game;
    c6::research::GameTechs graph;
    for (Int i = 0; i < 5; ++i) {
        graph.nodes.push_back({i});
        graph.definitions.push_back({100});
        graph.boosts.push_back({i, 40});
    }
    graph.definitions[4].repeatable = true;
    graph.iteration = {2, -1, 1, 0, 3, 4};
    c6::research::PlayerTechs a{graph}, b{graph};
    a.acquired[0] = true;
    b.acquired[2] = b.acquired[3] = b.acquired[4] = true;
    b.boost_triggered[1] = true;
    g.technologies = &graph;
    g.sources[0].techs = &a;
    g.sources[1].techs = &b;
    check(g.FindBestTechtoStealFromPlayer(0, -1) == -1 &&
          g.FindBestTechtoStealFromPlayer(0, 1) == 3, "last nonrepeatable technology");
    g.critical_techs = {2, 1, 4};
    check(g.FindBestTechtoStealFromPlayer(0, 1) == 1 && g.FindBestTechtoStealFromPlayer(1, 0) == 0,
          "critical takes priority, partner boost qualifies");
    g.SetIsAllied(0, 1, 3, 2);
    g.research_alliance = 3;
    g.friendship_limit = 4;
    g.alliance_limit = 6;
    f.p[0].alliance_research_turns = 2;
    check(f.p[0].GetAllianceResearchTurns() == 2, "research period");
    std::vector<Int> awards;
    for (Int owner : {0, 1}) {
        g.sources[owner].research_effects.boost = [&, owner](auto type, Int tech, Int, Int source) {
            if (type != c6::research::BoostReport::triggered) return;
            check(source == 5 && (!owner || a.boost_triggered[1]), "ordered boosts with source five");
            awards.push_back(tech);
        };
    }
    const Int living[]{1, 0};
    g.DoTurn(4, living);
    g.DoTurn(5, living);
    check(awards.empty(), "friendship gate and partial period");
    g.DoTurn(6, living);
    check(awards == std::vector<Int>{1, 0} && a.progress_q8[1] > 0 && b.progress_q8[0] > 0 &&
          g.FindBestTechtoStealFromPlayer(1, 0) == -1, "two directed boosts");
    g.DoTurn(8, living);
    check(awards == std::vector<Int>{1, 0, 2} && g.IsAllied(0, 1), "exact alliance cutoff");
    g.DoTurn(10, living);
    check(!g.IsAllied(0, 1) && !a.boost_triggered[3], "expiry occurs before research");
}
} // namespace

int main() {
    try {
        TestRelationships();
        TestPlayerAlliance();
        TestPoints();
        TestScores();
        TestOccupation();
        TestTurn();
        TestResearch();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
