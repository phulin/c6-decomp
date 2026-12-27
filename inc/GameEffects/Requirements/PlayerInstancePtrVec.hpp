#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using PlayerInstancePtrVec = eastl::vector<const GameCore::Player::Instance *, eastl::allocator>;

} // namespace GameEffects::Requirements
