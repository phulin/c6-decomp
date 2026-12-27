#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using PlayerScoreVec = std::vector<std::tuple<GameCore::Player::Instance *, int>, std::allocator<std::tuple<GameCore::Player::Instance *, int> > >;

} // namespace GameEffects::Requirements
