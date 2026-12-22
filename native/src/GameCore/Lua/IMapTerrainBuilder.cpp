#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/PlotIndexArray.hpp"
#include "Lua/Table.hpp"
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

// Linux XP2 RVA 0x2ccd900
int32 IMapTerrainBuilder::lSetTerrainType(lua_State* L) {
    Map::Plot::Instance* plot;
    int nextParam;
    if (IMapPlot::EditPlotInstance(L, &plot, 1, 1, &nextParam)) {
        const auto terrain = TerrainTypes(luaL_checkinteger(L, nextParam));
        Context::Globals::EditMap()->GetTerrainBuilder().SetTerrainType(plot, terrain);
    }
    return 0;
}

// Linux XP2 RVA 0x2ccd960
int32 IMapTerrainBuilder::lSetFeatureType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
    const bool result = Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
        plot, feature, DirectionTypes(-1));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ccd9c0
int32 IMapTerrainBuilder::lSetMultiPlotFeatureType(lua_State* L) {
    GameCore::Map::Terrain::PlotIndexArray plots;
    const bool isTable = lua_istable(L, 1);
    if (isTable) {
        ::Lua::Table table(L, 1);
        for (auto it = table.begin(); it != table.end(); ++it) {
            const int plot = it->second;
            plots.push_back(plot);
        }

        const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
        const bool result = Context::Globals::EditMap()->GetTerrainBuilder().SetMultiTiledFeatureType(
            plots, Map::Terrain::Builder::FeatureParam(feature));
        lua_pushboolean(L, result);
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ccdb40
int32 IMapTerrainBuilder::lCanHaveFeature(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    Map::Terrain::Builder::FeatureParam feature(
        FeatureTypes(luaL_checkinteger(L, 2)), DirectionTypes(-1));
    Map::Terrain::Builder::FeatureCheckOptions options;
    if (!GetFeatureParameters(L, 3, feature, options)) {
        options.eCheckMultiTiled = !GameCore::luaL_optbool(L, 3, true);
    }
    const bool result = Context::Globals::GetMap()->GetTerrainBuilder().CanHaveFeature(
        plot, feature, options);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ccdc10
int32 IMapTerrainBuilder::lGetFeaturePlacementPlotList(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    Map::Terrain::Builder::FeatureParam feature(
        FeatureTypes(luaL_checkinteger(L, 2)), DirectionTypes(-1));
    Map::Terrain::Builder::FeatureCheckOptions options;
    GetFeatureParameters(L, 3, feature, options);
    GameCore::Map::Terrain::PlotIndexArray plots;
    Map::Get().GetTerrainBuilder().GetFeaturePlacementPlotList(plot, feature, options, plots);
    const int size = plots.size();
    bool result = false;
    if (size > 0) {
        lua_createtable(L, size, 0);
        int index = 1;
        auto it = plots.begin();
        const auto end = plots.end();
        for (; it != end; ++it) {
            lua_pushinteger(L, *it);
            lua_rawseti(L, -2, index);
            ++index;
        }
        result = true;
    }
    return result;
}

// Linux XP2 RVA 0x2ccdd40
int32 IMapTerrainBuilder::lGetAdjacentFeatureCount(lua_State* L) {
    lua_State* state = L;
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
    int count = 0;
    if (plot) {
        const auto& map = Context::Globals::GetMap();
        for (int direction = 0; direction < 6; ++direction) {
            const auto location = plot->GetLocation();
            const auto* adjacent = map->GetAdjacentPlot(location, DirectionTypes(direction));
            if (adjacent && adjacent->GetFeatureType() != FeatureTypes(-1)) {
                count += feature == adjacent->GetFeatureType();
            }
        }
    }
    lua_pushinteger(state, count);
    return 1;
}

// Linux XP2 RVA 0x2ccde60
int32 IMapTerrainBuilder::lSetNEOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetNEOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(3), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(3));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(3), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ccdf70
int32 IMapTerrainBuilder::lSetWOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetWOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(1), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(1));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(1), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cce080
int32 IMapTerrainBuilder::lSetNWOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetNWOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(2), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(2));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(2), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cce2d0
int32 IMapTerrainBuilder::lGetRandomNumber(lua_State* L) {
    const int maximum = luaL_checkinteger(L, 1);
    const char* reason = luaL_checklstring(L, 2, nullptr);
    const auto value = Map::Generator::GetRandom().Get(maximum, reason);
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cce4e0
bool IMapTerrainBuilder::GetFeatureParameters(
    lua_State* L, int nextParam, Map::Terrain::Builder::FeatureParam& feature,
    Map::Terrain::Builder::FeatureCheckOptions& options) {
    if (lua_gettop(L) < nextParam || !lua_istable(L, nextParam)) {
        return false;
    }
    bool flag;
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "IgnoreExisting", flag)) {
        options.eIgnoreExistingFeature = flag;
    }
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "CheckMultiTiled", flag)) {
        options.eCheckMultiTiled = flag;
    }
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "DontCheckMultiTiled", flag)) {
        options.eCheckMultiTiled = !flag;
    }
    int value;
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "Direction", value)) {
        feature.eDirection = DirectionTypes(value);
    }
    if (GameCore::Lua::Utility::GetTableNumberOrHashValue(L, nextParam, "Feature", value)) {
        feature.eFeature = FeatureTypes(value);
    }
    return true;
}

} // namespace GameCore::Lua
