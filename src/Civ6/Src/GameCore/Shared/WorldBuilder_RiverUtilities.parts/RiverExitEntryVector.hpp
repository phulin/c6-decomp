#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Rivers { struct RiverExitEntry; }

namespace GameCore::WorldBuilder::Rivers {

using RiverExitEntryVector = eastl::vector<GameCore::WorldBuilder::Rivers::RiverExitEntry, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Rivers
