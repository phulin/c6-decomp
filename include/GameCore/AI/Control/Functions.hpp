#pragma once

#include "XP2/Types.hpp"

#include <chrono>

namespace GameCore::AI::Control {

void SetStartTurnTime();
[[nodiscard]] std::chrono::steady_clock::time_point GetStartTurnTime() noexcept;
} // namespace GameCore::AI::Control
