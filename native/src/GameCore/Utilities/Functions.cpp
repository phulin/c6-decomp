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
