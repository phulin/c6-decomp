#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Component { class IInstance; }

namespace GameCore::Player {

using CreateComponentFunc = std::function<GameCore::Player::Component::IInstance *()>;

} // namespace GameCore::Player
