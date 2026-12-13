#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::GetGameInitialItemsOverridesArgs
namespace GameCore::Map {
struct GetGameInitialItemsOverridesArgs {
public:
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;  // offset 0x0
    GameCore::Game::InitialItemsOverrides * pkOverrides;  // offset 0x8
    bool bSuccess;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::GetMapInitDataArgs
namespace GameCore::Map {
struct GetMapInitDataArgs {
public:
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;  // offset 0x0
    GameCore::Map::InitializationParameters * pkMapInitData;  // offset 0x8
    GameCore::MapSizeTypes eMapSize;  // offset 0x10
    bool bSuccess;  // offset 0x14
};
}
#endif // XP2 scaffold
