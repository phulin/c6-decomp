#include "auto/GameCore/Cache/Map/Instance.inl"
#include "auto/GameCore/Cache/Map/Player/Visibility/Instance.inl"
#include "GameCore/Cache/Context/Functions.hpp"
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

// Linux XP2 RVA 0x2799b90
int32 IMapCityPlots::lGetPurchasedPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, false);
    if (instance2) {
        eastl::vector<int, eastl::allocator> vector;
        instance->GetPurchasedPlots(instance2->GetComponentID(), vector);
        if (vector.size() != 0) {
            lua_createtable(L, vector.size(), 0);
            for (int i2 = 0; i2 < vector.size(); ++i2) {
                lua_pushinteger(L, vector[i2]);
                lua_rawseti(L, -2, i2 + 1);
            }
            return 1;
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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799a80
int32 IMapCityPlots::lGetPurchasedByCity(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        auto* purchasedByCity = instance->GetPurchasedByCity(plotCoord);
        if (purchasedByCity) {
            GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(purchasedByCity));
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2799970
int32 IMapCityPlots::lGetWorkingCity(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        auto* workingCity = instance->GetWorkingCity(plotCoord);
        if (workingCity) {
            GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(workingCity));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799ca0
int32 IMapCityPlots::lGetVisiblePurchasedPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (static_cast<int>(localPlayer) >= 0) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto& playerVisibility = map.GetPlayerVisibility(localPlayer);
        auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, false);
        if (instance2) {
            eastl::vector<int, eastl::allocator> vector;
            instance->GetPurchasedPlots(instance2->GetComponentID(), vector);
            if (vector.size() != 0) {
                lua_createtable(L, vector.size(), 0);
                for (int i2 = 0; i2 < vector.size(); ++i2) {
                    if (!playerVisibility.IsVisible(vector[i2])) {
                        if (playerVisibility.IsRevealed(vector[i2])) {
                            lua_pushinteger(L, vector[i2]);
                            lua_rawseti(L, -2, i2 + 1);
                        }
                    } else {
                        lua_pushinteger(L, vector[i2]);
                        lua_rawseti(L, -2, i2 + 1);
                    }
                }
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
