#pragma once

#include "Libraries.hpp"

namespace GameCore::Player::Component { class IInstance; }

namespace GameCore::Player::Component {

using ComponentPtr = std::unique_ptr<GameCore::Player::Component::IInstance, std::default_delete<GameCore::Player::Component::IInstance> >;

} // namespace GameCore::Player::Component
