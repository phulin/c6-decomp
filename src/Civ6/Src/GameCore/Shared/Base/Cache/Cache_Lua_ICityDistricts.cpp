#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityDistricts.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277a070
void ICityDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ICityDistricts.cpp)", "Shared/Base/Cache/Cache_Lua_ICityDistricts.cpp"),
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
    auto* pkInstance = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);

    Cache::District::Instance* pkDistrict = nullptr;
    if (index < static_cast<int>(pkInstance->GetList().size())) {
        pkDistrict = const_cast<Cache::District::Instance*>(pkInstance->Find(pkInstance->GetList()[index]));
        ++index;
    }
    if (pkDistrict) {
        lua_pushinteger(L, index);
        IDistrict::Push(L, pkDistrict);
        return 2;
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
    int plot = -1;
    if (lua_isnumber(L, 3)) plot = lua_tointeger(L, 3);
    const bool result = districts->IsComplete(type, plot);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x277a540
int32 ICityDistricts::lIsPillaged(lua_State* L) {
    auto* districts = GetInstance(L, 1, true);
    const auto type = static_cast<DistrictTypes>(lua_tointeger(L, 2));
    int plot = -1;
    if (lua_isnumber(L, 3)) plot = lua_tointeger(L, 3);
    const bool result = districts->IsPillaged(type, plot);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x277a0e0
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
