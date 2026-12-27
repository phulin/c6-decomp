#pragma once

#include "Libraries.hpp"
#include "EastlVectorMap.hpp"

namespace GameCore::Player { struct IncursionData; }

#include "GameCore/PromiseTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using IncursionMadeList = eastl::vector_map<GameCore::PromiseTypes, ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player
