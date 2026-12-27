#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct OffMapSpy; }

namespace GameCore::Player {

using OffMapSpyList = eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>;

} // namespace GameCore::Player
