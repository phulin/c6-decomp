#pragma once
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Utilities {
inline int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    if (iDivisor == 0) return ClampToInt(iNum);
    return ClampToInt(static_cast<int64>(iNum) * 100 / iDivisor);
}
}
