#include "Reconstruction/src/GameCore/Game/Climate/Footprint.inl"
#include "Reconstruction/src/GameCore/Game/EraThreshold.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include <cassert>
#include <limits>

using namespace GameCore::Game;

// Explicit instantiation lets this check use the private nested score type
// without changing the generated class or constructing the entire game.
template<class Scores>
struct CheckScores {
    friend void CheckEraScores() {
        Scores scores;
        assert(scores.GetTotalScore() == 0);
        scores.vEraScores[0] = 11;
        scores.vEraScores[21] = -4;
        scores.iEraScorePerTechBoost = 101;
        assert(scores.GetTotalScore() == 7);
        scores.vEraScores.clear();
        assert(scores.GetTotalScore() == 0);
        scores.vEraScores.push_back(std::numeric_limits<int>::max());
        scores.vEraScores.push_back(1);
        assert(scores.GetTotalScore() == std::numeric_limits<int>::min());
    }
};
template struct CheckScores<Eras::PlayerScores>;
void CheckEraScores();

int main() {
    CheckEraScores();
    const eastl::vector<int> shifts{-9, 1, 5};
    assert(ShiftAgeThreshold(12, shifts) == 9);
    assert(ShiftAgeThreshold(2, shifts) == 0);
    assert(ShiftAgeThreshold(7, {}) == 7);
    assert(ShiftAgeThreshold(std::numeric_limits<int>::max(), {1}) == 0);

    using Climate::ScaleFootprint;
    constexpr int maximum = std::numeric_limits<int>::max();
    assert(ScaleFootprint(37, -100) == 0);
    assert(ScaleFootprint(37, 50) == 55);
    assert(ScaleFootprint(-37, 50) == -55);
    assert(ScaleFootprint(2LL * maximum, -50) == maximum);
    assert(ScaleFootprint(2LL * maximum, -49) == maximum);
    assert(ScaleFootprint(2LL * maximum, -75) == maximum / 2);
}
