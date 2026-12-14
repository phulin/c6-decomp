#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Map::Route::Portal { class AreaInstance; }

namespace GameCore::Lua {

class IMapAreaPortal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance> {
public:
    // XP2 declaration 0x2cca7d0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cca8d0
    // DWARF: static int32 lGetEntrancePlotIndex(lua_State * L);
    static int32_t lGetEntrancePlotIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cca910
    // DWARF: static int32 lHasEntranceAt(lua_State * L);
    static int32_t lHasEntranceAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cca980
    // DWARF: static int32 lGetExitCount(lua_State * L);
    static int32_t lGetExitCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cca9c0
    // DWARF: static int32 lGetExitPlotIndex(lua_State * L);
    static int32_t lGetExitPlotIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccaa20
    // DWARF: static int32 lHasExitAt(lua_State * L);
    static int32_t lHasExitAt(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ccaa90
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ccaba0
    static const char * GetTypeName();
};

} // namespace GameCore::Lua
