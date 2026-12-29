#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"

#include <cassert>

int main() {
    using namespace GameEffects::Requirements;
    GameCore::Player::List first, second, third;
    const Victory::TeamScoreVec teams{{&first, 0}, {&second, 0}, {&third, 0}};
    first.push_back(nullptr);
    second.push_back(nullptr);
    second.push_back(nullptr);
    third.push_back(nullptr);
    third.push_back(nullptr);
    third.push_back(nullptr);

    Victory::TeamScoreVec points;
    unsigned calls = 0;
    auto positive = [&](GameCore::Player::Instance*) { ++calls; return 1u; };
    auto negative = [&](GameCore::Player::Instance*) { ++calls; return -1; };
    Victory::CalculatePoints(points, teams, positive);
    Victory::CalculatePoints(points, teams, negative);
    Victory::CalculatePoints(points, teams, negative);
    Victory::CalculatePoints(points, teams, positive);
    assert(calls == 24);
    Victory::FilterByHighestScore(points);
    assert((points == Victory::TeamScoreVec{{&third, 2}, {&first, 2}}));

    Victory::TeamScoreVec scores;
    Victory::CalculatePoints(scores, points, negative);
    assert(calls == 28);
    assert((scores == Victory::TeamScoreVec{{&first, 1}}));
    assert(points.size() == 2);
}
