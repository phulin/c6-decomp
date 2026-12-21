#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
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

} // namespace GameCore::Cache::Lua
