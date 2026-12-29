#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class PlayerComponent; }

namespace GameCore::Player {

using CreateAIComponentFunc = std::function<GameCore::AI::PlayerComponent *()>;

} // namespace GameCore::Player
