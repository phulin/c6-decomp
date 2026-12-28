#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Placement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Lua/IPlayerCities.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd68d0
void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd62e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lGetCapitalCity, 0, "lGetCapitalCity", 0);
    lua_setfield(L, t, "GetCapitalCity");
    hks_pushnamedcclosure(L, lGetOriginalCapitalCity, 0, "lGetOriginalCapitalCity", 0);
    lua_setfield(L, t, "GetOriginalCapitalCity");
    hks_pushnamedcclosure(L, lFindClosest, 0, "lFindClosest", 0);
    lua_setfield(L, t, "FindClosest");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lDestroy, 0, "lDestroy", 0);
    lua_setfield(L, t, "Destroy");
    hks_pushnamedcclosure(L, lIsValidFoundLocation, 0, "lIsValidFoundLocation", 0);
    lua_setfield(L, t, "IsValidFoundLocation");
}

// Linux XP2 RVA 0x2cd6530
int32 IPlayerCities::lMembers(lua_State* L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

// Linux XP2 RVA 0x2cd64a0
int32 IPlayerCities::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    const auto& list = collection->GetList();
    int index = lua_tointeger(L, 2);
    const auto* member = index ? list.NextIndex(&index) : list.BeginIndex(&index);
    if (member) {
        lua_pushinteger(L, index);
        ICity::Push(L, const_cast<City::Instance*>(member));
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd6560
int32 IPlayerCities::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

// Linux XP2 RVA 0x2cd65a0
int32 IPlayerCities::lFindID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    ICity::Push(L, instance->Find(uint(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cd67f0
int32 IPlayerCities::lDestroy(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    if (auto* member = ICity::GetInstance(L, 2, true))
        collection->Destroy(member, true);
    return 0;
}

// Linux XP2 RVA 0x2cd65f0
int32 IPlayerCities::lGetCapitalCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCapitalCity());
    return 1;
}

// Linux XP2 RVA 0x2cd6620
int32 IPlayerCities::lGetOriginalCapitalCity(lua_State* L) {
    const auto* city = GetInstance(L, 1, true)->GetOriginalCapitalCity();
    ICity::Push(L, const_cast<City::Instance*>(city));
    return 1;
}

// Linux XP2 RVA 0x2cd6650
int32 IPlayerCities::lFindClosest(lua_State* L) {
    auto* cities = GetInstance(L, 1, true);
    const int x = lua_tointeger(L, 2);
    const int y = lua_tointeger(L, 3);
    const auto owner = PlayerTypes(luaL_optinteger(L, 4, -1));
    const auto* plot = Context::Globals::GetMap()->GetPlot(x, y);
    if (plot) {
        ICity::Push(L, cities->FindClosest(plot, owner != PlayerTypes::NO_PLAYER, owner));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd6700
int32 IPlayerCities::lCreate(lua_State* L) {
    auto* cities = GetInstance(L, 1, true);
    const int x = luaL_optinteger(L, 2, -1);
    const int y = luaL_optinteger(L, 3, -1);
    if (x >= 0 && y >= 0) {
        City::InitializationParameters parameters;
        parameters.m_bCapital = cities->GetCount() == 0;
        parameters.m_bOriginalCapital = parameters.m_bCapital &&
            Rules::Players::Get().CanSetOriginalCapital(&cities->GetPlayer(), nullptr);
        auto* city = cities->Create(parameters, x, y, nullptr);
        ICity::Push(L, city);
    } else {
        ICity::Push(L, nullptr);
    }
    return 1;
}

// Linux XP2 RVA 0x2cd6840
int32 IPlayerCities::lIsValidFoundLocation(lua_State* L) {
    auto* cities = GetInstance(L, 1, true);
    const int x = luaL_optinteger(L, 2, -1);
    const int y = luaL_optinteger(L, 3, -1);
    lua_pushboolean(L, x >= 0 && y >= 0 &&
        int(City::Placement::IsValidFoundLocation(cities->GetPlayer().GetID(), x, y)) == 1);
    return 1;
}

} // namespace GameCore::Lua
