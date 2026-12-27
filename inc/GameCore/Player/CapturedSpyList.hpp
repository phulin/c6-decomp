#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct CapturedSpy; }

namespace GameCore::Player {

using CapturedSpyList = eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>;

} // namespace GameCore::Player
