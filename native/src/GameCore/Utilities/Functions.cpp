#include "GameCore/Utilities/Functions.hpp"
#include "Crypto/CRC.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Random.hpp"

namespace GameCore::Utilities {

// Linux XP2 RVA 0x2d57820
uint GetChecksumSeed() { return UINT32_MAX; }

// Linux XP2 RVA 0x2d57830
uint MakeChecksum(const void * data, uint size, uint seed) {
    return GetLazyHasher().Calc(data, static_cast<std::int32_t>(size), seed);
}

// Linux XP2 RVA 0x2d57860
uint MakeChecksum(const void * pvData, uint uiSize) {
    return MakeChecksum(pvData, uiSize, GetChecksumSeed());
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
    return static_cast<int>(std::clamp<std::int64_t>(iNum, 0, std::numeric_limits<int>::max()));
}

// Linux XP2 RVA 0x2d57d30
uint GetAlias(uint uiParamType) {
    const auto& aliases = GetAliasArray(uiParamType);
    return aliases.empty() ? 0 : aliases.front();
}

} // namespace GameCore::Utilities
