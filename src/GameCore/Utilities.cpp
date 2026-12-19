#include "GameCore/Utilities.hpp"

#include "Data/TypedVariant.hpp"

#include <EASTL/hash_map.h>
#include <algorithm>

namespace GameCore::Utilities {
namespace {
eastl::hash_map<Hash, AliasArray> ms_KeyAliasMap;
const AliasArray ms_kEmptyAliasArray;
} // namespace

// Linux Civ6 VA 0x3950850 -> 0x395085c
// Crypto::CRC::InitTable. The host also stores the polynomial at +0x400 and
// a derived word at +0x404; no simulator caller reads either.
CRC::CRC(Hash polynomial) {
    for (Hash i = 0; i < table.size(); ++i) {
        auto crc = i;
        for (int j = 0; j < 8; ++j)
            crc = (crc >> 1) ^ ((crc & 1) ? polynomial : 0);
        table[i] = crc;
    }
}

// Linux Civ6 VA 0x39508ca
Hash CRC::Calc(const void* data, std::int32_t length, Hash seed) const {
    const auto* bytes = static_cast<const unsigned char*>(data);
    for (std::int32_t i = 0; i < length; ++i)
        seed = (seed >> 8) ^ table[(seed ^ bytes[i]) & 255];
    return seed;
}

// Linux Civ6 VA 0x39508ee
Hash CRC::CalcString(const char* text, Hash seed) const {
    while (*text)
        seed = (seed >> 8) ^ table[(seed ^ static_cast<unsigned char>(*text++)) & 255];
    return seed;
}

// Linux XP2 RVA 0x2d57760
const CRC& GetLazyHasher() {
    static const CRC hasher(0xedb88320u);
    return hasher;
}

// Linux XP2 RVA 0x2d57820
Hash GetChecksumSeed() { return UINT32_MAX; }

// Linux XP2 RVA 0x2d57830
Hash MakeChecksum(const void* data, Hash size, Hash seed) {
    return GetLazyHasher().Calc(data, static_cast<std::int32_t>(size), seed);
}

// Linux XP2 RVA 0x2d578c0
int Range(int value, int low, int high) {
    if (value < low) return low;
    return value <= high ? value : high;
}

// Linux XP2 RVA 0x2d57b70
const Data::TypedVariant* FindVariant(const Data::TypedVariantKeyedContainer& fields, Hash key) {
    if (const auto* value = fields.FindVariant(key)) return value;
    for (Hash alias : GetAliasArray(key))
        if (const auto* value = fields.FindVariant(alias)) return value;
    return nullptr;
}

// Linux XP2 RVA 0x2d57bf0
const AliasArray& GetAliasArray(Hash key) {
    const auto it = ms_KeyAliasMap.find(key);
    return it == ms_KeyAliasMap.end() ? ms_kEmptyAliasArray : it->second;
}

// Linux XP2 RVA 0x2d57c60
void RegisterAlias(Hash key, Hash alias) {
    auto& aliases = ms_KeyAliasMap[key];
    if (std::find(aliases.begin(), aliases.end(), alias) == aliases.end())
        aliases.push_back(alias);
}

} // namespace GameCore::Utilities
