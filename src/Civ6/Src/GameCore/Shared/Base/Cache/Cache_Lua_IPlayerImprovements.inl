#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
