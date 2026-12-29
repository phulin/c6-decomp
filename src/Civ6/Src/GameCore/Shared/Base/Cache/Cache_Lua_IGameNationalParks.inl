#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameNationalParks::GetTypeName() { return "CacheGameNationalParks"; }
}
namespace GameCore::Cache::Lua {
inline void IGameNationalParks::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
