#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using ParentMap = eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;

} // namespace GameCore::ObjectPairing
