#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IBarbarianTribes : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">> {
public:
    // XP2 declaration 0x2ca07f0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ca08b0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca08c0
    // DWARF: static int32 lCreateTribeOfType(lua_State * L);
    static int32_t lCreateTribeOfType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca08d0
    // DWARF: static int32 lCreateSpecificTribe(lua_State * L);
    static int32_t lCreateSpecificTribe(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca08e0
    // DWARF: static int32 lCreateTribeUnits(lua_State * L);
    static int32_t lCreateTribeUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca08f0
    // DWARF: static int32 lStartOperationWithCityTarget(lua_State * L);
    static int32_t lStartOperationWithCityTarget(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca0a90
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
