#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/Trade.hpp"
#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
#include "GameCore/Cache/Lua/ICityBuildings.hpp"
#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
#include "GameCore/Cache/Lua/ICityCitizens.hpp"
#include "GameCore/Cache/Lua/ICityCulture.hpp"
#include "GameCore/Cache/Lua/ICityDistricts.hpp"
#include "GameCore/Cache/Lua/ICityGold.hpp"
#include "GameCore/Cache/Lua/ICityGrowth.hpp"
#include "GameCore/Cache/Lua/ICityReligion.hpp"
#include "GameCore/Cache/Lua/ICityTrade.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Lua/Details/Functions.hpp"
#include "au/GameCore/Cache/Lua/ICity.cpp.h"
#include <string>

namespace GameCore::Cache::Lua {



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

// Linux XP2 RVA 0x2771670
int32 ICity::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x27716b0
int32 ICity::lGetName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetName());
    return 1;
}

// Linux XP2 RVA 0x27716e0
int32 ICity::lGetProperty(lua_State* L) {
    const auto& properties = GetInstance(L, 1, true)->GetProperties();
    unsigned int key = 0;
    if (lua_isnumber(L, 2)) {
        key = static_cast<unsigned int>(lua_tointeger(L, 2));
    } else if (lua_isstring(L, 2)) {
        const char* name = lua_tostring(L, 2);
        if (!*name) return 0;
        key = properties.GetManager()->CreateKey(name);
    }

    const Data::TypedVariant* value = properties.FindVariant(key);
    if (value) {
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27717a0
int32 ICity::lGetProperties(lua_State* L) {
    const auto& properties = GetInstance(L, 1, true)->GetProperties();
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x27717f0
int32 ICity::lGetBuildings(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityBuildings::Push(L, &city->EditBuildings());
    return 1;
}

// Linux XP2 RVA 0x2771820
int32 ICity::lGetBuildQueue(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityBuildQueue::Push(L, &city->EditBuildQueue());
    return 1;
}

// Linux XP2 RVA 0x2771850
int32 ICity::lGetCitizens(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityCitizens::Push(L, &city->EditCitizens());
    return 1;
}

// Linux XP2 RVA 0x2771880
int32 ICity::lGetDistricts(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityDistricts::Push(L, &city->EditDistricts());
    return 1;
}

// Linux XP2 RVA 0x27718b0
int32 ICity::lGetGold(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityGold::Push(L, &city->EditGold());
    return 1;
}

// Linux XP2 RVA 0x27718e0
int32 ICity::lGetGrowth(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityGrowth::Push(L, &city->EditGrowth());
    return 1;
}

// Linux XP2 RVA 0x2771910
int32 ICity::lGetCulture(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityCulture::Push(L, &city->EditCulture());
    return 1;
}

// Linux XP2 RVA 0x2771940
int32 ICity::lGetReligion(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityReligion::Push(L, &city->EditReligion());
    return 1;
}

// Linux XP2 RVA 0x2771970
int32 ICity::lGetTrade(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityTrade::Push(L, &city->EditTrade());
    return 1;
}

// Linux XP2 RVA 0x27719a0
int32 ICity::lGetCityAI(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    IAiCityBuild::Push(L, &city->EditCityAi());
    return 1;
}

// Linux XP2 RVA 0x27719d0
int32 ICity::lGetLastTransferType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1, true)->GetLastTransferType()));
    return 1;
}

// Linux XP2 RVA 0x2771a00
int32 ICity::lGetYield(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    lua_pushnumber(L, city->GetYield(Utility::GetTypeHash(L, 2)).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2771a60
int32 ICity::lGetYieldToolTip(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        lua_pushstring(L, city->GetYieldToolTip(Utility::GetTypeHash(L, 2)).c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771ae0
int32 ICity::lGetBuildingYield(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        const uint building = Utility::GetTypeHash(L, 2);
        const uint yield = Utility::GetTypeHash(L, 3);
        lua_pushnumber(L, city->GetBuildingYield(building, yield).AsFloat());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771b70
int32 ICity::lGetBuildingPotentialYield(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        const uint building = Utility::GetTypeHash(L, 2);
        const uint yield = Utility::GetTypeHash(L, 3);
        const bool withPower = lua_toboolean(L, 4) != 0;
        lua_pushnumber(L, city->GetBuildingPotentialYield(building, yield, withPower).AsFloat());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771c10
int32 ICity::lGetAmenityAdvice(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetAmenityAdvice().c_str());
    return 1;
}

// Linux XP2 RVA 0x2771c80
int32 ICity::lGetHousingAdvice(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetHousingAdvice().c_str());
    return 1;
}

// Linux XP2 RVA 0x2771cf0
int32 ICity::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2771d50
int32 ICity::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetX);
}

// Linux XP2 RVA 0x2771d60
int32 ICity::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetY);
}

// Linux XP2 RVA 0x2771d70
int32 ICity::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetID);
}

// Linux XP2 RVA 0x2771d80
int32 ICity::lGetDistrictID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetDistrictID);
}

// Linux XP2 RVA 0x2771d90
int32 ICity::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwner);
}

// Linux XP2 RVA 0x2771da0
int32 ICity::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOriginalOwner);
}

// Linux XP2 RVA 0x2771db0
int32 ICity::lGetOwnerBeforeOccupation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwnerBeforeOccupation);
}

// Linux XP2 RVA 0x2771dc0
int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}

// Linux XP2 RVA 0x2771dd0
int32 ICity::lIsCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsCapital);
}

// Linux XP2 RVA 0x2771de0
int32 ICity::lIsOriginalCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOriginalCapital);
}

// Linux XP2 RVA 0x2771df0
int32 ICity::lIsOccupied(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOccupied);
}

// Linux XP2 RVA 0x2771e00
int32 ICity::lCanRaze(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::CanRaze);
}

// Linux XP2 RVA 0x2771e10
int32 ICity::lGetJustConqueredFrom(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetJustConqueredFrom);
}

} // namespace GameCore::Cache::Lua
