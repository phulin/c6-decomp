#pragma once

#include "Libraries.hpp"
#include "EastlVectorMap.hpp"

#include "GameCore/GossipTypes.hpp"

namespace GameCore::Player {

using GossipTypeCountList = eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>;

} // namespace GameCore::Player
