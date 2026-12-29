#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.h"
namespace GameCore::Cache::Lua {
inline const char * ICityBuildQueue::GetTypeName() { return "CacheCityBuildQueue"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
