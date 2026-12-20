#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccd730
void IMapTerrainBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetTerrainType, "SetTerrainType");
    RegisterMethod(L, lSetFeatureType, "SetFeatureType");
    RegisterMethod(L, lSetMultiPlotFeatureType, "SetMultiPlotFeatureType");
    RegisterMethod(L, lCanHaveFeature, "CanHaveFeature");
    RegisterMethod(L, lGetFeaturePlacementPlotList, "GetFeaturePlacementPlotList");
    RegisterMethod(L, lGetAdjacentFeatureCount, "GetAdjacentFeatureCount");
    RegisterMethod(L, lGetInlandCorner, "GetInlandCorner");
    RegisterMethod(L, lSetNEOfRiver, "SetNEOfRiver");
    RegisterMethod(L, lSetWOfRiver, "SetWOfRiver");
    RegisterMethod(L, lSetNWOfRiver, "SetNWOfRiver");
    RegisterMethod(L, lSetNEOfCliff, "SetNEOfCliff");
    RegisterMethod(L, lSetWOfCliff, "SetWOfCliff");
    RegisterMethod(L, lSetNWOfCliff, "SetNWOfCliff");
    RegisterMethod(L, lSetContinentType, "SetContinentType");
    RegisterMethod(L, lGetRandomNumber, "GetRandomNumber");
    RegisterMethod(L, lGetFractalFlags, "GetFractalFlags");
    RegisterMethod(L, lAnalyzeChokepoints, "AnalyzeChokepoints");
    RegisterMethod(L, lStampContinents, "StampContinents");
    RegisterMethod(L, lAddCoastalLowland, "AddCoastalLowland");
    RegisterMethod(L, lAddIce, "AddIce");
    RegisterMethod(L, lGenerateFloodplains, "GenerateFloodplains");
}

// Linux XP2 RVA 0x2ce92e0
const char * IMapTerrainBuilder::GetInstanceName() { return "TerrainBuilder"; }

// Linux XP2 RVA 0x2cce190
int32 IMapTerrainBuilder::lSetNEOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetNEOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce1e0
int32 IMapTerrainBuilder::lSetWOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetWOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce230
int32 IMapTerrainBuilder::lSetNWOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetNWOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce3b0
int32 IMapTerrainBuilder::lAnalyzeChokepoints(lua_State* L) {
    Context::Globals::EditMap()->GetTerrainBuilder().AnalyzeChokepoints();
    return 0;
}

// Linux XP2 RVA 0x2cce3d0
int32 IMapTerrainBuilder::lStampContinents(lua_State* L) {
    Context::Globals::EditMap()->GetTerrainBuilder().StampContinents();
    return 0;
}

// Linux XP2 RVA 0x2ccde10
int32 IMapTerrainBuilder::lGetInlandCorner(lua_State* L) {
    const auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto* corner = Context::Globals::EditMap()->GetTerrainBuilder().GetInlandCorner(plot);
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(corner));
    return 1;
}

// Linux XP2 RVA 0x2cce280
int32 IMapTerrainBuilder::lSetContinentType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ContinentTypes(luaL_checkinteger(L, 2));
    Context::Globals::EditMap()->GetTerrainBuilder().SetContinentType(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce320
int32 IMapTerrainBuilder::lGetFractalFlags(lua_State* L) {
    const int flags = Context::Globals::GetMap()->GetTerrainBuilder().GetFractalFlags();
    lua_createtable(L, 0, 2);
    if (flags & 1) {
        lua_pushboolean(L, true);
        lua_setfield(L, -2, "FRAC_WRAP_X");
    }
    if (flags & 2) {
        lua_pushboolean(L, true);
        lua_setfield(L, -2, "FRAC_WRAP_Y");
    }
    return 1;
}

// Linux XP2 RVA 0x2cce3f0
int32 IMapTerrainBuilder::lAddCoastalLowland(lua_State* L) {
    const int plot = luaL_checkinteger(L, 1);
    const auto type = CoastalLowlandTypes(luaL_checkinteger(L, 2));
    Map::Terrain::Manager::Edit().EditCoastalLowlands().AddCoastalLowland(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce440
int32 IMapTerrainBuilder::lAddIce(lua_State* L) {
    const int plot = luaL_checkinteger(L, 1);
    const auto event = RandomEventTypes(luaL_checkinteger(L, 2));
    Map::Feature::Manager::Edit().AddIce(plot, event);
    return 0;
}

// Linux XP2 RVA 0x2cce480
int32 IMapTerrainBuilder::lGenerateFloodplains(lua_State* L) {
    const bool riversStartInland = lua_toboolean(L, 1);
    const int minimum = luaL_checkinteger(L, 2);
    const int maximum = luaL_checkinteger(L, 3);
    Map::River::Manager::Edit().GenerateFloodplains(riversStartInland, minimum, maximum, nullptr);
    return 0;
}

} // namespace GameCore::Lua
