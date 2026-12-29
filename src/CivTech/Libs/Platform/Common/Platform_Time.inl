#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Reconstruction/inc/Platform/Counter.hpp"
namespace Platform {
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
