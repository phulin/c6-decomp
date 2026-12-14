#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Map::Route::Portal { class AreaInstance; }

namespace GameCore::Lua {

class IMapAreaPortal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance> {
public:
    // XP2 declaration 0x2cca7d0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cca8d0
    static int32_t lGetEntrancePlotIndex(lua_State * L);
    // XP2 declaration 0x2cca910
    static int32_t lHasEntranceAt(lua_State * L);
    // XP2 declaration 0x2cca980
    static int32_t lGetExitCount(lua_State * L);
    // XP2 declaration 0x2cca9c0
    static int32_t lGetExitPlotIndex(lua_State * L);
    // XP2 declaration 0x2ccaa20
    static int32_t lHasExitAt(lua_State * L);
public:
    // Linux XP2 RVA 0x2ccaa90
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2ccaba0
    static const char* GetTypeName() { return "MapPortal"; }
};

} // namespace GameCore::Lua
