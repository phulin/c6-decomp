#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "Localization/String.hpp"

namespace GameEffects::Requirements::Victory {

// Linux XP2 RVA 0x23929e0
void CalculatePoints(GameEffects::Requirements::Victory::TeamScoreVec & points, const GameCore::Player::TeamMap & teams, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction) {
    TeamScoreVec scores;
    scores.reserve(teams.size());
    for (const auto& [team, members] : teams)
        scores.emplace_back(&members, static_cast<int>(CalcTeamPointsSum(&members, scoringFunction)));
    AwardPoints(points, scores);
}

} // namespace GameEffects::Requirements::Victory
