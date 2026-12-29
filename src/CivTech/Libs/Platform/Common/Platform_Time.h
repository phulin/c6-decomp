#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Platform {

struct DateTime {
    uint Year;
    uint Month;
    uint Day;
    uint Hour;
    uint Minute;
    uint Second;
};

} // namespace Platform

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Platform {

using timestamp_t = uint64;

} // namespace Platform

namespace Platform {

struct SimpleTimer {
private:
    ::Platform::timestamp_t m_mark;
public:
    // XP2 declaration 0x1fc9530
    SimpleTimer();
    // XP2 declaration 0x1fc9550
    double Mark();
    // XP2 declaration 0x2b5caf0
    double Peek() const;
    // XP2 declaration 0x1fc9540
    void Reset();
};

} // namespace Platform
