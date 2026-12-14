#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapRouteBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder> {
public:
    // XP2 declaration 0x2ccc500
    static GameCore::Map::Route::Builder * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccc560
    static int32_t lSetRouteType(lua_State * L);
    // XP2 declaration 0x2ccc5c0
    static int32_t lSetRoutePillaged(lua_State * L);
    // XP2 declaration 0x2ccc620
    static int32_t lCanHaveRoute(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9260
    static const char* GetInstanceName() { return "RouteBuilder"; }
};

} // namespace GameCore::Lua
