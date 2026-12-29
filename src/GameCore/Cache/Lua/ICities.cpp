#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Cache/Lua/ICities.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27709b0
void ICities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetCityInPlot, "GetCityInPlot");
    RegisterMethod(L, lGetPlotPurchaseCity, "GetPlotPurchaseCity");
    RegisterMethod(L, lGetPlotWorkingCity, "GetPlotWorkingCity");
}

// Linux XP2 RVA 0x2770920
void ICities::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICities.cpp"),
            37, 51, 0) ICities());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770a00
int32 ICities::lGetCityInPlot(lua_State * L) {
    GameCore::Cache::City::Instance* city = nullptr;
    GameCore::PlotCoord location;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        const auto districtID = GameCore::Cache::Context::GetMap().GetCities().GetDistrict(location);
        if (districtID.IsValid()) {
            const auto* district = GameCore::Cache::City::Manager::GetDistrict(districtID);
            if (district && district->IsCityCenter()) city = const_cast<GameCore::Cache::City::Instance*>(GameCore::Cache::City::Manager::GetCity(district->GetCityID()));
        }
    }
    GameCore::Cache::Lua::ICity::Push(L, city);
    return 1;
}

// Linux XP2 RVA 0x2770ac0
int32 ICities::lGetPlotPurchaseCity(lua_State * L) {
    GameCore::Cache::City::Instance* city = nullptr;
    const GameCore::Cache::Map::Plot::Instance* plot;
    if (GameCore::Cache::Lua::Utility::GetPlotInstance(L, &plot, 1, 0, nullptr)) {
        if (GameCore::Cache::City::Manager::GetAttributes(plot).GetOwningCity().IsValid()) {
            city = const_cast<GameCore::Cache::City::Instance*>(
                GameCore::Cache::City::Manager::GetCity(GameCore::Cache::City::Manager::GetAttributes(plot).GetOwningCity()));
        }
    }
    GameCore::Cache::Lua::ICity::Push(L, city);
    return 1;
}

// Linux XP2 RVA 0x2770b50
int32 ICities::lGetPlotWorkingCity(lua_State * L) {
    GameCore::Cache::City::Instance* city = nullptr;
    const GameCore::Cache::Map::Plot::Instance* plot;
    if (GameCore::Cache::Lua::Utility::GetPlotInstance(L, &plot, 1, 0, nullptr)) {
        if (GameCore::Cache::City::Manager::GetAttributes(plot).GetWorkingCity().IsValid()) {
            city = const_cast<GameCore::Cache::City::Instance*>(
                GameCore::Cache::City::Manager::GetCity(GameCore::Cache::City::Manager::GetAttributes(plot).GetWorkingCity()));
        }
    }
    GameCore::Cache::Lua::ICity::Push(L, city);
    return 1;
}

} // namespace GameCore::Cache::Lua
