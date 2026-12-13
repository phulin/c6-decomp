#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::InitialItemsOverrides
namespace GameCore::Game {
class InitialItemsOverrides {
public:
    // No separate body
    InitialItemsOverrides();
    eastl::vector<bool, eastl::allocator> GrantInitialFreeTechsPerPlayer;  // offset 0x0
    eastl::vector<bool, eastl::allocator> GrantInitialGoldPerPlayer;  // offset 0x20
    eastl::vector<bool, eastl::allocator> GrantInitialCulturePerPlayer;  // offset 0x40
    eastl::vector<bool, eastl::allocator> ClearResearchQueuePerPlayer;  // offset 0x60
    eastl::vector<bool, eastl::allocator> GrantInitialUnitsPerPlayer;  // offset 0x80
};
}
#endif // XP2 scaffold
