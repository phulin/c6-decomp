#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }
}
