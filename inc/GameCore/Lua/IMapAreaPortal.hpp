#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Route::Portal { class AreaInstance; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IMapAreaPortal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance> {
public:
    // XP2 declaration 0x2cca7d0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ccaa90
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ccaba0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cca8d0
    static int32 lGetEntrancePlotIndex(lua_State * L);
    // XP2 declaration 0x2cca910
    static int32 lHasEntranceAt(lua_State * L);
    // XP2 declaration 0x2cca980
    static int32 lGetExitCount(lua_State * L);
    // XP2 declaration 0x2cca9c0
    static int32 lGetExitPlotIndex(lua_State * L);
    // XP2 declaration 0x2ccaa20
    static int32 lHasExitAt(lua_State * L);
};

} // namespace GameCore::Lua
