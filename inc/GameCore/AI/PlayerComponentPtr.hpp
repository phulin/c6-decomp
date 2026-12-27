#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class PlayerComponent; }

namespace GameCore::AI {

using PlayerComponentPtr = std::unique_ptr<GameCore::AI::PlayerComponent, std::default_delete<GameCore::AI::PlayerComponent> >;

} // namespace GameCore::AI
