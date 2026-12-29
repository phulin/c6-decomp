#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace Platform {

// XP2 uses the first bytes of its portable lock storage for the Win32 lock.
static_assert(sizeof(CRITICAL_SECTION) <= sizeof(CriticalSection), "critical section storage");
static_assert(alignof(CRITICAL_SECTION) <= alignof(CriticalSection), "critical section alignment");

CriticalSection::CriticalSection() {
    ::InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

CriticalSection::~CriticalSection() {
    ::DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

void CriticalSection::Enter() {
    ::EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

void CriticalSection::Leave() {
    ::LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

bool CriticalSection::Try() {
    return ::TryEnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data)) != 0;
}

} // namespace Platform
