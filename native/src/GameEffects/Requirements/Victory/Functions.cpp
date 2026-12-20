#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include <algorithm>

namespace GameEffects::Requirements::Victory {

// Linux XP2 RVA 0x23929e0
void CalculatePoints(GameEffects::Requirements::Victory::TeamScoreVec & points, const GameCore::Player::TeamMap & teams, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction) {
    TeamScoreVec scores;
    scores.reserve(teams.size());
    for (const auto& [team, members] : teams)
        scores.emplace_back(&members, static_cast<int>(CalcTeamPointsSum(&members, scoringFunction)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2392830
unsigned CalcTeamPointsSum(const GameCore::Player::List* members, GetScoreFunction scoringFunction) {
    unsigned sum = 0;
    if (members) std::for_each(members->begin(), members->end(),
        // Linux XP2 RVA 0x240a120
        [&](GameCore::Player::Instance* player) { sum += scoringFunction(player); });
    return sum;
}

// Linux XP2 RVA 0x2392b30
int GetScoreForTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    for (auto [members, score] : scores)
        if (GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team) return score;
    return -1;
}

// Linux XP2 RVA 0x2392ba0
void FilterByHighestScore(TeamScoreVec& scores) {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f9050
        [](const auto& a, const auto& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a140
        [&high](const auto& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2392c40
bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [&team](const auto& row) { return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(std::get<0>(row)) == team; });
}

// Linux XP2 RVA 0x23930f0
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, GetScoreFunction scoringFunction) {
    TeamScoreVec scores;
    scores.reserve(tied.size());
    for (auto [members, score] : tied)
        scores.emplace_back(members, static_cast<int>(CalcTeamPointsSum(members, scoringFunction)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2393210
GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List* members) {
    auto result = GameCore::PlayerTypes::NO_PLAYER;
    if (members) std::for_each(members->begin(), members->end(),
        // Linux XP2 RVA 0x240aa70
        [&result](const auto* player) {
            if (result == GameCore::PlayerTypes::NO_PLAYER || player->GetID() < result) result = player->GetID();
        });
    return result;
}

// Linux XP2 RVA 0x2394980
bool CheckTeamPointsSumLead(const ModifierObjectReference& context, const ModifierObjectReference& subject,
                            int& points, TeamListPtrVec& tied, GetScoreFunction scoringFunction) {
    const auto* gameView = context->QueryInterface<IGameInterface>();
    if (!gameView) return false;
    const auto* teamView = subject->QueryInterface<ITeamInterface>();
    if (!teamView) teamView = subject->QueryInterface<ITeamInterface>();
    if (!teamView) return false;
    const auto* game = gameView->GetGame();
    if (!game) return false;
    const auto* members = teamView->GetTeamPlayers();
    const auto team = teamView->GetTeam();
    if (!members) return false;
    points = static_cast<int>(CalcTeamPointsSum(members, scoringFunction));
    for (const auto& [id, other] : game->GetPlayerManager().GetTeamPlayersMap()) {
        if (id == team) continue;
        const int score = static_cast<int>(CalcTeamPointsSum(&other, scoringFunction));
        if (score > points) return false;
        if (score == points) tied.push_back(&other);
    }
    return true;
}

// Linux XP2 RVA 0x2398b10
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores) {
    FilterByHighestScore(scores);
    std::for_each(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a9c0
        [&points](const auto& row) {
            const auto it = std::find_if(points.begin(), points.end(),
                // Linux XP2 RVA 0x240aa60
                [&row](const auto& other) { return std::get<0>(other) == std::get<0>(row); });
            if (it == points.end()) points.emplace_back(std::get<0>(row), 1);
            else std::get<1>(*it) = static_cast<int>(1u + std::get<1>(*it));
        });
}

} // namespace GameEffects::Requirements::Victory
