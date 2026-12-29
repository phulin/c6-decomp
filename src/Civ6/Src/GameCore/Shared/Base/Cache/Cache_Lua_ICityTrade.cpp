#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityTrade.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityTrade_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277f830
void ICityTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityTrade.cpp"),
            27, 51, 0) ICityTrade());
    }
}

// Linux XP2 RVA 0x277f8b0
void ICityTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lHasActiveTradingPost, 0, "lHasActiveTradingPost", 0);
    lua_setfield(L, t, "HasActiveTradingPost");
    hks_pushnamedcclosure(L, lHasInactiveTradingPost, 0, "lHasInactiveTradingPost", 0);
    lua_setfield(L, t, "HasInactiveTradingPost");
    hks_pushnamedcclosure(L, lGetOutgoingRoutes, 0, "lGetOutgoingRoutes", 0);
    lua_setfield(L, t, "GetOutgoingRoutes");
    hks_pushnamedcclosure(L, lGetIncomingRoutes, 0, "lGetIncomingRoutes", 0);
    lua_setfield(L, t, "GetIncomingRoutes");
    hks_pushnamedcclosure(L, lHasTradeRouteFrom, 0, "lHasTradeRouteFrom", 0);
    lua_setfield(L, t, "HasTradeRouteFrom");
}

// Linux XP2 RVA 0x277f9d0
int32 ICityTrade::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x277fa00
int32 ICityTrade::lGetOutgoingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    eastl::vector<CityTrade::Reflection::CityRouteInfo1, eastl::allocator> routes;
    trade->GetOutgoingRoutes(routes);
    lRoutesHelper(L, routes);
    return 1;
}

// Linux XP2 RVA 0x277fa70
int32 ICityTrade::lGetIncomingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    eastl::vector<CityTrade::Reflection::CityRouteInfo1, eastl::allocator> routes;
    trade->GetIncomingRoutes(routes);
    lRoutesHelper(L, routes);
    return 1;
}

// Linux XP2 RVA 0x277fae0
int32 ICityTrade::lHasTradeRouteFrom(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    eastl::vector<CityTrade::Reflection::CityRouteInfo1, eastl::allocator> routes;
    trade->GetIncomingRoutes(routes);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    bool found = false;
    for (const auto& route : routes) {
        if (route.m_kOriginCity.GetPlayer() == player) {
            found = true;
            break;
        }
    }
    lua_pushboolean(L, found);
    return 1;
}

// Linux XP2 RVA 0x277fbc0
int32 ICityTrade::lRoutesHelper(lua_State* L, const eastl::vector<CityTrade::Reflection::CityRouteInfo1, eastl::allocator>& routes) {
    lua_createtable(L, routes.size(), 0);
    int index = 1;
    for (const auto& route : routes) {
        lua_createtable(L, 0, 8);
        lua_pushinteger(L, static_cast<int>(route.m_kOriginCity.GetPlayer()));
        lua_setfield(L, -2, "OriginCityPlayer");
        lua_pushinteger(L, route.m_kOriginCity.GetID());
        lua_setfield(L, -2, "OriginCityID");
        lua_pushinteger(L, static_cast<int>(route.m_kDestinationCity.GetPlayer()));
        lua_setfield(L, -2, "DestinationCityPlayer");
        lua_pushinteger(L, route.m_kDestinationCity.GetID());
        lua_setfield(L, -2, "DestinationCityID");
        lua_pushinteger(L, static_cast<int>(route.m_kTraderUnit.GetPlayer()));
        lua_setfield(L, -2, "TraderUnitPlayer");
        lua_pushinteger(L, route.m_kTraderUnit.GetID());
        lua_setfield(L, -2, "TraderUnitID");
        lRouteYieldsHelper(L, route.m_axOriginYields);
        lua_setfield(L, -2, "OriginYields");
        lRouteYieldsHelper(L, route.m_axDestinationYields);
        lua_setfield(L, -2, "DestinationYields");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x277fd90
int32 ICityTrade::lRouteYieldsHelper(lua_State* L, const eastl::vector<FixedPointT<8>, eastl::allocator>& yields) {
    lua_createtable(L, yields.size(), 0);
    for (int i = 0; i < static_cast<int>(yields.size()); ++i) {
        const int row = i + 1;
        lua_createtable(L, 0, 2);
        lua_pushnumber(L, yields[i].AsFloat());
        lua_setfield(L, -2, "Amount");
        lua_pushinteger(L, i);
        lua_setfield(L, -2, "YieldIndex");
        lua_rawseti(L, -2, row);
    }
    return 1;
}

// Linux XP2 RVA 0x277f8a0
void ICityTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
