#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

class Random {
public:
    // XP2 declaration 0x2d48bb0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2d48cb0
    // XP2 declaration 0x2d48cd0
    virtual ~Random();
    // XP2 declaration 0x2d48cc0
    void Uninitialize();
protected:
    // XP2 declaration 0x2d48d50
    void RecordCallStack();
public:
    // XP2 declaration 0x2d48ec0
    // DWARF: const GameCore::Random::SeedHistory & GetSeedHistory() const;
    const xp2::Type<"GameCore::Random::SeedHistory"> & GetSeedHistory() const;
    // XP2 declaration 0x2d48f30
    bool GetCallStackDebuggingEnabled() const;
    // XP2 declaration 0x2d48f40
    void SetCallStackDebuggingEnabled(bool enabled);
    // XP2 declaration 0x2d48f50
    void ClearCallstacks();
private:
    xp2::Type<"GameCore::Random::SeedType"> m_ulRandomSeed;  // 0x8
    uint32_t m_ulCallCount;  // 0xc
    uint32_t m_ulResetCount;  // 0x10
    unsigned int m_uiLockCount;  // 0x14
    bool m_bSynchronous;  // 0x18
};

} // namespace xp2::GameCore
