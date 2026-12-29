#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
