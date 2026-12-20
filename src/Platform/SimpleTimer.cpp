#include "Platform/SimpleTimer.hpp"

namespace Platform {

// Linux XP2 RVA 0x1fc9530
SimpleTimer::SimpleTimer() : start_(std::chrono::steady_clock::now()) {}

// Linux XP2 RVA 0x1fc9540
void SimpleTimer::Reset() { Mark(); }

// Linux XP2 RVA 0x1fc9550
double SimpleTimer::Mark() {
    const auto previous = start_;
    start_ = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(start_ - previous).count();
}

// Linux XP2 RVA 0x2b5caf0
double SimpleTimer::Peek() const {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count();
}

} // namespace Platform
