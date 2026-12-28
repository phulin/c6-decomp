#include "Lua/Table.inl"
#include "Lua/Table.hpp"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Lua/IGameNationalParks.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/NationalParks.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameNationalParks.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x2795470
void IGameNationalParks::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.cpp",
            28, 51, 0) IGameNationalParks());
    }
}

// Linux XP2 RVA 0x27954f0
void IGameNationalParks::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsNationalPark, 0, "lIsNationalPark", 0);
    lua_setfield(L, t, "IsNationalPark");
    hks_pushnamedcclosure(L, lGetNationalParkName, 0, "lGetNationalParkName", 0);
    lua_setfield(L, t, "GetNationalParkName");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lGetAtIndex, 0, "lGetAtIndex", 0);
    lua_setfield(L, t, "GetAtIndex");
    hks_pushnamedcclosure(L, lGetAtLocation, 0, "lGetAtLocation", 0);
    lua_setfield(L, t, "GetAtLocation");
    hks_pushnamedcclosure(L, lGetPossibleParkTiles, 0, "lGetPossibleParkTiles", 0);
    lua_setfield(L, t, "GetPossibleParkTiles");
    hks_pushnamedcclosure(L, lEnumerateNationalParks, 0, "lEnumerateNationalParks", 0);
    lua_setfield(L, t, "EnumerateNationalParks");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27957a0
int32 IGameNationalParks::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetCount());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27956d0
int32 IGameNationalParks::lGetNationalParkName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
        lua_pushstring(L, instance->GetNationalParkName(plotCoord).toUTF8());
        return 1;
    }
    lua_pushstring(L, "");
    return 1;
}

// Linux XP2 RVA 0x27958c0
int32 IGameNationalParks::lGetPossibleParkTiles(lua_State * L) {
    int result;
    int result2;
    auto* instance = GetInstance(L, 1, true);
    auto possibleParks = instance->GetPossibleParks(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
    lua_createtable(L, possibleParks.size() * 4 + 0, 0);
    auto* begin2 = possibleParks.begin();
    auto* end2 = possibleParks.end();
    int i2 = 1;
    int * it2 = begin2;
    while (end2 != it2) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto* plot = map.GetPlot(*it2);
        if (plot) {
            lua_pushinteger(L, *it2);
            lua_rawseti(L, -2, i2);
            auto& map2 = GameCore::Cache::Context::GetMap();
            auto* adjacentPlot = map2.GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(5));
            if (adjacentPlot) {
                lua_pushinteger(L, adjacentPlot->GetIndex());
                lua_rawseti(L, -2, i2 + 1);
            }
            auto& map3 = GameCore::Cache::Context::GetMap();
            auto* adjacentPlot2 = map3.GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(0));
            if (adjacentPlot2) {
                lua_pushinteger(L, adjacentPlot2->GetIndex());
                lua_rawseti(L, -2, (adjacentPlot ? i2 + 2 : i2 + 1));
            }
            if (adjacentPlot) {
                auto& map4 = GameCore::Cache::Context::GetMap();
                auto* adjacentPlot3 = map4.GetAdjacentPlot(adjacentPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(0));
                if (adjacentPlot3) {
                    lua_pushinteger(L, adjacentPlot3->GetIndex());
                    lua_rawseti(L, -2, (adjacentPlot2 ? (adjacentPlot ? i2 + 2 : i2 + 1) + 1 : (adjacentPlot ? i2 + 2 : i2 + 1)));
                }
                result = (adjacentPlot3 ? (adjacentPlot2 ? (adjacentPlot ? i2 + 2 : i2 + 1) + 1 : (adjacentPlot ? i2 + 2 : i2 + 1)) + 1 : (adjacentPlot2 ? (adjacentPlot ? i2 + 2 : i2 + 1) + 1 : (adjacentPlot ? i2 + 2 : i2 + 1)));
            } else {
                result = (adjacentPlot2 ? (adjacentPlot ? i2 + 2 : i2 + 1) + 1 : (adjacentPlot ? i2 + 2 : i2 + 1));
            }
            result2 = result;
        } else {
            result2 = i2;
        }
        i2 = result2;
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x2795640
int32 IGameNationalParks::lIsNationalPark(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr) && instance->IsNationalPark(plotCoord));
    return 1;
}

} // namespace GameCore::Cache::Lua
