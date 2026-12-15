#pragma once

#include <cstdint>
#include <functional>

namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation {

struct AutoplayEffects {
    GameCore::Configuration::Game::Instance* config = nullptr;
    std::function<void(std::int32_t)> control_changed{}, local_changed{}, swap_visibility{};
    std::function<void()> restore_visibility{};
    std::function<void(bool)> script{};
    bool visibility_messages_disabled = false;
};

} // namespace Simulation
