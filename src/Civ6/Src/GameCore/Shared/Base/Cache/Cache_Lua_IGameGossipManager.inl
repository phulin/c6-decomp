#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }
}
namespace GameCore::Cache::Lua {
inline void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
