#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Component { class IInstance; }

namespace GameCore::Game {

using CreateComponentFunc = std::function<GameCore::Game::Component::IInstance *()>;

} // namespace GameCore::Game
