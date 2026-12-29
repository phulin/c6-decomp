#include "auto/GameCore/Map/Plot/CityAttributes.inl"
#include "auto/GameCore/Lua/ICity.inl"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Lua/ICities.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/ICities.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0cd0
void ICities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsCityInPlot, "IsCityInPlot");
    RegisterMethod(L, lGetCityInPlot, "GetCityInPlot");
    RegisterMethod(L, lGetPlotPurchaseCity, "GetPlotPurchaseCity");
    RegisterMethod(L, lGetPlotWorkingCity, "GetPlotWorkingCity");
    RegisterMethod(L, lDestroyCity, "DestroyCity");
}



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0d40
int32 ICities::lIsCityInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) && GameCore::Context::Globals::GetMap()->GetCities().GetCity(plotCoord).IsValid());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0f70
int32 ICities::lDestroyCity(lua_State * L) {
    if (lua_gettop(L) == 1 && GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Lua::ICity::GetTypeName())) {
        auto* instance = GameCore::Lua::ICity::GetInstance(L, 1, true);
        if (!instance) {
            GameCore::Map::Plot::Instance const * instance2;
            if (GameCore::Lua::Utility::GetPlotInstance(L, &instance2, 1, 0, nullptr) && instance2->GetCityAttributes().GetWorkingCity().IsValid()) {
                auto* city = GameCore::City::CManager::EditCity(instance2->GetCityAttributes().GetWorkingCity());
                if (city) {
                    GameCore::City::Manager::Destroy(city, true);
                    return 0;
                }
                return 0;
            }
            return 0;
        }
        GameCore::City::Manager::Destroy(instance, true);
        return 0;
    }
    GameCore::Map::Plot::Instance const * instance3;
    if (GameCore::Lua::Utility::GetPlotInstance(L, &instance3, 1, 0, nullptr) && instance3->GetCityAttributes().GetWorkingCity().IsValid()) {
        auto* city2 = GameCore::City::CManager::EditCity(instance3->GetCityAttributes().GetWorkingCity());
        if (city2) {
            GameCore::City::Manager::Destroy(city2, true);
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER

namespace GameCore::Lua {

int32 ICities::lGetCityInPlot(lua_State* L) {
    City::Instance* city = nullptr;
    PlotCoord plot;
    if (Utility::GetPlotLocation(L, &plot, 1, 0, nullptr)) {
        const auto id = Context::Globals::GetMap()->GetCities().GetCity(plot);
        if (id.IsValid()) city = City::CManager::EditCity(id);
    }
    ICity::Push(L, city);
    return 1;
}

int32 ICities::lGetPlotPurchaseCity(lua_State* L) {
    City::Instance* city = nullptr;
    const Map::Plot::Instance* plot;
    if (Utility::GetPlotInstance(L, &plot, 1, 0, nullptr)) {
        const auto id = plot->GetCityAttributes().GetOwningCity();
        if (id.IsValid()) city = City::CManager::EditCity(id);
    }
    ICity::Push(L, city);
    return 1;
}

int32 ICities::lGetPlotWorkingCity(lua_State* L) {
    City::Instance* city = nullptr;
    const Map::Plot::Instance* plot;
    if (Utility::GetPlotInstance(L, &plot, 1, 0, nullptr)) {
        const auto id = plot->GetCityAttributes().GetWorkingCity();
        if (id.IsValid()) city = City::CManager::EditCity(id);
    }
    ICity::Push(L, city);
    return 1;
}

} // namespace GameCore::Lua
#endif
