#pragma once
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
namespace GameCore::Utilities {
inline int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    if (iDivisor == 0) return ClampToInt(iNum);
    return ClampToInt(static_cast<int64>(iNum) * 100 / iDivisor);
}
}
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationsListReader.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/ShuffleArray.inl"
namespace GameCore::Utilities {
inline uint MakeHash(const char16 * pszString) {
    return GetLazyHasher().CalcString(
        reinterpret_cast<const unsigned short *>(pszString), UINT32_MAX);
}
}
namespace GameCore::Utilities {
inline uint MakeHash(const wchar_t * pszString) {
    return GetLazyHasher().CalcString(reinterpret_cast<const uint32_t *>(pszString), UINT32_MAX);
}
}
namespace GameCore::Utilities {
inline int ClampToInt(int64 iNum) {
    if (iNum > INT_MAX) return INT_MAX;
    if (iNum < -INT_MAX) return -INT_MAX;
    return static_cast<int>(iNum);
}
}
namespace GameCore::Utilities {
inline uint GetChecksumSeed() { return UINT32_MAX; }
}
namespace GameCore::Utilities {
inline int ClampToPositveInt(int64 iNum) {
    if (iNum <= std::numeric_limits<int>::max()) {
        if (iNum <= 0) return 0;
        return static_cast<int>(iNum);
    }
    return std::numeric_limits<int>::max();
}
}
namespace GameCore::Utilities {
inline const Data::TypedVariant * FindVariant(const Data::TypedVariantKeyedContainer & kParameters,
                                       uint uiParamType, uint uiParamTypeAlias) {
    const Data::TypedVariant * pkVariant = kParameters.FindVariant(uiParamType);
    if (pkVariant) return pkVariant;
    return kParameters.FindVariant(uiParamTypeAlias);
}
}
namespace GameCore::Utilities {
inline uint MakeChecksum(const void * pvData, uint uiSize) {
    return GetLazyHasher().Calc(pvData, static_cast<std::int32_t>(uiSize), UINT32_MAX);
}
}
namespace GameCore::Utilities {
inline float Range(float fNum, float fLow, float fHigh) {
    if (fNum < fLow) return fLow;
    return fNum > fHigh ? fHigh : fNum;
}
}
