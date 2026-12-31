#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
#include <algorithm>
#include <cstdlib>

namespace GameEffects::Requirements::Victory {

// Linux XP2 RVA 0x2392900
void AddStatusIcon(const char* statusName, GameCore::TeamTypes subTeamID,
                   GameEffects::LocalizedString& str, const GameCore::Player::TeamMap& teamsMap,
                   GameEffects::Requirements::Victory::GetScoreFunction scoringFunction) {
    GameEffects::SubRequirementState subStatus = GameEffects::SubRequirementState::InProgress;
    TeamScoreVec team_scores;
    CalculatePoints(team_scores, teamsMap, scoringFunction);
    FilterByHighestScore(team_scores);

    if (ContainsTeam(team_scores, subTeamID)) {
        subStatus = team_scores.size() == 1 ? GameEffects::SubRequirementState::Completed
                                            : GameEffects::SubRequirementState::Tied;
    }
    const char* subStatusStr = GameEffects::SubRequirementStateIcon(subStatus);
    str.PushArgument(subStatusStr);
    str.NameArgument(str.GetArgumentCount(), statusName);
}

// Linux XP2 RVA 0x23929e0
void CalculatePoints(GameEffects::Requirements::Victory::TeamScoreVec & points, const GameCore::Player::TeamMap & teams, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction) {
    TeamScoreVec team_curScores;
    team_curScores.reserve(teams.size());
    for (auto teamMapIter = teams.begin(); teamMapIter != teams.end(); ++teamMapIter) {
        const auto* curTeamList = &teamMapIter->second;
        const uint curTeamScore = CalcTeamPointsSum(curTeamList, scoringFunction);
        team_curScores.push_back(TeamScoreVec::value_type(curTeamList, curTeamScore));
    }
    AwardPoints(points, team_curScores);
}

// Linux XP2 RVA 0x2392830
unsigned CalcTeamPointsSum(const GameCore::Player::List* members, GetScoreFunction scoringFunction) {
    unsigned sum = 0;
    if (members) std::for_each(members->begin(), members->end(),
        // Linux XP2 RVA 0x240a120
        [&](GameCore::Player::Instance* player) { sum += scoringFunction(player); });
    return sum;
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
    if (gameView) {
        const auto* teamView = subject->QueryInterface<ITeamInterface>();
        if (!teamView) teamView = subject->QueryInterface<ITeamInterface>();
        if (teamView) {
            const auto* game = gameView->GetGame();
            if (game) {
                const auto* members = teamView->GetTeamPlayers();
                const auto team = teamView->GetTeam();
                if (members) {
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
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2394fa0
bool ScoreTieBreaker(TeamScoreVec& team_scores, GameCore::TeamTypes my_team) {
    if (!ContainsTeam(team_scores, my_team)) return false;

    for (TeamScoreVec::value_type& team : team_scores) {
        int score = 0;
        const auto* teamPlayers = std::get<0>(team);
        if (teamPlayers) {
            for (GameCore::Player::Instance* const& player : *teamPlayers) {
                if (player) score += player->GetScore();
            }
        }
        std::get<1>(team) = score;
    }
    FilterByHighestScore(team_scores);
    if (ContainsTeam(team_scores, my_team)) {
        if (team_scores.size() == 1) return true;

        const auto& definitions = GameCore::Definitions::GetScoringLineItemDefinitions();
        std::vector<const GameCore::Definition::ScoringLineItem*> sorted(definitions.begin(), definitions.end());
        ASL::StdLib::Sort::sort(sorted.begin(), sorted.end(),
            // Linux XP2 RVA 0x240a6a0
            [](const GameCore::Definition::ScoringLineItem* const& a,
               const GameCore::Definition::ScoringLineItem* const& b) {
                return a->GetTieBreakerPriority() > b->GetTieBreakerPriority();
            });

        for (const auto*& lineItem : sorted) {
            for (TeamScoreVec::value_type& team : team_scores) {
                int score = 0;
                const auto* teamPlayers = std::get<0>(team);
                if (teamPlayers) {
                    for (GameCore::Player::Instance* const& player : *teamPlayers) {
                        if (player) score += player->GetScoring().GetRawScore(lineItem);
                    }
                }
                std::get<1>(team) = score;
            }
            FilterByHighestScore(team_scores);
            if (!ContainsTeam(team_scores, my_team)) return false;
            if (team_scores.size() == 1) return true;
        }

        auto& playerManager = GameCore::Context::Globals::GetPlayerManager();
        const auto p = std::min_element(team_scores.cbegin(), team_scores.cend(),
            // Linux XP2 RVA 0x23f9060
            [&playerManager](const TeamScoreVec::value_type& a, const TeamScoreVec::value_type& b) {
                return std::abs(static_cast<int>(playerManager.GetListTeamID(std::get<0>(a)))) <
                       std::abs(static_cast<int>(playerManager.GetListTeamID(std::get<0>(b))));
            });
        if (p != team_scores.cend()) {
            const auto team = playerManager.GetListTeamID(std::get<0>(*p));
            if (team == my_team) return true;
        }
    }
    return false;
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
            if (it == points.end()) points.push_back(std::make_tuple(std::get<0>(row), 1));
            else std::get<1>(*it) = static_cast<int>(1u + std::get<1>(*it));
        });
}

} // namespace GameEffects::Requirements::Victory

namespace GameEffects::Requirements::Victory {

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

bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [team](const TeamScoreVec::value_type& row) {
            const auto* members = std::get<0>(row);
            return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team;
        });
}

} // namespace GameEffects::Requirements::Victory
