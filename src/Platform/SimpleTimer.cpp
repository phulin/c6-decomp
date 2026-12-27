#include "Platform/SimpleTimer.hpp"
#include "Platform/Counter.hpp"

namespace Platform {

// Linux XP2 RVA 0x1fc9530
SimpleTimer::SimpleTimer() : m_mark(QueryPlatformCounter()) {}

// Linux XP2 RVA 0x1fc9540
void SimpleTimer::Reset() { Mark(); }

// Linux XP2 RVA 0x1fc9550
double SimpleTimer::Mark() {
    const timestamp_t previous = m_mark;
    m_mark = QueryPlatformCounter();
    return CounterDeltaToSeconds(previous, m_mark);
}

// Linux XP2 RVA 0x2b5caf0
double SimpleTimer::Peek() const {
    return CounterDeltaToSeconds(m_mark, QueryPlatformCounter());
}

} // namespace Platform
