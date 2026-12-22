#include "GameCore/Fractal/Functions.hpp"

namespace GameCore::Fractal {

// Linux XP2 RVA 0x2d32a60
GameCore::DirectionTypes EstimateDirection(int iDX, int iDY) {
    constexpr double displacements[6][2] = {{0.5, 0.866025}, {1.0, 0.0}, {0.5, -0.866025},
                                            {-0.5, -0.866025}, {-1.0, 0.0}, {-0.5, -0.866025}};
    double dBestScore = 0.0;
    int iBestDirection = -1;
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const double dScore = iDX * displacements[iDirection][0] + iDY * displacements[iDirection][1];
        if (dScore > dBestScore) {
            iBestDirection = iDirection;
            dBestScore = dScore;
        }
    }
    return static_cast<GameCore::DirectionTypes>(iBestDirection);
}

} // namespace GameCore::Fractal
