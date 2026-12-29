#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IFalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua::XP2 {
inline int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}
}
