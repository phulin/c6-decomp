#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct DiplomaticYieldModifier; }

namespace GameCore::Player {

using DiplomaticYieldModifierList = eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>;

} // namespace GameCore::Player
