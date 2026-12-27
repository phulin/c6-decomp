#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct MissionHistoryRecord; }

namespace GameCore::Player {

using MissionHistoryList = eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>;

} // namespace GameCore::Player
