#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"

#include <string_view>

namespace Simulation::Test {

// Keep unrelated slots present in tests that exercise one XP2 manager at a time.
struct GameComponent final : GameCore::Game::Component::IInstance {
    void Initialize(GameCore::Game::IInstance* game) override { parent = game; }
};

inline GameCore::Game::CreateComponentFunc GameFactory(std::string_view) {
    return [] { return new GameComponent; };
}

} // namespace Simulation::Test
