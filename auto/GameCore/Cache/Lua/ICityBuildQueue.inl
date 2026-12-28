#pragma once
#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityBuildQueue::GetTypeName() { return "CacheCityBuildQueue"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
