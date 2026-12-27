#pragma once
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IGame::lGetHeroesManager(lua_State* L) {
    if (!GetInstance(L, 1)) return 0;
    IGameHeroesManager::Push(L, &Game::HeroesManager::Edit());
    return 1;
}
}
namespace GameCore::Lua {
inline const char * IGame::GetInstanceName() { return "Game"; }
}
