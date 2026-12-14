#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IBarbarianTribes : public GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager> {
public:
    // XP2 declaration 0x2ca07f0
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2ca08b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ca08c0
    static int32_t lCreateTribeOfType(lua_State * L);
    // XP2 declaration 0x2ca08d0
    static int32_t lCreateSpecificTribe(lua_State * L);
    // XP2 declaration 0x2ca08e0
    static int32_t lCreateTribeUnits(lua_State * L);
    // XP2 declaration 0x2ca08f0
    static int32_t lStartOperationWithCityTarget(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca0a90
    static const char* GetTypeName() { return "IBarbarianTribes"; }
};

} // namespace GameCore::Lua
