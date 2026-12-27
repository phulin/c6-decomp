#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Route { class Manager; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IMapRoutes : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager> {
public:
    // XP2 declaration 0x2ce9ed0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccc6d0
    static GameCore::Map::Route::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccc6e0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccc710
    static int32 lGetPortalCount(lua_State * L);
    // XP2 declaration 0x2ccc740
    static int32 lGetIndexedPortal(lua_State * L);
};

} // namespace GameCore::Lua
