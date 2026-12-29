#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IWorldCongress.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IWorldCongress::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IWorldCongress::GetTypeName() { return "CacheCongressManager"; }
}
