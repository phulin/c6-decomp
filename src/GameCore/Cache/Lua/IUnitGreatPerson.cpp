#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6c0
const char * IUnitGreatPerson::GetTypeName() { return "CacheUnitGreatPerson"; }

// Linux XP2 RVA 0x27b0ab0
void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27b0a40
void IUnitGreatPerson::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitGreatPerson.cpp",
            27, 51, 0) IUnitGreatPerson());
    }
}

// Linux XP2 RVA 0x27b0ac0
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsGreatPerson, 0, "lIsGreatPerson", 0);
    lua_setfield(L, t, "IsGreatPerson");
    hks_pushnamedcclosure(L, lGetIndividual, 0, "lGetIndividual", 0);
    lua_setfield(L, t, "GetIndividual");
    hks_pushnamedcclosure(L, lGetClass, 0, "lGetClass", 0);
    lua_setfield(L, t, "GetClass");
    hks_pushnamedcclosure(L, lGetActionCharges, 0, "lGetActionCharges", 0);
    lua_setfield(L, t, "GetActionCharges");
    hks_pushnamedcclosure(L, lHasPassiveEffect, 0, "lHasPassiveEffect", 0);
    lua_setfield(L, t, "HasPassiveEffect");
    hks_pushnamedcclosure(L, lGetPassiveNameText, 0, "lGetPassiveNameText", 0);
    lua_setfield(L, t, "GetPassiveNameText");
    hks_pushnamedcclosure(L, lGetPassiveEffectText, 0, "lGetPassiveEffectText", 0);
    lua_setfield(L, t, "GetPassiveEffectText");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
}

// Linux XP2 RVA 0x27b0c90
int32 IUnitGreatPerson::lGetPassiveNameText(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetPassiveNameText().c_str());
    return 1;
}

// Linux XP2 RVA 0x27b0cf0
int32 IUnitGreatPerson::lGetPassiveEffectText(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetPassiveEffectText().c_str());
    return 1;
}

// Linux XP2 RVA 0x27b0d50
int32 IUnitGreatPerson::lGetActivationHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const int range = luaL_optinteger(L, 2, -1);
    Unit::PlotList plots;
    unit->GetActivationPlots(plots, range);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0e40
int32 IUnitGreatPerson::lGetAreaHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    Unit::PlotList plots;
    unit->GetAreaHighlightPlots(plots);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0f30
int32 IUnitGreatPerson::lGetUnit(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27b0f80
int32 IUnitGreatPerson::lIsGreatPerson(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::IsGreatPerson);
}

// Linux XP2 RVA 0x27b0f90
int32 IUnitGreatPerson::lGetIndividual(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetIndividual);
}

// Linux XP2 RVA 0x27b0fa0
int32 IUnitGreatPerson::lGetClass(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetClass);
}

// Linux XP2 RVA 0x27b0fb0
int32 IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetActionCharges);
}

// Linux XP2 RVA 0x27b0fc0
int32 IUnitGreatPerson::lHasPassiveEffect(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::HasPassiveEffect);
}

} // namespace GameCore::Cache::Lua
