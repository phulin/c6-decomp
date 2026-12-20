#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb24f0
void IFreeCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb2500
int32 IFreeCities::lGetIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}

// Linux XP2 RVA 0x2cb2510
int32 IFreeCities::lGetX(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}

// Linux XP2 RVA 0x2cb2520
int32 IFreeCities::lGetY(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}

// Linux XP2 RVA 0x2cb2530
int32 IFreeCities::lGetUrbanDefenses(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}

// Linux XP2 RVA 0x2cb2710
const char * IFreeCities::GetTypeName() { return "FreeCities"; }

// Linux XP2 RVA 0x2cb2330
void IFreeCities::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetIndex, 0, "lGetIndex", 0);
    lua_setfield(L, t, "GetIndex");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetPlot, 0, "lGetPlot", 0);
    lua_setfield(L, t, "GetPlot");
    hks_pushnamedcclosure(L, lGetUrbanDefenses, 0, "lGetUrbanDefenses", 0);
    lua_setfield(L, t, "GetUrbanDefenses");
}

// Linux XP2 RVA 0x2cb2450
int32 IFreeCities::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2cb2480
int32 IFreeCities::lGetPlot(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto* plot = Context::Globals::GetMap()->GetPlot(city->GetLocation());
    if (!plot) return 0;
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
    return 1;
}

} // namespace GameCore::Lua
