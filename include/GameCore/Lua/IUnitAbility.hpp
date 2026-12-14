#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitAbility : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance> {
public:
    // Linux XP2 RVA 0x2ce3a00
    static const char* GetTypeName() { return "UnitAbility"; }
    // XP2 declaration 0x2ce3a10
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce3b50
    static int32_t lCanHaveAbility(lua_State * L);
    // XP2 declaration 0x2ce3bb0
    static int32_t lGetAbilities(lua_State * L);
    // XP2 declaration 0x2ce3ce0
    static int32_t lAddAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3d30
    static int32_t lRemoveAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3d80
    static int32_t lChangeAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3df0
    static int32_t lHasAbility(lua_State * L);
    // XP2 declaration 0x2ce3e50
    static int32_t lGetAbilityCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce3eb0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
