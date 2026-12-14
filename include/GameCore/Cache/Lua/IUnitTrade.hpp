#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> {
public:
    // Linux XP2 RVA 0x27af6d0
    static const char* GetTypeName() { return "CacheUnitTrade"; }
    // XP2 declaration 0x27b4900
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27b4970
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27b4980
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b49f0
    static int32_t lGetLastOriginTradeCityComponentID(lua_State * L);
    // XP2 declaration 0x27b4a30
    static int32_t lGetLastDestinationTradeCityComponentID(lua_State * L);
public:
    // XP2 declaration 0x27b4a70
    IUnitTrade();
};

} // namespace GameCore::Cache::Lua
