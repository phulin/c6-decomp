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
    for (auto it = teams.begin(); it != teams.end(); ++it) {
        const auto* members = &it->second;
        const int score = static_cast<int>(CalcTeamPointsSum(members, scoringFunction));
        scores.push_back(TeamScoreVec::value_type(members, score));
    }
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
    int result = -1;
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        const auto* members = std::get<0>(*it);
        const auto currentTeam = GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members);
        if (currentTeam == team) {
            result = std::get<1>(*it);
            break;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2392ba0
void FilterByHighestScore(TeamScoreVec& scores) {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f9050
        [](const TeamScoreVec::value_type& a, const TeamScoreVec::value_type& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a140
        [&high](TeamScoreVec::value_type& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2392c40
bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [team](const TeamScoreVec::value_type& row) {
            const auto* members = std::get<0>(row);
            return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team;
        });
}

// Linux XP2 RVA 0x23930f0
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, GetScoreFunction scoringFunction) {
    TeamScoreVec scores;
    scores.reserve(tied.size());
    for (auto it = tied.begin(); it != tied.end(); ++it) {
        const auto* members = std::get<0>(*it);
        const int score = static_cast<int>(CalcTeamPointsSum(members, scoringFunction));
        scores.push_back(TeamScoreVec::value_type(members, score));
    }
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2393210
GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List* members) {
    auto result = GameCore::PlayerTypes::NO_PLAYER;
    if (members) std::for_each(members->begin(), members->end(),
        // Linux XP2 RVA 0x240aa70
        [&result](const GameCore::Player::Instance* player) {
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
    const auto& teams = game->GetPlayerManager().GetTeamPlayersMap();
    for (auto it = teams.begin(); it != teams.end(); ++it) {
        if (it->first == team) continue;
        const int score = static_cast<int>(CalcTeamPointsSum(&it->second, scoringFunction));
        if (score > points) return false;
        if (score == points) tied.push_back(&it->second);
    }
    return true;
}

// Linux XP2 RVA 0x2398b10
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores) {
    FilterByHighestScore(scores);
    std::for_each(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a9c0
        [&points](TeamScoreVec::value_type& row) {
            const auto it = std::find_if(points.begin(), points.end(),
                // Linux XP2 RVA 0x240aa60
                [&row](const TeamScoreVec::value_type& other) { return std::get<0>(other) == std::get<0>(row); });
            if (it == points.end()) points.push_back(TeamScoreVec::value_type(std::get<0>(row), 1));
            else std::get<1>(*it) = static_cast<int>(1u + std::get<1>(*it));
        });
}

} // namespace GameEffects::Requirements::Victory
