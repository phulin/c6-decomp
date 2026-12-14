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
    /* XP2 assembly
    0x28b7db0: push   r14
    0x28b7db2: push   rbx
    0x28b7db3: push   rax
    0x28b7db4: mov    rbx,rsi
    0x28b7db7: mov    r14,rdi
    0x28b7dba: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b7dbf: mov    al,BYTE PTR [rbx+0x4]
    0x28b7dc2: mov    BYTE PTR [r14+0x4],al
    0x28b7dc6: add    rsp,0x8
    0x28b7dca: pop    rbx
    0x28b7dcb: pop    r14
    0x28b7dcd: ret
    */
    throw "TODO: reconstruct 0x28b7db0";
}
// XP2 pending 0x28b7dd0
GameCore::CachedValue<FixedPointT<8> > & GameCore::CachedValue<FixedPointT<8> >::operator=(const GameCore::CachedValue<FixedPointT<8> > &) {
    /* XP2 assembly
    0x28b7dd0: push   r14
    0x28b7dd2: push   rbx
    0x28b7dd3: push   rax
    0x28b7dd4: mov    r14,rsi
    0x28b7dd7: mov    rbx,rdi
    0x28b7dda: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b7ddf: mov    al,BYTE PTR [r14+0x4]
    0x28b7de3: mov    BYTE PTR [rbx+0x4],al
    0x28b7de6: mov    rax,rbx
    0x28b7de9: add    rsp,0x8
    0x28b7ded: pop    rbx
    0x28b7dee: pop    r14
    0x28b7df0: ret
    */
    throw "TODO: reconstruct 0x28b7dd0";
}
// XP2 pending 0x28b7e00
GameCore::CachedValue<FixedPointT<8> >::CachedValue(const GameCore::CachedValue<FixedPointT<8> > &) {
    /* XP2 assembly
    0x28b7e00: push   r14
    0x28b7e02: push   rbx
    0x28b7e03: push   rax
    0x28b7e04: mov    rbx,rsi
    0x28b7e07: mov    r14,rdi
    0x28b7e0a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b7e0f: mov    al,BYTE PTR [rbx+0x4]
    0x28b7e12: mov    BYTE PTR [r14+0x4],al
    0x28b7e16: add    rsp,0x8
    0x28b7e1a: pop    rbx
    0x28b7e1b: pop    r14
    0x28b7e1d: ret
    */
    throw "TODO: reconstruct 0x28b7e00";
}
// XP2 pending 0x289be60
GameCore::CachedValue<FixedPointT<8> >::CachedValue() {
    /* XP2 assembly
    0x289be60: push   rbx
    0x289be61: mov    rbx,rdi
    0x289be64: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x289be69: mov    BYTE PTR [rbx+0x4],0x0
    0x289be6d: pop    rbx
    0x289be6e: ret
    */
    throw "TODO: reconstruct 0x289be60";
}
// XP2 pending 0x289c3e0
bool GameCore::CachedValue<FixedPointT<8> >::IsCached() const {
    /* XP2 assembly
    0x289c3e0: mov    al,BYTE PTR [rdi+0x4]
    0x289c3e3: ret
    */
    throw "TODO: reconstruct 0x289c3e0";
}
// XP2 pending 0x289c3f0
const FixedPointT<8> & GameCore::CachedValue<FixedPointT<8> >::Get() const {
    /* XP2 assembly
    0x289c3f0: mov    rax,rdi
    0x289c3f3: ret
    */
    throw "TODO: reconstruct 0x289c3f0";
}
// XP2 pending 0x289bdf0
void GameCore::CachedValue<FixedPointT<8> >::Reset() {
    /* XP2 assembly
    0x289bdf0: mov    BYTE PTR [rdi+0x4],0x0
    0x289bdf4: ret
    */
    throw "TODO: reconstruct 0x289bdf0";
}
// XP2 pending 0x289c400
const FixedPointT<8> & GameCore::CachedValue<FixedPointT<8> >::Set(const FixedPointT<8> & kValue) const {
    /* XP2 assembly
    0x289c400: push   rbx
    0x289c401: mov    rbx,rdi
    0x289c404: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289c409: mov    BYTE PTR [rbx+0x4],0x1
    0x289c40d: mov    rax,rbx
    0x289c410: pop    rbx
    0x289c411: ret
    */
    throw "TODO: reconstruct 0x289c400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::InitializeOnUse<int>
// XP2 pending 0x2c0d7a0
GameCore::InitializeOnUse<int>::~InitializeOnUse() {
    /* XP2 assembly
    0x2c0d7a0: jmp    1ea3450 <std::__1::function<int ()>::~function()@plt>
    */
    throw "TODO: reconstruct 0x2c0d7a0";
}
// XP2 pending 0x2c0d730
GameCore::InitializeOnUse<int>::InitializeOnUse(GameCore::InitializeOnUse<int>::IntitializerFunction func) {
    /* XP2 assembly
    0x2c0d730: push   rbx
    0x2c0d731: mov    rbx,rdi
    0x2c0d734: call   1e533c0 <std::__1::function<int ()>::function(std::__1::function<int ()> const&)@plt>
    0x2c0d739: mov    BYTE PTR [rbx+0x34],0x0
    0x2c0d73d: pop    rbx
    0x2c0d73e: ret
    */
    throw "TODO: reconstruct 0x2c0d730";
}
// XP2 pending 0x2c0d740
const int & GameCore::InitializeOnUse<int>::Get() const {
    /* XP2 assembly
    0x2c0d740: push   rbx
    0x2c0d741: mov    rbx,rdi
    0x2c0d744: cmp    BYTE PTR [rbx+0x34],0x0
    0x2c0d748: jne    2c0d760
    0x2c0d74a: cmp    QWORD PTR [rbx+0x20],0x0
    0x2c0d74f: je     2c0d760
    0x2c0d751: mov    BYTE PTR [rbx+0x34],0x1
    0x2c0d755: mov    rdi,rbx
    0x2c0d758: call   1fb1ba0 <std::__1::function<int ()>::operator()() const@plt>
    0x2c0d75d: mov    DWORD PTR [rbx+0x30],eax
    0x2c0d760: add    rbx,0x30
    0x2c0d764: mov    rax,rbx
    0x2c0d767: pop    rbx
    0x2c0d768: ret
    */
    throw "TODO: reconstruct 0x2c0d740";
}
#endif // XP2 scaffold
