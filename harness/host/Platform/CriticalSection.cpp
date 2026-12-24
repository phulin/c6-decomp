#include "Platform/CriticalSection.hpp"
#include "Windows/CriticalSection.hpp"

namespace Platform {

namespace {
CRITICAL_SECTION* Native(std::uint64_t* data) { return reinterpret_cast<CRITICAL_SECTION*>(data); }
const CRITICAL_SECTION* Native(const std::uint64_t* data) { return reinterpret_cast<const CRITICAL_SECTION*>(data); }
} // namespace

// Linux Civ6 VA 0x3c402ac
CriticalSection::CriticalSection() { InitializeCriticalSection(Native(m_Data)); }

// Linux Civ6 VA 0x3c402b2
CriticalSection::~CriticalSection() { DeleteCriticalSection(Native(m_Data)); }

// Linux Civ6 VA 0x3c402c2
int CriticalSection::GetLockCount() const { return Native(m_Data)->LockCount; }

// Linux Civ6 VA 0x3c402c6
int CriticalSection::GetRecursionCount() const { return Native(m_Data)->RecursionCount; }

// Linux Civ6 VA 0x3c402ca
bool CriticalSection::Try() { return TryEnterCriticalSection(Native(m_Data)) != 0; }

// Linux Civ6 VA 0x3c402d8
void CriticalSection::Enter() { EnterCriticalSection(Native(m_Data)); }

// Linux Civ6 VA 0x3c402de
void CriticalSection::Leave() { LeaveCriticalSection(Native(m_Data)); }

} // namespace Platform
