#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "GetCapitalCity", lGetCapitalCity);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalCapitalCity", lGetOriginalCapitalCity);
    GameCore::Lua::detail::setMethod(L, t, "FindClosest", lFindClosest);
    GameCore::Lua::detail::setMethod(L, t, "Create", lCreate);
    GameCore::Lua::detail::setMethod(L, t, "Destroy", lDestroy);
    GameCore::Lua::detail::setMethod(L, t, "IsValidFoundLocation", lIsValidFoundLocation);
}

// Linux XP2 RVA 0x2cd64a0
int32_t IPlayerCities::lMembersAux(lua_State* L) {
    auto* cities = GetInstance(L, 1);
    int cursor = lua_tointeger(L, 2);
    if (cursor < 0) cursor = 0;
    auto* city = cursor ? cities->NextIndex(cursor) : cities->BeginIndex(cursor);
    if (!city) return 0;
    lua_pushinteger(L, cursor);
    ICity::Push(L, const_cast<City::Instance*>(city));
    return 2;
}

// Linux XP2 RVA 0x2cd6530
int32_t IPlayerCities::lMembers(lua_State* L) {
    lua_pushvalue(L, detail::globals - 1);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

// Linux XP2 RVA 0x2cd6560
int32_t IPlayerCities::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->Size());
    return 1;
}

// Linux XP2 RVA 0x2cd65a0
int32_t IPlayerCities::lFindID(lua_State* L) {
    auto* cities = GetInstance(L, 1);
    const auto* city = Simulation::TeleportOperations::FindCity(*cities, lua_tointeger(L, 2));
    ICity::Push(L, const_cast<City::Instance*>(city));
    return 1;
}

// Linux XP2 RVA 0x2cd65f0
int32_t IPlayerCities::lGetCapitalCity(lua_State* L) {
    const auto& player = GetInstance(L, 1)->GetPlayer();
    const auto& world = ScriptMapBindings::Get(L).map.world.build.game;
    const auto* city = Simulation::Elimination::World::GetCapitalCity(player, world, player.GetID());
    ICity::Push(L, const_cast<City::Instance*>(city));
    return 1;
}

// Linux XP2 RVA 0x2cd6620
int32_t IPlayerCities::lGetOriginalCapitalCity(lua_State* L) {
    const auto owner = GetInstance(L, 1)->GetPlayer().GetID();
    ICity::Push(L, ScriptMapBindings::Get(L).map.world.build.game.EditOriginalCapitalCity(owner));
    return 1;
}

// Linux XP2 RVA 0x2cd6650
int32_t IPlayerCities::lFindClosest(lua_State* L) {
    const auto owner = GetInstance(L, 1)->GetPlayer().GetID();
    const int x = lua_tointeger(L, 2);
    const int y = lua_tointeger(L, 3);
    const int prefer = luaL_optinteger(L, 4, -1);
    auto& map = ScriptMapBindings::Get(L).map;
    const auto* plot = map.GetPlot(x, y);
    if (!plot) return 0;
    ICity::Push(L, map.world.GetTerrainBuilder().world.FindClosest(owner, *plot, prefer != -1, prefer));
    return 1;
}

// Linux XP2 RVA 0x2cd6700
int32_t IPlayerCities::lCreate(lua_State* L) {
    auto* cities = GetInstance(L, 1);
    const int x = luaL_optinteger(L, 2, -1);
    const int y = luaL_optinteger(L, 3, -1);
    City::Instance* city = nullptr;
    if (x >= 0 && y >= 0) {
        auto& world = ScriptMapBindings::Get(L).map.world.build.game;
        const auto owner = cities->GetPlayer().GetID();
        Simulation::FoundCity::Parameters params;
        params.capital = cities->Size() == 0;
        params.original_capital = params.capital && world.CanSetOriginalCapital(owner);
        city = world.Create(owner, params, {x, y}, false);
    }
    ICity::Push(L, city);
    return 1;
}

// Linux XP2 RVA 0x2cd67f0
int32_t IPlayerCities::lDestroy(lua_State* L) {
    auto* cities = GetInstance(L, 1);
    auto* city = ICity::GetInstance(L, 2);
    if (!city || !std::ranges::any_of(cities->cities, [city](const auto& row) { return &row.second == city; }))
        return 0;
    auto* transfers = ScriptMapBindings::Get(L).map.world.build.game.transfers;
    if (!transfers) return luaL_error(L, "City transfers are not bound.");
    transfers->Destroy(city, true);
    return 0;
}

// Linux XP2 RVA 0x2cd6840
int32_t IPlayerCities::lIsValidFoundLocation(lua_State* L) {
    const auto owner = GetInstance(L, 1)->GetPlayer().GetID();
    const int x = luaL_optinteger(L, 2, -1);
    const int y = luaL_optinteger(L, 3, -1);
    auto& world = ScriptMapBindings::Get(L).map.world.build.game;
    lua_pushboolean(L, x >= 0 && y >= 0 && world.IsValidFoundLocation(owner, x, y));
    return 1;
}

// Linux XP2 RVA 0x2cd61f0
const char* IPlayerCities::GetTypeName() { return "PlayerCities"; }

// Linux XP2 RVA 0x2cd68d0
void IPlayerCities::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
