#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <vector>

namespace GameCore::Utilities {
using Hash = std::uint32_t;
using AliasArray = std::vector<Hash>;
using AliasMap = std::map<Hash, AliasArray>;

class CRC {
    std::array<Hash, 256> table{};
public:
    explicit CRC(Hash polynomial);
    [[nodiscard]] Hash Calc(const void*, std::int32_t length, Hash seed) const;
    [[nodiscard]] Hash CalcString(const char*, Hash seed) const;
};

[[nodiscard]] const CRC& GetLazyHasher();
[[nodiscard]] Hash GetChecksumSeed();
[[nodiscard]] Hash MakeChecksum(const void*, Hash size, Hash seed);
[[nodiscard]] int Range(int value, int low, int high);
[[nodiscard]] const AliasArray& GetAliasArray(const AliasMap&, Hash key);
} // namespace GameCore::Utilities

#if 0 // XP2 scaffold
// GameCore::CachedValue<FixedPointT<8> >
namespace GameCore {
class CachedValue<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // XP2 declaration 0x28b7db0
    CachedValue(GameCore::CachedValue<FixedPointT<8> > &&);
    // XP2 declaration 0x28b7dd0
    GameCore::CachedValue<FixedPointT<8> > & operator=(const GameCore::CachedValue<FixedPointT<8> > &);
    // XP2 declaration 0x28b7e00
    CachedValue(const GameCore::CachedValue<FixedPointT<8> > &);
    // XP2 declaration 0x289be60
    CachedValue();
private:
    using IntitializerFunction = std::__1::function<FixedPointT<8> ()>;
public:
    // XP2 declaration 0x289c3e0
    bool IsCached() const;
    // XP2 declaration 0x289c3f0
    const FixedPointT<8> & Get() const;
    // No separate body
    const FixedPointT<8> & Get(GameCore::CachedValue<FixedPointT<8> >::IntitializerFunction) const;
    // No separate body
    const FixedPointT<8> & Get(GameCore::CachedValue<FixedPointT<8> >::IntitializerFunction, bool) const;
    // No separate body
    operator const FixedPointT<8> &() const;
    // XP2 declaration 0x289bdf0
    void Reset();
    // XP2 declaration 0x289c400
    const FixedPointT<8> & Set(const FixedPointT<8> & kValue) const;
private:
    FixedPointT<8> m_Value;  // offset 0x0
    bool m_bIsCached;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::InitializeOnUse<int>
namespace GameCore {
class InitializeOnUse<int> {
private:
    /* template argument T = int */
public:
    // XP2 declaration 0x2c0d7a0
    ~InitializeOnUse();
private:
    using IntitializerFunction = std::__1::function<int ()>;
public:
    // XP2 declaration 0x2c0d730
    InitializeOnUse(GameCore::InitializeOnUse<int>::IntitializerFunction func);
    // XP2 declaration 0x2c0d740
    const int & Get() const;
    // No separate body
    operator const int &() const;
    // No separate body
    void Reset();
    // No separate body
    void SetInitializer(GameCore::InitializeOnUse<int>::IntitializerFunction);
private:
    GameCore::InitializeOnUse<int>::IntitializerFunction m_Func;  // offset 0x0
    int m_Value;  // offset 0x30
    bool m_bInitialized;  // offset 0x34
};
}
#endif // XP2 scaffold
