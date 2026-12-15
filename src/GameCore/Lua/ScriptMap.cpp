#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace GameCore::Lua {
namespace {
using Simulation::Initialization::ScriptMap;
constexpr int registry = -10000;
char mapKey;

ScriptMapBindings& bindings(lua_State* L) {
    lua_pushlightuserdata(L, &mapKey);
    lua_rawget(L, registry);
    auto* result = static_cast<ScriptMapBindings*>(lua_touserdata(L, -1));
    lua_settop(L, -2);
    if (!result) luaL_error(L, "No map bound to this Lua state.");
    return *result;
}

int integer(lua_State* L, int index) { return int(lua_tointeger(L, index)); }
int checked(lua_State* L, int index) { return int(luaL_checkinteger(L, index)); }

std::optional<int> numberOrHash(lua_State* L, int index) {
    if (lua_isnumber(L, index)) return integer(L, index);
    if (lua_isstring(L, index)) {
        const char* text = lua_tolstring(L, index, nullptr);
        if (*text) return int(GameCore::Utilities::MakeHash(text));
    }
    return {};
}

int pushInt(lua_State* L, int value) {
    lua_pushinteger(L, value);
    return 1;
}

int pushPlot(lua_State* L, const ScriptMap::Plot* plot) {
    if (!plot) {
        lua_pushnil(L);
    } else {
        IMapPlot::Push(L, bindings(L).PlotView(plot));
    }
    return 1;
}

const ScriptMap::Plot& plotArg(lua_State* L, int index = 1) {
    return IMapPlot::GetInstance(L, index)->plot;
}

ScriptMap::Argument indexOrPlot(lua_State* L) {
    if (CheckScopedInstanceType(L, 1, IMapPlot::GetTypeName())) return &plotArg(L);
    return integer(L, 1);
}

ScriptMap::FeatureArgument featureOptions(lua_State* L) {
    if (lua_type(L, 3) != detail::table) {
        if (lua_type(L, 3) > detail::nil) return bool(lua_toboolean(L, 3));
        return {};
    }
    ScriptMap::FeatureTable options;
    auto flag = [&](const char* key, std::optional<bool>& out) {
        lua_getfield(L, 3, key);
        if (lua_type(L, -1) > detail::nil) out = bool(lua_toboolean(L, -1));
        lua_settop(L, -2);
    };
    flag("IgnoreExisting", options.ignore_existing);
    flag("CheckMultiTiled", options.check_multi_tiled);
    flag("DontCheckMultiTiled", options.dont_check_multi_tiled);
    lua_getfield(L, 3, "Direction");
    if (lua_type(L, -1) > detail::nil) options.direction = integer(L, -1);
    lua_settop(L, -2);
    lua_getfield(L, 3, "Feature");
    options.feature = numberOrHash(L, -1);
    lua_settop(L, -2);
    return options;
}

std::optional<int> playerArg(lua_State* L, ScriptMapBindings& host) {
    if (!host.map.world.game.IsPlayerManagerInitialized()) return {};
    return int(host.PlayerID(IPlayer::GetInstance(L, 1)));
}

int editRiver(lua_State* L, decltype(&Simulation::Terrain::RiverEdits::SetNEOfRiver) edit) {
    const auto& p = plotArg(L);
    const bool present = lua_toboolean(L, 2);
    const int flow = checked(L, 3);
    auto& host = bindings(L);
    Simulation::Terrain::RiverEdits edits{host.map.world.GetTerrainBuilder(), host.rivers};
    std::optional<int> id;
    if (present && lua_gettop(L) >= 4) {
        // XP2 changes terrain before checking the optional membership ID.
        if (!lua_isnumber(L, 4)) (edits.*edit)(p, present, flow, {});
        id = checked(L, 4);
    }
    (edits.*edit)(p, present, flow, id);
    return 0;
}
} // namespace

ScriptMapBindings& ScriptMapBindings::Get(lua_State* L) {
    return bindings(L);
}

PlayerTypes ScriptMapBindings::PlayerID(PlayerReference* reference) {
    // Native references alias GetPlayerToID entries. The simulator stores
    // integer IDs, so refresh the typed view before each use.
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (reference == &players[i])
            return reference->m_id = PlayerTypes(map.world.game.GetPlayerToID()[i]);
    }
    return reference->m_id;
}

void ScriptMapBindings::Bind(lua_State* L) {
    lua_pushlightuserdata(L, &mapKey);
    lua_pushlightuserdata(L, this);
    lua_rawset(L, registry);
}

// The native RVA tags stay on the converted implementations in map_generation.cpp
// and terrain.cpp. These entries restore their Lua argument and result handling.

// Lua entry for 0x2cc35f0
int IMap::lGetGridSize(lua_State* L) {
    const auto size = bindings(L).map.GetGridSize();
    lua_pushinteger(L, size[0]);
    lua_pushinteger(L, size[1]);
    return 2;
}

