#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using IDArray = eastl::vector<GameCore::Player::ComponentID, eastl::allocator>;

} // namespace GameCore::ObjectPairing
