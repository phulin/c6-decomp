#pragma once

namespace Platform::AtomicLock {

template<unsigned Spins>
class ScopedLock_Infinite {
    volatile int& m_Lock;

public:
    ScopedLock_Infinite(volatile int& lock);
    ~ScopedLock_Infinite() { m_Lock = 0; }
};

} // namespace Platform::AtomicLock
