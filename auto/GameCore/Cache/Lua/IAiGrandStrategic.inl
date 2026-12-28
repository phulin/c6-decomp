#pragma once
#include "GameCore/Cache/Lua/IAiGrandStrategic.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IAiGrandStrategic::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IAiGrandStrategic::GetTypeName() { return "CacheAiGrandStrategic"; }
}
