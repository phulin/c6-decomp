#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3a10
void IUnitAbility::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CanHaveAbility", lCanHaveAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetAbilities", lGetAbilities);
    GameCore::Lua::detail::setMethod(L, t, "AddAbilityCount", lAddAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "RemoveAbilityCount", lRemoveAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "ChangeAbilityCount", lChangeAbilityCount);
    GameCore::Lua::detail::setMethod(L, t, "HasAbility", lHasAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetAbilityCount", lGetAbilityCount);
}

// Linux XP2 RVA 0x2ce3b50
int32_t IUnitAbility::lCanHaveAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 2) return 0;
    const int key = Utility::GetNumberOrHash(L, 2);
    const int index = unitGrants(L).AbilityIndex(key);
    lua_pushboolean(L, unitGrants(L).CanHaveAbility(*unit, index));
    return 1;
}

// Linux XP2 RVA 0x2ce3bb0
int32_t IUnitAbility::lGetAbilities(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    auto& grants = unitGrants(L);
    const auto abilities = unit->veteran.GetAbilities();
    lua_createtable(L, int(abilities.size()), 0);
    int i = 0;
    for (int ability : abilities) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, ability);
        lua_setfield(L, -2, "Ability");
        lua_pushinteger(L, unit->GetAbilityCount(grants, ability));
        lua_setfield(L, -2, "Count");
        lua_rawseti(L, -2, ++i);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3ce0
int32_t IUnitAbility::lAddAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 2) return 0;
    const int key = Utility::GetNumberOrHash(L, 2);
    const int index = unitGrants(L).AbilityIndex(key);
    unitServices(L, *unit).AddAbilityCount(*unit, index);
    return 0;
}

// Linux XP2 RVA 0x2ce3d30
int32_t IUnitAbility::lRemoveAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 2) return 0;
    const int key = Utility::GetNumberOrHash(L, 2);
    const int index = unitGrants(L).AbilityIndex(key);
    unitServices(L, *unit).RemoveAbilityCount(*unit, index);
    return 0;
}

// Linux XP2 RVA 0x2ce3d80
int32_t IUnitAbility::lChangeAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 3) {
        lua_pushboolean(L, false);
        return 1;
    }
    const int key = Utility::GetNumberOrHash(L, 2);
    const int index = unitGrants(L).AbilityIndex(key);
    const int delta = int(lua_tointeger(L, 3));
    lua_pushboolean(L, unitServices(L, *unit).ChangeAbilityCount(*unit, index, delta));
    return 1;
}

// Linux XP2 RVA 0x2ce3df0
int32_t IUnitAbility::lHasAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 2) {
        lua_pushboolean(L, false);
        return 1;
    }
    const int key = Utility::GetNumberOrHash(L, 2);
    const int index = unitGrants(L).AbilityIndex(key);
    lua_pushboolean(L, unit->veteran.HasAbility(index));
    return 1;
}

// Linux XP2 RVA 0x2ce3e50
int32_t IUnitAbility::lGetAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!unit || lua_gettop(L) < 2) {
        lua_pushinteger(L, 0);
        return 1;
    }
    const int key = Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, unit->GetAbilityCount(unitGrants(L), key));
    return 1;
}

// Linux XP2 RVA 0x2ce3a00
const char* IUnitAbility::GetTypeName() { return "UnitAbility"; }

// Linux XP2 RVA 0x2ce3eb0
void IUnitAbility::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
