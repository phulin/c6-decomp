#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameTechs::GetTypeName() { return "CacheGameTechs"; }
}
namespace GameCore::Cache::Lua {
inline void IGameTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
