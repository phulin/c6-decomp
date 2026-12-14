#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
public:
    // Linux XP2 RVA 0x279e960
    static const char* GetTypeName() { return "CachePlayerTrade"; }
    // XP2 declaration 0x27a8f60
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a8fd0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a8fe0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a90d0
    IPlayerTrade();
protected:
    // XP2 declaration 0x27a90f0
    static int32_t lGetNumOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x27a9100
    static int32_t lGetOutgoingRouteCapacity(lua_State * L);
    // XP2 declaration 0x27a9110
    static int32_t lGetLandRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9120
    static int32_t lGetWaterRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9130
    static int32_t lGetInternationalYieldModifier(lua_State * L);
};

} // namespace GameCore::Cache::Lua
