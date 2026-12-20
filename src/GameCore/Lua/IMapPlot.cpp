#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Lua {
namespace {
GameCore::Map::Area::Instance* scriptArea(lua_State* L, const Simulation::PlotViews::Area* area) {
    return area ? ScriptMapBindings::Get(L).map.world.EditAreas().Get(area->first) : nullptr;
}
} // namespace

// Linux XP2 RVA 0x2cc6bf0
void IMapPlot::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsNone", lIsNone);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "IsAt", lIsAt);
    GameCore::Lua::detail::setMethod(L, t, "GetIndex", lGetIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetArea", lGetArea);
    GameCore::Lua::detail::setMethod(L, t, "GetAreaID", lGetAreaID);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "IsOwned", lIsOwned);
    GameCore::Lua::detail::setMethod(L, t, "IsFlatlands", lIsFlatlands);
    GameCore::Lua::detail::setMethod(L, t, "IsHills", lIsHills);
    GameCore::Lua::detail::setMethod(L, t, "IsOpenGround", lIsOpenGround);
    GameCore::Lua::detail::setMethod(L, t, "IsRoughGround", lIsRoughGround);
    GameCore::Lua::detail::setMethod(L, t, "IsMountain", lIsMountain);
    GameCore::Lua::detail::setMethod(L, t, "IsCanyon", lIsCanyon);
    GameCore::Lua::detail::setMethod(L, t, "IsRiver", lIsRiver);
    GameCore::Lua::detail::setMethod(L, t, "IsWater", lIsWater);
    GameCore::Lua::detail::setMethod(L, t, "IsShallowWater", lIsShallowWater);
    GameCore::Lua::detail::setMethod(L, t, "IsLake", lIsLake);
    GameCore::Lua::detail::setMethod(L, t, "IsFreshWater", lIsFreshWater);
    GameCore::Lua::detail::setMethod(L, t, "IsImpassable", lIsImpassable);
    GameCore::Lua::detail::setMethod(L, t, "IsNaturalWonder", lIsNaturalWonder);
    GameCore::Lua::detail::setMethod(L, t, "IsStartingPlot", lIsStartingPlot);
    GameCore::Lua::detail::setMethod(L, t, "GetWorkerCount", lGetWorkerCount);
    GameCore::Lua::detail::setMethod(L, t, "IsCity", lIsCity);
    GameCore::Lua::detail::setMethod(L, t, "IsUnit", lIsUnit);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitCount", lGetUnitCount);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverAdjacent", lIsRiverAdjacent);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverSide", lIsRiverSide);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverConnection", lIsRiverConnection);
    GameCore::Lua::detail::setMethod(L, t, "IsNEOfRiver", lIsNEOfRiver);
    GameCore::Lua::detail::setMethod(L, t, "IsWOfRiver", lIsWOfRiver);
    GameCore::Lua::detail::setMethod(L, t, "IsNWOfRiver", lIsNWOfRiver);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverEFlowDirection", lGetRiverEFlowDirection);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverSEFlowDirection", lGetRiverSEFlowDirection);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverSWFlowDirection", lGetRiverSWFlowDirection);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverCrossingCount", lGetRiverCrossingCount);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverCrossing", lIsRiverCrossing);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverCrossingToPlot", lIsRiverCrossingToPlot);
    GameCore::Lua::detail::setMethod(L, t, "IsRiverCrossingFlowClockwise", lIsRiverCrossingFlowClockwise);
    GameCore::Lua::detail::setMethod(L, t, "IsNEOfCliff", lIsNEOfCliff);
    GameCore::Lua::detail::setMethod(L, t, "IsWOfCliff", lIsWOfCliff);
    GameCore::Lua::detail::setMethod(L, t, "IsNWOfCliff", lIsNWOfCliff);
    GameCore::Lua::detail::setMethod(L, t, "IsCoastalLand", lIsCoastalLand);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceType", lGetResourceType);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceTypeHash", lGetResourceTypeHash);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceCount", lGetResourceCount);
    GameCore::Lua::detail::setMethod(L, t, "GetRouteType", lGetRouteType);
    GameCore::Lua::detail::setMethod(L, t, "IsRoute", lIsRoute);
    GameCore::Lua::detail::setMethod(L, t, "IsRoutePillaged", lIsRoutePillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetFeatureType", lGetFeatureType);
    GameCore::Lua::detail::setMethod(L, t, "HasFeatureBeenAdded", lHasFeatureBeenAdded);
    GameCore::Lua::detail::setMethod(L, t, "GetFeature", lGetFeature);
    GameCore::Lua::detail::setMethod(L, t, "GetTerrainType", lGetTerrainType);
    GameCore::Lua::detail::setMethod(L, t, "GetTerrainClassType", lGetTerrainClassType);
    GameCore::Lua::detail::setMethod(L, t, "GetImprovementType", lGetImprovementType);
    GameCore::Lua::detail::setMethod(L, t, "IsImprovementPillaged", lIsImprovementPillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetImprovementOwner", lGetImprovementOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictType", lGetDistrictType);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictID", lGetDistrictID);
    GameCore::Lua::detail::setMethod(L, t, "IsInternalOnlyDistrict", lIsInternalOnlyDistrict);
    GameCore::Lua::detail::setMethod(L, t, "GetWonderType", lGetWonderType);
    GameCore::Lua::detail::setMethod(L, t, "IsWonderComplete", lIsWonderComplete);
    GameCore::Lua::detail::setMethod(L, t, "GetAirUnits", lGetAirUnits);
    GameCore::Lua::detail::setMethod(L, t, "IsAdjacentToArea", lIsAdjacentToArea);
    GameCore::Lua::detail::setMethod(L, t, "SharesAdjacentArea", lSharesAdjacentArea);
    GameCore::Lua::detail::setMethod(L, t, "IsAdjacentToLand", lIsAdjacentToLand);
    GameCore::Lua::detail::setMethod(L, t, "IsAdjacentToShallowWater", lIsAdjacentToShallowWater);
    GameCore::Lua::detail::setMethod(L, t, "IsCoastalLand", lIsCoastalLand);
    GameCore::Lua::detail::setMethod(L, t, "GetNearestLandArea", lGetNearestLandArea);
    GameCore::Lua::detail::setMethod(L, t, "GetNearestLandPlot", lGetNearestLandPlot);
    GameCore::Lua::detail::setMethod(L, t, "IsAdjacentOwned", lIsAdjacentOwned);
    GameCore::Lua::detail::setMethod(L, t, "IsAdjacentPlayer", lIsAdjacentPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetContinentType", lGetContinentType);
    GameCore::Lua::detail::setMethod(L, t, "GetYield", lGetYield);
    GameCore::Lua::detail::setMethod(L, t, "IsChokepoint", lIsChokepoint);
    GameCore::Lua::detail::setMethod(L, t, "IsValidFoundLocation", lIsValidFoundLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetMovementCost", lGetMovementCost);
    GameCore::Lua::detail::setMethod(L, t, "GetDefenseModifier", lGetDefenseModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetAppeal", lGetAppeal);
    GameCore::Lua::detail::setMethod(L, t, "GetAdjacencyYield", lGetAdjacencyYield);
    GameCore::Lua::detail::setMethod(L, t, "CanHaveDistrict", lCanHaveDistrict);
    GameCore::Lua::detail::setMethod(L, t, "CanHaveWonder", lCanHaveWonder);
    GameCore::Lua::detail::setMethod(L, t, "GetAdjacencyBonusType", lGetAdjacencyBonusType);
    GameCore::Lua::detail::setMethod(L, t, "GetAdjacencyBonusTooltip", lGetAdjacencyBonusTooltip);
    GameCore::Lua::detail::setMethod(L, t, "IsNationalPark", lIsNationalPark);
    GameCore::Lua::detail::setMethod(L, t, "GetNationalParkName", lGetNationalParkName);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    if (GameCore::Scripting::Manager::IsGameCoreState(L)) {
        GameCore::Lua::detail::setMethod(L, t, "SetOwner", lSetOwner);
        GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
    }
}

// XP2 pending 0x2cc7bc0
int32_t IMapPlot::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2cc7bc0: push   rbx
    0x2cc7bc1: mov    rbx,rdi
    0x2cc7bc4: xor    esi,esi
    0x2cc7bc6: mov    edx,0x1
    0x2cc7bcb: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7bd0: xor    esi,esi
    0x2cc7bd2: test   rax,rax
    0x2cc7bd5: sete   sil
    0x2cc7bd9: mov    rdi,rbx
    0x2cc7bdc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7be1: mov    eax,0x1
    0x2cc7be6: pop    rbx
    0x2cc7be7: ret
    */
    xp2::unimplemented(0x2cc7bc0);
}

// Linux XP2 RVA 0x2cc7bf0
int32_t IMapPlot::lGetComponentID(lua_State* L) {
    auto* view = GetInstance(L, 1);
    ::Lua::Details::Push(L, view->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cc7c30
int32_t IMapPlot::lGetArea(lua_State* L) {
    auto* view = GetInstance(L, 1);
    IMapArea::Push(L, scriptArea(L, view->GetArea()));
    return 1;
}

// Linux XP2 RVA 0x2cc7c60
int32_t IMapPlot::lGetAreaID(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto* area = scriptArea(L, view->GetArea());
    lua_pushinteger(L, area ? area->GetID() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7cb0
int32_t IMapPlot::lIsRiverCrossingToPlot(lua_State* L) {
    auto* view = GetInstance(L, 1);
    auto* other = GetInstance(L, 2);
    bool crossing = false;
    if (view && other) {
        const int direction = view->GetMap().GetDirectionToPlot(view->plot.GetLocation(), other->plot.GetLocation());
        crossing = view->edges().IsRiverCrossing(direction);
    }
    lua_pushboolean(L, crossing);
    return 1;
}

// Linux XP2 RVA 0x2cc7d60
int32_t IMapPlot::lIsRiverCrossingFlowClockwise(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const int direction = int(lua_tointeger(L, 2));
    lua_pushboolean(L, view->IsRiverCrossingFlowClockwise(direction));
    return 1;
}

// Linux XP2 RVA 0x2cc7db0
int32_t IMapPlot::lGetResourceType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? Simulation::GrowthPlots::GetResourceType(view->tile()) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7df0
int32_t IMapPlot::lGetResourceTypeHash(lua_State* L) {
    auto* view = GetInstance(L, 1);
    int hash = -1;
    if (view) {
        const auto resource = Simulation::GrowthPlots::GetResourceType(view->tile());
        if (resource != -1)
            hash = int(view->terrain.world.build.yields.defs.resources.at(resource).GetTypeHash());
    }
    lua_pushinteger(L, hash);
    return 1;
}

// Linux XP2 RVA 0x2cc7e50
int32_t IMapPlot::lGetFeatureType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? Simulation::TeleportOperations::GetFeatureType(view->tile()) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7e90
int32_t IMapPlot::lGetFeature(lua_State* L) {
    auto* view = GetInstance(L, 1);
    if (!view) return 0;
    IMapFeature::Push(L, view);
    return 1;
}

// Linux XP2 RVA 0x2cc7ed0
int32_t IMapPlot::lGetTerrainType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? view->tile().GetTerrainType() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7f10
int32_t IMapPlot::lGetTerrainClassType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? view->GetTerrainClassType(ScriptMapBindings::Get(L).map.world.terrain_classes) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7f50
int32_t IMapPlot::lGetDistrictType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? view->tile().GetDistrictType() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc7fa0
int32_t IMapPlot::lGetDistrictID(lua_State* L) {
    auto* view = GetInstance(L, 1);
    GameCore::Player::ComponentID district;
    if (view) district = view->terrain.world.build.game.GetCityAttributes(view->plot).GetDistrict();
    lua_pushinteger(L, int(district.GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cc8020
int32_t IMapPlot::lIsInternalOnlyDistrict(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushboolean(L, view && view->GetDistrictType() != -1 &&
                       view->tile().IsInternalOnlyDistrict(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc8080
int32_t IMapPlot::lGetWonderType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? view->tile().GetWonderType() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cc80d0
int32_t IMapPlot::lIsWonderComplete(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushboolean(L, view && view->terrain.world.build.yields.IsWonderComplete(view->tile()));
    return 1;
}

// XP2 pending 0x2cc8110
int32_t IMapPlot::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x2cc8110: push   rbp
    0x2cc8111: push   r15
    0x2cc8113: push   r14
    0x2cc8115: push   r13
    0x2cc8117: push   r12
    0x2cc8119: push   rbx
    0x2cc811a: sub    rsp,0x28
    0x2cc811e: mov    r12,rdi
    0x2cc8121: mov    esi,0x1
    0x2cc8126: mov    edx,0x1
    0x2cc812b: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8130: mov    rbx,rax
    0x2cc8133: xor    ebp,ebp
    0x2cc8135: test   rbx,rbx
    0x2cc8138: je     2cc82ce
    0x2cc813e: mov    rax,QWORD PTR [rbx]
    0x2cc8141: mov    esi,0x49ec56a8
    0x2cc8146: mov    rdi,rbx
    0x2cc8149: call   QWORD PTR [rax+0x18]
    0x2cc814c: test   al,al
    0x2cc814e: je     2cc82ce
    0x2cc8154: mov    rdi,rbx
    0x2cc8157: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2cc815c: cmp    eax,0xffffffff
    0x2cc815f: je     2cc82ce
    0x2cc8165: mov    rdi,rbx
    0x2cc8168: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2cc816d: mov    r14d,eax
    0x2cc8170: cmp    r14d,0xffffffff
    0x2cc8174: je     2cc82ce
    0x2cc817a: mov    rdi,rbx
    0x2cc817d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc8182: mov    r15d,eax
    0x2cc8185: lea    rdi,[rsp+0x8]
    0x2cc818a: call   1e722b0 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::vector()@plt>
    0x2cc818f: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2cc8194: mov    rbp,rax
    0x2cc8197: mov    rbx,rsp
    0x2cc819a: mov    ecx,0x46
    0x2cc819f: mov    rdi,rbx
    0x2cc81a2: mov    esi,r14d
    0x2cc81a5: mov    edx,r15d
    0x2cc81a8: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cc81ad: mov    rdi,rbp
    0x2cc81b0: mov    rsi,rbx
    0x2cc81b3: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2cc81b8: mov    r15,rax
    0x2cc81bb: mov    rdi,r15
    0x2cc81be: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x2cc81c3: mov    rbp,rax
    0x2cc81c6: mov    rdi,r15
    0x2cc81c9: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2cc81ce: cmp    rbp,rax
    0x2cc81d1: je     2cc8251
    0x2cc81d3: mov    r13,rsp
    0x2cc81d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc81e0: mov    rdi,rbp
    0x2cc81e3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2cc81e8: cmp    eax,0x1
    0x2cc81eb: jne    2cc8240
    0x2cc81ed: mov    edi,r14d
    0x2cc81f0: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cc81f5: mov    rdi,rax
    0x2cc81f8: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2cc81fd: mov    rbx,rax
    0x2cc8200: mov    rdi,rbp
    0x2cc8203: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cc8208: mov    rdi,rbx
    0x2cc820b: mov    esi,eax
    0x2cc820d: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2cc8212: mov    QWORD PTR [rsp],rax
    0x2cc8216: test   rax,rax
    0x2cc8219: je     2cc8240
    0x2cc821b: mov    rdi,rax
    0x2cc821e: call   1e561f0 <GameCore::Cache::Unit::Instance::GetDomain() const@plt>
    0x2cc8223: cmp    eax,0x1
    0x2cc8226: jne    2cc8240
    0x2cc8228: lea    rdi,[rsp+0x8]
    0x2cc822d: mov    rsi,r13
    0x2cc8230: call   1f82c90 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::push_back(GameCore::Cache::Unit::Instance const* const&)@plt>
    0x2cc8235: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc8240: add    rbp,0x8
    0x2cc8244: mov    rdi,r15
    0x2cc8247: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2cc824c: cmp    rbp,rax
    0x2cc824f: jne    2cc81e0
    0x2cc8251: lea    rdi,[rsp+0x8]
    0x2cc8256: call   1e69200 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::size() const@plt>
    0x2cc825b: xor    edx,edx
    0x2cc825d: mov    rdi,r12
    0x2cc8260: mov    esi,eax
    0x2cc8262: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc8267: lea    rbx,[rsp+0x8]
    0x2cc826c: mov    rdi,rbx
    0x2cc826f: call   1e69a00 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::begin()@plt>
    0x2cc8274: mov    rbp,rax
    0x2cc8277: mov    rdi,rbx
    0x2cc827a: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x2cc827f: cmp    rbp,rax
    0x2cc8282: je     2cc82bf
    0x2cc8284: mov    ebx,0x1
    0x2cc8289: lea    r14,[rsp+0x8]
    0x2cc828e: xchg   ax,ax
    0x2cc8290: mov    rsi,QWORD PTR [rbp+0x0]
    0x2cc8294: mov    rdi,r12
    0x2cc8297: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x2cc829c: mov    esi,0xfffffffe
    0x2cc82a1: mov    rdi,r12
    0x2cc82a4: mov    edx,ebx
    0x2cc82a6: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc82ab: add    ebx,0x1
    0x2cc82ae: add    rbp,0x8
    0x2cc82b2: mov    rdi,r14
    0x2cc82b5: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x2cc82ba: cmp    rbp,rax
    0x2cc82bd: jne    2cc8290
    0x2cc82bf: lea    rdi,[rsp+0x8]
    0x2cc82c4: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x2cc82c9: mov    ebp,0x1
    0x2cc82ce: mov    eax,ebp
    0x2cc82d0: add    rsp,0x28
    0x2cc82d4: pop    rbx
    0x2cc82d5: pop    r12
    0x2cc82d7: pop    r13
    0x2cc82d9: pop    r14
    0x2cc82db: pop    r15
    0x2cc82dd: pop    rbp
    0x2cc82de: ret
    0x2cc82df: jmp    2cc82e9
    0x2cc82e1: jmp    2cc82e9
    0x2cc82e3: jmp    2cc82e9
    0x2cc82e5: jmp    2cc82e9
    0x2cc82e7: jmp    2cc82e9
    0x2cc82e9: mov    rbx,rax
    0x2cc82ec: lea    rdi,[rsp+0x8]
    0x2cc82f1: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x2cc82f6: mov    rdi,rbx
    0x2cc82f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cc8110);
}

// Linux XP2 RVA 0x2cc8300
int32_t IMapPlot::lIsAdjacentToArea(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto* area = IMapArea::GetInstance(L, 2);
    lua_pushboolean(L, view->IsAdjacentToArea(area->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cc8360
int32_t IMapPlot::lSharesAdjacentArea(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto* other = GetInstance(L, 2);
    lua_pushboolean(L, view->SharesAdjacentArea(*other));
    return 1;
}

// Linux XP2 RVA 0x2cc83b0
int32_t IMapPlot::lGetNearestLandArea(lua_State* L) {
    auto* view = GetInstance(L, 1);
    IMapArea::Push(L, scriptArea(L, view->GetNearestLandArea()));
    return 1;
}

// Linux XP2 RVA 0x2cc83e0
int32_t IMapPlot::lGetNearestLandPlot(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Push(L, ScriptMapBindings::Get(L).PlotView(view->GetNearestLandPlot()));
    return 1;
}

// Linux XP2 RVA 0x2cc8410
int32_t IMapPlot::lGetContinentType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    lua_pushinteger(L, view ? view->tile().GetContinentType() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cc8450
int32_t IMapPlot::lGetYield(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const int yield = int(lua_tointeger(L, 2));
    auto& rules = view->terrain.world.build.yields;
    const bool natural = lua_gettop(L) < 3 || lua_toboolean(L, 3);
    int player = -1;
    if (lua_gettop(L) >= 4) {
        const int id = int(lua_tointeger(L, 4));
        if (id == -1 || rules.players.IsValid(id)) player = id;
    }
    lua_pushinteger(L, rules.GetPlotYield(view->plot, yield, player, natural));
    return 1;
}

// XP2 pending 0x2cc8540
int32_t IMapPlot::lIsChokepoint(lua_State * L) {
    /* XP2 assembly
    0x2cc8540: push   rbp
    0x2cc8541: push   r14
    0x2cc8543: push   rbx
    0x2cc8544: mov    rbx,rdi
    0x2cc8547: mov    esi,0x1
    0x2cc854c: mov    edx,0x1
    0x2cc8551: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8556: mov    rbp,rax
    0x2cc8559: xor    r14d,r14d
    0x2cc855c: test   rbp,rbp
    0x2cc855f: je     2cc8580
    0x2cc8561: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc8565: mov    esi,0x49ec56a8
    0x2cc856a: mov    rdi,rbp
    0x2cc856d: call   QWORD PTR [rax+0x18]
    0x2cc8570: test   al,al
    0x2cc8572: je     2cc8580
    0x2cc8574: mov    rdi,rbp
    0x2cc8577: call   1f35800 <GameCore::Cache::Map::Plot::Instance::IsChokepoint() const@plt>
    0x2cc857c: movzx  r14d,al
    0x2cc8580: mov    rdi,rbx
    0x2cc8583: mov    esi,r14d
    0x2cc8586: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc858b: mov    eax,0x1
    0x2cc8590: pop    rbx
    0x2cc8591: pop    r14
    0x2cc8593: pop    rbp
    0x2cc8594: ret
    */
    xp2::unimplemented(0x2cc8540);
}

// XP2 pending 0x2cc85a0
int32_t IMapPlot::lIsValidFoundLocation(lua_State * L) {
    /* XP2 assembly
    0x2cc85a0: push   rbp
    0x2cc85a1: push   r14
    0x2cc85a3: push   rbx
    0x2cc85a4: mov    rbx,rdi
    0x2cc85a7: mov    esi,0x1
    0x2cc85ac: mov    edx,0x1
    0x2cc85b1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc85b6: mov    rbp,rax
    0x2cc85b9: xor    r14d,r14d
    0x2cc85bc: test   rbp,rbp
    0x2cc85bf: je     2cc85e0
    0x2cc85c1: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc85c5: mov    esi,0x49ec56a8
    0x2cc85ca: mov    rdi,rbp
    0x2cc85cd: call   QWORD PTR [rax+0x18]
    0x2cc85d0: test   al,al
    0x2cc85d2: je     2cc85e0
    0x2cc85d4: mov    rdi,rbp
    0x2cc85d7: call   1f03b60 <GameCore::Cache::Map::Plot::Instance::IsValidFoundLocation() const@plt>
    0x2cc85dc: movzx  r14d,al
    0x2cc85e0: mov    rdi,rbx
    0x2cc85e3: mov    esi,r14d
    0x2cc85e6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc85eb: mov    eax,0x1
    0x2cc85f0: pop    rbx
    0x2cc85f1: pop    r14
    0x2cc85f3: pop    rbp
    0x2cc85f4: ret
    */
    xp2::unimplemented(0x2cc85a0);
}

// XP2 pending 0x2cc8600
int32_t IMapPlot::lGetMovementCost(lua_State * L) {
    /* XP2 assembly
    0x2cc8600: push   rbx
    0x2cc8601: mov    rbx,rdi
    0x2cc8604: mov    esi,0x1
    0x2cc8609: mov    edx,0x1
    0x2cc860e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8613: test   rax,rax
    0x2cc8616: je     2cc8625
    0x2cc8618: mov    rcx,QWORD PTR [rax]
    0x2cc861b: mov    rdi,rax
    0x2cc861e: call   QWORD PTR [rcx+0x20]
    0x2cc8621: mov    esi,eax
    0x2cc8623: jmp    2cc8627
    0x2cc8625: xor    esi,esi
    0x2cc8627: mov    rdi,rbx
    0x2cc862a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc862f: mov    eax,0x1
    0x2cc8634: pop    rbx
    0x2cc8635: ret
    */
    xp2::unimplemented(0x2cc8600);
}

// XP2 pending 0x2cc8640
int32_t IMapPlot::lGetDefenseModifier(lua_State * L) {
    /* XP2 assembly
    0x2cc8640: push   rbx
    0x2cc8641: mov    rbx,rdi
    0x2cc8644: mov    esi,0x1
    0x2cc8649: mov    edx,0x1
    0x2cc864e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8653: test   rax,rax
    0x2cc8656: je     2cc8665
    0x2cc8658: mov    rcx,QWORD PTR [rax]
    0x2cc865b: mov    rdi,rax
    0x2cc865e: call   QWORD PTR [rcx+0x28]
    0x2cc8661: mov    esi,eax
    0x2cc8663: jmp    2cc8667
    0x2cc8665: xor    esi,esi
    0x2cc8667: mov    rdi,rbx
    0x2cc866a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc866f: mov    eax,0x1
    0x2cc8674: pop    rbx
    0x2cc8675: ret
    */
    xp2::unimplemented(0x2cc8640);
}

// Linux XP2 RVA 0x2cc8680
int32_t IMapPlot::lGetAdjacencyYield(lua_State* L) {
    auto* view = GetInstance(L, 1);
    int result = 0;
    if (view && lua_gettop(L) >= 5) {
        const int player = int(lua_tointeger(L, 2));
        const auto city = unsigned(lua_tointeger(L, 3));
        const int district = int(lua_tointeger(L, 4));
        const int yield = int(lua_tointeger(L, 5));
        result = view->GetAdjacencyYield(player, city, district, yield);
    }
    lua_pushinteger(L, result);
    return 1;
}

// XP2 pending 0x2cc8720
int32_t IMapPlot::lCanHaveDistrict(lua_State * L) {
    /* XP2 assembly
    0x2cc8720: push   rbp
    0x2cc8721: push   r15
    0x2cc8723: push   r14
    0x2cc8725: push   r13
    0x2cc8727: push   r12
    0x2cc8729: push   rbx
    0x2cc872a: push   rax
    0x2cc872b: mov    rbx,rdi
    0x2cc872e: mov    esi,0x1
    0x2cc8733: mov    edx,0x1
    0x2cc8738: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc873d: mov    r14,rax
    0x2cc8740: test   r14,r14
    0x2cc8743: je     2cc8794
    0x2cc8745: mov    esi,0x2
    0x2cc874a: mov    rdi,rbx
    0x2cc874d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8752: mov    r15d,eax
    0x2cc8755: mov    esi,0x3
    0x2cc875a: mov    rdi,rbx
    0x2cc875d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8762: mov    r12d,eax
    0x2cc8765: mov    esi,0x4
    0x2cc876a: mov    rdi,rbx
    0x2cc876d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8772: mov    r13d,eax
    0x2cc8775: call   1f6cf70 <GameCore::Rules::Cities::Get()@plt>
    0x2cc877a: mov    rbp,QWORD PTR [rax]
    0x2cc877d: mov    rdi,rax
    0x2cc8780: mov    rsi,r14
    0x2cc8783: mov    edx,r15d
    0x2cc8786: mov    ecx,r12d
    0x2cc8789: mov    r8d,r13d
    0x2cc878c: call   QWORD PTR [rbp+0x60]
    0x2cc878f: movzx  esi,al
    0x2cc8792: jmp    2cc8796
    0x2cc8794: xor    esi,esi
    0x2cc8796: mov    rdi,rbx
    0x2cc8799: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc879e: mov    eax,0x1
    0x2cc87a3: add    rsp,0x8
    0x2cc87a7: pop    rbx
    0x2cc87a8: pop    r12
    0x2cc87aa: pop    r13
    0x2cc87ac: pop    r14
    0x2cc87ae: pop    r15
    0x2cc87b0: pop    rbp
    0x2cc87b1: ret
    */
    xp2::unimplemented(0x2cc8720);
}

// XP2 pending 0x2cc87c0
int32_t IMapPlot::lCanHaveWonder(lua_State * L) {
    /* XP2 assembly
    0x2cc87c0: push   rbp
    0x2cc87c1: push   r15
    0x2cc87c3: push   r14
    0x2cc87c5: push   r13
    0x2cc87c7: push   r12
    0x2cc87c9: push   rbx
    0x2cc87ca: push   rax
    0x2cc87cb: mov    rbx,rdi
    0x2cc87ce: mov    esi,0x1
    0x2cc87d3: mov    edx,0x1
    0x2cc87d8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc87dd: mov    r14,rax
    0x2cc87e0: test   r14,r14
    0x2cc87e3: je     2cc8834
    0x2cc87e5: mov    esi,0x2
    0x2cc87ea: mov    rdi,rbx
    0x2cc87ed: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc87f2: mov    r15d,eax
    0x2cc87f5: mov    esi,0x3
    0x2cc87fa: mov    rdi,rbx
    0x2cc87fd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8802: mov    r12d,eax
    0x2cc8805: mov    esi,0x4
    0x2cc880a: mov    rdi,rbx
    0x2cc880d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8812: mov    r13d,eax
    0x2cc8815: call   1f6cf70 <GameCore::Rules::Cities::Get()@plt>
    0x2cc881a: mov    rbp,QWORD PTR [rax]
    0x2cc881d: mov    rdi,rax
    0x2cc8820: mov    rsi,r14
    0x2cc8823: mov    edx,r15d
    0x2cc8826: mov    ecx,r12d
    0x2cc8829: mov    r8d,r13d
    0x2cc882c: call   QWORD PTR [rbp+0x68]
    0x2cc882f: movzx  esi,al
    0x2cc8832: jmp    2cc8836
    0x2cc8834: xor    esi,esi
    0x2cc8836: mov    rdi,rbx
    0x2cc8839: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc883e: mov    eax,0x1
    0x2cc8843: add    rsp,0x8
    0x2cc8847: pop    rbx
    0x2cc8848: pop    r12
    0x2cc884a: pop    r13
    0x2cc884c: pop    r14
    0x2cc884e: pop    r15
    0x2cc8850: pop    rbp
    0x2cc8851: ret
    */
    xp2::unimplemented(0x2cc87c0);
}

// XP2 pending 0x2cc8860
int32_t IMapPlot::lGetAdjacencyBonusType(lua_State * L) {
    /* XP2 assembly
    0x2cc8860: push   rbp
    0x2cc8861: push   r15
    0x2cc8863: push   r14
    0x2cc8865: push   r13
    0x2cc8867: push   r12
    0x2cc8869: push   rbx
    0x2cc886a: sub    rsp,0x18
    0x2cc886e: mov    rbx,rdi
    0x2cc8871: mov    esi,0x1
    0x2cc8876: mov    edx,0x1
    0x2cc887b: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8880: mov    r14,rax
    0x2cc8883: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2cc8888: mov    rbp,rax
    0x2cc888b: mov    rax,QWORD PTR [r14]
    0x2cc888e: xor    esi,esi
    0x2cc8890: mov    rdi,r14
    0x2cc8893: call   QWORD PTR [rax+0x18]
    0x2cc8896: test   al,al
    0x2cc8898: mov    QWORD PTR [rsp+0x10],rbp
    0x2cc889d: jne    2cc88ba
    0x2cc889f: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc88a3: mov    r15,QWORD PTR [rax+0x48]
    0x2cc88a7: mov    rdi,r14
    0x2cc88aa: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc88af: mov    rdi,rbp
    0x2cc88b2: mov    esi,eax
    0x2cc88b4: call   r15
    0x2cc88b7: mov    r14,rax
    0x2cc88ba: mov    esi,0x2
    0x2cc88bf: mov    rdi,rbx
    0x2cc88c2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88c7: mov    r12d,eax
    0x2cc88ca: mov    esi,0x3
    0x2cc88cf: mov    rdi,rbx
    0x2cc88d2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88d7: mov    r13d,eax
    0x2cc88da: mov    esi,0x4
    0x2cc88df: mov    rdi,rbx
    0x2cc88e2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88e7: mov    ebp,eax
    0x2cc88e9: mov    esi,0x5
    0x2cc88ee: mov    rdi,rbx
    0x2cc88f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88f6: mov    r15d,eax
    0x2cc88f9: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2cc8901: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cc8906: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2cc890b: lea    rcx,[rsp+0xc]
    0x2cc8910: mov    QWORD PTR [rsp],rcx
    0x2cc8914: mov    rdi,rax
    0x2cc8917: mov    esi,r12d
    0x2cc891a: mov    edx,r13d
    0x2cc891d: mov    ecx,ebp
    0x2cc891f: mov    r8,r14
    0x2cc8922: mov    r9d,r15d
    0x2cc8925: call   1f46c90 <GameCore::Map::Improvement::Yields::GetAdjacencyBonusType(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, int&) const@plt>
    0x2cc892a: mov    rdi,rbx
    0x2cc892d: mov    esi,eax
    0x2cc892f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8934: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc8938: mov    rdi,rbx
    0x2cc893b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8940: mov    eax,0x2
    0x2cc8945: add    rsp,0x18
    0x2cc8949: pop    rbx
    0x2cc894a: pop    r12
    0x2cc894c: pop    r13
    0x2cc894e: pop    r14
    0x2cc8950: pop    r15
    0x2cc8952: pop    rbp
    0x2cc8953: ret
    */
    xp2::unimplemented(0x2cc8860);
}

// XP2 pending 0x2cc8960
int32_t IMapPlot::lGetAdjacencyBonusTooltip(lua_State * L) {
    /* XP2 assembly
    0x2cc8960: push   rbp
    0x2cc8961: push   r15
    0x2cc8963: push   r14
    0x2cc8965: push   r13
    0x2cc8967: push   r12
    0x2cc8969: push   rbx
    0x2cc896a: sub    rsp,0xa8
    0x2cc8971: mov    rbp,rdi
    0x2cc8974: mov    esi,0x1
    0x2cc8979: mov    edx,0x1
    0x2cc897e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8983: mov    rbx,rax
    0x2cc8986: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2cc898b: mov    r15,rax
    0x2cc898e: mov    rax,QWORD PTR [rbx]
    0x2cc8991: xor    esi,esi
    0x2cc8993: mov    rdi,rbx
    0x2cc8996: call   QWORD PTR [rax+0x18]
    0x2cc8999: test   al,al
    0x2cc899b: mov    QWORD PTR [rsp+0x20],r15
    0x2cc89a0: je     2cc89a7
    0x2cc89a2: mov    r15,rbx
    0x2cc89a5: jmp    2cc89c1
    0x2cc89a7: mov    rax,QWORD PTR [r15]
    0x2cc89aa: mov    r14,QWORD PTR [rax+0x48]
    0x2cc89ae: mov    rdi,rbx
    0x2cc89b1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc89b6: mov    rdi,r15
    0x2cc89b9: mov    esi,eax
    0x2cc89bb: call   r14
    0x2cc89be: mov    r15,rax
    0x2cc89c1: mov    esi,0x2
    0x2cc89c6: mov    rdi,rbp
    0x2cc89c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89ce: mov    r12d,eax
    0x2cc89d1: mov    esi,0x3
    0x2cc89d6: mov    rdi,rbp
    0x2cc89d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89de: mov    r13d,eax
    0x2cc89e1: mov    esi,0x4
    0x2cc89e6: mov    rdi,rbp
    0x2cc89e9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89ee: mov    ebx,eax
    0x2cc89f0: mov    esi,0x5
    0x2cc89f5: mov    QWORD PTR [rsp+0x18],rbp
    0x2cc89fa: mov    rdi,rbp
    0x2cc89fd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8a02: mov    r14d,eax
    0x2cc8a05: mov    rdi,QWORD PTR [rsp+0x20]
    0x2cc8a0a: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2cc8a0f: mov    DWORD PTR [rsp],r14d
    0x2cc8a13: lea    rdi,[rsp+0x10]
    0x2cc8a18: mov    rsi,rax
    0x2cc8a1b: mov    edx,r12d
    0x2cc8a1e: mov    ecx,r13d
    0x2cc8a21: mov    r8d,ebx
    0x2cc8a24: mov    r9,r15
    0x2cc8a27: call   1e9d4b0 <GameCore::Map::Improvement::Yields::GetAdjacencyBonusTooltip(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*, GameCore::YieldTypes) const@plt>
    0x2cc8a2c: lea    rdi,[rsp+0x8]
    0x2cc8a31: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2cc8a36: mov    r13,r15
    0x2cc8a39: mov    rdi,r13
    0x2cc8a3c: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2cc8a41: cmp    eax,0xffffffff
    0x2cc8a44: mov    r14,QWORD PTR [rsp+0x18]
    0x2cc8a49: je     2cc8a7d
    0x2cc8a4b: lea    rsi,[rip+0x2b8529]        # 2f80f7b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7bb>
    0x2cc8a52: lea    rdi,[rsp+0x28]
    0x2cc8a57: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8a5c: lea    rdi,[rsp+0x28]
    0x2cc8a61: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8a66: lea    rdi,[rsp+0x8]
    0x2cc8a6b: mov    rsi,rax
    0x2cc8a6e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2cc8a73: lea    rdi,[rsp+0x28]
    0x2cc8a78: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8a7d: mov    edi,r12d
    0x2cc8a80: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cc8a85: mov    r15,rax
    0x2cc8a88: mov    rdi,r13
    0x2cc8a8b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2cc8a90: mov    ebx,eax
    0x2cc8a92: cmp    ebx,0xffffffff
    0x2cc8a95: je     2cc8b9e
    0x2cc8a9b: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2cc8aa0: mov    rdi,rax
    0x2cc8aa3: mov    esi,ebx
    0x2cc8aa5: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2cc8aaa: mov    r12,rax
    0x2cc8aad: mov    rdi,r12
    0x2cc8ab0: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x2cc8ab5: test   al,al
    0x2cc8ab7: je     2cc8b9e
    0x2cc8abd: mov    rdi,r12
    0x2cc8ac0: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8ac5: test   rax,rax
    0x2cc8ac8: je     2cc8b9e
    0x2cc8ace: mov    rdi,r12
    0x2cc8ad1: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8ad6: mov    rdi,rax
    0x2cc8ad9: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2cc8ade: mov    ebx,eax
    0x2cc8ae0: cmp    ebx,0xffffffff
    0x2cc8ae3: je     2cc8afb
    0x2cc8ae5: mov    rdi,r15
    0x2cc8ae8: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2cc8aed: mov    rdi,rax
    0x2cc8af0: mov    esi,ebx
    0x2cc8af2: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2cc8af7: test   al,al
    0x2cc8af9: je     2cc8b3a
    0x2cc8afb: lea    rsi,[rip+0x2b84bc]        # 2f80fbe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7fe>
    0x2cc8b02: lea    rdi,[rsp+0x28]
    0x2cc8b07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8b0c: mov    rdi,r12
    0x2cc8b0f: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2cc8b14: lea    rdi,[rsp+0x28]
    0x2cc8b19: mov    rsi,rax
    0x2cc8b1c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b21: lea    rdi,[rsp+0x28]
    0x2cc8b26: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8b2b: lea    rdi,[rsp+0x8]
    0x2cc8b30: mov    rsi,rax
    0x2cc8b33: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8b38: jmp    2cc8b94
    0x2cc8b3a: lea    rsi,[rip+0x2b845b]        # 2f80f9c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7dc>
    0x2cc8b41: lea    rdi,[rsp+0x28]
    0x2cc8b46: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8b4b: mov    rdi,r12
    0x2cc8b4e: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8b53: mov    rdi,rax
    0x2cc8b56: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2cc8b5b: lea    rdi,[rsp+0x28]
    0x2cc8b60: mov    rsi,rax
    0x2cc8b63: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b68: mov    rdi,r12
    0x2cc8b6b: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2cc8b70: lea    rdi,[rsp+0x28]
    0x2cc8b75: mov    rsi,rax
    0x2cc8b78: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b7d: lea    rdi,[rsp+0x28]
    0x2cc8b82: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8b87: lea    rdi,[rsp+0x8]
    0x2cc8b8c: mov    rsi,rax
    0x2cc8b8f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8b94: lea    rdi,[rsp+0x28]
    0x2cc8b99: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8b9e: mov    rdi,r15
    0x2cc8ba1: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2cc8ba6: mov    rbx,rax
    0x2cc8ba9: mov    rdi,r13
    0x2cc8bac: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc8bb1: mov    rdi,rbx
    0x2cc8bb4: mov    esi,eax
    0x2cc8bb6: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x2cc8bbb: mov    ebx,eax
    0x2cc8bbd: cmp    ebx,0xffffffff
    0x2cc8bc0: je     2cc8c8b
    0x2cc8bc6: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2cc8bcb: mov    rdi,rax
    0x2cc8bce: mov    esi,ebx
    0x2cc8bd0: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2cc8bd5: mov    rbx,rax
    0x2cc8bd8: test   rbx,rbx
    0x2cc8bdb: je     2cc8c8b
    0x2cc8be1: mov    rdi,rbx
    0x2cc8be4: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x2cc8be9: mov    rdi,rax
    0x2cc8bec: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x2cc8bf1: test   eax,eax
    0x2cc8bf3: je     2cc8c8b
    0x2cc8bf9: mov    rdi,rbx
    0x2cc8bfc: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x2cc8c01: xor    esi,esi
    0x2cc8c03: mov    rdi,rax
    0x2cc8c06: call   1f2c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::At(unsigned int) const@plt>
    0x2cc8c0b: mov    rdi,rax
    0x2cc8c0e: call   1f338a0 <GameCore::Definition::Resource_Harvest::GetPrereqTechReference() const@plt>
    0x2cc8c13: mov    r12,rax
    0x2cc8c16: test   r12,r12
    0x2cc8c19: je     2cc8c44
    0x2cc8c1b: mov    rdi,r12
    0x2cc8c1e: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2cc8c23: mov    ebp,eax
    0x2cc8c25: cmp    ebp,0xffffffff
    0x2cc8c28: je     2cc8c44
    0x2cc8c2a: mov    rdi,r15
    0x2cc8c2d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2cc8c32: mov    rdi,rax
    0x2cc8c35: mov    esi,ebp
    0x2cc8c37: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2cc8c3c: test   al,al
    0x2cc8c3e: je     2cc8d00
    0x2cc8c44: lea    rsi,[rip+0x2b83b4]        # 2f80fff <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x83f>
    0x2cc8c4b: lea    rdi,[rsp+0x28]
    0x2cc8c50: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8c55: mov    rdi,rbx
    0x2cc8c58: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2cc8c5d: lea    rdi,[rsp+0x28]
    0x2cc8c62: mov    rsi,rax
    0x2cc8c65: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8c6a: lea    rdi,[rsp+0x28]
    0x2cc8c6f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8c74: lea    rdi,[rsp+0x8]
    0x2cc8c79: mov    rsi,rax
    0x2cc8c7c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8c81: lea    rdi,[rsp+0x28]
    0x2cc8c86: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8c8b: lea    rdi,[rsp+0x10]
    0x2cc8c90: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cc8c95: mov    rbx,rax
    0x2cc8c98: lea    rdi,[rsp+0x10]
    0x2cc8c9d: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2cc8ca2: mov    rdi,r14
    0x2cc8ca5: mov    rsi,rbx
    0x2cc8ca8: mov    rdx,rax
    0x2cc8cab: call   1e7f690 <lua_pushlstring(lua_State*, char const*, unsigned long)@plt>
    0x2cc8cb0: lea    rdi,[rsp+0x8]
    0x2cc8cb5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cc8cba: mov    rbx,rax
    0x2cc8cbd: lea    rdi,[rsp+0x8]
    0x2cc8cc2: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2cc8cc7: mov    rdi,r14
    0x2cc8cca: mov    rsi,rbx
    0x2cc8ccd: mov    rdx,rax
    0x2cc8cd0: call   1e7f690 <lua_pushlstring(lua_State*, char const*, unsigned long)@plt>
    0x2cc8cd5: lea    rdi,[rsp+0x8]
    0x2cc8cda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8cdf: lea    rdi,[rsp+0x10]
    0x2cc8ce4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8ce9: mov    eax,0x2
    0x2cc8cee: add    rsp,0xa8
    0x2cc8cf5: pop    rbx
    0x2cc8cf6: pop    r12
    0x2cc8cf8: pop    r13
    0x2cc8cfa: pop    r14
    0x2cc8cfc: pop    r15
    0x2cc8cfe: pop    rbp
    0x2cc8cff: ret
    0x2cc8d00: lea    rsi,[rip+0x2b82d6]        # 2f80fdd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x81d>
    0x2cc8d07: lea    rdi,[rsp+0x28]
    0x2cc8d0c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8d11: mov    rdi,r12
    0x2cc8d14: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2cc8d19: lea    rdi,[rsp+0x28]
    0x2cc8d1e: mov    rsi,rax
    0x2cc8d21: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8d26: mov    rdi,rbx
    0x2cc8d29: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2cc8d2e: lea    rdi,[rsp+0x28]
    0x2cc8d33: mov    rsi,rax
    0x2cc8d36: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8d3b: lea    rdi,[rsp+0x28]
    0x2cc8d40: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8d45: lea    rdi,[rsp+0x8]
    0x2cc8d4a: mov    rsi,rax
    0x2cc8d4d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8d52: jmp    2cc8c81
    0x2cc8d57: jmp    2cc8d89
    0x2cc8d59: jmp    2cc8d89
    0x2cc8d5b: jmp    2cc8d89
    0x2cc8d5d: jmp    2cc8d89
    0x2cc8d5f: jmp    2cc8d89
    0x2cc8d61: jmp    2cc8d89
    0x2cc8d63: jmp    2cc8d89
    0x2cc8d65: jmp    2cc8d7a
    0x2cc8d67: jmp    2cc8d7a
    0x2cc8d69: jmp    2cc8d7a
    0x2cc8d6b: jmp    2cc8d89
    0x2cc8d6d: jmp    2cc8d89
    0x2cc8d6f: jmp    2cc8d7a
    0x2cc8d71: jmp    2cc8d89
    0x2cc8d73: mov    rbx,rax
    0x2cc8d76: jmp    2cc8d96
    0x2cc8d78: jmp    2cc8d89
    0x2cc8d7a: mov    rbx,rax
    0x2cc8d7d: lea    rdi,[rsp+0x28]
    0x2cc8d82: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8d87: jmp    2cc8d8c
    0x2cc8d89: mov    rbx,rax
    0x2cc8d8c: lea    rdi,[rsp+0x8]
    0x2cc8d91: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8d96: lea    rdi,[rsp+0x10]
    0x2cc8d9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8da0: mov    rdi,rbx
    0x2cc8da3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cc8960);
}

// XP2 pending 0x2cc8db0
int32_t IMapPlot::lIsNationalPark(lua_State * L) {
    /* XP2 assembly
    0x2cc8db0: push   r15
    0x2cc8db2: push   r14
    0x2cc8db4: push   r12
    0x2cc8db6: push   rbx
    0x2cc8db7: sub    rsp,0x18
    0x2cc8dbb: mov    r14,rdi
    0x2cc8dbe: mov    esi,0x1
    0x2cc8dc3: mov    edx,0x1
    0x2cc8dc8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8dcd: mov    rbx,rax
    0x2cc8dd0: test   rbx,rbx
    0x2cc8dd3: je     2cc8e14
    0x2cc8dd5: mov    rax,QWORD PTR [rbx]
    0x2cc8dd8: mov    esi,0x49ec56a8
    0x2cc8ddd: mov    rdi,rbx
    0x2cc8de0: call   QWORD PTR [rax+0x18]
    0x2cc8de3: test   al,al
    0x2cc8de5: je     2cc8e18
    0x2cc8de7: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2cc8dec: mov    rdi,rax
    0x2cc8def: call   1ea3530 <GameCore::Cache::Game::Instance::GetNationalParks() const@plt>
    0x2cc8df4: mov    r15,rax
    0x2cc8df7: lea    r12,[rsp+0x10]
    0x2cc8dfc: mov    rdi,r12
    0x2cc8dff: mov    rsi,rbx
    0x2cc8e02: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8e07: mov    rdi,r15
    0x2cc8e0a: mov    rsi,r12
    0x2cc8e0d: call   1e03fa0 <GameCore::Cache::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x2cc8e12: jmp    2cc8e3b
    0x2cc8e14: xor    eax,eax
    0x2cc8e16: jmp    2cc8e3b
    0x2cc8e18: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2cc8e1d: mov    r15,rax
    0x2cc8e20: lea    r12,[rsp+0x8]
    0x2cc8e25: mov    rdi,r12
    0x2cc8e28: mov    rsi,rbx
    0x2cc8e2b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8e30: mov    rdi,r15
    0x2cc8e33: mov    rsi,r12
    0x2cc8e36: call   1f528e0 <GameCore::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x2cc8e3b: movzx  esi,al
    0x2cc8e3e: mov    rdi,r14
    0x2cc8e41: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8e46: mov    eax,0x1
    0x2cc8e4b: add    rsp,0x18
    0x2cc8e4f: pop    rbx
    0x2cc8e50: pop    r12
    0x2cc8e52: pop    r14
    0x2cc8e54: pop    r15
    0x2cc8e56: ret
    */
    xp2::unimplemented(0x2cc8db0);
}

// XP2 pending 0x2cc8e60
int32_t IMapPlot::lGetNationalParkName(lua_State * L) {
    /* XP2 assembly
    0x2cc8e60: push   r15
    0x2cc8e62: push   r14
    0x2cc8e64: push   rbx
    0x2cc8e65: sub    rsp,0x110
    0x2cc8e6c: mov    r14,rdi
    0x2cc8e6f: mov    esi,0x1
    0x2cc8e74: mov    edx,0x1
    0x2cc8e79: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8e7e: mov    rbx,rax
    0x2cc8e81: lea    rdi,[rsp+0x90]
    0x2cc8e89: call   1eeb740 <Localization::String::String()@plt>
    0x2cc8e8e: test   rbx,rbx
    0x2cc8e91: je     2cc8f2b
    0x2cc8e97: mov    rax,QWORD PTR [rbx]
    0x2cc8e9a: mov    esi,0x49ec56a8
    0x2cc8e9f: mov    rdi,rbx
    0x2cc8ea2: call   QWORD PTR [rax+0x18]
    0x2cc8ea5: test   al,al
    0x2cc8ea7: je     2cc8eec
    0x2cc8ea9: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2cc8eae: mov    rdi,rax
    0x2cc8eb1: call   1ea3530 <GameCore::Cache::Game::Instance::GetNationalParks() const@plt>
    0x2cc8eb6: mov    r15,rax
    0x2cc8eb9: lea    rdi,[rsp+0x8]
    0x2cc8ebe: mov    rsi,rbx
    0x2cc8ec1: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8ec6: lea    rdi,[rsp+0x10]
    0x2cc8ecb: lea    rdx,[rsp+0x8]
    0x2cc8ed0: mov    rsi,r15
    0x2cc8ed3: call   1e87220 <GameCore::Cache::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x2cc8ed8: lea    rdi,[rsp+0x90]
    0x2cc8ee0: lea    rsi,[rsp+0x10]
    0x2cc8ee5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2cc8eea: jmp    2cc8f21
    0x2cc8eec: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2cc8ef1: mov    r15,rax
    0x2cc8ef4: mov    rdi,rsp
    0x2cc8ef7: mov    rsi,rbx
    0x2cc8efa: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8eff: lea    rdi,[rsp+0x10]
    0x2cc8f04: mov    rdx,rsp
    0x2cc8f07: mov    rsi,r15
    0x2cc8f0a: call   1ea1b60 <GameCore::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x2cc8f0f: lea    rdi,[rsp+0x90]
    0x2cc8f17: lea    rsi,[rsp+0x10]
    0x2cc8f1c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2cc8f21: lea    rdi,[rsp+0x10]
    0x2cc8f26: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f2b: lea    rdi,[rsp+0x90]
    0x2cc8f33: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8f38: mov    rdi,r14
    0x2cc8f3b: mov    rsi,rax
    0x2cc8f3e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc8f43: lea    rdi,[rsp+0x90]
    0x2cc8f4b: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f50: mov    eax,0x1
    0x2cc8f55: add    rsp,0x110
    0x2cc8f5c: pop    rbx
    0x2cc8f5d: pop    r14
    0x2cc8f5f: pop    r15
    0x2cc8f61: ret
    0x2cc8f62: jmp    2cc8f64
    0x2cc8f64: mov    rbx,rax
    0x2cc8f67: lea    rdi,[rsp+0x10]
    0x2cc8f6c: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f71: jmp    2cc8f7a
    0x2cc8f73: jmp    2cc8f77
    0x2cc8f75: jmp    2cc8f77
    0x2cc8f77: mov    rbx,rax
    0x2cc8f7a: lea    rdi,[rsp+0x90]
    0x2cc8f82: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f87: mov    rdi,rbx
    0x2cc8f8a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cc8e60);
}

// Linux XP2 RVA 0x2cc8f90
int32_t IMapPlot::lGetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    return Utility::GetProperty(L, 2, owner->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cc8fc0
int32_t IMapPlot::lSetOwner(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto player = Args::toValue<PlayerTypes>(L, 2);
    const auto city = Args::toValue<unsigned>(L, 3);
    view->terrain.world.build.game.SetOwner(view->plot, int(player), city);
    return 0;
}

// Linux XP2 RVA 0x2cc8fd0
int32_t IMapPlot::lSetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(Reporting::Event::Type(0x6195d70f), owner->plot.GetLocation(), int(key));
        auto& signals = ScriptMapBindings::Get(L).map.world.game.GetSignals();
        signals.plot_property_changed.Emit(owner->plot.GetLocation(), key, int(result));
    }
    return 0;
}

// Linux XP2 RVA 0x2cc90b0
bool IMapPlot::GetPlotIndex(lua_State* L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    int next = iParamIndex;
    if (count > 0 && CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        auto* view = GetInstance(L, iParamIndex);
        *piPlotIndex = view ? view->plot.index : -1;
        // The scoped plot branch leaves the next argument at the original index.
    } else if (count == 1) {
        *piPlotIndex = int(lua_tointeger(L, iParamIndex));
        ++next;
    } else if (count == 2) {
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *piPlotIndex = ScriptMapBindings::Get(L).map.world.grid.GetPlotIndex(x, y);
        next += 2;
    } else {
        if (piNextParamIndex) *piNextParamIndex = next;
        return false;
    }
    if (piNextParamIndex) *piNextParamIndex = next;
    return true;
}

// Linux XP2 RVA 0x2cc92b0
bool IMapPlot::GetPlotInstance(lua_State* L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count == 1 && CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        *ppkPlot = GetInstance(L, iParamIndex);
    } else if (count == 1 || count == 2) {
        const int first = int(lua_tointeger(L, iParamIndex));
        auto& host = ScriptMapBindings::Get(L);
        const auto& grid = host.map.world.grid;
        *ppkPlot = host.PlotView(count == 1 ? grid.GetPlot(first)
                                           : grid.GetPlot(first, int(lua_tointeger(L, iParamIndex + 1))));
    } else {
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return false;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex + count;
    return true;
}

// Linux XP2 RVA 0x2cc9470
bool IMapPlot::EditPlotInstance(lua_State* L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex) {
    const int top = lua_gettop(L);
    if (top < iParamIndex) return false;
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        *ppkPlot = GetInstance(L, iParamIndex);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
    } else {
        if (top == iParamIndex) return false;
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        auto& host = ScriptMapBindings::Get(L);
        *ppkPlot = host.PlotView(host.map.world.grid.GetPlot(x, y));
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
    }
    return true;
}

// Linux XP2 RVA 0x2cc9540
int32_t IMapPlot::lGetX(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->plot.GetX());
    return 1;
}

// Linux XP2 RVA 0x2cc9550
int32_t IMapPlot::lGetY(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->plot.GetY());
    return 1;
}

// Linux XP2 RVA 0x2cc9560
int32_t IMapPlot::lIsAt(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAt);
}

// Linux XP2 RVA 0x2cc9570
int32_t IMapPlot::lGetIndex(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->plot.GetIndex(view->GetMap()));
    return 1;
}

// Linux XP2 RVA 0x2cc9580
int32_t IMapPlot::lGetOwner(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.world.build.yields.plots.at(view->plot.index).GetOwner());
    return 1;
}

// Linux XP2 RVA 0x2cc9590
int32_t IMapPlot::lIsOwned(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.world.build.yields.plots.at(view->plot.index).IsOwned());
    return 1;
}

// Linux XP2 RVA 0x2cc95a0
int32_t IMapPlot::lIsFlatlands(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsFlatlands(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc95b0
int32_t IMapPlot::lIsHills(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsHills(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc95c0
int32_t IMapPlot::lIsOpenGround(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsOpenGround(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc95d0
int32_t IMapPlot::lIsRoughGround(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsRoughGround(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc95e0
int32_t IMapPlot::lIsMountain(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, Simulation::Stats::IsMountain(view->tile()));
    return 1;
}

// Linux XP2 RVA 0x2cc95f0
int32_t IMapPlot::lIsCanyon(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsCanyon());
    return 1;
}

// Linux XP2 RVA 0x2cc9600
int32_t IMapPlot::lIsRiver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiver);
}

// Linux XP2 RVA 0x2cc9610
int32_t IMapPlot::lIsWater(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsWater(view->terrain.world.build.yields.defs));
    return 1;
}

// XP2 pending 0x2cc9620
int32_t IMapPlot::lIsShallowWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9620: mov    rsi,QWORD PTR [rip+0xe44e61]        # 3b0e488 <GameCore::Map::Plot::Instance::IsShallowWater() const+0xf44a98>
    0x2cc9627: xor    edx,edx
    0x2cc9629: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9620);
}

// Linux XP2 RVA 0x2cc9630
int32_t IMapPlot::lIsLake(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.land.IsLake(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc9640
int32_t IMapPlot::lIsFreshWater(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsFreshWater);
}

// Linux XP2 RVA 0x2cc9650
int32_t IMapPlot::lIsImpassable(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, Simulation::TeleportOperations::IsImpassable(view->tile()));
    return 1;
}

// Linux XP2 RVA 0x2cc9660
int32_t IMapPlot::lIsNaturalWonder(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsNaturalWonder(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc9670
int32_t IMapPlot::lIsStartingPlot(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.world.reveal.IsStartingPlot(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc9680
int32_t IMapPlot::lGetWorkerCount(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.world.build.game.GetWorkerCount(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc9690
int32_t IMapPlot::lIsCity(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->tile().IsCity(view->terrain.world.build.yields.defs));
    return 1;
}

// Linux XP2 RVA 0x2cc96a0
int32_t IMapPlot::lIsUnit(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsUnit);
}

// Linux XP2 RVA 0x2cc96b0
int32_t IMapPlot::lGetUnitCount(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, Simulation::Initialization::GetUnitCount(view->terrain.world.build.game.grants, view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc96c0
int32_t IMapPlot::lIsRiverAdjacent(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.IsRiverAdjacent(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc96d0
int32_t IMapPlot::lIsRiverSide(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.IsRiverSide(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc96e0
int32_t IMapPlot::lIsRiverConnection(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverConnection);
}

// Linux XP2 RVA 0x2cc96f0
int32_t IMapPlot::lIsNEOfRiver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfRiver);
}

// Linux XP2 RVA 0x2cc9700
int32_t IMapPlot::lIsWOfRiver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfRiver);
}

// Linux XP2 RVA 0x2cc9710
int32_t IMapPlot::lIsNWOfRiver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfRiver);
}

// Linux XP2 RVA 0x2cc9720
int32_t IMapPlot::lGetRiverEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetRiverEFlowDirection);
}

// Linux XP2 RVA 0x2cc9730
int32_t IMapPlot::lGetRiverSEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetRiverSEFlowDirection);
}

// Linux XP2 RVA 0x2cc9740
int32_t IMapPlot::lGetRiverSWFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetRiverSWFlowDirection);
}

// Linux XP2 RVA 0x2cc9750
int32_t IMapPlot::lGetRiverCrossingCount(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetRiverCrossingCount);
}

// Linux XP2 RVA 0x2cc9760
int32_t IMapPlot::lIsRiverCrossing(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto direction = Args::toValue<DirectionTypes>(L, 2);
    Args::pushValue(L, view->edges().IsRiverCrossing(int(direction)));
    return 1;
}

// Linux XP2 RVA 0x2cc9770
int32_t IMapPlot::lIsNEOfCliff(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfCliff);
}

// Linux XP2 RVA 0x2cc9780
int32_t IMapPlot::lIsWOfCliff(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfCliff);
}

// Linux XP2 RVA 0x2cc9790
int32_t IMapPlot::lIsNWOfCliff(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfCliff);
}

// Linux XP2 RVA 0x2cc97a0
int32_t IMapPlot::lIsCoastalLand(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const int minimum = Args::toValue<int>(L, 2);
    Args::pushValue(L, view->terrain.world.build.game.IsCoastalLand(view->plot, minimum));
    return 1;
}

// Linux XP2 RVA 0x2cc97b0
int32_t IMapPlot::lGetResourceCount(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->terrain.world.build.tiles.at(view->plot.index).GetResourceCount());
    return 1;
}

// Linux XP2 RVA 0x2cc97c0
int32_t IMapPlot::lGetRouteType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    auto* routes = view->terrain.world.routes;
    if (!routes) return luaL_error(L, "Missing route builder.");
    Args::pushValue(L, routes->map.routes.at(view->plot.index).GetRouteType());
    return 1;
}

// Linux XP2 RVA 0x2cc97d0
int32_t IMapPlot::lIsRoute(lua_State* L) {
    auto* view = GetInstance(L, 1);
    auto* routes = view->terrain.world.routes;
    if (!routes) return luaL_error(L, "Missing route builder.");
    Args::pushValue(L, routes->map.routes.at(view->plot.index).IsRoute());
    return 1;
}

// Linux XP2 RVA 0x2cc97e0
int32_t IMapPlot::lIsRoutePillaged(lua_State* L) {
    auto* view = GetInstance(L, 1);
    auto* routes = view->terrain.world.routes;
    if (!routes) return luaL_error(L, "Missing route builder.");
    Args::pushValue(L, routes->map.routes.at(view->plot.index).IsRoutePillaged());
    return 1;
}

// Linux XP2 RVA 0x2cc97f0
int32_t IMapPlot::lHasFeatureBeenAdded(lua_State* L) {
    auto* view = GetInstance(L, 1);
    const auto* appeal = GameCore::Rules::Appeal::Instance::Get(view->terrain.world.build.game);
    if (!appeal) return luaL_error(L, "Missing feature planting context.");
    Args::pushValue(L, appeal->HasFeatureBeenAdded(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc9800
int32_t IMapPlot::lGetImprovementType(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, int(view->GetImprovement().GetType()));
    return 1;
}

// Linux XP2 RVA 0x2cc9810
int32_t IMapPlot::lIsImprovementPillaged(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, view->GetImprovement().IsPillaged());
    return 1;
}

// Linux XP2 RVA 0x2cc9820
int32_t IMapPlot::lGetImprovementOwner(lua_State* L) {
    auto* view = GetInstance(L, 1);
    Args::pushValue(L, int(view->GetImprovement().GetOwner()));
    return 1;
}

// XP2 pending 0x2cc9830
int32_t IMapPlot::lIsAdjacentToLand(lua_State * L) {
    /* XP2 assembly
    0x2cc9830: mov    rsi,QWORD PTR [rip+0xe45a39]        # 3b0f270 <GameCore::Map::Plot::Instance::IsAdjacentToLand() const+0xf458e0>
    0x2cc9837: xor    edx,edx
    0x2cc9839: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9830);
}

// XP2 pending 0x2cc9840
int32_t IMapPlot::lIsAdjacentToShallowWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9840: mov    rsi,QWORD PTR [rip+0xe495b1]        # 3b12df8 <GameCore::Map::Plot::Instance::IsAdjacentToShallowWater() const+0xf49388>
    0x2cc9847: xor    edx,edx
    0x2cc9849: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9840);
}

// Linux XP2 RVA 0x2cc9850
int32_t IMapPlot::lIsAdjacentOwned(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentOwned);
}

// Linux XP2 RVA 0x2cc9860
int32_t IMapPlot::lIsAdjacentPlayer(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentPlayer);
}

// Linux XP2 RVA 0x2cc9870
int32_t IMapPlot::lGetAppeal(lua_State* L) {
    auto* view = GetInstance(L, 1);
    auto& rules = view->terrain.world.build.yields;
    if (!view->tile().IsOwned() && !rules.unowned_appeal)
        return luaL_error(L, "Missing unowned appeal calculation.");
    Args::pushValue(L, rules.GetAppeal(view->plot));
    return 1;
}

// Linux XP2 RVA 0x2cc9090
void IMapPlot::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc90a0
const char* IMapPlot::GetTypeName() { return "Plot"; }

} // namespace GameCore::Lua
