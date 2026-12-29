#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerCities::GetTypeName() { return "CachePlayerCities"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
