#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

using BoostFunction = std::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>;

} // namespace GameCore::AI
