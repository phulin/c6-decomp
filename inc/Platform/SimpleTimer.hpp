#pragma once

#include "Libraries.hpp"

#include "Platform/timestamp_t.hpp"
#include "uint64.hpp"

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
