#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IUnitRockBand.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IUnitRockBand.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4710
void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27b48f0
const char * IUnitRockBand::GetTypeName() { return "CacheUnitRockBand"; }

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

// Linux XP2 RVA 0x27b4750
int32 IUnitRockBand::lGetAlbumSales(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::GetAlbumSales);
}

// Linux XP2 RVA 0x27b4720
int32 IUnitRockBand::lGetRockBandLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::GetRockBandLevel);
}

// Linux XP2 RVA 0x27b4730
int32 IUnitRockBand::lIsMaxLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::IsMaxLevel);
}

// Linux XP2 RVA 0x27b4740
int32 IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::IsMaxPromotions);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4500
int32 IUnitRockBand::lGetUnit(lua_State * L) {
    GameCore::Cache::Lua::IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

} // namespace GameCore::Cache::Lua
