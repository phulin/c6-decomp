#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cca290
    static int32_t lUnits(lua_State * L);
    // XP2 declaration 0x2cca2e0
    static int32_t lUnitsAux(lua_State * L);
    // XP2 declaration 0x2cca450
    static int32_t lGetCount(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
};

} // namespace GameCore::Lua
