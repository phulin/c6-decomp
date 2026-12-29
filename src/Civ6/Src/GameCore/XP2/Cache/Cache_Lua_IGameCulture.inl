#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameCulture::GetTypeName() { return "CacheGameCulture"; }
}
namespace GameCore::Cache::Lua {
inline void IGameCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
