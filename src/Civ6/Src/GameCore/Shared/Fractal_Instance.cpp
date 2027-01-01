#include "Civ6/Src/GameCore/Shared/Fractal_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::Fractal {

struct VoronoiSeed {
    int m_iHexspaceX;
    int m_iHexspaceY;
    int m_iWeakness;
    int m_eBiasDirection;
    int m_iDirectionalBiasStrength;
};

} // namespace GameCore::Fractal

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include <algorithm>

#include <cstdlib>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

namespace GameCore::Fractal {

// Linux XP2 RVA 0x2d32a60
GameCore::DirectionTypes EstimateDirection(int iDX, int iDY) {
    static double displacements[6][2] = {{0.5, 0.866025}, {1.0, 0.0}, {0.5, -0.866025},
                                            {-0.5, -0.866025}, {-1.0, 0.0}, {-0.5, -0.866025}};
    double dBestScore = 0.0;
    int iBestDirection = -1;
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const double dScore = iDX * displacements[iDirection][0] + iDY * displacements[iDirection][1];
        if (dScore > dBestScore) {
            dBestScore = dScore;
            iBestDirection = iDirection;
        }
    }
    return static_cast<GameCore::DirectionTypes>(iBestDirection);
}

} // namespace GameCore::Fractal

// Linux XP2 RVA 0x2d32ad0
GameCore::Fractal::Instance::Instance() {
    m_iFracYExp = -1;
    m_iXs = -1;
    m_iYs = -1;
    m_iFlags = 0;
    m_iFracX = -1;
    m_iFracY = -1;
    m_iFracXExp = -1;
}

namespace GameCore::Fractal {

Instance::~Instance() = default;

} // namespace GameCore::Fractal

// Linux XP2 RVA 0x2d32b00
void GameCore::Fractal::Instance::Destroy() {
}

