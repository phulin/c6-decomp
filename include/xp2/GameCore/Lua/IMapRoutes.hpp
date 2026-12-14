#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapRoutes : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager">> {
public:
    // XP2 declaration 0x2ccc6d0
    // DWARF: static GameCore::Map::Route::Manager * GetInstance(lua_State *, int);
    static GameCore::Map::Route::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccc6e0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ccc710
    // DWARF: static int32 lGetPortalCount(lua_State * L);
    static int32_t lGetPortalCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccc740
    // DWARF: static int32 lGetIndexedPortal(lua_State * L);
    static int32_t lGetIndexedPortal(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9ed0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
