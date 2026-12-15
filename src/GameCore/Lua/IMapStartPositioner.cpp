#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccca40
GameCore::Map::StartPositioner* IMapStartPositioner::GetInstance(lua_State* L, int) {
    return &ScriptMapBindings::Get(L).map.world.GetStartPositioner();
}

// Linux XP2 RVA 0x2ccca50
void IMapStartPositioner::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lDivideMapIntoMajorRegions, "DivideMapIntoMajorRegions");
    RegisterMethod(L, lDivideMapIntoMinorRegions, "DivideMapIntoMinorRegions");
    RegisterMethod(L, lMarkMajorRegionUsed, "MarkMajorRegionUsed");
    RegisterMethod(L, lGetNumMajorCivStarts, "GetNumMajorCivStarts");
    RegisterMethod(L, lGetNumMinorCivStarts, "GetNumMinorCivStarts");
    RegisterMethod(L, lGetMajorCivStartInfo, "GetMajorCivStartInfo");
    RegisterMethod(L, lGetMinorCivStartInfo, "GetMinorCivStartInfo");
    RegisterMethod(L, lGetMajorCivStartPlots, "GetMajorCivStartPlots");
    RegisterMethod(L, lGetMinorCivStartPlots, "GetMinorCivStartPlots");
    RegisterMethod(L, lGetPlotFertility, "GetPlotFertility");
    RegisterMethod(L, lGetTotalOceanStartCandidates, "GetTotalOceanStartCandidates");
    RegisterMethod(L, lPlaceOceanStartCivs, "PlaceOceanStartCivs");
    RegisterMethod(L, lGetOceanStartTile, "GetOceanStartTile");
}

namespace {
using Regions = GameCore::Map::StartPositioner::Regions;

GameCore::Map::StartPositioner& liveStarts(lua_State* L) {
    auto& world = ScriptMapBindings::Get(L).map.world;
    auto& starts = world.GetStartPositioner();
    if (!starts.fresh_water) {
        starts.fresh_water = [&world](const auto& plot) {
            return world.View(plot.index).IsFreshWater();
        };
    }
    return starts;
}

int totalPlots(const Simulation::Terrain::Boundaries& bounds) {
    return int((unsigned(bounds.north) + 1 - bounds.south) * (unsigned(bounds.east) + 1 - bounds.west));
}

int pushStartInfo(lua_State* L, const Regions& regions, int index) {
    if (std::size_t(index) >= regions.size()) return 0;
    const auto& region = regions[index];
    const auto bounds = region.GetBoundaries();
    lua_createtable(L, 0, 3);
    auto field = [&](const char* key, int value) {
        lua_pushstring(L, key);
        lua_pushinteger(L, value);
        lua_rawset(L, -3);
    };
    field("ContinentType", region.GetContinentType());
    field("LandmassID", region.GetLandmassID());
    field("Fertility", int(region.GetFertility()));
    field("TotalPlots", totalPlots(bounds));
    field("WestEdge", bounds.west);
    field("EastEdge", bounds.east);
    field("NorthEdge", bounds.north);
    field("SouthEdge", bounds.south);
    return 1;
}

int pushStartPlots(lua_State* L, const Regions& regions, int index) {
    if (std::size_t(index) >= regions.size()) return 0;
    const auto& region = regions[index];
    const auto bounds = region.GetBoundaries();
    const int continent = region.GetContinentType(), landmass = region.GetLandmassID();
    lua_createtable(L, totalPlots(bounds), 0);
    const auto& world = ScriptMapBindings::Get(L).map.world;
    int next = 1;
    for (int y = bounds.south; y <= bounds.north; ++y) {
        for (int x = bounds.west; x <= bounds.east; ++x) {
            const auto* plot = world.grid.GetPlot(x, y);
            if (!plot) continue;
            const auto view = world.View(plot->index);
            if (view.tile().GetContinentType() != continent) continue;
            const auto* mass = view.GetLandmass();
            if (!mass || mass->GetID() != landmass) continue;
            lua_pushinteger(L, plot->GetIndex(world.grid));
            lua_rawseti(L, -2, next++);
        }
    }
    return 1;
}
} // namespace

// Linux XP2 RVA 0x2cccb70
int32_t IMapStartPositioner::lDivideMapIntoMajorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    const auto major = std::uint32_t(luaL_checkinteger(L, 2));
    const auto minor = std::uint32_t(luaL_checkinteger(L, 3));
    const bool largest = lua_toboolean(L, 4);
    liveStarts(L).DivideMapIntoMajorRegions(count, major, minor, largest);
    return 0;
}

