#include "GameCore/Fractal/Instance.hpp"
#include "GameCore/Fractal/Functions.hpp"
#include "GameCore/Fractal/VoronoiSeed.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Random.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Types/LinearAlloc/DefaultInline.inl"

#include <algorithm>
#include <cstdlib>
#include <cstring>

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

// Linux XP2 RVA 0x2d32b00
void GameCore::Fractal::Instance::Destroy() {
}

namespace GameCore::Fractal {

// Linux XP2 RVA 0x2d32af0
Instance::~Instance() = default;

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
    InitializeInternal(iNewXs, iNewYs, iGrain, random, nullptr, 0, iFlags, pRifts,
                       iFracXExp, iFracYExp);
}

// Linux XP2 RVA 0x2d32b70
void Instance::InitializeInternal(int iNewXs, int iNewYs, int iGrain,
                                  GameCore::Random& random, byte* pbyHints, int,
                                  int iFlags, Instance* pRifts, int iFracXExp,
                                  int iFracYExp) {
    Reset();
    m_iFracXExp = iFracXExp < 0 ? 7 : iFracXExp;
    m_iFracYExp = iFracYExp < 0 ? 6 : iFracYExp;
    m_iFracX = 1 << m_iFracXExp;
    m_iFracY = 1 << m_iFracYExp;
    if (m_iFracXExp != 31) {
        for (int i = 0; i < m_iFracX; ++i) {
            if (m_iFracYExp != 31) {
                const int iRows = m_iFracY < 0 ? 0 : m_iFracY;
                std::memset(m_aaiFrac[i], 0, iRows * 4 + 4);
            }
        }
    }
    m_iXs = iNewXs;
    m_iYs = iNewYs;
    m_iFlags = iFlags;
    m_iXInc = (1000 << m_iFracXExp) / m_iXs;
    m_iYInc = (1000 << m_iFracYExp) / m_iYs;

    int iMinExp = std::min(m_iFracXExp, m_iFracYExp);
    int iSmooth = iMinExp - iGrain;
    if (iSmooth < 0) iSmooth = 0;
    if (iSmooth > iMinExp) iSmooth = iMinExp;
    int iHintsWidth = (m_iFracX >> iSmooth) + !(m_iFlags & 1);
    int iHintsHeight = (m_iFracY >> iSmooth) + !(m_iFlags & 2);

    for (int iPass = iSmooth; iPass >= 0; --iPass) {
        for (int iX = 0; iX <= m_iFracX; ++iX) {
            if (m_iFlags & 2) {
                m_aaiFrac[iX][m_iFracY] = m_aaiFrac[iX][0];
            } else if (m_iFlags & 8) {
                m_aaiFrac[iX][0] = 0;
                m_aaiFrac[iX][m_iFracY] = 0;
            }
        }
        for (int iY = 0; iY <= m_iFracY; ++iY) {
            if (m_iFlags & 1) {
                m_aaiFrac[m_iFracX][iY] = m_aaiFrac[0][iY];
            } else if (m_iFlags & 8) {
                m_aaiFrac[0][iY] = 0;
                m_aaiFrac[m_iFracX][iY] = 0;
            }
        }

        if (m_iFlags & 16) {
            if (m_iFlags & 2) {
                for (int iX = 0; iX <= m_iFracX; ++iX) {
                    for (int iI = 0; iI < m_iFracY / 6; ++iI) {
                        const int iDivisor = 1 + std::abs(m_iFracY / 12 - iI);
                        m_aaiFrac[iX][iI] /= iDivisor;
                        m_aaiFrac[iX][iI + m_iFracY / 2] /= iDivisor;
                    }
                }
            }
            if (m_iFlags & 1) {
                for (int iY = 0; iY <= m_iFracY; ++iY) {
                    for (int iI = 0; iI < m_iFracX / 6; ++iI) {
                        const int iDivisor = 1 + std::abs(m_iFracX / 12 - iI);
                        m_aaiFrac[iI][iY] /= iDivisor;
                        m_aaiFrac[iI + m_iFracX / 2][iY] /= iDivisor;
                    }
                }
            }
        }

        int iScreen = 1 << iPass;
        for (int iX = 0;
             iX < (m_iFracX >> iPass) + !(m_iFlags & 1); ++iX) {
            int iXX = iX << iPass;
            for (int iY = 0;
                 iY < (m_iFracY >> iPass) + !(m_iFlags & 2); ++iY) {
                int iYY = iY << iPass;
                if (iPass == iSmooth) {
                    if (pbyHints) {
                        int iHintsI = (iY / iHintsHeight) * iHintsWidth +
                                      iX % iHintsWidth;
                        m_aaiFrac[iXX][iYY] = pbyHints[iHintsI];
                    } else {
                        m_aaiFrac[iXX][iYY] = random.Get(256, "Fractal Gen");
                    }
                } else {
                    int iSum;
                    if ((iXX & iScreen) && (iYY & iScreen)) {
                        iSum = (m_aaiFrac[iXX - iScreen][iYY - iScreen] +
                                m_aaiFrac[iXX + iScreen][iYY - iScreen] +
                                m_aaiFrac[iXX - iScreen][iYY + iScreen] +
                                m_aaiFrac[iXX + iScreen][iYY + iScreen]) >> 2;
                        int iValue = iSum +
                                     random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 2") -
                                     (1 << (8 - iSmooth + iPass)) / 2;
                        if (iValue < 0) iValue = 0;
                        if (iValue >= 256) iValue = 255;
                        m_aaiFrac[iXX][iYY] = iValue;
                    } else if (iXX & iScreen) {
                        iSum = (m_aaiFrac[iXX - iScreen][iYY] +
                                m_aaiFrac[iXX + iScreen][iYY]) >> 1;
                        int iValue = iSum +
                                     random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 3") -
                                     (1 << (8 - iSmooth + iPass)) / 2;
                        if (iValue < 0) iValue = 0;
                        if (iValue >= 256) iValue = 255;
                        m_aaiFrac[iXX][iYY] = iValue;
                    } else if (iYY & iScreen) {
                        iSum = (m_aaiFrac[iXX][iYY - iScreen] +
                                m_aaiFrac[iXX][iYY + iScreen]) >> 1;
                        int iValue = iSum +
                                     random.Get(1 << (8 - iSmooth + iPass), "Fractal Gen 4") -
                                     (1 << (8 - iSmooth + iPass)) / 2;
                        if (iValue < 0) iValue = 0;
                        if (iValue >= 256) iValue = 255;
                        m_aaiFrac[iXX][iYY] = iValue;
                    }
                }
            }
        }
    }

    if (pRifts) TectonicAction(pRifts);
    if (m_iFlags & 32) {
        for (int iX = 0; iX < m_iFracX; ++iX) {
            for (int iY = 0; iY < m_iFracY; ++iY) {
                m_aaiFrac[iX][iY] = 255 - m_aaiFrac[iX][iY];
            }
        }
    }
}

