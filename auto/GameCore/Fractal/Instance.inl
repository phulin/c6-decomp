#pragma once
#include "GameCore/Fractal/Instance.hpp"
#include "GameCore/Random.hpp"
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
namespace GameCore::Fractal {
inline Instance::~Instance() = default;
}
