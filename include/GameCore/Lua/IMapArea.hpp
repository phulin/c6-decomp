#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapArea : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance> {
public:
    // XP2 declaration 0x2cc4d60
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cc4fe0
    static int32_t lIsNone(lua_State * L);
    // XP2 declaration 0x2cc5010
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2cc5040
    static int32_t lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2cc5070
    static int32_t lGetRiverEdgeCount(lua_State * L);
    // XP2 declaration 0x2cc50a0
    static int32_t lIsWater(lua_State * L);
    // XP2 declaration 0x2cc50d0
    static int32_t lIsMountains(lua_State * L);
    // XP2 declaration 0x2cc5100
    static int32_t lIsCanyons(lua_State * L);
    // XP2 declaration 0x2cc5130
    static int32_t lHasNoFlatCoast(lua_State * L);
    // XP2 declaration 0x2cc5160
    static int32_t lGetResourceCount(lua_State * L);
    // XP2 declaration 0x2cc51b0
    static int32_t lGetTotalResources(lua_State * L);
    // XP2 declaration 0x2cc51e0
    static int32_t lGetImprovementCount(lua_State * L);
    // XP2 declaration 0x2cc5230
    static int32_t lGetTotalImprovements(lua_State * L);
    // XP2 declaration 0x2cc5260
    static int32_t lGetTotalNaturalWonders(lua_State * L);
    // XP2 declaration 0x2cc5290
    static int32_t lGetBoundaries(lua_State * L);
public:
    // Linux XP2 RVA 0x2cc5360
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2cc5530
    static const char* GetTypeName() { return "Area"; }
};

} // namespace GameCore::Lua
