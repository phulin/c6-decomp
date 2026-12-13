#pragma once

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

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x233d560
// DWARF GameEffects_Utilities.cpp:109; GameEffects::StringOrEmpty(char const*)
std::string GameEffects::StringOrEmpty(char const*);
// XP2 declaration 0x244c060
// DWARF GameEffects_Utilities.h:82; GameEffects::MakeHash(unsigned long&)
void GameEffects::MakeHash(unsigned long&);
// XP2 declaration 0x2d57760
// DWARF Utilities.cpp:19; GameCore::Utilities::GetLazyHasher()
Crypto::CRC & GameCore::Utilities::GetLazyHasher();
// XP2 declaration 0x2d57820
// DWARF Utilities.cpp:61; GameCore::Utilities::GetChecksumSeed()
uint GameCore::Utilities::GetChecksumSeed();
// XP2 declaration 0x2d57830
// DWARF Utilities.cpp:67; GameCore::Utilities::MakeChecksum(void const*, unsigned int, unsigned int)
uint GameCore::Utilities::MakeChecksum(void const*, unsigned int, unsigned int);
// XP2 declaration 0x2d578c0
// DWARF Utilities.cpp:99; GameCore::Utilities::Range(int, int, int)
int GameCore::Utilities::Range(int, int, int);
// XP2 declaration 0x2d57bf0
// DWARF Utilities.cpp:301; GameCore::Utilities::GetAliasArray(unsigned int)
const GameCore::Utilities::AliasArray & GameCore::Utilities::GetAliasArray(unsigned int);
#endif // XP2 scaffold: outside stock declarations
