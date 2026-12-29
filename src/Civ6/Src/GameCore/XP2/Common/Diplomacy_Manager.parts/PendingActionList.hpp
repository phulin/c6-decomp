#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy { struct PendingAction; }

namespace GameCore::Diplomacy {

using PendingActionList = eastl::vector<GameCore::Diplomacy::PendingAction, eastl::allocator>;

} // namespace GameCore::Diplomacy
