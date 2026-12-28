#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Cache/Lua/IMapCityPlots.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IMapCityPlots.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27997b0
const char * IMapCityPlots::GetTypeName() { return "CityPlots"; }

// Linux XP2 RVA 0x2799840
void IMapCityPlots::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27997d0
void IMapCityPlots::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapCityPlots.cpp",
            28, 51, 0) IMapCityPlots());
    }
}

// Linux XP2 RVA 0x2799850
void IMapCityPlots::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetWorkingCity, 0, "lGetWorkingCity", 0);
    lua_setfield(L, t, "GetWorkingCity");
    hks_pushnamedcclosure(L, lGetWorkingCityID, 0, "lGetWorkingCityID", 0);
    lua_setfield(L, t, "GetWorkingCityID");
    hks_pushnamedcclosure(L, lGetPurchasedByCity, 0, "lGetPurchasedByCity", 0);
    lua_setfield(L, t, "GetPurchasedByCity");
    hks_pushnamedcclosure(L, lGetPurchasedByCityID, 0, "lGetPurchasedByCityID", 0);
    lua_setfield(L, t, "GetPurchasedByCityID");
    hks_pushnamedcclosure(L, lGetPurchasedPlots, 0, "lGetPurchasedPlots", 0);
    lua_setfield(L, t, "GetPurchasedPlots");
    hks_pushnamedcclosure(L, lGetVisiblePurchasedPlots, 0, "lGetVisiblePurchasedPlots", 0);
    lua_setfield(L, t, "GetVisiblePurchasedPlots");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799b00
int32 IMapCityPlots::lGetPurchasedByCityID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        auto* purchasedByCity = instance->GetPurchasedByCity(plotCoord);
        if (purchasedByCity) {
            lua_pushinteger(L, static_cast<int>(purchasedByCity->GetOwner()));
            lua_pushinteger(L, purchasedByCity->GetID());
            return 2;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x27999f0
int32 IMapCityPlots::lGetWorkingCityID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        auto* workingCity = instance->GetWorkingCity(plotCoord);
        if (workingCity) {
            lua_pushinteger(L, static_cast<int>(workingCity->GetOwner()));
            lua_pushinteger(L, workingCity->GetID());
            return 2;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
