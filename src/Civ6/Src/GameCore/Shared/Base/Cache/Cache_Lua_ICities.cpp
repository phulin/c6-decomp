#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICities.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityContainer.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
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
