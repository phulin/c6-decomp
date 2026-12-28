#pragma once
#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IEmergencyManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IEmergencyManager::GetTypeName() { return "CacheEmergencyManager"; }
}
