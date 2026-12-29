#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiCityBuild.h"
namespace GameCore::Cache::Lua {
inline const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
