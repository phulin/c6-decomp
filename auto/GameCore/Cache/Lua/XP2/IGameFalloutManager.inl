#pragma once
#include "GameCore/Cache/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Fallout::Manager::GetReactorCount);
}
}
