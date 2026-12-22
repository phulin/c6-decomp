#include "FixedPointT.inl"

#include "GameCore/Utilities/Functions.hpp"
#include "Crypto/CRC.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Random.hpp"

#include <EASTL/hash_map.h>

namespace GameCore::Utilities {
eastl::hash_map<uint, AliasArray> ms_KeyAliasMap;
extern const AliasArray ms_kEmptyAliasArray{};

template<class T>
void ShuffleArray(T * piShuffle, int iNum, GameCore::Random & rand_wincompatible);

// Linux XP2 RVA 0x2d577e0
uint MakeHash(const char16 * pszString) {
    return GetLazyHasher().CalcString(
        reinterpret_cast<const unsigned short *>(pszString), UINT32_MAX);
}

// Linux XP2 RVA 0x2d577c0
uint MakeHash(const char * pszString) {
    return GetLazyHasher().CalcString(pszString, UINT32_MAX);
}

// Linux XP2 RVA 0x2d57800
uint MakeHash(const wchar_t * pszString) {
    return GetLazyHasher().CalcString(reinterpret_cast<const uint32_t *>(pszString), UINT32_MAX);
}

// Linux XP2 RVA 0x2d57890
void MakeShuffledArray(int * piShuffle, int iNum, GameCore::Random & rand_wincompatible) {
    if (iNum > 0) {
        for (int i = 0; i < iNum; ++i) piShuffle[i] = i;
    }
    ShuffleArray<int>(piShuffle, iNum, rand_wincompatible);
}

// Linux XP2 RVA 0x2d578f0
int ClampToInt(int64 iNum) {
    if (iNum > INT_MAX) return INT_MAX;
    if (iNum < -INT_MAX) return -INT_MAX;
    return static_cast<int>(iNum);
}

// Linux XP2 RVA 0x2d57930
int ScaleByPercentageClamped(int iNum, int iMultiplier) {
    return ClampToInt(static_cast<int64>(iNum) * iMultiplier / 100);
}

// Linux XP2 RVA 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    if (iDivisor == 0) return ClampToInt(iNum);
    return ClampToInt(static_cast<int64>(iNum) * 100 / iDivisor);
}

// Linux XP2 RVA 0x2d57990
int ComputeTurnsLeft(int iProgressRequired, GameCore::FixedPoint xProgressSoFar,
                     GameCore::FixedPoint xProgressPerTurn) {
    GameCore::FixedPoint xProductionLeft;
    GameCore::FixedPoint xRequired(iProgressRequired);
    xProductionLeft = xRequired - xProgressSoFar;

    int iTurnsLeft = -1;
    if (xProgressPerTurn <= GameCore::FixedPoint(0)) return iTurnsLeft;
    iTurnsLeft = 1;
    if (xProductionLeft <= GameCore::FixedPoint(0)) return iTurnsLeft;

    GameCore::FixedPoint xTurnsLeft = xProductionLeft / xProgressPerTurn;
    const float fProgressMade = static_cast<float>(xTurnsLeft.AsInt()) * xProgressPerTurn.AsFloat();
    iTurnsLeft = xProductionLeft.AsFloat() > fProgressMade;
    iTurnsLeft = iTurnsLeft + xTurnsLeft.AsInt();
    return iTurnsLeft;
}

// Linux XP2 RVA 0x2d57aa0
int ComputePercentComplete(int iProgressRequired, GameCore::FixedPoint xProgressSoFar) {
    GameCore::FixedPoint xPercentComplete;
    if (iProgressRequired <= 0) return -1;

    xPercentComplete = (xProgressSoFar * GameCore::FixedPoint(100)) /
        GameCore::FixedPoint(iProgressRequired);
    const int iPercentComplete = xPercentComplete.AsInt();
    return iPercentComplete < 100 ? iPercentComplete : 100;
}

// Linux XP2 RVA 0x2d57b40
const Data::TypedVariant * FindVariant(const Data::TypedVariantKeyedContainer & kParameters,
                                       uint uiParamType, uint uiParamTypeAlias) {
    const Data::TypedVariant * pkVariant = kParameters.FindVariant(uiParamType);
    if (pkVariant) return pkVariant;
    return kParameters.FindVariant(uiParamTypeAlias);
}

// Linux XP2 RVA 0x2d57b70
const Data::TypedVariant * FindVariant(const Data::TypedVariantKeyedContainer & kParameters,
                                       uint uiParamType) {
    const Data::TypedVariant * pkVariant = kParameters.FindVariant(uiParamType);
    if (pkVariant) return pkVariant;
    const AliasArray & aAliasArray = GetAliasArray(uiParamType);
    for (uint key : aAliasArray) {
        pkVariant = kParameters.FindVariant(key);
        if (pkVariant) return pkVariant;
    }
    return pkVariant;
}

// Linux XP2 RVA 0x2d57c60
void RegisterAlias(uint uiParamType, uint uiParamAlias) {
    auto itr = ms_KeyAliasMap.find(uiParamType);
    if (itr != ms_KeyAliasMap.end()) {
        for (uint key : (*itr).second) {
            if (key == uiParamAlias) return;
        }
    } else {
        auto inserted = ms_KeyAliasMap.insert(uiParamType);
        (*inserted.first).second.push_back(uiParamAlias);
        return;
    }
    (*itr).second.push_back(uiParamAlias);
}

// Linux XP2 RVA 0x2d57dc0
uint GetNumberOrHash(const Data::TypedVariant * pkVariant) {
    if (!pkVariant) return 0;
    const char * pszValue = static_cast<const char *>(*pkVariant);
    if (!pszValue) return static_cast<uint>(*pkVariant);
    if (*pszValue == '\0') return 0;
    return MakeHash(pszValue);
}

// Linux XP2 RVA 0x2d57820
uint GetChecksumSeed() { return UINT32_MAX; }

// Linux XP2 RVA 0x2d57830
uint MakeChecksum(const void * data, uint size, uint seed) {
    return GetLazyHasher().Calc(data, static_cast<std::int32_t>(size), seed);
}

// Linux XP2 RVA 0x2d57860
uint MakeChecksum(const void * pvData, uint uiSize) {
    return GetLazyHasher().Calc(pvData, static_cast<std::int32_t>(uiSize), UINT32_MAX);
}

// Linux XP2 RVA 0x2d578c0
int Range(int value, int low, int high) {
    if (value < low) return low;
    return value <= high ? value : high;
}

// Linux XP2 RVA 0x2d578d0
float Range(float fNum, float fLow, float fHigh) {
    if (fNum < fLow) return fLow;
    return fNum > fHigh ? fHigh : fNum;
}

// Linux XP2 RVA 0x2d57910
int ClampToPositveInt(int64 iNum) {
    if (iNum <= std::numeric_limits<int>::max()) {
        if (iNum <= 0) return 0;
        return static_cast<int>(iNum);
    }
    return std::numeric_limits<int>::max();
}

// Linux XP2 RVA 0x2d57bf0
const AliasArray& GetAliasArray(uint uiParamType) {
    const auto it = ms_KeyAliasMap.find(uiParamType);
    if (it != ms_KeyAliasMap.end()) return (*it).second;
    return ms_kEmptyAliasArray;
}

// Linux XP2 RVA 0x2d57d30
uint GetAlias(uint uiParamType) {
    auto it = ms_KeyAliasMap.find(uiParamType);
    const bool found = it != ms_KeyAliasMap.end();
    uint alias = 0;
    if (found && (*it).second.size()) alias = (*it).second.front();
    return alias;
}

} // namespace GameCore::Utilities
