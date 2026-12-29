#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

using IDList = eastl::fixed_vector<GameCore::PlayerTypes, 65, true, eastl::allocator>;

} // namespace GameCore::Player

namespace GameCore::Player {

using IndexList = eastl::fixed_vector<int, 65, true, eastl::allocator>;

} // namespace GameCore::Player
