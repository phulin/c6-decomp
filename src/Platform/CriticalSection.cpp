#include "Platform/CriticalSection.hpp"

#include <atomic>
#include <mutex>

namespace Platform {
namespace {

// The Civ6 host uses a recursive pthread mutex and counts contenders from -1.
struct Section {
    std::recursive_mutex mutex;
    std::atomic<int> locks{-1}, recursion{0};
};

Section& state(std::uint64_t address) {
    return *reinterpret_cast<Section*>(address);
}

} // namespace

// Linux Civ6 VA 0x3c402ac -> 0x2ce0c12
CriticalSection::CriticalSection() : m_Data{} {
    m_Data[3] = reinterpret_cast<std::uint64_t>(new Section);
    m_Data[4] = 150;
}

// Linux Civ6 VA 0x3c402b2 -> 0x2ce0cc3
CriticalSection::~CriticalSection() {
    delete &state(m_Data[3]);
}

// Linux Civ6 VA 0x3c402c2
int CriticalSection::GetLockCount() const { return state(m_Data[3]).locks.load(); }

// Linux Civ6 VA 0x3c402c6
int CriticalSection::GetRecursionCount() const { return state(m_Data[3]).recursion.load(); }

// Linux Civ6 VA 0x3c402ca -> 0x2ce0d7a
bool CriticalSection::Try() {
    auto& section = state(m_Data[3]);
    ++section.locks;
    if (!section.mutex.try_lock()) {
        --section.locks;
        return false;
    }
    ++section.recursion;
    return true;
}

// Linux Civ6 VA 0x3c402d8 -> 0x2ce0cfd
void CriticalSection::Enter() {
    auto& section = state(m_Data[3]);
    ++section.locks;
    for (auto spins = m_Data[4]; spins; --spins) {
        if (section.mutex.try_lock()) {
            ++section.recursion;
            return;
        }
    }
    try {
        section.mutex.lock();
    } catch (...) {
        --section.locks;
        throw;
    }
    ++section.recursion;
}

// Linux Civ6 VA 0x3c402de -> 0x2ce0d56
void CriticalSection::Leave() {
    auto& section = state(m_Data[3]);
    --section.recursion;
    --section.locks;
    section.mutex.unlock();
}

} // namespace Platform
