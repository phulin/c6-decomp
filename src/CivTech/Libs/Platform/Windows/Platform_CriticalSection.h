#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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
