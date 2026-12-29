#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiGrandStrategic.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IAiGrandStrategic::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IAiGrandStrategic::GetTypeName() { return "CacheAiGrandStrategic"; }
}
