#include <EASTL/hash_map.h>

#include <cstdint>

#include <limits>

#include <EASTL/vector.h>

#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

namespace GameCore::Utilities {

using AliasMap = eastl::hash_map<unsigned int, eastl::vector<unsigned int, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Utilities

#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Utilities {

extern const AliasArray ms_kEmptyAliasArray{};

#if defined(_WIN32)
// Windows XP2 uses a static CRC object; Linux XP2 keeps the lazy allocation.
static Crypto::CRC ms_Hasher(0xedb88320u);

Crypto::CRC& GetLazyHasher() { return ms_Hasher; }
#else
static Crypto::CRC* s_hasher;

// Linux XP2 RVA 0x2d57760
Crypto::CRC& GetLazyHasher() {
    if (!s_hasher)
        s_hasher = new Crypto::CRC(0xedb88320u);
    return *s_hasher;
}
#endif

uint MakeHash(const char16 * pszString) {
    return GetLazyHasher().CalcString(
        reinterpret_cast<const unsigned short *>(pszString), UINT32_MAX);
}

uint MakeHash(const wchar_t * pszString) {
    // The host hashes the bytes of each native wide character.
    using CodeUnit = std::conditional_t<sizeof(wchar_t) == 2, unsigned short, uint32_t>;
    return GetLazyHasher().CalcString(reinterpret_cast<const CodeUnit*>(pszString), UINT32_MAX);
}

// Linux XP2 RVA 0x2d577c0
unsigned int MakeHash(const char* name) {
    return GetLazyHasher().CalcString(name, UINT32_MAX);
}

// Linux XP2 RVA 0x2d57820
uint GetChecksumSeed() { return UINT32_MAX; }

uint MakeChecksum(const void * pvData, uint uiSize) {
    return GetLazyHasher().Calc(pvData, static_cast<std::int32_t>(uiSize), UINT32_MAX);
}

// Linux XP2 RVA 0x2d57830
uint MakeChecksum(const void * data, uint size, uint seed) {
    return GetLazyHasher().Calc(data, static_cast<std::int32_t>(size), seed);
}

// Linux XP2 RVA 0x2d57890
void MakeShuffledArray(int * piShuffle, int iNum, GameCore::Random & rand_wincompatible) {
    int iI;
    for (iI = 0; iI < iNum; iI++) {
        piShuffle[iI] = iI;
    }
    ShuffleArray<int>(piShuffle, iNum, rand_wincompatible);
}

float Range(float fNum, float fLow, float fHigh) {
    if (fNum < fLow) return fLow;
    return fNum > fHigh ? fHigh : fNum;
}

// Linux XP2 RVA 0x2d578c0
int Range(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

// Linux XP2 RVA 0x2d578f0
int ClampToInt(int64 iNum) {
    if (iNum > INT_MAX) return INT_MAX;
    if (iNum < -INT_MAX) return -INT_MAX;
    return static_cast<int>(iNum);
}

// Linux XP2 RVA 0x2d57910
int ClampToPositveInt(int64 iNum) {
    if (iNum <= std::numeric_limits<int>::max()) {
        if (iNum <= 0) return 0;
        return static_cast<int>(iNum);
    }
    return std::numeric_limits<int>::max();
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

    if (xProgressPerTurn <= GameCore::FixedPoint(0)) return -1;
    if (xProductionLeft <= GameCore::FixedPoint(0)) return 1;

    GameCore::FixedPoint xTurnsLeft = xProductionLeft / xProgressPerTurn;
    if (xTurnsLeft.AsInt() * xProgressPerTurn.AsFloat() < xProductionLeft.AsFloat())
        return xTurnsLeft.AsInt() + 1;
    return xTurnsLeft.AsInt();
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

eastl::hash_map<uint, AliasArray> ms_KeyAliasMap;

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

// Linux XP2 RVA 0x2d57d30
uint GetAlias(uint uiParamType) {
    auto it = ms_KeyAliasMap.find(uiParamType);
    const bool found = it != ms_KeyAliasMap.end();
    uint alias = 0;
    if (found && (*it).second.size()) alias = (*it).second.front();
    return alias;
}

// Linux XP2 RVA 0x2d57bf0
const AliasArray& GetAliasArray(uint uiParamType) {
    const auto it = ms_KeyAliasMap.find(uiParamType);
    if (it != ms_KeyAliasMap.end()) return (*it).second;
    return ms_kEmptyAliasArray;
}

// Linux XP2 RVA 0x2d57dc0
uint GetNumberOrHash(const Data::TypedVariant * pkVariant) {
    if (pkVariant) {
        const char * szValue = static_cast<const char *>(*pkVariant);
        if (szValue) {
            if (*szValue != '\0') return MakeHash(szValue);
        } else {
            return static_cast<uint>(*pkVariant);
        }
    }
    return 0;
}

} // namespace GameCore::Utilities
