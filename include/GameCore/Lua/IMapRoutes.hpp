#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapRoutes : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager> {
public:
    // XP2 declaration 0x2ccc6d0
    static GameCore::Map::Route::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccc6e0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccc710
    static int32_t lGetPortalCount(lua_State * L);
    // XP2 declaration 0x2ccc740
    static int32_t lGetIndexedPortal(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9ed0
    static const char* GetInstanceName() { return "MapRoutes"; }
};

} // namespace GameCore::Lua
