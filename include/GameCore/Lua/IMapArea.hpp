#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapArea : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cc4fe0
    static int32_t lIsNone(lua_State * L);
    static int32_t lGetID(lua_State * L);
    static int32_t lGetPlotCount(lua_State * L);
    static int32_t lGetRiverEdgeCount(lua_State * L);
    static int32_t lIsWater(lua_State * L);
    static int32_t lIsMountains(lua_State * L);
    static int32_t lIsCanyons(lua_State * L);
    static int32_t lHasNoFlatCoast(lua_State * L);
    static int32_t lGetResourceCount(lua_State * L);
    static int32_t lGetTotalResources(lua_State * L);
    static int32_t lGetImprovementCount(lua_State * L);
    static int32_t lGetTotalImprovements(lua_State * L);
    static int32_t lGetTotalNaturalWonders(lua_State * L);
    static int32_t lGetBoundaries(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
