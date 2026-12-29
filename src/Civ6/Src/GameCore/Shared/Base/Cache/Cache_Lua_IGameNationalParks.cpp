#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2795470
void IGameNationalParks::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGameNationalParks.cpp"),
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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2795ae0
int32 IGameNationalParks::lEnumerateNationalParks(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto count = instance->GetCount();
    auto parks = ::Lua::Table::Create(L, count, 0);
    int next = 1;
    for (int i = 0; i < count; ++i) {
        const auto* park = instance->GetAtIndex(i);
        if (park) {
            auto plots = ::Lua::Table::Create(L, static_cast<uint>(park->m_aPlotIndices.size()), 0);
            int k = 1;
            for (auto plot : park->m_aPlotIndices) {
                plots.SetField<unsigned int>(k, static_cast<unsigned int>(plot));
                ++k;
            }
            auto entry = ::Lua::Table::Create(L, 0, 4);
            entry["Name"] = park->m_szName.c_str();
            entry["Founder"] = static_cast<int>(park->m_eFounder);
            entry["Plots"] = plots;
            parks.SetField<::Lua::Table>(next, entry);
            ++next;
        }
    }
    parks.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/src/String/Base.inl"
#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2795db0 leaves the plot list at the top of the stack.
static void PushPark(lua_State* L, const GameCore::GameNationalParks::Reflection::ParkData1* park) {
    lua_createtable(L, 0, 4);
    lua_pushinteger(L, static_cast<int>(park->m_eFounder));
    lua_setfield(L, -2, "Founder");
    lua_pushinteger(L, park->m_iTurnFounded);
    lua_setfield(L, -2, "TurnFounded");
    Localization::String name(park->m_szName.c_str());
    lua_pushstring(L, name.toUTF8());
    lua_setfield(L, -2, "Name");
    lua_createtable(L, park->m_aPlotIndices.size(), 0);
    int index = 1;
    for (auto plot : park->m_aPlotIndices) {
        lua_pushinteger(L, plot);
        lua_rawseti(L, -2, index++);
    }
}

int32 IGameNationalParks::lGetAtIndex(lua_State* L) {
    auto parks = GetInstance(L, 1, true);
    const auto park = parks->GetAtIndex(lua_tointeger(L, 2));
    if (!park) return 0;
    PushPark(L, park);
    return 1;
}

int32 IGameNationalParks::lGetAtLocation(lua_State* L) {
    auto parks = GetInstance(L, 1, true);
    PlotCoord plot;
    if (!GameCore::Lua::IMapPlot::GetPlotLocation(L, &plot, 2, 0, nullptr)) return 0;
    const auto park = parks->GetAtLocation(plot);
    if (!park) return 0;
    PushPark(L, park);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
