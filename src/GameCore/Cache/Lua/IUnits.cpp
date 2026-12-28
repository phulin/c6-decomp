#include "GameCore/Cache/Map/Functions.hpp"
#include "auto/GameCore/Map/UnitContainer.inl"
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Lua/IUnits.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IUnits.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4c00
void IUnits::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lAreUnitsInPlot, "AreUnitsInPlot");
    RegisterMethod(L, lAreUnitsInPlotLayerID, "AreUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlot, "GetUnitCountInPlot");
    RegisterMethod(L, lGetUnitByIndexInPlot, "GetUnitByIndexInPlot");
    RegisterMethod(L, lGetUnitsInPlot, "GetUnitsInPlot");
    RegisterMethod(L, lGetPlayerUnitsInPlot, "GetPlayerUnitsInPlot");
    RegisterMethod(L, lGetPlayerUnitsInPlotLayerID, "GetPlayerUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitsInPlotLayerID, "GetUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitsInPlotLayerIndex, "GetUnitsInPlotLayerIndex");
    RegisterMethod(L, lGetUnitCountInPlotLayerID, "GetUnitCountInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlotLayerIndex, "GetUnitCountInPlotLayerIndex");
    RegisterMethod(L, lGetLayerCount, "GetLayerCount");
}

// Linux XP2 RVA 0x27b4b70
void IUnits::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnits.cpp",
            43, 51, 0) IUnits());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4d10
int32 IUnits::lAreUnitsInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) && GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(plotCoord) > 0);
    return 1;
}

// Linux XP2 RVA 0x27b5b10
int32 IUnits::lGetLayerCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetLayerCount());
    return 1;
}

// Linux XP2 RVA 0x27b4e70
int32 IUnits::lGetUnitCountInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushinteger(L, (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) ? GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(plotCoord) : 0));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4be0
GameCore::Cache::Map::UnitContainer * IUnits::GetInstance(lua_State * arg1, int arg2) {
    return const_cast<GameCore::Cache::Map::UnitContainer *>(&GameCore::Cache::Context::GetMap().GetUnits());
}

} // namespace GameCore::Cache::Lua
