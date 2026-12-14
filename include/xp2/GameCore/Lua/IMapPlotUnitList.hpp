#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector">> {
public:
    // XP2 declaration 0x2cc4d50
    static const char * GetTypeName();
    // XP2 declaration 0x2cca200
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cca290
    // DWARF: static int32 lUnits(lua_State * L);
    static int32_t lUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cca2e0
    // DWARF: static int32 lUnitsAux(lua_State * L);
    static int32_t lUnitsAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cca450
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cca480
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
