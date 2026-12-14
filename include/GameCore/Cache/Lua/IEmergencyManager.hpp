#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class IEmergencyManager : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager> {
public:
    // XP2 declaration 0x27824d0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2782560
    static int32_t lGetEmergencyInfoTable(lua_State * L);
    // XP2 declaration 0x2784090
    static int32_t lGetNextBlockingEmergency(lua_State * L);
    // XP2 declaration 0x27841a0
    static int32_t lGetSingleEmergency(lua_State * L);
public:
    // Linux XP2 RVA 0x2785d50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x27861e0
    static const char* GetTypeName() { return "CacheEmergencyManager"; }
};

} // namespace GameCore::Cache::Lua