// Linux XP2 RVA 0x2d33430
void Instance::InitializeHinted(int iNewXs, int iNewYs, int iGrain,
                                GameCore::Random& random, byte* pbyHints,
                                int iHintsLength, int iFlags, Instance* pRifts,
                                int iFracXExp, int iFracYExp) {
    InitializeInternal(iNewXs, iNewYs, iGrain, random, pbyHints, iHintsLength,
                       iFlags & ~8, pRifts, iFracXExp, iFracYExp);
}

// Linux XP2 RVA 0x2d33470
void Instance::TectonicAction(Instance* pRifts) {
    const int* riftColumn = pRifts->m_aaiFrac[3 * (m_iFracX / 4)];
    for (int y = 0; y <= m_iFracY; ++y) {
        for (int j = 0, i = 0; j > -16; ++i, --j) {
            const int center = ((riftColumn[y] - 128) * m_iFracX) / 1024;
            const int right = YieldX(center + i);
            const int left = YieldX(center + j);
            m_aaiFrac[right][y] = (m_aaiFrac[right][y] * i) / 16;
            m_aaiFrac[left][y] = (m_aaiFrac[left][y] * i) / 16;
        }
    }
    for (int y = 0; y <= m_iFracY; ++y) {
        m_aaiFrac[m_iFracX][y] = m_aaiFrac[0][y];
    }
}

