#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"

#include <cassert>
#include <climits>

int main() {
    using namespace GameEffects::Requirements::Victory;
    GameCore::Player::List first, second, third;
    TeamScoreVec points, scores;
    AwardPoints(points, scores);
    assert(points.empty());
    scores = {{&first, -4}, {&second, -8}, {&third, -4}};
    AwardPoints(points, scores);
    assert((scores == TeamScoreVec{{&first, -4}, {&third, -4}}));
    assert((points == TeamScoreVec{{&first, 1}, {&third, 1}}));
    scores = {{&second, 0}, {&first, 0}, {&third, -1}};
    AwardPoints(points, scores);
    assert((points == TeamScoreVec{{&first, 2}, {&third, 1}, {&second, 1}}));

    unsigned calls = 0;
    auto next = [&](GameCore::Player::Instance*) { return ++calls; };
    assert(CalcTeamPointsSum(nullptr, next) == 0);
    assert(CalcTeamPointsSum(&first, next) == 0);
    first.push_back(nullptr);
    first.push_back(nullptr);
    second.push_back(nullptr);
    CalculatePoints(points, scores, next);
    assert(calls == 3);
    assert((points == TeamScoreVec{{&first, 3}, {&third, 1}, {&second, 1}}));
    assert(CalcTeamPointsSum(&first, [](GameCore::Player::Instance*) { return UINT_MAX; }) == UINT_MAX - 1);
}
