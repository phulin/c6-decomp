#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3a00
const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }

// Linux XP2 RVA 0x2ce3eb0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce3a10
void IUnitAbility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanHaveAbility, 0, "lCanHaveAbility", 0);
    lua_setfield(L, t, "CanHaveAbility");
    hks_pushnamedcclosure(L, lGetAbilities, 0, "lGetAbilities", 0);
    lua_setfield(L, t, "GetAbilities");
    hks_pushnamedcclosure(L, lAddAbilityCount, 0, "lAddAbilityCount", 0);
    lua_setfield(L, t, "AddAbilityCount");
    hks_pushnamedcclosure(L, lRemoveAbilityCount, 0, "lRemoveAbilityCount", 0);
    lua_setfield(L, t, "RemoveAbilityCount");
    hks_pushnamedcclosure(L, lChangeAbilityCount, 0, "lChangeAbilityCount", 0);
    lua_setfield(L, t, "ChangeAbilityCount");
    hks_pushnamedcclosure(L, lHasAbility, 0, "lHasAbility", 0);
    lua_setfield(L, t, "HasAbility");
    hks_pushnamedcclosure(L, lGetAbilityCount, 0, "lGetAbilityCount", 0);
    lua_setfield(L, t, "GetAbilityCount");
}

} // namespace GameCore::Lua
