#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitExperience.h"
namespace GameCore::Cache::Lua {
inline const char * IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
