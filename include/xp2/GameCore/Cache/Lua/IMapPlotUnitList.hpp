#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector">> {
public:
    // XP2 declaration 0x27997c0
    static const char * GetTypeName();
    // XP2 declaration 0x2799f50
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799fc0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799fd0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x279a040
    // DWARF: static int32 lUnits(lua_State * L);
    static int32_t lUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279a090
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279a0c0
    // DWARF: static int32 lUnitsAux(lua_State * L);
    static int32_t lUnitsAux(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279a230
    IMapPlotUnitList();
};

} // namespace xp2::GameCore::Cache::Lua
