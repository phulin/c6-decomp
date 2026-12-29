#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitTrade.h"
namespace GameCore::Cache::Lua {
inline const char * IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