// Linux XP2 RVA 0x2cccbf0
int32_t IMapStartPositioner::lDivideMapIntoMinorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    liveStarts(L).DivideMapIntoMinorRegions(count);
    return 0;
}

// Linux XP2 RVA 0x2cccc20
int32_t IMapStartPositioner::lMarkMajorRegionUsed(lua_State* L) {
    const int index = int(luaL_checkinteger(L, 1));
    auto* starts = GetInstance(L, 1);
    if (std::size_t(index) >= starts->GetMajorStartRegions().size())
        return luaL_error(L, "Invalid major start index.");
    starts->MarkMajorRegionUsed(index);
    return 0;
}

// Linux XP2 RVA 0x2cccc50
int32_t IMapStartPositioner::lGetNumMajorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1)->GetMajorStartRegions().size()));
    return 1;
}

// Linux XP2 RVA 0x2cccc90
int32_t IMapStartPositioner::lGetNumMinorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1)->GetMinorStartRegions().size()));
    return 1;
}

// Linux XP2 RVA 0x2ccccd0
int32_t IMapStartPositioner::lGetMajorCivStartInfo(lua_State* L) {
    const int index = int(lua_tointeger(L, 1));
    return pushStartInfo(L, GetInstance(L, 1)->GetMajorStartRegions(), index);
}

// Linux XP2 RVA 0x2cccee0
int32_t IMapStartPositioner::lGetMinorCivStartInfo(lua_State* L) {
    const int index = int(lua_tointeger(L, 1));
    return pushStartInfo(L, GetInstance(L, 1)->GetMinorStartRegions(), index);
}

// Linux XP2 RVA 0x2ccd0f0
int32_t IMapStartPositioner::lGetMajorCivStartPlots(lua_State* L) {
    const int index = int(lua_tointeger(L, 1));
    return pushStartPlots(L, GetInstance(L, 1)->GetMajorStartRegions(), index);
}

// Linux XP2 RVA 0x2ccd280
int32_t IMapStartPositioner::lGetMinorCivStartPlots(lua_State* L) {
    const int index = int(lua_tointeger(L, 1));
    return pushStartPlots(L, GetInstance(L, 1)->GetMinorStartRegions(), index);
}

// Linux XP2 RVA 0x2ccd410
int32_t IMapStartPositioner::lGetPlotFertility(lua_State* L) {
    const int index = int(lua_tointeger(L, 1));
    const auto* plot = ScriptMapBindings::Get(L).map.world.grid.GetPlot(index);
    const int region = int(luaL_checkinteger(L, 2));
    const bool penalize = lua_toboolean(L, 3);
    if (!plot) return luaL_error(L, "Invalid fertility plot.");
    auto& starts = liveStarts(L);
    if (region == int(starts.GetMajorStartRegions().size()))
        return luaL_error(L, "Invalid fertility region.");
    lua_pushinteger(L, starts.GetPlotFertility(*plot, region, penalize));
    return 1;
}

// Linux XP2 RVA 0x2ccd490
int32_t IMapStartPositioner::lGetTotalOceanStartCandidates(lua_State* L) {
    const bool reduced = lua_toboolean(L, 1);
    lua_pushinteger(L, GetInstance(L, 1)->GetTotalOceanStartCandidates(reduced));
    return 1;
}

// Linux XP2 RVA 0x2ccd4e0
int32_t IMapStartPositioner::lPlaceOceanStartCivs(lua_State* L) {
    const bool reduced = lua_toboolean(L, 1);
    const int count = int(luaL_checkinteger(L, 2));
    if (count <= 0) return 0;

    std::vector<int> land;
    if (lua_type(L, 3) == detail::table) {
        const auto length = lua_objlen(L, 3);
        for (std::size_t i = 1; i <= length; ++i) {
            lua_rawgeti(L, 3, int(i));
            land.push_back(int(lua_tointeger(L, -1)));
            lua_settop(L, -2);
        }
    }
    lua_pushinteger(L, GetInstance(L, 1)->PlaceOceanStartCivs(reduced, count, land));
    return 1;
}

// Linux XP2 RVA 0x2ccd610
int32_t IMapStartPositioner::lGetOceanStartTile(lua_State* L) {
    const int index = int(luaL_checkinteger(L, 1));
    auto* starts = GetInstance(L, 1);
    if (std::size_t(index) >= starts->ocean.size())
        return luaL_error(L, "Invalid ocean start index.");
    lua_pushinteger(L, starts->GetOceanStartTile(index));
    return 1;
}

// Linux XP2 RVA 0x2ce93e0
const char* IMapStartPositioner::GetInstanceName() { return "StartPositioner"; }

} // namespace GameCore::Lua
