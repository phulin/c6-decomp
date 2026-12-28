#pragma once
#include "GameCore/Lua/ICityBuildQueue.hpp"
namespace GameCore::Lua {
inline const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
