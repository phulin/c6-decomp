#pragma once

#include <chrono>

namespace Platform {

class SimpleTimer {
public:
    SimpleTimer();
    void Reset();
    double Mark();
    double Peek() const;

    std::chrono::steady_clock::time_point start() const noexcept { return start_; }

private:
    std::chrono::steady_clock::time_point start_;
};

} // namespace Platform
