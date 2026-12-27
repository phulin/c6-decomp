#pragma once

#include "Libraries.hpp"

namespace GameCore::Game {

class InitialItemsOverrides {
public:
    eastl::vector<bool, eastl::allocator> GrantInitialFreeTechsPerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialGoldPerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialCulturePerPlayer;
    eastl::vector<bool, eastl::allocator> ClearResearchQueuePerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialUnitsPerPlayer;
    InitialItemsOverrides();
};

} // namespace GameCore::Game
