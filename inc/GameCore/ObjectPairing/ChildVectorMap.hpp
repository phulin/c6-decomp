#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using ChildVectorMap = eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;

} // namespace GameCore::ObjectPairing
