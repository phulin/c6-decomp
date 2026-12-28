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

// Linux XP2 RVA 0x278b240
const char * IGameNationalParks::GetTypeName() { return "CacheGameNationalParks"; }

// Linux XP2 RVA 0x27954e0
void IGameNationalParks::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x2795640
int32 IGameNationalParks::lIsNationalPark(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr) && instance->IsNationalPark(plotCoord));
    return 1;
}

} // namespace GameCore::Cache::Lua
