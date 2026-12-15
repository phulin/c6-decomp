#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IBarbarianTribes : public GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager> {
public:
    static void PushMethods(lua_State * L, int t);
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lCreateTribeOfType(lua_State * L);
    // XP2 declaration 0x2ca08d0
    static int32_t lCreateSpecificTribe(lua_State * L);
    static int32_t lCreateTribeUnits(lua_State * L);
    static int32_t lStartOperationWithCityTarget(lua_State * L);
public:
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
