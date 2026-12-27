#pragma once

#include "Libraries.hpp"
#include "EastlVectorMap.hpp"

namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PromiseTypes.hpp"

namespace GameCore::Player {

using OldPromisesMade = eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>;

} // namespace GameCore::Player
