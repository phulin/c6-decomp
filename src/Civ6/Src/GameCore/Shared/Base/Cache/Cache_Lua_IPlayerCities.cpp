#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.parts/Cities.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerCities.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ec40
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerCities.cpp"),
            28, 51, 0) IPlayerCities());
    }
}

// Linux XP2 RVA 0x279ecc0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lGetCapitalCity, 0, "lGetCapitalCity", 0);
    lua_setfield(L, t, "GetCapitalCity");
    hks_pushnamedcclosure(L, lGetNextCapturedCity, 0, "lGetNextCapturedCity", 0);
    lua_setfield(L, t, "GetNextCapturedCity");
    hks_pushnamedcclosure(L, lGetFirstRangedAttackCity, 0, "lGetFirstRangedAttackCity", 0);
    lua_setfield(L, t, "GetFirstRangedAttackCity");
    hks_pushnamedcclosure(L, lFindClosest, 0, "lFindClosest", 0);
    lua_setfield(L, t, "FindClosest");
    hks_pushnamedcclosure(L, lIsCityWithinRange, 0, "lIsCityWithinRange", 0);
    lua_setfield(L, t, "IsCityWithinRange");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ef50
int32 IPlayerCities::lFindID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::ICity::Push(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x279efa0
int32 IPlayerCities::lGetCapitalCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetCapitalCity());
    return 1;
}

// Linux XP2 RVA 0x279f000
int32 IPlayerCities::lGetFirstRangedAttackCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetFirstRangedAttackCity());
    return 1;
}

// Linux XP2 RVA 0x279efd0
int32 IPlayerCities::lGetNextCapturedCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetNextCapturedCity());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ef10
int32 IPlayerCities::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

// Linux XP2 RVA 0x279f0d0
int32 IPlayerCities::lIsCityWithinRange(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue)) {
        lua_pushboolean(L, instance->IsCityWithinRange(plotCoord, lua_tointeger(L, intValue)));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279f030
int32 IPlayerCities::lFindClosest(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        GameCore::PlotCoord plotCoord2(plotCoord);
        int intValue;
        GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(instance->FindClosest(plotCoord2, &intValue)));
        lua_pushinteger(L, intValue);
        return 2;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279eee0
int32 IPlayerCities::lMembers(lua_State * L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"

namespace GameCore::Cache::Lua {

int32 IPlayerCities::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);
    const auto& list = collection->GetList();
    const auto* member = index ? list.NextIndex(&index) : list.BeginIndex(&index);
    if (!member) return 0;
    lua_pushinteger(L, index);
    ICity::Push(L, const_cast<City::Instance*>(member));
    return 2;
}

} // namespace GameCore::Cache::Lua
#endif