namespace GameCore::Fractal {

// Linux XP2 RVA 0x2d32b10
void Instance::Reset() {
    m_iFracYExp = -1;
    m_iXs = -1;
    m_iYs = -1;
    m_iFlags = 0;
    m_iFracX = -1;
    m_iFracY = -1;
    m_iFracXExp = -1;
}

// Linux XP2 RVA 0x2d32b30
void Instance::Initialize(int iNewXs, int iNewYs, int iGrain, GameCore::Random& random,
                          int iFlags, Instance* pRifts, int iFracXExp, int iFracYExp) {
    InitializeInternal(iNewXs, iNewYs, iGrain, random, nullptr, -1, iFlags, pRifts,
                       iFracXExp, iFracYExp);
}

// Linux XP2 RVA 0x2d33430
void Instance::InitializeHinted(int iNewXs, int iNewYs, int iGrain,
                                GameCore::Random& random, byte* pbyHints,
                                int iHintsLength, int iFlags, Instance* pRifts,
                                int iFracXExp, int iFracYExp) {
    InitializeInternal(iNewXs, iNewYs, iGrain, random, pbyHints, iHintsLength,
                       iFlags & ~8, pRifts, iFracXExp, iFracYExp);
}

// Linux XP2 RVA 0x2d32b70
void Instance::InitializeInternal(int iNewXs, int iNewYs, int iGrain,
                                  GameCore::Random& random, byte* pbyHints, int,
                                  int iFlags, Instance* pRifts, int iFracXExp,
                                  int iFracYExp) {
    int iSmooth;
    int iScreen;
    int iPass;
    int iSum;
    int iX, iY;
    int iI;

    Reset();

    if (iFracXExp < 0) {
        iFracXExp = 7;
    }
    if (iFracYExp < 0) {
        iFracYExp = 6;
    }

    m_iFracXExp = iFracXExp;
    m_iFracYExp = iFracYExp;
    m_iFracX = 1 << m_iFracXExp;
    m_iFracY = 1 << m_iFracYExp;

    for (iX = 0; iX < m_iFracX + 1; ++iX) {
        for (iY = 0; iY < m_iFracY + 1; ++iY) {
            m_aaiFrac[iX][iY] = 0;
        }
    }

    m_iXs = iNewXs;
    m_iYs = iNewYs;
    m_iFlags = iFlags;
    m_iXInc = (m_iFracX * 1000) / m_iXs;
    m_iYInc = (m_iFracY * 1000) / m_iYs;

    const int iMinExp = MIN(m_iFracXExp, m_iFracYExp);
    iSmooth = MIN(MAX(iMinExp - iGrain, 0), iMinExp);

    const int iHintsWidth = (1 << (m_iFracXExp - iSmooth)) + ((m_iFlags & 1) ? 0 : 1);
    const int iHintsHeight = (1 << (m_iFracYExp - iSmooth)) + ((m_iFlags & 2) ? 0 : 1);

    for (iPass = iSmooth; iPass >= 0; --iPass) {
        iScreen = 0;
        for (iI = 0; iI <= iPass; ++iI) {
            iScreen |= 1 << iI;
        }

        if (m_iFlags & 2) {
            for (iX = 0; iX < m_iFracX + 1; ++iX) {
                m_aaiFrac[iX][m_iFracY] = m_aaiFrac[iX][0];
            }
        } else if (m_iFlags & 8) {
            for (iX = 0; iX < m_iFracX + 1; ++iX) {
                m_aaiFrac[iX][0] = 0;
                m_aaiFrac[iX][m_iFracY] = 0;
            }
        }

        if (m_iFlags & 1) {
            for (iY = 0; iY < m_iFracY + 1; ++iY) {
                m_aaiFrac[m_iFracX][iY] = m_aaiFrac[0][iY];
            }
        } else if (m_iFlags & 8) {
            for (iY = 0; iY < m_iFracY + 1; ++iY) {
                m_aaiFrac[0][iY] = 0;
                m_aaiFrac[m_iFracX][iY] = 0;
            }
        }

        if (m_iFlags & 16) {
            if (m_iFlags & 2) {
                for (iX = 0; iX < m_iFracX + 1; ++iX) {
                    for (iI = 0; iI < m_iFracY / 6; ++iI) {
                        m_aaiFrac[iX][iI] /= (std::abs((m_iFracY / 12) - iI) + 1);
                        m_aaiFrac[iX][(m_iFracY / 2) + iI] /= (std::abs((m_iFracY / 12) - iI) + 1);
                    }
                }
            }

            if (m_iFlags & 1) {
                for (iY = 0; iY < m_iFracY + 1; ++iY) {
                    for (iI = 0; iI < m_iFracX / 6; ++iI) {
                        m_aaiFrac[iI][iY] /= (std::abs((m_iFracX / 12) - iI) + 1);
                        m_aaiFrac[(m_iFracX / 2) + iI][iY] /= (std::abs((m_iFracX / 12) - iI) + 1);
                    }
                }
            }
        }

        for (iX = 0; iX < (m_iFracX >> iPass) + !(m_iFlags & 1); ++iX) {
            for (iY = 0; iY < (m_iFracY >> iPass) + !(m_iFlags & 2); ++iY) {
                if (iPass == iSmooth) {
                    if (pbyHints == nullptr) {
                        m_aaiFrac[iX << iPass][iY << iPass] = random.Get(256, "Fractal Gen");
                    } else {
                        const int iXX = iX % iHintsWidth;
                        const int iYY = iY % iHintsHeight;
                        const int iHintsI = iYY * iHintsWidth + iXX;

                        m_aaiFrac[iX << iPass][iY << iPass] = pbyHints[iHintsI];
                    }
                } else {
                    iSum = 0;
                    if ((iX << iPass) & iScreen) {
                        if ((iY << iPass) & iScreen) {
                            iSum += m_aaiFrac[(iX - 1) << iPass][(iY - 1) << iPass];
                            iSum += m_aaiFrac[(iX + 1) << iPass][(iY - 1) << iPass];
                            iSum += m_aaiFrac[(iX - 1) << iPass][(iY + 1) << iPass];
                            iSum += m_aaiFrac[(iX + 1) << iPass][(iY + 1) << iPass];
                            iSum >>= 2;
                            iSum += random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 2");
                            iSum -= 1 << (7 - iSmooth + iPass);
                            iSum = MIN(MAX(iSum, 0), 255);
                            m_aaiFrac[iX << iPass][iY << iPass] = iSum;
                        } else {
                            iSum += m_aaiFrac[(iX - 1) << iPass][iY << iPass];
                            iSum += m_aaiFrac[(iX + 1) << iPass][iY << iPass];
                            iSum >>= 1;
                            iSum += random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 3");
                            iSum -= 1 << (7 - iSmooth + iPass);
                            iSum = MIN(MAX(iSum, 0), 255);
                            m_aaiFrac[iX << iPass][iY << iPass] = iSum;
                        }
                    } else if ((iY << iPass) & iScreen) {
                        iSum += m_aaiFrac[iX << iPass][(iY - 1) << iPass];
                        iSum += m_aaiFrac[iX << iPass][(iY + 1) << iPass];
                        iSum >>= 1;
                        iSum += random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 4");
                        iSum -= 1 << (7 - iSmooth + iPass);
                        iSum = MIN(MAX(iSum, 0), 255);
                        m_aaiFrac[iX << iPass][iY << iPass] = static_cast<byte>(iSum);
                    }
                }
            }
        }
    }

    if (pRifts != nullptr) {
        TectonicAction(pRifts);
    }

    if (m_iFlags & 32) {
        for (iX = 0; iX < m_iFracX; ++iX) {
            for (iY = 0; iY < m_iFracY; ++iY) {
                m_aaiFrac[iX][iY] = 255 - m_aaiFrac[iX][iY];
            }
        }
    }
}

// Linux XP2 RVA 0x2d335d0
int Instance::GetHeight(int iX, int iY) {
    int iErrX;
    int iErrY;
    int iSum;
    int iHeight;
    int iLowX;
    int iLowY;

    if (iX < 0 || iX >= m_iXs) {
        return 0;
    }
    if (iY < 0 || iY >= m_iYs) {
        return 0;
    }
    iLowX = (m_iXInc * iX) / 1000;
    if (iLowX > m_iFracX - 1) {
        iLowX = m_iFracX - 1;
    }
    iErrX = (m_iXInc * iX) - (iLowX * 1000);

    iLowY = (m_iYInc * iY) / 1000;
    if (iLowY > m_iFracY - 1) {
        iLowY = m_iFracY - 1;
    }
    iErrY = (m_iYInc * iY) - (iLowY * 1000);

    if (static_cast<uint>(iLowX) > 255 || static_cast<uint>(iLowY) > 255) {
        return 0;
    }

    iSum = 0;
    iSum += (1000 - iErrX) * (1000 - iErrY) * m_aaiFrac[iLowX][iLowY];
    iSum += iErrX * (1000 - iErrY) * m_aaiFrac[iLowX + 1][iLowY];
    iSum += (1000 - iErrX) * iErrY * m_aaiFrac[iLowX][iLowY + 1];
    iSum += iErrX * iErrY * m_aaiFrac[iLowX + 1][iLowY + 1];

    iSum /= (1000 * 1000);

    iHeight = (255 > std::max(0, iSum) ? std::max(0, iSum) : 255);

    if (m_iFlags & 4) {
        return iHeight * 100 / 256;
    }
    return iHeight;
}

// Linux XP2 RVA 0x2d33700
int Instance::GetHeightFromPercent(int iPercent) {
    int iEstimate;
    int iLowerBound = 0;
    int iUpperBound = 255;
    int iSum;
    int iX, iY;

    iPercent = iPercent > 0 ? iPercent : 0;
    iPercent = iPercent < 100 ? iPercent : 100;
    iEstimate = 255 * iPercent / 100;
    while (iEstimate != iLowerBound) {
        iSum = 0;
        for (iX = 0; iX < m_iFracX; ++iX) {
            for (iY = 0; iY < m_iFracY; ++iY) {
                if (m_aaiFrac[iX][iY] < iEstimate) {
                    ++iSum;
                }
            }
        }
        if ((100 * iSum) / (m_iFracX * m_iFracY) > iPercent) {
            iUpperBound = iEstimate;
            iEstimate = (iLowerBound + iEstimate) / 2;
        } else {
            iLowerBound = iEstimate;
            iEstimate = (iEstimate + iUpperBound) / 2;
        }
    }
    return iEstimate;
}

// Linux XP2 RVA 0x2d33470
void Instance::TectonicAction(Instance* pRifts) {
    // The rift runs down the map at three quarters of its width.
    const int iRift2x = (m_iFracX / 4) * 3;
    const int iWidth = 16;
    for (int iY = 0; iY < m_iFracY + 1; ++iY) {
        for (int iX = 0; iX < iWidth; ++iX) {
            const int iDeep = 0;
            const int iRx = YieldX((((pRifts->m_aaiFrac[iRift2x][iY] - 128) * m_iFracX) / 128) / 8 + iX);
            const int iLx = YieldX((((pRifts->m_aaiFrac[iRift2x][iY] - 128) * m_iFracX) / 128) / 8 - iX);
            m_aaiFrac[iRx][iY] = (m_aaiFrac[iRx][iY] * iX + iDeep * (iWidth - iX)) / iWidth;
            m_aaiFrac[iLx][iY] = (m_aaiFrac[iLx][iY] * iX + iDeep * (iWidth - iX)) / iWidth;
        }
    }
    for (int iY = 0; iY < m_iFracY + 1; ++iY) {
        m_aaiFrac[m_iFracX][iY] = m_aaiFrac[0][iY];
    }
}

// Linux XP2 RVA 0x2d33810
int Instance::YieldX(int iBadX) {
    if (iBadX < 0) return iBadX + m_iFracX;
    if (iBadX >= m_iFracX) return iBadX - m_iFracX;
    return iBadX;
}

// Linux XP2 RVA 0x2d33830
void Instance::RidgeBuilder(GameCore::Random& random, int iNumVoronoiSeeds,
                            int iRidgeFlags, int iBlendRidge, int iBlendFract) {
    if (iNumVoronoiSeeds < 3) iNumVoronoiSeeds = 3;
    using Allocator = ::Types::LinearAlloc::DefaultInline<VoronoiSeed, 256, 51, 0>;
    ::Types::Vector<VoronoiSeed, Allocator> vVoronoiSeeds;
    vVoronoiSeeds.reserve(iNumVoronoiSeeds);

    for (int iThisVoronoiSeedIndex = 0;
         iThisVoronoiSeedIndex < iNumVoronoiSeeds;
         ++iThisVoronoiSeedIndex) {
        VoronoiSeed thisVoronoiSeed;
        thisVoronoiSeed.m_iHexspaceY = random.Get(m_iFracY, "Ridge Gen 1");
        thisVoronoiSeed.m_iHexspaceX = GameCore::Map::Hexspace::PlotXToX(
            random.Get(m_iFracX, "Ridge Gen 2"), thisVoronoiSeed.m_iHexspaceY);

        thisVoronoiSeed.m_iWeakness = random.Get(7, "Ridge Gen 3") < 3
            ? 0 : random.Get(7, "Ridge Gen 3") - 3;
        thisVoronoiSeed.m_eBiasDirection = random.Get(6, "Ridge Gen 4");
        thisVoronoiSeed.m_iDirectionalBiasStrength = random.Get(8, "Ridge Gen 5") < 4
            ? 0 : random.Get(8, "Ridge Gen 5") - 4;

        bool bNeedToRecheck = true;
        while (bNeedToRecheck) {
            bNeedToRecheck = false;
            for (int iThatVoronoiSeedIndex = 0;
                 iThatVoronoiSeedIndex < iThisVoronoiSeedIndex;
                 ++iThatVoronoiSeedIndex) {
                int iDistanceBetweenVoronoiSeeds =
                    GameCore::Map::Hexspace::Distance(
                        thisVoronoiSeed.m_iHexspaceX -
                            vVoronoiSeeds[iThatVoronoiSeedIndex].m_iHexspaceX,
                        thisVoronoiSeed.m_iHexspaceY -
                            vVoronoiSeeds[iThatVoronoiSeedIndex].m_iHexspaceY);
                if (iDistanceBetweenVoronoiSeeds <= 6) {
                    thisVoronoiSeed.m_iHexspaceX =
                        random.Get(m_iFracX, "Ridge Gen 6");
                    thisVoronoiSeed.m_iHexspaceY =
                        random.Get(m_iFracY, "Ridge Gen 7");
                    bNeedToRecheck = true;
                    break;
                }
            }
        }
        vVoronoiSeeds.push_back(thisVoronoiSeed);
    }

    for (int iX = 0; iX < m_iFracX; ++iX) {
        for (int iY = 0; iY < m_iFracY; ++iY) {
            int iThisHexX = GameCore::Map::Hexspace::PlotXToX(iX, iY);
            int iClosestSeed = 0x7fffffff;
            int iNextClosestSeed = 0x7fffffff;
            for (int iThisVoronoiSeedIndex = 0;
                 iThisVoronoiSeedIndex < iNumVoronoiSeeds;
                 ++iThisVoronoiSeedIndex) {
                int iModifiedHexspaceDistance = GameCore::Map::Hexspace::Distance(
                    iThisHexX - vVoronoiSeeds[iThisVoronoiSeedIndex].m_iHexspaceX,
                    iY - vVoronoiSeeds[iThisVoronoiSeedIndex].m_iHexspaceY);
                if (iRidgeFlags) {
                    iModifiedHexspaceDistance +=
                        vVoronoiSeeds[iThisVoronoiSeedIndex].m_iWeakness;
                    iModifiedHexspaceDistance += random.Get(3, "Ridge Gen 8");
                    GameCore::DirectionTypes eRelativeDirection =
                        GameCore::Fractal::EstimateDirection(
                            vVoronoiSeeds[iThisVoronoiSeedIndex].m_iHexspaceX - iThisHexX,
                            vVoronoiSeeds[iThisVoronoiSeedIndex].m_iHexspaceY - iY);
                    if (eRelativeDirection == static_cast<GameCore::DirectionTypes>(
                                                  vVoronoiSeeds[iThisVoronoiSeedIndex].m_eBiasDirection)) {
                        iModifiedHexspaceDistance -=
                            vVoronoiSeeds[iThisVoronoiSeedIndex].m_iDirectionalBiasStrength;
                    } else if (eRelativeDirection == static_cast<GameCore::DirectionTypes>(
                                                         (vVoronoiSeeds[iThisVoronoiSeedIndex].m_eBiasDirection + 3) % 6)) {
                        iModifiedHexspaceDistance +=
                            vVoronoiSeeds[iThisVoronoiSeedIndex].m_iDirectionalBiasStrength;
                    }
                    if (iModifiedHexspaceDistance < 1) iModifiedHexspaceDistance = 1;
                }
                if (iModifiedHexspaceDistance < iClosestSeed) {
                    iNextClosestSeed = iClosestSeed;
                    iClosestSeed = iModifiedHexspaceDistance;
                } else if (iModifiedHexspaceDistance < iNextClosestSeed) {
                    iNextClosestSeed = iModifiedHexspaceDistance;
                }
            }
            int iRidgeHeight = iClosestSeed * 255 / iNextClosestSeed;
            m_aaiFrac[iX][iY] = (iRidgeHeight * iBlendRidge +
                                 m_aaiFrac[iX][iY] * iBlendFract) /
                                (iBlendRidge + iBlendFract > 0 ? iBlendRidge + iBlendFract : 1);
        }
    }
}

} // namespace GameCore::Fractal
