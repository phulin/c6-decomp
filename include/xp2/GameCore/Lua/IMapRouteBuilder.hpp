#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapRouteBuilder : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder">> {
public:
    // XP2 declaration 0x2ccc500
    // DWARF: static GameCore::Map::Route::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Route::Builder * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccc510
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ccc560
    // DWARF: static int32 lSetRouteType(lua_State * L);
    static int32_t lSetRouteType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccc5c0
    // DWARF: static int32 lSetRoutePillaged(lua_State * L);
    static int32_t lSetRoutePillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccc620
    // DWARF: static int32 lCanHaveRoute(lua_State * L);
    static int32_t lCanHaveRoute(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9260
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