// Lua entry for 0x2cc3640
int IMap::lGetPlotCount(lua_State* L) {
    return pushInt(L, bindings(L).map.GetPlotCount());
}

// Lua entry for 0x2cc3960
int IMap::lGetLandPlotCount(lua_State* L) {
    return pushInt(L, bindings(L).map.GetLandPlotCount());
}

// Lua entry for 0x2cc3670
int IMap::lGetResourceCount(lua_State* L) {
    return pushInt(L, bindings(L).map.GetResourceCount(numberOrHash(L, 1).value_or(-1)));
}

// Lua entry for 0x2cc36b0
int IMap::lGetLandResourceCount(lua_State* L) {
    return pushInt(L, bindings(L).map.GetLandResourceCount(numberOrHash(L, 1).value_or(-1)));
}

// Lua entry for 0x2cc36f0
int IMap::lGetFeatureCount(lua_State* L) {
    return pushInt(L, bindings(L).map.GetFeatureCount(numberOrHash(L, 1).value_or(-1)));
}

// Linux XP2 RVA 0x2cb2480
int32_t IFreeCities::lGetPlot(lua_State* L) {
    const auto& location = GetInstance(L, 1)->GetLocation();
    const auto* plot = bindings(L).map.world.grid.GetPlot(location);
    return plot ? pushPlot(L, plot) : 0;
}

// Lua entry for 0x2cc3730
int IMap::lGetPlot(lua_State* L) {
    auto* plot = bindings(L).map.GetPlot(integer(L, 1), integer(L, 2));
    return plot ? pushPlot(L, plot) : 0;
}

// Lua entry for 0x2cc37a0
int IMap::lGetPlotByIndex(lua_State* L) {
    auto* plot = bindings(L).map.GetPlotByIndex(integer(L, 1));
    return plot ? pushPlot(L, plot) : 0;
}

// Lua entry for 0x2cc37f0
int IMap::lGetPlotXY(lua_State* L) {
    auto& map = bindings(L).map;
    const int x = integer(L, 1), y = integer(L, 2);
    if (lua_gettop(L) == 2) return pushPlot(L, map.GetPlotXY({x, y}));
    return pushPlot(L, map.GetPlotXY({x, y, integer(L, 3), integer(L, 4)}));
}

// Lua entry for 0x2cc3c40
int IMap::lGetAdjacentPlot(lua_State* L) {
    return pushPlot(L, bindings(L).map.GetAdjacentPlot(integer(L, 1), integer(L, 2), integer(L, 3)));
}

// Lua entry for 0x2cc5580
int IMapAreaBuilder::lRecalculate(lua_State* L) {
    bindings(L).map.RecalculateAreas();
    return 0;
}

// Lua entry for 0x2cc55a0
int IMapAreaBuilder::lCalculate(lua_State* L) {
    bindings(L).map.CalculateAreas();
    return 0;
}

// Lua entry for 0x2ccd900
int IMapTerrainBuilder::lSetTerrainType(lua_State* L) {
    auto& map = bindings(L).map;
    if (lua_gettop(L) == 2) map.SetTerrainType({indexOrPlot(L), checked(L, 2)});
    if (lua_gettop(L) == 3) map.SetTerrainType({integer(L, 1), integer(L, 2), checked(L, 3)});
    return 0;
}

// Lua entry for 0x2ccd960
int IMapTerrainBuilder::lSetFeatureType(lua_State* L) {
    const auto& p = plotArg(L);
    lua_pushboolean(L, bindings(L).map.SetFeatureType(p, checked(L, 2)));
    return 1;
}

// Lua entry for 0x2ccd9c0
int IMapTerrainBuilder::lSetMultiPlotFeatureType(lua_State* L) {
    if (lua_type(L, 1) != detail::table) {
        lua_pushboolean(L, false);
        return 1;
    }
    const int type = checked(L, 2);
    std::vector<int> plots;
    lua_pushnil(L);
    while (lua_next(L, 1)) {
        plots.push_back(integer(L, -1));
        lua_settop(L, -2);
    }
    lua_pushboolean(L, bindings(L).map.SetMultiPlotFeatureType(&plots, type));
    return 1;
}

// Lua entry for 0x2ccdb40
int IMapTerrainBuilder::lCanHaveFeature(lua_State* L) {
    const auto& p = plotArg(L);
    const int type = checked(L, 2);
    lua_pushboolean(L, bindings(L).map.CanHaveFeature(p, type, featureOptions(L)));
    return 1;
}

