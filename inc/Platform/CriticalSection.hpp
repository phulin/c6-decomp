#pragma once

#include "Libraries.hpp"

#include "uint64.hpp"

namespace Platform {

class CriticalSection {
    uint64 m_Data[8];
public:
    CriticalSection();
    ~CriticalSection();
    bool Try();
    void Enter();
    void Leave();
    int GetLockCount() const;
    int GetRecursionCount() const;
private:
    CriticalSection(const ::Platform::CriticalSection &);
    ::Platform::CriticalSection & operator=(const ::Platform::CriticalSection &);
};

} // namespace Platform
