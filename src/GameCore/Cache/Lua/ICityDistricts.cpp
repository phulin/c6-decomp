#include "GameCore/Cache/Lua/ICityDistricts.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DistrictCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"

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

// Linux XP2 RVA 0x277a300
int32 ICityDistricts::lMembersAux(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    const int index = lua_tointeger(L, 2);
    if (index < static_cast<int>(districts->GetList().size())) {
        if (auto* district = districts->Find(districts->GetList()[index])) {
            lua_pushinteger(L, index + 1);
            IDistrict::Push(L, district);
            return 2;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x277a3a0
int32 ICityDistricts::lMembers(lua_State* L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

// Linux XP2 RVA 0x277a3d0
int32 ICityDistricts::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().size());
    return 1;
}

// Linux XP2 RVA 0x277a410
int32 ICityDistricts::lFindID(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    IDistrict::Push(L, districts->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x277a460
int32 ICityDistricts::lGetDistrict(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    const uint type = Utility::GetTypeHash(L, 2);
    if (const auto* definition = Definitions::GetDistrictDefinitions().Find(type))
        IDistrict::Push(L, const_cast<Cache::District::Instance*>(
            districts->GetDistrict(static_cast<DistrictTypes>(definition->GetCollectionIndex()))));
    else
        lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x277a4d0
int32 ICityDistricts::lIsComplete(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    const auto type = static_cast<DistrictTypes>(lua_tointeger(L, 2));
    const int plot = lua_isnumber(L, 3) ? lua_tointeger(L, 3) : -1;
    lua_pushboolean(L, districts->IsComplete(type, plot));
    return 1;
}

// Linux XP2 RVA 0x277a540
int32 ICityDistricts::lIsPillaged(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    const auto type = static_cast<DistrictTypes>(lua_tointeger(L, 2));
    const int plot = lua_isnumber(L, 3) ? lua_tointeger(L, 3) : -1;
    lua_pushboolean(L, districts->IsPillaged(type, plot));
    return 1;
}

// Linux XP2 RVA 0x277a5d0
int32 ICityDistricts::lHasDistrict(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::HasDistrict);
}

// Linux XP2 RVA 0x277a5e0
int32 ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumZonedDistrictsRequiringPopulation);
}

// Linux XP2 RVA 0x277a5f0
int32 ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumAllowedDistrictsRequiringPopulation);
}

// Linux XP2 RVA 0x277a600
int32 ICityDistricts::lIsContaminated(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::IsContaminated);
}

// Linux XP2 RVA 0x277a610
int32 ICityDistricts::lGetNumDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumDistricts);
}

} // namespace GameCore::Cache::Lua
