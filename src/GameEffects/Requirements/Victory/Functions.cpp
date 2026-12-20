#include "GameEffects/Requirements/Victory/Functions.hpp"

#include "Localization/String.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/TeamVictory.hpp"

namespace GameEffects::Requirements::Victory {

unsigned CalcTeamPointsSum(const Members* members, const Bindings& data, Metric metric) {
    return CalcTeamPointsSum(members, [&](const auto* player) { return metric(data, player->GetID()); });
}

// Linux XP2 RVA 0x2392830
unsigned CalcTeamPointsSum(const Members* members, GetScoreFunction scoringFunction) {
    unsigned sum = 0;
    if (members) std::ranges::for_each(*members,
        // Linux XP2 RVA 0x240a120
        [&](GameCore::Player::Instance* player) { sum += scoringFunction(player); });
    return sum;
}

// Linux XP2 RVA 0x2392900
void AddStatusIcon(const char* statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString& str,
                   const Teams& teamsMap, GetScoreFunction scoringFunction) {
    TeamScoreVec points;
    CalculatePoints(points, teamsMap, scoringFunction);
    FilterByHighestScore(points);
    // Live players carry the initializer that owns the team lists.
    const Game* game = nullptr;
    for (const auto& [members, score] : points) {
        if (!members->empty() && members->front()) {
            game = members->front()->game;
            if (game) break;
        }
    }
    const bool leading = game && ContainsTeam(points, *game, int(subTeamID));
    Simulation::Requirements::AppendStatusIcon(str, statusName, leading, points.size());
}

void CalculatePoints(TeamScoreVec& points, const Teams& teams, const Bindings& data, Metric metric) {
    CalculatePoints(points, teams, [&](const auto* player) { return metric(data, player->GetID()); });
}

// Linux XP2 RVA 0x23929e0
void CalculatePoints(TeamScoreVec& points, const Teams& teams, GetScoreFunction scoringFunction) {
    TeamScoreVec scores;
    scores.reserve(teams.size());
    for (const auto& [team, members] : teams)
        scores.emplace_back(&members, static_cast<int>(CalcTeamPointsSum(&members, scoringFunction)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2392b30
int GetScoreForTeam(const TeamScoreVec& scores, const Game& game, int team) {
    for (auto [members, score] : scores)
        if (game.GetListTeamID(members) == GameCore::TeamTypes(team)) return score;
    return -1;
}

// Linux XP2 RVA 0x2392ba0
void FilterByHighestScore(TeamScoreVec& scores) {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f9050
        [](const auto& a, const auto& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    std::erase_if(scores,
        // Linux XP2 RVA 0x240a140
        [&high](const auto& row) { return std::get<1>(row) != high; });
}

// Linux XP2 RVA 0x2392c40
bool ContainsTeam(const TeamScoreVec& scores, const Game& game, int team) {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x240a150
        [&game, team](const auto& row) { return game.GetListTeamID(std::get<0>(row)) == GameCore::TeamTypes(team); });
}

// Linux XP2 RVA 0x23930f0
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, const Bindings& data, Metric metric) {
    TeamScoreVec scores;
    scores.reserve(tied.size());
    for (auto [members, score] : tied)
        scores.emplace_back(members, static_cast<int>(CalcTeamPointsSum(members, data, metric)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2393210
int FindLowestPlayerID(const Members* members) {
    int result = -1;
    if (members) std::ranges::for_each(*members,
        // Linux XP2 RVA 0x240aa70
        [&result](const auto* player) {
            if (result == -1 || player->GetID() < result) result = player->GetID();
        });
    return result;
}

// Linux XP2 RVA 0x2394980
bool CheckTeamPointsSumLead(const Bindings& data, const Simulation::Requirements::Object& context,
    const Simulation::Requirements::Object& subject, int& points, std::vector<const Members*>& tied, Metric metric) {
    if (!data.IsGame(context)) return false;
    const auto* members = data.TeamPlayers(subject);
    const auto team = data.Team(subject);
    if (!team || !members) return false;
    points = static_cast<int>(CalcTeamPointsSum(members, data, metric));
    for (const auto& [id, other] : data.world.game.GetTeamPlayersMap()) {
        if (int(id) == *team) continue;
        const int score = static_cast<int>(CalcTeamPointsSum(&other, data, metric));
        if (score > points) return false;
        if (score == points) tied.push_back(&other);
    }
    return true;
}

// Linux XP2 RVA 0x2394fa0
bool ScoreTieBreaker(TeamScoreVec& scores, const Simulation::Victory::TeamWorld& world, int team) {
    const auto& game = world.game;
    if (!ContainsTeam(scores, game, team)) return false;
    const auto rank = [&](const GameCore::Definition::ScoringLineItem* item) {
        for (auto& [members, score] : scores) {
            unsigned sum = 0;
            if (members) {
                for (const auto* player : *members) {
                    if (!player) continue;
                    const auto p = player->GetID();
                    sum += item ? world.GetScoring(p).GetRawScore(*item) : world.GetScore(p);
                }
            }
            score = static_cast<int>(sum);
        }
        FilterByHighestScore(scores);
        return ContainsTeam(scores, game, team);
    };
    if (!rank(nullptr)) return false;
    if (scores.size() == 1) return true;
    std::vector<const GameCore::Definition::ScoringLineItem*> items;
    for (const auto& item : world.tie_breakers) items.push_back(&item);
    std::ranges::sort(items,
        // Linux XP2 RVA 0x240a6a0
        [](const auto* a, const auto* b) { return a->GetTieBreakerPriority() > b->GetTieBreakerPriority(); });
    for (const auto* item : items) {
        if (!rank(item)) return false;
        if (scores.size() == 1) return true;
    }
    const auto first = std::ranges::min_element(scores,
        // Linux XP2 RVA 0x23f9060
        [&game](const auto& a, const auto& b) {
            return std::abs(int(game.GetListTeamID(std::get<0>(a)))) <
                   std::abs(int(game.GetListTeamID(std::get<0>(b))));
        });
    return first != scores.end() && game.GetListTeamID(std::get<0>(*first)) == GameCore::TeamTypes(team);
}

// Linux XP2 RVA 0x2398b10
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores) {
    FilterByHighestScore(scores);
    std::ranges::for_each(scores,
        // Linux XP2 RVA 0x240a9c0
        [&points](const auto& row) {
            const auto it = std::ranges::find_if(points,
                // Linux XP2 RVA 0x240aa60
                [&row](const auto& other) { return std::get<0>(other) == std::get<0>(row); });
            if (it == points.end()) points.emplace_back(std::get<0>(row), 1);
            else std::get<1>(*it) = static_cast<int>(1u + std::get<1>(*it));
        });
}

} // namespace GameEffects::Requirements::Victory
