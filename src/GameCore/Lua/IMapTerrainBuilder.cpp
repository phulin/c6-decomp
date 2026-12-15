#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2ccd720
GameCore::Map::Terrain::Builder * IMapTerrainBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccd720: push   rax
    0x2ccd721: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd726: mov    rdi,rax
    0x2ccd729: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2ccd72e: pop    rcx
    0x2ccd72f: ret
    */
    xp2::unimplemented(0x2ccd720);
}

// Linux XP2 RVA 0x2ccd730
void IMapTerrainBuilder::RegisterMembers(lua_State* L) {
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

// Linux XP2 RVA 0x2ccde10
int32_t IMapTerrainBuilder::lGetInlandCorner(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1);
    auto& host = ScriptMapBindings::Get(L);
    const auto* corner = host.map.world.GetTerrainBuilder().GetInlandCorner(plot->plot);
    IMapPlot::Push(L, host.PlotView(corner));
    return 1;
}

// Linux XP2 RVA 0x2cce190
int32_t IMapTerrainBuilder::lSetNEOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetNEOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce1e0
int32_t IMapTerrainBuilder::lSetWOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetWOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce230
int32_t IMapTerrainBuilder::lSetNWOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetNWOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce280
int32_t IMapTerrainBuilder::lSetContinentType(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const int value = int(luaL_checkinteger(L, 2));
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetContinentType(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce320
int32_t IMapTerrainBuilder::lGetFractalFlags(lua_State* L) {
    const auto& world = ScriptMapBindings::Get(L).map.world;
    const int flags = world.GetTerrainBuilder().GetFractalFlags();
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

// Linux XP2 RVA 0x2cce3b0
int32_t IMapTerrainBuilder::lAnalyzeChokepoints(lua_State* L) {
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().AnalyzeChokepoints();
    return 0;
}

// Linux XP2 RVA 0x2cce3d0
int32_t IMapTerrainBuilder::lStampContinents(lua_State* L) {
    auto& world = ScriptMapBindings::Get(L).map.world;
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Missing map definitions.");
    const auto* size = Definitions::GetMapDefinitions().At(world.grid.GetMapSize());
    if (!size) return luaL_error(L, "Invalid map size.");
    const auto& continents = Definitions::GetContinentDefinitions();
    if (!continents.size()) return luaL_error(L, "Missing continent definitions.");
    std::vector<int> types;
    types.reserve(continents.size());
    for (const auto& row : continents) types.push_back(int(row->GetCollectionIndex()));
    world.GetTerrainBuilder().StampContinents(size->GetContinents(), types);
    return 0;
}

// Linux XP2 RVA 0x2cce3f0
int32_t IMapTerrainBuilder::lAddCoastalLowland(lua_State* L) {
    const int plot = int(luaL_checkinteger(L, 1));
    const int type = int(luaL_checkinteger(L, 2));
    auto* manager = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!manager) return luaL_error(L, "No terrain manager bound to this map.");
    manager->GetClimate().AddCoastalLowland(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce440
int32_t IMapTerrainBuilder::lAddIce(lua_State* L) {
    const int plot = int(luaL_checkinteger(L, 1));
    const int type = int(luaL_checkinteger(L, 2));
    auto* manager = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!manager) return luaL_error(L, "No terrain manager bound to this map.");
    manager->GetClimate().AddIce(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce480
int32_t IMapTerrainBuilder::lGenerateFloodplains(lua_State* L) {
    const bool reverse = lua_toboolean(L, 1);
    const int minimum = int(luaL_checkinteger(L, 2));
    const int maximum = int(luaL_checkinteger(L, 3));
    auto& host = ScriptMapBindings::Get(L);
    if (!host.flood_settings) return luaL_error(L, "No flood settings bound to this map.");
    host.rivers.GenerateFloodplains(reverse, minimum, maximum, nullptr,
                                    host.map.world.GetTerrainBuilder(), *host.flood_settings);
    return 0;
}

// Linux XP2 RVA 0x2ce92e0
const char* IMapTerrainBuilder::GetInstanceName() { return "TerrainBuilder"; }

} // namespace GameCore::Lua
