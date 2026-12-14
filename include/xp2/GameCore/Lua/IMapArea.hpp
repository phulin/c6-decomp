#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapArea : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IMapArea, GameCore::Map::Area::Instance">> {
public:
    // XP2 declaration 0x2cc4d60
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cc4fe0
    // DWARF: static int32 lIsNone(lua_State * L);
    static int32_t lIsNone(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5010
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5040
    // DWARF: static int32 lGetPlotCount(lua_State * L);
    static int32_t lGetPlotCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5070
    // DWARF: static int32 lGetRiverEdgeCount(lua_State * L);
    static int32_t lGetRiverEdgeCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc50a0
    // DWARF: static int32 lIsWater(lua_State * L);
    static int32_t lIsWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc50d0
    // DWARF: static int32 lIsMountains(lua_State * L);
    static int32_t lIsMountains(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5100
    // DWARF: static int32 lIsCanyons(lua_State * L);
    static int32_t lIsCanyons(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5130
    // DWARF: static int32 lHasNoFlatCoast(lua_State * L);
    static int32_t lHasNoFlatCoast(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5160
    // DWARF: static int32 lGetResourceCount(lua_State * L);
    static int32_t lGetResourceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc51b0
    // DWARF: static int32 lGetTotalResources(lua_State * L);
    static int32_t lGetTotalResources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc51e0
    // DWARF: static int32 lGetImprovementCount(lua_State * L);
    static int32_t lGetImprovementCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5230
    // DWARF: static int32 lGetTotalImprovements(lua_State * L);
    static int32_t lGetTotalImprovements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5260
    // DWARF: static int32 lGetTotalNaturalWonders(lua_State * L);
    static int32_t lGetTotalNaturalWonders(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5290
    // DWARF: static int32 lGetBoundaries(lua_State * L);
    static int32_t lGetBoundaries(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc5360
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5530
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
