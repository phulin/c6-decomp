#pragma once
#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua::XP2 {
inline int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}
}
