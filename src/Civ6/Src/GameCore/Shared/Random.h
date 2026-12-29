#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore {

class Random {
public:
    using SeedType = uint32;
private:
    using IntRange = uint16;
public:
    using RandomNumberDelegate = fastdelegate::FastDelegate2<unsigned short, const char *, unsigned short>;
private:
    using SeedHistory = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Random::SeedType m_ulRandomSeed;
    uint32 m_ulCallCount;
    uint32 m_ulResetCount;
    uint m_uiLockCount;
    bool m_bSynchronous;
public:
    // XP2 declaration 0x2d48c40
    Random(bool extendedCallStackDebugging);
    // XP2 declaration 0x2d48c10
    Random();
    // XP2 declaration 0x2d48c60
    Random(const GameCore::Random & source);
    // XP2 declaration 0x2d48cb0
    // XP2 declaration 0x2d48cd0
    virtual ~Random();
    // XP2 declaration 0x2d48cf0
    void Initialize(GameCore::Random::SeedType ulSeed);
    // XP2 declaration 0x2d48cc0
    void Uninitialize();
    // XP2 declaration 0x2d48c30
    void Reset(GameCore::Random::SeedType ulSeed);
    // XP2 declaration 0x2d48d60
    GameCore::Random::IntRange Get(GameCore::Random::IntRange usNum, const char * pszLog);
    // XP2 declaration 0x2d48e70
    void Reseed(GameCore::Random::SeedType ulNewValue);
    // XP2 declaration 0x2d48e60
    GameCore::Random::SeedType GetSeed() const;
    // XP2 declaration 0x2d48e80
    uint32 GetCallCount() const;
    // XP2 declaration 0x2d48e90
    uint32 GetResetCount() const;
    // XP2 declaration 0x2d48ea0
    void Lock();
    // XP2 declaration 0x2d48eb0
    void Unlock();
    bool IsLocked() const;
    // XP2 declaration 0x2662080
    void SetSynchronous(bool synch);
    // XP2 declaration 0x2d48ab0
    void Read(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d48a20
    void Write(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d48bb0
    AutoVariableString toString() const;
    // XP2 declaration 0x2d48c90
    bool operator==(const GameCore::Random & source) const;
    // XP2 declaration 0x2d48ca0
    bool operator!=(const GameCore::Random & source) const;
    // XP2 declaration 0x2d48ec0
    const GameCore::Random::SeedHistory & GetSeedHistory() const;
    // XP2 declaration 0x2d48f30
    bool GetCallStackDebuggingEnabled() const;
    // XP2 declaration 0x2d48f40
    void SetCallStackDebuggingEnabled(bool enabled);
    // XP2 declaration 0x2d48f50
    void ClearCallstacks();
protected:
    // XP2 declaration 0x2d48d50
    void RecordCallStack();
};

} // namespace GameCore

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline GameCore::Random::Random(bool) : m_ulRandomSeed(0), m_ulCallCount(0), m_ulResetCount(0),
                                 m_uiLockCount(0), m_bSynchronous(false) {}
inline GameCore::Random::Random(const Random& kSource)
    : m_ulRandomSeed(kSource.m_ulRandomSeed), m_ulCallCount(kSource.m_ulCallCount),
      m_ulResetCount(kSource.m_ulResetCount), m_uiLockCount(0),
      m_bSynchronous(kSource.m_bSynchronous) {}
inline bool GameCore::Random::operator==(const Random& kSource) const {
    return m_ulRandomSeed == kSource.m_ulRandomSeed;
}

namespace GameCore {
inline bool Random::operator!=(const GameCore::Random & other) const { return !(*this == other); }
}

namespace GameCore {

// Linux XP2 RVA 0x2662080
inline void Random::SetSynchronous(bool value) { m_bSynchronous = value; }

} // namespace GameCore
