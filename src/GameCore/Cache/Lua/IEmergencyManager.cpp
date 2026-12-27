#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IEmergencyManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2785d50
void IEmergencyManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27861e0
const char * IEmergencyManager::GetTypeName() { return "CacheEmergencyManager"; }

// Linux XP2 RVA 0x27824d0
void IEmergencyManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEmergencyInfoTable, 0, "lGetEmergencyInfoTable", 0);
    lua_setfield(L, t, "GetEmergencyInfoTable");
    hks_pushnamedcclosure(L, lGetNextBlockingEmergency, 0, "lGetNextBlockingEmergency", 0);
    lua_setfield(L, t, "GetNextBlockingEmergency");
    hks_pushnamedcclosure(L, lGetSingleEmergency, 0, "lGetSingleEmergency", 0);
    lua_setfield(L, t, "GetSingleEmergency");
}

} // namespace GameCore::Cache::Lua
