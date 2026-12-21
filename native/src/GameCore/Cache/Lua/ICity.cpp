#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770fc0
const char * ICity::GetTypeName() { return "CacheCity"; }

// Linux XP2 RVA 0x2771040
void ICity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2770fd0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.cpp",
            40, 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x2771050
void ICity::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetDistrictID, 0, "lGetDistrictID", 0);
    lua_setfield(L, t, "GetDistrictID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetOriginalOwner, 0, "lGetOriginalOwner", 0);
    lua_setfield(L, t, "GetOriginalOwner");
    hks_pushnamedcclosure(L, lGetOwnerBeforeOccupation, 0, "lGetOwnerBeforeOccupation", 0);
    lua_setfield(L, t, "GetOwnerBeforeOccupation");
    hks_pushnamedcclosure(L, lGetPopulation, 0, "lGetPopulation", 0);
    lua_setfield(L, t, "GetPopulation");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
    hks_pushnamedcclosure(L, lGetBuildings, 0, "lGetBuildings", 0);
    lua_setfield(L, t, "GetBuildings");
    hks_pushnamedcclosure(L, lGetBuildQueue, 0, "lGetBuildQueue", 0);
    lua_setfield(L, t, "GetBuildQueue");
    hks_pushnamedcclosure(L, lGetCitizens, 0, "lGetCitizens", 0);
    lua_setfield(L, t, "GetCitizens");
    hks_pushnamedcclosure(L, lGetDistricts, 0, "lGetDistricts", 0);
    lua_setfield(L, t, "GetDistricts");
    hks_pushnamedcclosure(L, lGetGold, 0, "lGetGold", 0);
    lua_setfield(L, t, "GetGold");
    hks_pushnamedcclosure(L, lGetGrowth, 0, "lGetGrowth", 0);
    lua_setfield(L, t, "GetGrowth");
    hks_pushnamedcclosure(L, lGetCulture, 0, "lGetCulture", 0);
    lua_setfield(L, t, "GetCulture");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetTrade, 0, "lGetTrade", 0);
    lua_setfield(L, t, "GetTrade");
    hks_pushnamedcclosure(L, lGetCityAI, 0, "lGetCityAI", 0);
    lua_setfield(L, t, "GetCityAI");
    hks_pushnamedcclosure(L, lIsCapital, 0, "lIsCapital", 0);
    lua_setfield(L, t, "IsCapital");
    hks_pushnamedcclosure(L, lIsOriginalCapital, 0, "lIsOriginalCapital", 0);
    lua_setfield(L, t, "IsOriginalCapital");
    hks_pushnamedcclosure(L, lIsOccupied, 0, "lIsOccupied", 0);
    lua_setfield(L, t, "IsOccupied");
    hks_pushnamedcclosure(L, lCanRaze, 0, "lCanRaze", 0);
    lua_setfield(L, t, "CanRaze");
    hks_pushnamedcclosure(L, lGetLastTransferType, 0, "lGetLastTransferType", 0);
    lua_setfield(L, t, "GetLastTransferType");
    hks_pushnamedcclosure(L, lGetJustConqueredFrom, 0, "lGetJustConqueredFrom", 0);
    lua_setfield(L, t, "GetJustConqueredFrom");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetYieldToolTip, 0, "lGetYieldToolTip", 0);
    lua_setfield(L, t, "GetYieldToolTip");
    hks_pushnamedcclosure(L, lGetBuildingYield, 0, "lGetBuildingYield", 0);
    lua_setfield(L, t, "GetBuildingYield");
    hks_pushnamedcclosure(L, lGetBuildingPotentialYield, 0, "lGetBuildingPotentialYield", 0);
    lua_setfield(L, t, "GetBuildingPotentialYield");
    hks_pushnamedcclosure(L, lGetAmenityAdvice, 0, "lGetAmenityAdvice", 0);
    lua_setfield(L, t, "GetAmenityAdvice");
    hks_pushnamedcclosure(L, lGetHousingAdvice, 0, "lGetHousingAdvice", 0);
    lua_setfield(L, t, "GetHousingAdvice");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
}

} // namespace GameCore::Cache::Lua
