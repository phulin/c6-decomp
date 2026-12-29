#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
namespace GameCore::Cache::Lua {
inline void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "CacheGameFalloutManager"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride);
}
}
