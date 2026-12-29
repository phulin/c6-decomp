#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "au/GameCore/Lua/IUnitAbility.cpp.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2ce3b50
int32 IUnitAbility::lCanHaveAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (!unit || lua_gettop(L) < 2) return 0;
    lua_pushboolean(L, unit->CanHaveAbility(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ce3ce0
int32 IUnitAbility::lAddAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2)
        unit->AddAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce3d30
int32 IUnitAbility::lRemoveAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2)
        unit->RemoveAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce3d80
int32 IUnitAbility::lChangeAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 3) {
        lua_pushboolean(L, unit->ChangeAbilityCount(
            UnitAbilityTypes(Utility::GetNumberOrHash(L, 2)), lua_tointeger(L, 3)));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3df0
int32 IUnitAbility::lHasAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2) {
        lua_pushboolean(L, unit->HasAbility(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3e50
int32 IUnitAbility::lGetAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2) {
        lua_pushinteger(L, unit->GetAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3bb0
int32 IUnitAbility::lGetAbilities(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    auto abilities = unit->GetAbilities();
    lua_createtable(L, int(abilities.size()), 0);
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, int(abilities[i]));
        lua_setfield(L, -2, "Ability");
        lua_pushinteger(L, unit->GetAbilityCount(abilities[i]));
        lua_setfield(L, -2, "Count");
        lua_rawseti(L, -2, int(i + 1));
    }
    return 1;
}

} // namespace GameCore::Lua
