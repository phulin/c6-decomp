#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x279a040
    static int32_t lUnits(lua_State * L);
    // XP2 declaration 0x279a090
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x279a0c0
    static int32_t lUnitsAux(lua_State * L);
public:
    IMapPlotUnitList();
};

} // namespace GameCore::Cache::Lua
