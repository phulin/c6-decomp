#pragma once

#include <cstdint>

namespace Platform {

// Linux XP2 DWARF 0x11a86f9.
class CriticalSection {
    std::uint64_t m_Data[8];

    CriticalSection(const CriticalSection&);
    CriticalSection& operator=(const CriticalSection&);

public:
    CriticalSection();
    ~CriticalSection();
    bool Try();
    void Enter();
    void Leave();
    int GetLockCount() const;
    int GetRecursionCount() const;
};

static_assert(sizeof(CriticalSection) == 0x40);

} // namespace Platform
