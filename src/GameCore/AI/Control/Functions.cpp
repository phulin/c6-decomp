#include "GameCore/AI/Control/Functions.hpp"

namespace GameCore::AI::Control {

namespace {
std::chrono::steady_clock::time_point g_TurnTimer{};
}

// Linux XP2 RVA 0x1fc94a0
void SetStartTurnTime() {
    g_TurnTimer = std::chrono::steady_clock::now();
}

std::chrono::steady_clock::time_point GetStartTurnTime() noexcept {
    return g_TurnTimer;
}

} // namespace GameCore::AI::Control
