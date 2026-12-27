#pragma once

#include "Libraries.hpp"
#include "EastlVectorMap.hpp"

namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }

#include "GameCore/PromiseTypes.hpp"

namespace GameCore::Player {

using OldPromiseTypeMadeList = eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player
