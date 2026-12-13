#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapRouteBuilder
namespace GameCore::Lua {
class IMapRouteBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder> {
public:
    // XP2 declaration 0x2ce9260
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccc500
    static GameCore::Map::Route::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccc510
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccc560
    static int32 lSetRouteType(lua_State * L);
    // No separate body
    static int32 lSetRouteEra(lua_State *);
    // XP2 declaration 0x2ccc5c0
    static int32 lSetRoutePillaged(lua_State * L);
    // No separate body
    static int32 lSetRouteBridged(lua_State *);
    // XP2 declaration 0x2ccc620
    static int32 lCanHaveRoute(lua_State * L);
};
}
#endif // XP2 scaffold
