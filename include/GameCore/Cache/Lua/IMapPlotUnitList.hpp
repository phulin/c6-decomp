#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    // Linux XP2 RVA 0x27997c0
    static const char* GetTypeName() { return "CachePlotUnitList"; }
    // XP2 declaration 0x2799f50
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2799fc0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2799fd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x279a040
    static int32_t lUnits(lua_State * L);
    // XP2 declaration 0x279a090
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x279a0c0
    static int32_t lUnitsAux(lua_State * L);
public:
    // XP2 declaration 0x279a230
    IMapPlotUnitList();
};

} // namespace GameCore::Cache::Lua
