#pragma once

#include <cstdint>

// Civ6 implements the Windows lock API over pthread mutexes.
struct CRITICAL_SECTION {
    void* DebugInfo;
    std::int32_t LockCount;
    std::int32_t RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    std::uint64_t SpinCount;
};
static_assert(sizeof(CRITICAL_SECTION) == 0x28);

extern "C" {
void InitializeCriticalSection(CRITICAL_SECTION* section);
void DeleteCriticalSection(CRITICAL_SECTION* section);
void EnterCriticalSection(CRITICAL_SECTION* section);
int TryEnterCriticalSection(CRITICAL_SECTION* section);
void LeaveCriticalSection(CRITICAL_SECTION* section);
}
