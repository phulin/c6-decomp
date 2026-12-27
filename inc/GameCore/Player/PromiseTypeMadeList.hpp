#pragma once

#include "Libraries.hpp"
#include "EastlVectorMap.hpp"

namespace GameCore::Player { struct PromiseData; }

#include "GameCore/PromiseTypes.hpp"

namespace GameCore::Player {

using PromiseTypeMadeList = eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player
