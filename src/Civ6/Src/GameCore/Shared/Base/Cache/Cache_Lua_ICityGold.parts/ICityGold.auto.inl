#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGold.h"
namespace GameCore::Cache::Lua {
inline const char * ICityGold::GetTypeName() { return "CacheCityGold"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
