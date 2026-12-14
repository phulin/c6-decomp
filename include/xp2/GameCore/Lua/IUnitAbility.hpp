#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitAbility : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnitAbility, GameCore::Unit::Instance">> {
public:
    // XP2 declaration 0x2ce3a00
    static const char * GetTypeName();
    // XP2 declaration 0x2ce3a10
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ce3b50
    // DWARF: static int32 lCanHaveAbility(lua_State * L);
    static int32_t lCanHaveAbility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3bb0
    // DWARF: static int32 lGetAbilities(lua_State * L);
    static int32_t lGetAbilities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3ce0
    // DWARF: static int32 lAddAbilityCount(lua_State * L);
    static int32_t lAddAbilityCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3d30
    // DWARF: static int32 lRemoveAbilityCount(lua_State * L);
    static int32_t lRemoveAbilityCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3d80
    // DWARF: static int32 lChangeAbilityCount(lua_State * L);
    static int32_t lChangeAbilityCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3df0
    // DWARF: static int32 lHasAbility(lua_State * L);
    static int32_t lHasAbility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce3e50
    // DWARF: static int32 lGetAbilityCount(lua_State * L);
    static int32_t lGetAbilityCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce3eb0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
