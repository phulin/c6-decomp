#include "Platform/SimpleTimer.hpp"
#include "GameCore/AI/Control/Functions.hpp"

namespace GameCore::AI::Control {

namespace {
Platform::SimpleTimer g_TurnTimer;
}

// Linux XP2 RVA 0x1fc94a0
void SetStartTurnTime() {
    g_TurnTimer.Reset();
}

std::chrono::steady_clock::time_point GetStartTurnTime() noexcept {
    return g_TurnTimer.start();
}

} // namespace GameCore::AI::Control
