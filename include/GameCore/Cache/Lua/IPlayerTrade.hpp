#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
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