// Lua entry for 0x2ccdc10
int IMapTerrainBuilder::lGetFeaturePlacementPlotList(lua_State* L) {
    const auto& p = plotArg(L);
    const int type = checked(L, 2);
    const auto result = bindings(L).map.GetFeaturePlacementPlotList(p, type, featureOptions(L));
    if (!result) return 0;
    lua_createtable(L, int(result->size()), 0);
    int i = 1;
    for (int index : *result) {
        lua_pushinteger(L, index);
        lua_rawseti(L, -2, i++);
    }
    return 1;
}

// Lua entry for 0x2ccdd40
int IMapTerrainBuilder::lGetAdjacentFeatureCount(lua_State* L) {
    const auto& p = plotArg(L);
    return pushInt(L, bindings(L).map.GetAdjacentFeatureCount(&p, checked(L, 2)));
}

// Lua entry for 0x2ccde60
int IMapTerrainBuilder::lSetNEOfRiver(lua_State* L) {
    return editRiver(L, &Simulation::Terrain::RiverEdits::SetNEOfRiver);
}

// Lua entry for 0x2ccdf70
int IMapTerrainBuilder::lSetWOfRiver(lua_State* L) {
    return editRiver(L, &Simulation::Terrain::RiverEdits::SetWOfRiver);
}

// Lua entry for 0x2cce080
int IMapTerrainBuilder::lSetNWOfRiver(lua_State* L) {
    return editRiver(L, &Simulation::Terrain::RiverEdits::SetNWOfRiver);
}

// Lua entry for 0x2cce2d0
int IMapTerrainBuilder::lGetRandomNumber(lua_State* L) {
    const int bound = checked(L, 1);
    const char* reason = luaL_checklstring(L, 2, nullptr);
    return pushInt(L, *Simulation::Initialization::Generator::GetRandomNumber(bindings(L).map.world.game, bound, reason));
}

// Lua entry for 0x2ccac30
int IMapResourceBuilder::lSetResourceType(lua_State* L) {
    const auto& p = plotArg(L);
    const int key = checked(L, 2);
    auto& map = bindings(L).map;
    const Simulation::TradeOperations::Resources rows{map.world.build.yields.defs};
    std::optional<int> count;
    if (rows.GetIndex(key) != -1) count = checked(L, 3);
    map.SetResourceType(p, key, count);
    return 0;
}

// Lua entry for 0x2ccaca0
int IMapResourceBuilder::lSetResourceCount(lua_State* L) {
    const auto& p = plotArg(L);
    bindings(L).map.SetResourceCount(p, checked(L, 2));
    return 0;
}

// Lua entry for 0x2ccada0
int IMapResourceBuilder::lChangeResourceCount(lua_State* L) {
    const auto& p = plotArg(L);
    bindings(L).map.ChangeResourceCount(p, checked(L, 2));
    return 0;
}

// Lua entry for 0x2ccad10
int IMapResourceBuilder::lGetAdjacentResourceCount(lua_State* L) {
    auto& map = bindings(L).map;
    if (lua_gettop(L) > 0 && CheckScopedInstanceType(L, 1, IMapPlot::GetTypeName()))
        return pushInt(L, map.GetAdjacentResourceCount({&plotArg(L)}));
    if (lua_gettop(L) == 1) return pushInt(L, map.GetAdjacentResourceCount({integer(L, 1)}));
    if (lua_gettop(L) == 2) return pushInt(L, map.GetAdjacentResourceCount({integer(L, 1), integer(L, 2)}));
    return pushInt(L, 0);
}

// Lua entry for 0x2ccadf0
int IMapResourceBuilder::lCanHaveResource(lua_State* L) {
    const auto& p = plotArg(L);
    return bindings(L).map.CanHaveResource(p, checked(L, 2), [L](bool value) { lua_pushboolean(L, value); });
}

// Lua entry for 0x2cd2900
int IPlayer::lGetStartingPlot(lua_State* L) {
    auto& host = bindings(L);
    auto result = host.map.GetStartingPlot(playerArg(L, host));
    return result ? pushPlot(L, *result) : 0;
}

// Lua entry for 0x2cd2960
int IPlayer::lSetStartingPlot(lua_State* L) {
    auto& host = bindings(L);
    auto id = playerArg(L, host);
    host.map.SetStartingPlot(id, plotArg(L, 2));
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce7c20
bool GetPlotIndex(lua_State* L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    return IMapPlot::GetPlotIndex(L, piPlotIndex, iParamIndex, iExtraParameters, piNextParamIndex);
}

} // namespace GameCore::Lua::Utility

namespace GameCore::Lua {

GameCore::Map::Plot::Instance* ScriptMapBindings::PlotView(const GameCore::Map::IInstance::Plot* plot) {
    if (!plot) return nullptr;
    auto it = plots.try_emplace(plot->index, map.world.GetTerrainBuilder(), *plot, map.world.GetRegionBuilder().owners);
    return &it.first->second;
}

} // namespace GameCore::Lua
