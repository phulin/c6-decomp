#include "GameCore/Utilities/utilities.hpp"

namespace GameCore::Utilities {

CRC::CRC(Hash polynomial) {
    for (Hash i = 0; i < table.size(); ++i) {
        auto crc = i;
        for (int j = 0; j < 8; ++j)
            crc = (crc >> 1) ^ ((crc & 1) ? polynomial : 0);
        table[i] = crc;
    }
}

Hash CRC::Calc(const void* data, std::int32_t length, Hash seed) const {
    const auto* bytes = static_cast<const unsigned char*>(data);
    for (std::int32_t i = 0; i < length; ++i)
        seed = (seed >> 8) ^ table[(seed ^ bytes[i]) & 255];
    return seed;
}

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

// Linux XP2 RVA 0x2d57bf0
const AliasArray& GetAliasArray(const AliasMap& aliases, Hash key) {
    static const AliasArray empty;
    const auto it = aliases.find(key);
    return it == aliases.end() ? empty : it->second;
}

} // namespace GameCore::Utilities
