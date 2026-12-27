#pragma once

#include "Libraries.hpp"

namespace GameCore::Player::Operations { class BaseHandler; }

namespace GameCore::Player::Operations {

using CreateHandlerFunc = std::function<GameCore::Player::Operations::BaseHandler *()>;

} // namespace GameCore::Player::Operations
