#pragma once
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Utilities {
inline int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    if (iDivisor == 0) return ClampToInt(iNum);
    return ClampToInt(static_cast<int64>(iNum) * 100 / iDivisor);
}
}
#include "FixedPointT.inl"
#include "Crypto/CRC.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities/ShuffleArray.inl"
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
