#pragma once

#include <functional>

namespace GameCore::AI { class PlayerComponent; }

namespace GameCore::Player {

using CreateAIComponentFunc = std::function<GameCore::AI::PlayerComponent *()>;

} // namespace GameCore::Player
