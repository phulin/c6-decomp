#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27709b0
void ICities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetCityInPlot, "GetCityInPlot");
    RegisterMethod(L, lGetPlotPurchaseCity, "GetPlotPurchaseCity");
    RegisterMethod(L, lGetPlotWorkingCity, "GetPlotWorkingCity");
}

// Linux XP2 RVA 0x2770fb0
const char * ICities::GetInstanceName() { return "Cities"; }

// Linux XP2 RVA 0x2770920
void ICities::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer = std::unique_ptr<ICities>(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICities.cpp",
            37, 51, 0) ICities());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
