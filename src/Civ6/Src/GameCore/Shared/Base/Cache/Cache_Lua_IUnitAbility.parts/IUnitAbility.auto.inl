#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitAbility.h"
namespace GameCore::Cache::Lua {
inline const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
