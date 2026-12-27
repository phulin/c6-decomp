#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using PlayerScore = std::tuple<GameCore::Player::Instance *, int>;

} // namespace GameEffects::Requirements
