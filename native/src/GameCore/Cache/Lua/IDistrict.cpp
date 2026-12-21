#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277abd0
const char * IDistrict::GetTypeName() { return "CacheDistrict"; }

// Linux XP2 RVA 0x2781610
void IDistrict::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27815a0
void IDistrict::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.cpp",
            32, 51, 0) IDistrict());
    }
}

// Linux XP2 RVA 0x2781620
void IDistrict::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lIsComplete, 0, "lIsComplete", 0);
    lua_setfield(L, t, "IsComplete");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetDamage, 0, "lGetDamage", 0);
    lua_setfield(L, t, "GetDamage");
    hks_pushnamedcclosure(L, lGetMaxDamage, 0, "lGetMaxDamage", 0);
    lua_setfield(L, t, "GetMaxDamage");
    hks_pushnamedcclosure(L, lGetBaseDefenseStrength, 0, "lGetBaseDefenseStrength", 0);
    lua_setfield(L, t, "GetBaseDefenseStrength");
    hks_pushnamedcclosure(L, lGetDefenseStrength, 0, "lGetDefenseStrength", 0);
    lua_setfield(L, t, "GetDefenseStrength");
    hks_pushnamedcclosure(L, lGetAttackStrength, 0, "lGetAttackStrength", 0);
    lua_setfield(L, t, "GetAttackStrength");
    hks_pushnamedcclosure(L, lCanAttack, 0, "lCanAttack", 0);
    lua_setfield(L, t, "CanAttack");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetAdjacencyYield, 0, "lGetAdjacencyYield", 0);
    lua_setfield(L, t, "GetAdjacencyYield");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetAirUnitCount, 0, "lGetAirUnitCount", 0);
    lua_setfield(L, t, "GetAirUnitCount");
    hks_pushnamedcclosure(L, lGetAirUnits, 0, "lGetAirUnits", 0);
    lua_setfield(L, t, "GetAirUnits");
    hks_pushnamedcclosure(L, lGetAirSlots, 0, "lGetAirSlots", 0);
    lua_setfield(L, t, "GetAirSlots");
    hks_pushnamedcclosure(L, lGetReligionHealRate, 0, "lGetReligionHealRate", 0);
    lua_setfield(L, t, "GetReligionHealRate");
    hks_pushnamedcclosure(L, lGetExtraRegionalRange, 0, "lGetExtraRegionalRange", 0);
    lua_setfield(L, t, "GetExtraRegionalRange");
    hks_pushnamedcclosure(L, lGetExtraRegionalEntertainment, 0, "lGetExtraRegionalEntertainment", 0);
    lua_setfield(L, t, "GetExtraRegionalEntertainment");
    hks_pushnamedcclosure(L, lIsUnderSiege, 0, "lIsUnderSiege", 0);
    lua_setfield(L, t, "IsUnderSiege");
}

} // namespace GameCore::Cache::Lua
