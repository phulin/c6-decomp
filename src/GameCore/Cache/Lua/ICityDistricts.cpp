#include "GameCore/Cache/Lua/ICityDistricts.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e50
const char * ICityDistricts::GetTypeName() { return "CacheCityDistricts"; }

// Linux XP2 RVA 0x277a0e0
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277a070
void ICityDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityDistricts.cpp",
            29, 51, 0) ICityDistricts());
    }
}

// Linux XP2 RVA 0x277a0f0
void ICityDistricts::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lHasDistrict, 0, "lHasDistrict", 0);
    lua_setfield(L, t, "HasDistrict");
    hks_pushnamedcclosure(L, lGetDistrict, 0, "lGetDistrict", 0);
    lua_setfield(L, t, "GetDistrict");
    hks_pushnamedcclosure(L, lGetNumZonedDistrictsRequiringPopulation, 0, "lGetNumZonedDistrictsRequiringPopulation", 0);
    lua_setfield(L, t, "GetNumZonedDistrictsRequiringPopulation");
    hks_pushnamedcclosure(L, lGetNumAllowedDistrictsRequiringPopulation, 0, "lGetNumAllowedDistrictsRequiringPopulation", 0);
    lua_setfield(L, t, "GetNumAllowedDistrictsRequiringPopulation");
    hks_pushnamedcclosure(L, lIsComplete, 0, "lIsComplete", 0);
    lua_setfield(L, t, "IsComplete");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lIsContaminated, 0, "lIsContaminated", 0);
    lua_setfield(L, t, "IsContaminated");
    hks_pushnamedcclosure(L, lGetNumDistricts, 0, "lGetNumDistricts", 0);
    lua_setfield(L, t, "GetNumDistricts");
}

} // namespace GameCore::Cache::Lua
