#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.inl"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICities.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"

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
