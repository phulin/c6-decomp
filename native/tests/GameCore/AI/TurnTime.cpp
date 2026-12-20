#include "GameCore/AI/Control/Functions.hpp"
#include "Platform/Counter.hpp"
#include "Platform/SimpleTimer.hpp"
#include <cassert>

namespace Platform {

static timestamp_t counter;
timestamp_t QueryPlatformCounter() { return counter; }
double CounterDeltaToSeconds(timestamp_t start, timestamp_t end) {
    return static_cast<double>(end - start) / 1024.0;
}

} // namespace Platform

int main() {
    using namespace GameCore::AI::Control;
    using Platform::counter;
    Platform::SimpleTimer timer;
    counter = 256;
    assert(timer.Peek() == 0.25);
    counter = 512;
    assert(timer.Mark() == 0.5);
    assert(timer.Peek() == 0.0);

    SetStartTurnTime();
    counter += 257;
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 250);
    counter += 257;
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 500);
    counter += 512;
    ResetAccumulatedTurnTime();
    assert(GetAccumulatedTurnTime() == 0);
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 500);
}
