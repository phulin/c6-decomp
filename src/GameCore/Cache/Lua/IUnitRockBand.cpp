#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IUnitRockBand.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IUnitRockBand.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27b43c0
void IUnitRockBand::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetRockBandLevel, 0, "lGetRockBandLevel", 0);
    lua_setfield(L, t, "GetRockBandLevel");
    hks_pushnamedcclosure(L, lIsMaxLevel, 0, "lIsMaxLevel", 0);
    lua_setfield(L, t, "IsMaxLevel");
    hks_pushnamedcclosure(L, lIsMaxPromotions, 0, "lIsMaxPromotions", 0);
    lua_setfield(L, t, "IsMaxPromotions");
    hks_pushnamedcclosure(L, lGetAlbumSales, 0, "lGetAlbumSales", 0);
    lua_setfield(L, t, "GetAlbumSales");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {









} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4500
int32 IUnitRockBand::lGetUnit(lua_State * L) {
    GameCore::Cache::Lua::IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4530
int32 IUnitRockBand::lGetActivationHighlightPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = luaL_optinteger(L, 2, -1);
    GameCore::Cache::Unit::PlotList plots;
    instance->GetActivationPlots(plots, value);
    if (plots.size() > 0) {
        lua_createtable(L, plots.size(), 0);
        for (uint i = 0; i < plots.size(); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4620
int32 IUnitRockBand::lGetAreaHighlightPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Unit::PlotList plots;
    instance->GetAreaHighlightPlots(plots);
    if (plots.size() > 0) {
        lua_createtable(L, plots.size(), 0);
        for (uint i = 0; i < plots.size(); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
