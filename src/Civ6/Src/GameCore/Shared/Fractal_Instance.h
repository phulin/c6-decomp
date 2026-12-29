#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Fractal {

enum FracVals { FRAC_WRAP_X = 1, FRAC_WRAP_Y = 2, FRAC_PERCENT = 4, FRAC_POLAR = 8, FRAC_CENTER_RIFT = 16, FRAC_INVERT_HEIGHTS = 32, DEFAULT_FRAC_X_EXP = 7, DEFAULT_FRAC_Y_EXP = 6, };

} // namespace GameCore::Fractal

namespace GameCore { class Random; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/byte.hpp"

namespace GameCore::Fractal {

class Instance {
protected:
    int m_iXs;
    int m_iYs;
    int m_iFlags;
    int m_iFracX;
    int m_iFracY;
    int m_iFracXExp;
    int m_iFracYExp;
    int m_iXInc;
    int m_iYInc;
    int m_aaiFrac[256][256];
public:
    // XP2 declaration 0x2d32ad0
    Instance();
    // XP2 declaration 0x2d32af0
    ~Instance();
    // XP2 declaration 0x2d32b30
    void Initialize(int iNewXs, int iNewYs, int iGrain, GameCore::Random & random, int iFlags, GameCore::Fractal::Instance * pRifts, int iFracXExp, int iFracYExp);
    // XP2 declaration 0x2d33430
    void InitializeHinted(int iNewXs, int iNewYs, int iGrain, GameCore::Random & random, byte * pbyHints, int iHintsLength, int iFlags, GameCore::Fractal::Instance * pRifts, int iFracXExp, int iFracYExp);
    // XP2 declaration 0x2d335d0
    int GetHeight(int iX, int iY);
    // XP2 declaration 0x2d33700
    int GetHeightFromPercent(int iPercent);
    // XP2 declaration 0x2d32b10
    void Reset();
    // XP2 declaration 0x2d32b00
    void Destroy();
    // XP2 declaration 0x2d33830
    void RidgeBuilder(GameCore::Random & random, int iNumVoronoiSeeds, int iRidgeFlags, int iBlendRidge, int iBlendFract);
protected:
    // XP2 declaration 0x2d32b70
    void InitializeInternal(int iNewXs, int iNewYs, int iGrain, GameCore::Random & random, byte * pbyHints, int iHintsLength, int iFlags, GameCore::Fractal::Instance * pRifts, int iFracXExp, int iFracYExp);
    // XP2 declaration 0x2d33470
    void TectonicAction(GameCore::Fractal::Instance * pRifts);
    // XP2 declaration 0x2d33810
    int YieldX(int iBadX);
};

} // namespace GameCore::Fractal

#include "Civ6/Src/GameCore/Shared/Random.h"
inline void GameCore::Fractal::Instance::Destroy() {
}
namespace GameCore::Fractal {
inline void Instance::Reset() {
    m_iFracYExp = -1;
    m_iXs = -1;
    m_iYs = -1;
    m_iFlags = 0;
    m_iFracX = -1;
    m_iFracY = -1;
    m_iFracXExp = -1;
}
}
namespace GameCore::Fractal {
inline void Instance::InitializeHinted(int iNewXs, int iNewYs, int iGrain,
                                GameCore::Random& random, byte* pbyHints,
                                int iHintsLength, int iFlags, Instance* pRifts,
                                int iFracXExp, int iFracYExp) {
    InitializeInternal(iNewXs, iNewYs, iGrain, random, pbyHints, iHintsLength,
                       iFlags & ~8, pRifts, iFracXExp, iFracYExp);
}
}
namespace GameCore::Fractal {
inline int Instance::YieldX(int iBadX) {
    if (iBadX < 0) return iBadX + m_iFracX;
    if (iBadX >= m_iFracX) return iBadX - m_iFracX;
    return iBadX;
}
}