// Linux XP2 RVA 0x2d335d0
int Instance::GetHeight(int iX, int iY) {
    if (iX < 0) return 0;
    if (iY < 0) return 0;
    if (m_iXs <= iX) return 0;
    if (m_iYs <= iY) return 0;

    const int iScaledX = iX * m_iXInc;
    int iLowX = iScaledX / 1000;
    if (iLowX >= m_iFracX) iLowX = m_iFracX - 1;
    const int iScaledY = iY * m_iYInc;
    int iLowY = iScaledY / 1000;
    if (iLowY >= m_iFracY) iLowY = m_iFracY - 1;
    if (static_cast<unsigned int>(iLowX | iLowY) > 255) return 0;

    int iErrX = iScaledX - iLowX * 1000;
    int iErrY = iScaledY - iLowY * 1000;
    int iSum = (m_aaiFrac[iLowX][iLowY] * (1000 - iErrX) +
                m_aaiFrac[iLowX + 1][iLowY] * iErrX) * (1000 - iErrY) +
               (m_aaiFrac[iLowX][iLowY + 1] * (1000 - iErrX) +
                m_aaiFrac[iLowX + 1][iLowY + 1] * iErrX) * iErrY;
    int iHeight = iSum / 1000000;
    if (iHeight < 0) iHeight = 0;
    if (iHeight >= 256) iHeight = 255;
    if (m_iFlags & 4) iHeight = (iHeight * 100) >> 8;
    return iHeight;
}

// Linux XP2 RVA 0x2d33700
int Instance::GetHeightFromPercent(int iPercent) {
    if (iPercent < 0) iPercent = 0;
    if (iPercent > 100) iPercent = 100;
    int iLow = 0;
    int iHigh = 255;
    int iProbe = iPercent * 255 / 100;
    while (iProbe != iLow) {
        int iBelow = 0;
        for (int iX = 0; iX < m_iFracX; ++iX) {
            for (int iY = 0; iY < m_iFracY; ++iY) {
                iBelow += m_aaiFrac[iX][iY] < iProbe;
            }
        }
        const bool bAbove = iBelow * 100 / (m_iFracX * m_iFracY) > iPercent;
        const int iMidpointBound = bAbove ? iLow : iHigh;
        if (!bAbove) iLow = iProbe;
        if (bAbove) iHigh = iProbe;
        iProbe = (iMidpointBound + iProbe) / 2;
    }
    return iProbe;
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

        if (random.Get(7, "Ridge Gen 3") >= 3) {
            thisVoronoiSeed.m_iWeakness = random.Get(7, "Ridge Gen 3") - 3;
        } else {
            thisVoronoiSeed.m_iWeakness = 0;
        }
        thisVoronoiSeed.m_eBiasDirection = random.Get(6, "Ridge Gen 4");
        if (random.Get(8, "Ridge Gen 5") >= 4) {
            thisVoronoiSeed.m_iDirectionalBiasStrength = random.Get(8, "Ridge Gen 5") - 4;
        } else {
            thisVoronoiSeed.m_iDirectionalBiasStrength = 0;
        }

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

    int iWeight = iBlendRidge + iBlendFract;
    if (iWeight <= 0) iWeight = 1;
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
                        vVoronoiSeeds[iThisVoronoiSeedIndex].m_iWeakness +
                        random.Get(3, "Ridge Gen 8");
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
                } else {
                    iNextClosestSeed = std::min(iNextClosestSeed,
                                                iModifiedHexspaceDistance);
                }
            }
            int iRidgeHeight = iClosestSeed * 255 / iNextClosestSeed;
            m_aaiFrac[iX][iY] = (iRidgeHeight * iBlendRidge +
                                 m_aaiFrac[iX][iY] * iBlendFract) / iWeight;
        }
    }
}
} // namespace GameCore::Fractal
