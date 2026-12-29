#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Platform {

struct DateTime {
    uint Year;
    uint Month;
    uint Day;
    uint Hour;
    uint Minute;
    uint Second;
};

using timestamp_t = uint64;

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

// Host calls from SimpleTimer at XP2 0x1fc9534 and 0x1fc956f.
timestamp_t QueryPlatformCounter();
double CounterDeltaToSeconds(timestamp_t start, timestamp_t end);

inline SimpleTimer::SimpleTimer() : m_mark(QueryPlatformCounter()) {}
}
namespace Platform {
inline void SimpleTimer::Reset() { Mark(); }
}
namespace Platform {
inline double SimpleTimer::Mark() {
    const timestamp_t previous = m_mark;
    m_mark = QueryPlatformCounter();
    return CounterDeltaToSeconds(previous, m_mark);
}
}
namespace Platform {
inline double SimpleTimer::Peek() const {
    return CounterDeltaToSeconds(m_mark, QueryPlatformCounter());
}
}

namespace Platform {

// Civ6 0x3c449e3 reads a 64-bit FILETIME and optionally converts it
// to signed milliseconds since the Unix epoch.
int64 GetTime(bool unixMilliseconds, bool utc);

} // namespace Platform
