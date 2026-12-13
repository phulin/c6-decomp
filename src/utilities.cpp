#include "c6/utilities.hpp"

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

#if 0 // XP2 scaffold
// GameCore::CachedValue<FixedPointT<8> >
// XP2 pending 0x28b7db0
GameCore::CachedValue<FixedPointT<8> >::CachedValue(GameCore::CachedValue<FixedPointT<8> > &&) {
    throw "TODO: reconstruct 0x28b7db0";
}
// XP2 pending 0x28b7dd0
GameCore::CachedValue<FixedPointT<8> > & GameCore::CachedValue<FixedPointT<8> >::operator=(const GameCore::CachedValue<FixedPointT<8> > &) {
    throw "TODO: reconstruct 0x28b7dd0";
}
// XP2 pending 0x28b7e00
GameCore::CachedValue<FixedPointT<8> >::CachedValue(const GameCore::CachedValue<FixedPointT<8> > &) {
    throw "TODO: reconstruct 0x28b7e00";
}
// XP2 pending 0x289be60
GameCore::CachedValue<FixedPointT<8> >::CachedValue() {
    throw "TODO: reconstruct 0x289be60";
}
// XP2 pending 0x289c3e0
bool GameCore::CachedValue<FixedPointT<8> >::IsCached() const {
    throw "TODO: reconstruct 0x289c3e0";
}
// XP2 pending 0x289c3f0
const FixedPointT<8> & GameCore::CachedValue<FixedPointT<8> >::Get() const {
    throw "TODO: reconstruct 0x289c3f0";
}
// XP2 pending 0x289bdf0
void GameCore::CachedValue<FixedPointT<8> >::Reset() {
    throw "TODO: reconstruct 0x289bdf0";
}
// XP2 pending 0x289c400
const FixedPointT<8> & GameCore::CachedValue<FixedPointT<8> >::Set(const FixedPointT<8> & kValue) const {
    throw "TODO: reconstruct 0x289c400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::InitializeOnUse<int>
// XP2 pending 0x2c0d7a0
GameCore::InitializeOnUse<int>::~InitializeOnUse() {
    throw "TODO: reconstruct 0x2c0d7a0";
}
// XP2 pending 0x2c0d730
GameCore::InitializeOnUse<int>::InitializeOnUse(GameCore::InitializeOnUse<int>::IntitializerFunction func) {
    throw "TODO: reconstruct 0x2c0d730";
}
// XP2 pending 0x2c0d740
const int & GameCore::InitializeOnUse<int>::Get() const {
    throw "TODO: reconstruct 0x2c0d740";
}
#endif // XP2 scaffold
