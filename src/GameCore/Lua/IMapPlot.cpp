#include "GameCore/Lua/Utility/functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/plot_yield/plot_views.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Lua {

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

// XP2 pending 0x2cc7bf0
int32_t IMapPlot::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cc7bf0: push   r14
    0x2cc7bf2: push   rbx
    0x2cc7bf3: push   rax
    0x2cc7bf4: mov    rbx,rdi
    0x2cc7bf7: mov    esi,0x1
    0x2cc7bfc: mov    edx,0x1
    0x2cc7c01: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c06: mov    r14,rsp
    0x2cc7c09: mov    rdi,r14
    0x2cc7c0c: mov    rsi,rax
    0x2cc7c0f: call   1f54e50 <GameCore::Map::Plot::Instance::GetComponentID() const@plt>
    0x2cc7c14: mov    rdi,rbx
    0x2cc7c17: mov    rsi,r14
    0x2cc7c1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cc7c1f: mov    eax,0x1
    0x2cc7c24: add    rsp,0x8
    0x2cc7c28: pop    rbx
    0x2cc7c29: pop    r14
    0x2cc7c2b: ret
    */
    xp2::unimplemented(0x2cc7bf0);
}

// XP2 pending 0x2cc7c30
int32_t IMapPlot::lGetArea(lua_State * L) {
    /* XP2 assembly
    0x2cc7c30: push   rbx
    0x2cc7c31: mov    rbx,rdi
    0x2cc7c34: mov    esi,0x1
    0x2cc7c39: mov    edx,0x1
    0x2cc7c3e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c43: mov    rdi,rax
    0x2cc7c46: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x2cc7c4b: mov    rdi,rbx
    0x2cc7c4e: mov    rsi,rax
    0x2cc7c51: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc7c56: mov    eax,0x1
    0x2cc7c5b: pop    rbx
    0x2cc7c5c: ret
    */
    xp2::unimplemented(0x2cc7c30);
}

// XP2 pending 0x2cc7c60
int32_t IMapPlot::lGetAreaID(lua_State * L) {
    /* XP2 assembly
    0x2cc7c60: push   rbx
    0x2cc7c61: mov    rbx,rdi
    0x2cc7c64: mov    esi,0x1
    0x2cc7c69: mov    edx,0x1
    0x2cc7c6e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c73: mov    rdi,rax
    0x2cc7c76: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x2cc7c7b: test   rax,rax
    0x2cc7c7e: je     2cc7c8f
    0x2cc7c80: mov    rdi,rax
    0x2cc7c83: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc7c88: mov    rdi,rbx
    0x2cc7c8b: mov    esi,eax
    0x2cc7c8d: jmp    2cc7c97
    0x2cc7c8f: mov    esi,0xffffffff
    0x2cc7c94: mov    rdi,rbx
    0x2cc7c97: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7c9c: mov    eax,0x1
    0x2cc7ca1: pop    rbx
    0x2cc7ca2: ret
    */
    xp2::unimplemented(0x2cc7c60);
}

// XP2 pending 0x2cc7cb0
int32_t IMapPlot::lIsRiverCrossingToPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc7cb0: push   rbp
    0x2cc7cb1: push   r15
    0x2cc7cb3: push   r14
    0x2cc7cb5: push   r13
    0x2cc7cb7: push   r12
    0x2cc7cb9: push   rbx
    0x2cc7cba: sub    rsp,0x18
    0x2cc7cbe: mov    rbx,rdi
    0x2cc7cc1: mov    esi,0x1
    0x2cc7cc6: mov    edx,0x1
    0x2cc7ccb: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7cd0: mov    r14,rax
    0x2cc7cd3: mov    esi,0x2
    0x2cc7cd8: mov    edx,0x1
    0x2cc7cdd: mov    rdi,rbx
    0x2cc7ce0: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7ce5: mov    r15,rax
    0x2cc7ce8: xor    esi,esi
    0x2cc7cea: test   r14,r14
    0x2cc7ced: je     2cc7d37
    0x2cc7cef: test   r15,r15
    0x2cc7cf2: je     2cc7d37
    0x2cc7cf4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc7cf9: mov    r12,rax
    0x2cc7cfc: lea    r13,[rsp+0x10]
    0x2cc7d01: mov    rdi,r13
    0x2cc7d04: mov    rsi,r14
    0x2cc7d07: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc7d0c: lea    rbp,[rsp+0x8]
    0x2cc7d11: mov    rdi,rbp
    0x2cc7d14: mov    rsi,r15
    0x2cc7d17: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc7d1c: mov    rdi,r12
    0x2cc7d1f: mov    rsi,r13
    0x2cc7d22: mov    rdx,rbp
    0x2cc7d25: call   1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2cc7d2a: mov    rdi,r14
    0x2cc7d2d: mov    esi,eax
    0x2cc7d2f: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2cc7d34: movzx  esi,al
    0x2cc7d37: mov    rdi,rbx
    0x2cc7d3a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7d3f: mov    eax,0x1
    0x2cc7d44: add    rsp,0x18
    0x2cc7d48: pop    rbx
    0x2cc7d49: pop    r12
    0x2cc7d4b: pop    r13
    0x2cc7d4d: pop    r14
    0x2cc7d4f: pop    r15
    0x2cc7d51: pop    rbp
    0x2cc7d52: ret
    */
    xp2::unimplemented(0x2cc7cb0);
}

// XP2 pending 0x2cc7d60
int32_t IMapPlot::lIsRiverCrossingFlowClockwise(lua_State * L) {
    /* XP2 assembly
    0x2cc7d60: push   r14
    0x2cc7d62: push   rbx
    0x2cc7d63: push   rax
    0x2cc7d64: mov    rbx,rdi
    0x2cc7d67: mov    esi,0x1
    0x2cc7d6c: mov    edx,0x1
    0x2cc7d71: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7d76: mov    r14,rax
    0x2cc7d79: mov    esi,0x2
    0x2cc7d7e: mov    rdi,rbx
    0x2cc7d81: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc7d86: mov    rdi,r14
    0x2cc7d89: mov    esi,eax
    0x2cc7d8b: call   1f15860 <GameCore::Map::Plot::Instance::IsRiverCrossingFlowClockwise(GameCore::DirectionTypes) const@plt>
    0x2cc7d90: movzx  esi,al
    0x2cc7d93: mov    rdi,rbx
    0x2cc7d96: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7d9b: mov    eax,0x1
    0x2cc7da0: add    rsp,0x8
    0x2cc7da4: pop    rbx
    0x2cc7da5: pop    r14
    0x2cc7da7: ret
    */
    xp2::unimplemented(0x2cc7d60);
}

// XP2 pending 0x2cc7db0
int32_t IMapPlot::lGetResourceType(lua_State * L) {
    /* XP2 assembly
    0x2cc7db0: push   rbx
    0x2cc7db1: mov    rbx,rdi
    0x2cc7db4: mov    esi,0x1
    0x2cc7db9: mov    edx,0x1
    0x2cc7dbe: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7dc3: test   rax,rax
    0x2cc7dc6: je     2cc7dd4
    0x2cc7dc8: mov    rdi,rax
    0x2cc7dcb: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc7dd0: mov    esi,eax
    0x2cc7dd2: jmp    2cc7dd9
    0x2cc7dd4: mov    esi,0xffffffff
    0x2cc7dd9: mov    rdi,rbx
    0x2cc7ddc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7de1: mov    eax,0x1
    0x2cc7de6: pop    rbx
    0x2cc7de7: ret
    */
    xp2::unimplemented(0x2cc7db0);
}

// XP2 pending 0x2cc7df0
int32_t IMapPlot::lGetResourceTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2cc7df0: push   rbp
    0x2cc7df1: push   r14
    0x2cc7df3: push   rbx
    0x2cc7df4: mov    r14,rdi
    0x2cc7df7: mov    esi,0x1
    0x2cc7dfc: mov    edx,0x1
    0x2cc7e01: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7e06: mov    ebp,0xffffffff
    0x2cc7e0b: test   rax,rax
    0x2cc7e0e: je     2cc7e38
    0x2cc7e10: mov    rdi,rax
    0x2cc7e13: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc7e18: mov    ebx,eax
    0x2cc7e1a: cmp    ebx,0xffffffff
    0x2cc7e1d: je     2cc7e38
    0x2cc7e1f: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2cc7e24: mov    rdi,rax
    0x2cc7e27: mov    esi,ebx
    0x2cc7e29: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2cc7e2e: mov    rdi,rax
    0x2cc7e31: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2cc7e36: mov    ebp,eax
    0x2cc7e38: mov    rdi,r14
    0x2cc7e3b: mov    esi,ebp
    0x2cc7e3d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7e42: mov    eax,0x1
    0x2cc7e47: pop    rbx
    0x2cc7e48: pop    r14
    0x2cc7e4a: pop    rbp
    0x2cc7e4b: ret
    */
    xp2::unimplemented(0x2cc7df0);
}

// XP2 pending 0x2cc7e50
int32_t IMapPlot::lGetFeatureType(lua_State * L) {
    /* XP2 assembly
    0x2cc7e50: push   rbx
    0x2cc7e51: mov    rbx,rdi
    0x2cc7e54: mov    esi,0x1
    0x2cc7e59: mov    edx,0x1
    0x2cc7e5e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7e63: test   rax,rax
    0x2cc7e66: je     2cc7e74
    0x2cc7e68: mov    rdi,rax
    0x2cc7e6b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2cc7e70: mov    esi,eax
    0x2cc7e72: jmp    2cc7e79
    0x2cc7e74: mov    esi,0xffffffff
    0x2cc7e79: mov    rdi,rbx
    0x2cc7e7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7e81: mov    eax,0x1
    0x2cc7e86: pop    rbx
    0x2cc7e87: ret
    */
    xp2::unimplemented(0x2cc7e50);
}

// XP2 pending 0x2cc7e90
int32_t IMapPlot::lGetFeature(lua_State * L) {
    /* XP2 assembly
    0x2cc7e90: push   rbp
    0x2cc7e91: push   rbx
    0x2cc7e92: push   rax
    0x2cc7e93: mov    rbx,rdi
    0x2cc7e96: mov    ebp,0x1
    0x2cc7e9b: mov    esi,0x1
    0x2cc7ea0: mov    edx,0x1
    0x2cc7ea5: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7eaa: test   rax,rax
    0x2cc7ead: je     2cc7ebc
    0x2cc7eaf: mov    rdi,rbx
    0x2cc7eb2: mov    rsi,rax
    0x2cc7eb5: call   1f8b0f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cc7eba: jmp    2cc7ebe
    0x2cc7ebc: xor    ebp,ebp
    0x2cc7ebe: mov    eax,ebp
    0x2cc7ec0: add    rsp,0x8
    0x2cc7ec4: pop    rbx
    0x2cc7ec5: pop    rbp
    0x2cc7ec6: ret
    */
    xp2::unimplemented(0x2cc7e90);
}

// XP2 pending 0x2cc7ed0
int32_t IMapPlot::lGetTerrainType(lua_State * L) {
    /* XP2 assembly
    0x2cc7ed0: push   rbx
    0x2cc7ed1: mov    rbx,rdi
    0x2cc7ed4: mov    esi,0x1
    0x2cc7ed9: mov    edx,0x1
    0x2cc7ede: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7ee3: test   rax,rax
    0x2cc7ee6: je     2cc7ef4
    0x2cc7ee8: mov    rdi,rax
    0x2cc7eeb: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2cc7ef0: mov    esi,eax
    0x2cc7ef2: jmp    2cc7ef9
    0x2cc7ef4: mov    esi,0xffffffff
    0x2cc7ef9: mov    rdi,rbx
    0x2cc7efc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f01: mov    eax,0x1
    0x2cc7f06: pop    rbx
    0x2cc7f07: ret
    */
    xp2::unimplemented(0x2cc7ed0);
}

// XP2 pending 0x2cc7f10
int32_t IMapPlot::lGetTerrainClassType(lua_State * L) {
    /* XP2 assembly
    0x2cc7f10: push   rbx
    0x2cc7f11: mov    rbx,rdi
    0x2cc7f14: mov    esi,0x1
    0x2cc7f19: mov    edx,0x1
    0x2cc7f1e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7f23: test   rax,rax
    0x2cc7f26: je     2cc7f34
    0x2cc7f28: mov    rdi,rax
    0x2cc7f2b: call   1e6d8f0 <GameCore::Map::Plot::Instance::GetTerrainClassType() const@plt>
    0x2cc7f30: mov    esi,eax
    0x2cc7f32: jmp    2cc7f39
    0x2cc7f34: mov    esi,0xffffffff
    0x2cc7f39: mov    rdi,rbx
    0x2cc7f3c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f41: mov    eax,0x1
    0x2cc7f46: pop    rbx
    0x2cc7f47: ret
    */
    xp2::unimplemented(0x2cc7f10);
}

// XP2 pending 0x2cc7f50
int32_t IMapPlot::lGetDistrictType(lua_State * L) {
    /* XP2 assembly
    0x2cc7f50: push   rbx
    0x2cc7f51: mov    rbx,rdi
    0x2cc7f54: mov    esi,0x1
    0x2cc7f59: mov    edx,0x1
    0x2cc7f5e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7f63: test   rax,rax
    0x2cc7f66: je     2cc7f7d
    0x2cc7f68: mov    rcx,QWORD PTR [rax]
    0x2cc7f6b: mov    rdi,rax
    0x2cc7f6e: call   QWORD PTR [rcx+0x38]
    0x2cc7f71: mov    rdi,rax
    0x2cc7f74: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2cc7f79: mov    esi,eax
    0x2cc7f7b: jmp    2cc7f82
    0x2cc7f7d: mov    esi,0xffffffff
    0x2cc7f82: mov    rdi,rbx
    0x2cc7f85: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f8a: mov    eax,0x1
    0x2cc7f8f: pop    rbx
    0x2cc7f90: ret
    */
    xp2::unimplemented(0x2cc7f50);
}

// XP2 pending 0x2cc7fa0
int32_t IMapPlot::lGetDistrictID(lua_State * L) {
    /* XP2 assembly
    0x2cc7fa0: push   r14
    0x2cc7fa2: push   rbx
    0x2cc7fa3: sub    rsp,0x18
    0x2cc7fa7: mov    rbx,rdi
    0x2cc7faa: lea    rdi,[rsp+0x8]
    0x2cc7faf: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cc7fb4: mov    esi,0x1
    0x2cc7fb9: mov    edx,0x1
    0x2cc7fbe: mov    rdi,rbx
    0x2cc7fc1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7fc6: test   rax,rax
    0x2cc7fc9: je     2cc7ff1
    0x2cc7fcb: mov    rcx,QWORD PTR [rax]
    0x2cc7fce: mov    rdi,rax
    0x2cc7fd1: call   QWORD PTR [rcx+0x38]
    0x2cc7fd4: lea    r14,[rsp+0x10]
    0x2cc7fd9: mov    rdi,r14
    0x2cc7fdc: mov    rsi,rax
    0x2cc7fdf: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2cc7fe4: lea    rdi,[rsp+0x8]
    0x2cc7fe9: mov    rsi,r14
    0x2cc7fec: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2cc7ff1: lea    rdi,[rsp+0x8]
    0x2cc7ff6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cc7ffb: mov    rdi,rbx
    0x2cc7ffe: mov    esi,eax
    0x2cc8000: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8005: mov    eax,0x1
    0x2cc800a: add    rsp,0x18
    0x2cc800e: pop    rbx
    0x2cc800f: pop    r14
    0x2cc8011: ret
    */
    xp2::unimplemented(0x2cc7fa0);
}

// XP2 pending 0x2cc8020
int32_t IMapPlot::lIsInternalOnlyDistrict(lua_State * L) {
    /* XP2 assembly
    0x2cc8020: push   rbp
    0x2cc8021: push   r14
    0x2cc8023: push   rbx
    0x2cc8024: mov    r14,rdi
    0x2cc8027: mov    esi,0x1
    0x2cc802c: mov    edx,0x1
    0x2cc8031: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8036: mov    rbx,rax
    0x2cc8039: xor    ebp,ebp
    0x2cc803b: test   rbx,rbx
    0x2cc803e: je     2cc8061
    0x2cc8040: mov    rdi,rbx
    0x2cc8043: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x2cc8048: cmp    eax,0xffffffff
    0x2cc804b: je     2cc8061
    0x2cc804d: mov    rax,QWORD PTR [rbx]
    0x2cc8050: mov    rdi,rbx
    0x2cc8053: call   QWORD PTR [rax+0x38]
    0x2cc8056: mov    rdi,rax
    0x2cc8059: call   1f1fd80 <GameCore::Map::Plot::CityAttributes::IsInternalOnlyDistrict() const@plt>
    0x2cc805e: movzx  ebp,al
    0x2cc8061: mov    rdi,r14
    0x2cc8064: mov    esi,ebp
    0x2cc8066: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc806b: mov    eax,0x1
    0x2cc8070: pop    rbx
    0x2cc8071: pop    r14
    0x2cc8073: pop    rbp
    0x2cc8074: ret
    */
    xp2::unimplemented(0x2cc8020);
}

// XP2 pending 0x2cc8080
int32_t IMapPlot::lGetWonderType(lua_State * L) {
    /* XP2 assembly
    0x2cc8080: push   rbx
    0x2cc8081: mov    rbx,rdi
    0x2cc8084: mov    esi,0x1
    0x2cc8089: mov    edx,0x1
    0x2cc808e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8093: test   rax,rax
    0x2cc8096: je     2cc80ad
    0x2cc8098: mov    rcx,QWORD PTR [rax]
    0x2cc809b: mov    rdi,rax
    0x2cc809e: call   QWORD PTR [rcx+0x38]
    0x2cc80a1: mov    rdi,rax
    0x2cc80a4: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x2cc80a9: mov    esi,eax
    0x2cc80ab: jmp    2cc80b2
    0x2cc80ad: mov    esi,0xffffffff
    0x2cc80b2: mov    rdi,rbx
    0x2cc80b5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc80ba: mov    eax,0x1
    0x2cc80bf: pop    rbx
    0x2cc80c0: ret
    */
    xp2::unimplemented(0x2cc8080);
}

// XP2 pending 0x2cc80d0
int32_t IMapPlot::lIsWonderComplete(lua_State * L) {
    /* XP2 assembly
    0x2cc80d0: push   rbx
    0x2cc80d1: mov    rbx,rdi
    0x2cc80d4: mov    esi,0x1
    0x2cc80d9: mov    edx,0x1
    0x2cc80de: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc80e3: test   rax,rax
    0x2cc80e6: je     2cc80fe
    0x2cc80e8: mov    rcx,QWORD PTR [rax]
    0x2cc80eb: mov    rdi,rax
    0x2cc80ee: call   QWORD PTR [rcx+0x38]
    0x2cc80f1: mov    rdi,rax
    0x2cc80f4: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x2cc80f9: movzx  esi,al
    0x2cc80fc: jmp    2cc8100
    0x2cc80fe: xor    esi,esi
    0x2cc8100: mov    rdi,rbx
    0x2cc8103: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8108: mov    eax,0x1
    0x2cc810d: pop    rbx
    0x2cc810e: ret
    */
    xp2::unimplemented(0x2cc80d0);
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

// XP2 pending 0x2cc8300
int32_t IMapPlot::lIsAdjacentToArea(lua_State * L) {
    /* XP2 assembly
    0x2cc8300: push   r14
    0x2cc8302: push   rbx
    0x2cc8303: push   rax
    0x2cc8304: mov    rbx,rdi
    0x2cc8307: mov    esi,0x1
    0x2cc830c: mov    edx,0x1
    0x2cc8311: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8316: mov    r14,rax
    0x2cc8319: mov    esi,0x2
    0x2cc831e: mov    edx,0x1
    0x2cc8323: mov    rdi,rbx
    0x2cc8326: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc832b: mov    rdi,rax
    0x2cc832e: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc8333: mov    rdi,r14
    0x2cc8336: mov    esi,eax
    0x2cc8338: call   1e160c0 <GameCore::Map::Plot::Instance::IsAdjacentToArea(int) const@plt>
    0x2cc833d: movzx  esi,al
    0x2cc8340: mov    rdi,rbx
    0x2cc8343: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8348: mov    eax,0x1
    0x2cc834d: add    rsp,0x8
    0x2cc8351: pop    rbx
    0x2cc8352: pop    r14
    0x2cc8354: ret
    */
    xp2::unimplemented(0x2cc8300);
}

// XP2 pending 0x2cc8360
int32_t IMapPlot::lSharesAdjacentArea(lua_State * L) {
    /* XP2 assembly
    0x2cc8360: push   r14
    0x2cc8362: push   rbx
    0x2cc8363: push   rax
    0x2cc8364: mov    rbx,rdi
    0x2cc8367: mov    esi,0x1
    0x2cc836c: mov    edx,0x1
    0x2cc8371: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8376: mov    r14,rax
    0x2cc8379: mov    esi,0x2
    0x2cc837e: mov    edx,0x1
    0x2cc8383: mov    rdi,rbx
    0x2cc8386: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc838b: mov    rdi,r14
    0x2cc838e: mov    rsi,rax
    0x2cc8391: call   1f15b60 <GameCore::Map::Plot::Instance::SharesAdjacentArea(GameCore::Map::Plot::Instance const*) const@plt>
    0x2cc8396: movzx  esi,al
    0x2cc8399: mov    rdi,rbx
    0x2cc839c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc83a1: mov    eax,0x1
    0x2cc83a6: add    rsp,0x8
    0x2cc83aa: pop    rbx
    0x2cc83ab: pop    r14
    0x2cc83ad: ret
    */
    xp2::unimplemented(0x2cc8360);
}

// XP2 pending 0x2cc83b0
int32_t IMapPlot::lGetNearestLandArea(lua_State * L) {
    /* XP2 assembly
    0x2cc83b0: push   rbx
    0x2cc83b1: mov    rbx,rdi
    0x2cc83b4: mov    esi,0x1
    0x2cc83b9: mov    edx,0x1
    0x2cc83be: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc83c3: mov    rdi,rax
    0x2cc83c6: call   1eefef0 <GameCore::Map::Plot::Instance::GetNearestLandArea() const@plt>
    0x2cc83cb: mov    rdi,rbx
    0x2cc83ce: mov    rsi,rax
    0x2cc83d1: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc83d6: mov    eax,0x1
    0x2cc83db: pop    rbx
    0x2cc83dc: ret
    */
    xp2::unimplemented(0x2cc83b0);
}

// XP2 pending 0x2cc83e0
int32_t IMapPlot::lGetNearestLandPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc83e0: push   rbx
    0x2cc83e1: mov    rbx,rdi
    0x2cc83e4: mov    esi,0x1
    0x2cc83e9: mov    edx,0x1
    0x2cc83ee: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc83f3: mov    rdi,rax
    0x2cc83f6: call   1eaf060 <GameCore::Map::Plot::Instance::GetNearestLandPlot() const@plt>
    0x2cc83fb: mov    rdi,rbx
    0x2cc83fe: mov    rsi,rax
    0x2cc8401: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cc8406: mov    eax,0x1
    0x2cc840b: pop    rbx
    0x2cc840c: ret
    */
    xp2::unimplemented(0x2cc83e0);
}

// XP2 pending 0x2cc8410
int32_t IMapPlot::lGetContinentType(lua_State * L) {
    /* XP2 assembly
    0x2cc8410: push   rbx
    0x2cc8411: mov    rbx,rdi
    0x2cc8414: mov    esi,0x1
    0x2cc8419: mov    edx,0x1
    0x2cc841e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8423: test   rax,rax
    0x2cc8426: je     2cc8437
    0x2cc8428: mov    rdi,rax
    0x2cc842b: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2cc8430: mov    rdi,rbx
    0x2cc8433: mov    esi,eax
    0x2cc8435: jmp    2cc843c
    0x2cc8437: xor    esi,esi
    0x2cc8439: mov    rdi,rbx
    0x2cc843c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8441: mov    eax,0x1
    0x2cc8446: pop    rbx
    0x2cc8447: ret
    */
    xp2::unimplemented(0x2cc8410);
}

// XP2 pending 0x2cc8450
int32_t IMapPlot::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2cc8450: push   rbp
    0x2cc8451: push   r15
    0x2cc8453: push   r14
    0x2cc8455: push   r13
    0x2cc8457: push   r12
    0x2cc8459: push   rbx
    0x2cc845a: push   rax
    0x2cc845b: mov    rbx,rdi
    0x2cc845e: mov    esi,0x1
    0x2cc8463: mov    edx,0x1
    0x2cc8468: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc846d: mov    r14,rax
    0x2cc8470: mov    esi,0x2
    0x2cc8475: mov    rdi,rbx
    0x2cc8478: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc847d: mov    r15d,eax
    0x2cc8480: mov    rax,QWORD PTR [r14]
    0x2cc8483: mov    esi,0x49ec56a8
    0x2cc8488: mov    rdi,r14
    0x2cc848b: call   QWORD PTR [rax+0x10]
    0x2cc848e: test   al,al
    0x2cc8490: je     2cc849f
    0x2cc8492: xor    r13d,r13d
    0x2cc8495: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x2cc849a: mov    r12d,eax
    0x2cc849d: jmp    2cc84a8
    0x2cc849f: mov    r13b,0x1
    0x2cc84a2: mov    r12d,0xffffffff
    0x2cc84a8: mov    rdi,rbx
    0x2cc84ab: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc84b0: cmp    eax,0x3
    0x2cc84b3: jl     2cc84c5
    0x2cc84b5: mov    esi,0x3
    0x2cc84ba: mov    rdi,rbx
    0x2cc84bd: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cc84c2: mov    r13d,eax
    0x2cc84c5: mov    rdi,rbx
    0x2cc84c8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc84cd: cmp    eax,0x4
    0x2cc84d0: jl     2cc84fc
    0x2cc84d2: mov    esi,0x4
    0x2cc84d7: mov    rdi,rbx
    0x2cc84da: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc84df: mov    ebp,eax
    0x2cc84e1: cmp    ebp,0xffffffff
    0x2cc84e4: je     2cc84f9
    0x2cc84e6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cc84eb: mov    rdi,rax
    0x2cc84ee: mov    esi,ebp
    0x2cc84f0: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cc84f5: test   al,al
    0x2cc84f7: je     2cc84fc
    0x2cc84f9: mov    r12d,ebp
    0x2cc84fc: test   r14,r14
    0x2cc84ff: je     2cc851a
    0x2cc8501: movzx  ecx,r13b
    0x2cc8505: mov    rdi,r14
    0x2cc8508: mov    esi,r15d
    0x2cc850b: mov    edx,r12d
    0x2cc850e: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2cc8513: mov    rdi,rbx
    0x2cc8516: mov    esi,eax
    0x2cc8518: jmp    2cc851f
    0x2cc851a: xor    esi,esi
    0x2cc851c: mov    rdi,rbx
    0x2cc851f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8524: mov    eax,0x1
    0x2cc8529: add    rsp,0x8
    0x2cc852d: pop    rbx
    0x2cc852e: pop    r12
    0x2cc8530: pop    r13
    0x2cc8532: pop    r14
    0x2cc8534: pop    r15
    0x2cc8536: pop    rbp
    0x2cc8537: ret
    */
    xp2::unimplemented(0x2cc8450);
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

// XP2 pending 0x2cc8680
int32_t IMapPlot::lGetAdjacencyYield(lua_State * L) {
    /* XP2 assembly
    0x2cc8680: push   rbp
    0x2cc8681: push   r15
    0x2cc8683: push   r14
    0x2cc8685: push   r12
    0x2cc8687: push   rbx
    0x2cc8688: mov    rbx,rdi
    0x2cc868b: mov    esi,0x1
    0x2cc8690: mov    edx,0x1
    0x2cc8695: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc869a: mov    r14,rax
    0x2cc869d: xor    ebp,ebp
    0x2cc869f: test   r14,r14
    0x2cc86a2: je     2cc8702
    0x2cc86a4: mov    rdi,rbx
    0x2cc86a7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc86ac: cmp    eax,0x5
    0x2cc86af: jl     2cc8702
    0x2cc86b1: mov    esi,0x2
    0x2cc86b6: mov    rdi,rbx
    0x2cc86b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86be: mov    r15d,eax
    0x2cc86c1: mov    esi,0x3
    0x2cc86c6: mov    rdi,rbx
    0x2cc86c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86ce: mov    r12d,eax
    0x2cc86d1: mov    esi,0x4
    0x2cc86d6: mov    rdi,rbx
    0x2cc86d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86de: mov    ebp,eax
    0x2cc86e0: mov    esi,0x5
    0x2cc86e5: mov    rdi,rbx
    0x2cc86e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86ed: mov    rdi,r14
    0x2cc86f0: mov    esi,r15d
    0x2cc86f3: mov    edx,r12d
    0x2cc86f6: mov    ecx,ebp
    0x2cc86f8: mov    r8d,eax
    0x2cc86fb: call   1e31370 <GameCore::Map::Plot::Instance::GetAdjacencyYield(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes) const@plt>
    0x2cc8700: mov    ebp,eax
    0x2cc8702: mov    rdi,rbx
    0x2cc8705: mov    esi,ebp
    0x2cc8707: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc870c: mov    eax,0x1
    0x2cc8711: pop    rbx
    0x2cc8712: pop    r12
    0x2cc8714: pop    r14
    0x2cc8716: pop    r15
    0x2cc8718: pop    rbp
    0x2cc8719: ret
    */
    xp2::unimplemented(0x2cc8680);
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

// XP2 pending 0x2cc8fc0
int32_t IMapPlot::lSetOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc8fc0: mov    rsi,QWORD PTR [rip+0xe4a5a9]        # 3b13570 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)+0xf4a7c0>
    0x2cc8fc7: xor    edx,edx
    0x2cc8fc9: jmp    1f3caf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int>(lua_State*, void (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, unsigned int))@plt>
    */
    xp2::unimplemented(0x2cc8fc0);
}

// Linux XP2 RVA 0x2cc8fd0
int32_t IMapPlot::lSetProperty(lua_State* L) {
    /* XP2 assembly
    0x2cc8fd0: push   r15
    0x2cc8fd2: push   r14
    0x2cc8fd4: push   r12
    0x2cc8fd6: push   rbx
    0x2cc8fd7: sub    rsp,0x28
    0x2cc8fdb: mov    rbx,rdi
    0x2cc8fde: mov    esi,0x1
    0x2cc8fe3: mov    edx,0x1
    0x2cc8fe8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8fed: mov    r15,rax
    0x2cc8ff0: mov    rax,QWORD PTR [r15]
    0x2cc8ff3: mov    rdi,r15
    0x2cc8ff6: call   QWORD PTR [rax+0x60]
    0x2cc8ff9: lea    rcx,[rsp+0xc]
    0x2cc8ffe: mov    esi,0x2
    0x2cc9003: mov    rdi,rbx
    0x2cc9006: mov    rdx,rax
    0x2cc9009: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cc900e: mov    r14d,eax
    0x2cc9011: lea    eax,[r14-0x3]
    0x2cc9015: cmp    eax,0x1
    0x2cc9018: ja     2cc9080
    0x2cc901a: lea    rdi,[rsp+0x10]
    0x2cc901f: mov    esi,0x6195d70f
    0x2cc9024: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cc9029: lea    rbx,[rsp+0x20]
    0x2cc902e: mov    rdi,rbx
    0x2cc9031: mov    rsi,r15
    0x2cc9034: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc9039: mov    edx,DWORD PTR [rsp+0xc]
    0x2cc903d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cc9042: mov    rsi,rbx
    0x2cc9045: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2cc904a: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2cc904f: mov    rdi,rax
    0x2cc9052: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2cc9057: lea    rbx,[rax+0x1140]
    0x2cc905e: lea    r12,[rsp+0x18]
    0x2cc9063: mov    rdi,r12
    0x2cc9066: mov    rsi,r15
    0x2cc9069: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc906e: mov    edx,DWORD PTR [rsp+0xc]
    0x2cc9072: mov    rdi,rbx
    0x2cc9075: mov    rsi,r12
    0x2cc9078: mov    ecx,r14d
    0x2cc907b: call   1f99cc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::PlotCoord, unsigned int, int)@plt>
    0x2cc9080: xor    eax,eax
    0x2cc9082: add    rsp,0x28
    0x2cc9086: pop    rbx
    0x2cc9087: pop    r12
    0x2cc9089: pop    r14
    0x2cc908b: pop    r15
    0x2cc908d: ret
    */
    auto* owner = GetInstance(L, 1);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        // XP2 sends the reporting event before dispatching the gameplay signal.
        auto& signals = ScriptMapBindings::Get(L).map.world.game.GetSignals();
        signals.plot_property_changed.Emit(owner->plot.GetLocation(), key, int(result));
    }
    return 0;
}

// XP2 pending 0x2cc90b0
bool IMapPlot::GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc90b0: push   rbp
    0x2cc90b1: push   r15
    0x2cc90b3: push   r14
    0x2cc90b5: push   r13
    0x2cc90b7: push   r12
    0x2cc90b9: push   rbx
    0x2cc90ba: push   rax
    0x2cc90bb: mov    r14,r8
    0x2cc90be: mov    ebp,ecx
    0x2cc90c0: mov    r12d,edx
    0x2cc90c3: mov    r15,rsi
    0x2cc90c6: mov    r13,rdi
    0x2cc90c9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc90ce: mov    ebx,0x1
    0x2cc90d3: sub    ebx,r12d
    0x2cc90d6: sub    ebx,ebp
    0x2cc90d8: add    ebx,eax
    0x2cc90da: test   ebx,ebx
    0x2cc90dc: jle    2cc915a
    0x2cc90de: lea    rdx,[rip+0x23b61b]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc90e5: mov    rdi,r13
    0x2cc90e8: mov    esi,r12d
    0x2cc90eb: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc90f0: test   al,al
    0x2cc90f2: je     2cc9113
    0x2cc90f4: mov    edx,0x1
    0x2cc90f9: mov    rdi,r13
    0x2cc90fc: mov    esi,r12d
    0x2cc90ff: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9104: test   rax,rax
    0x2cc9107: je     2cc9166
    0x2cc9109: mov    rdi,rax
    0x2cc910c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc9111: jmp    2cc916b
    0x2cc9113: cmp    ebx,0x1
    0x2cc9116: je     2cc9177
    0x2cc9118: cmp    ebx,0x2
    0x2cc911b: jne    2cc915a
    0x2cc911d: mov    rdi,r13
    0x2cc9120: mov    esi,r12d
    0x2cc9123: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9128: mov    ebp,eax
    0x2cc912a: lea    esi,[r12+0x1]
    0x2cc912f: mov    rdi,r13
    0x2cc9132: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9137: mov    ebx,eax
    0x2cc9139: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc913e: mov    rdi,rax
    0x2cc9141: mov    esi,ebp
    0x2cc9143: mov    edx,ebx
    0x2cc9145: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2cc914a: mov    DWORD PTR [r15],eax
    0x2cc914d: mov    al,0x1
    0x2cc914f: test   r14,r14
    0x2cc9152: je     2cc9193
    0x2cc9154: add    r12d,0x2
    0x2cc9158: jmp    2cc9190
    0x2cc915a: test   r14,r14
    0x2cc915d: je     2cc9162
    0x2cc915f: mov    DWORD PTR [r14],r12d
    0x2cc9162: xor    eax,eax
    0x2cc9164: jmp    2cc9193
    0x2cc9166: mov    eax,0xffffffff
    0x2cc916b: mov    DWORD PTR [r15],eax
    0x2cc916e: mov    al,0x1
    0x2cc9170: test   r14,r14
    0x2cc9173: jne    2cc9190
    0x2cc9175: jmp    2cc9193
    0x2cc9177: mov    rdi,r13
    0x2cc917a: mov    esi,r12d
    0x2cc917d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9182: mov    DWORD PTR [r15],eax
    0x2cc9185: mov    al,0x1
    0x2cc9187: test   r14,r14
    0x2cc918a: je     2cc9193
    0x2cc918c: add    r12d,0x1
    0x2cc9190: mov    DWORD PTR [r14],r12d
    0x2cc9193: add    rsp,0x8
    0x2cc9197: pop    rbx
    0x2cc9198: pop    r12
    0x2cc919a: pop    r13
    0x2cc919c: pop    r14
    0x2cc919e: pop    r15
    0x2cc91a0: pop    rbp
    0x2cc91a1: ret
    */
    xp2::unimplemented(0x2cc90b0);
}

// XP2 pending 0x2cc92b0
bool IMapPlot::GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc92b0: push   rbp
    0x2cc92b1: push   r15
    0x2cc92b3: push   r14
    0x2cc92b5: push   r12
    0x2cc92b7: push   rbx
    0x2cc92b8: mov    r14,r8
    0x2cc92bb: mov    ebp,ecx
    0x2cc92bd: mov    r12d,edx
    0x2cc92c0: mov    r15,rsi
    0x2cc92c3: mov    rbx,rdi
    0x2cc92c6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc92cb: mov    ecx,0x1
    0x2cc92d0: sub    ecx,r12d
    0x2cc92d3: sub    ecx,ebp
    0x2cc92d5: add    ecx,eax
    0x2cc92d7: cmp    ecx,0x1
    0x2cc92da: je     2cc931f
    0x2cc92dc: cmp    ecx,0x2
    0x2cc92df: jne    2cc9347
    0x2cc92e1: mov    rdi,rbx
    0x2cc92e4: mov    esi,r12d
    0x2cc92e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc92ec: mov    ebp,eax
    0x2cc92ee: lea    esi,[r12+0x1]
    0x2cc92f3: mov    rdi,rbx
    0x2cc92f6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc92fb: mov    ebx,eax
    0x2cc92fd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc9302: mov    rcx,QWORD PTR [rax]
    0x2cc9305: mov    rdi,rax
    0x2cc9308: mov    esi,ebp
    0x2cc930a: mov    edx,ebx
    0x2cc930c: call   QWORD PTR [rcx+0x68]
    0x2cc930f: mov    QWORD PTR [r15],rax
    0x2cc9312: mov    al,0x1
    0x2cc9314: test   r14,r14
    0x2cc9317: je     2cc9381
    0x2cc9319: add    r12d,0x2
    0x2cc931d: jmp    2cc937e
    0x2cc931f: lea    rdx,[rip+0x23b3da]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc9326: mov    rdi,rbx
    0x2cc9329: mov    esi,r12d
    0x2cc932c: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc9331: test   al,al
    0x2cc9333: je     2cc9353
    0x2cc9335: mov    edx,0x1
    0x2cc933a: mov    rdi,rbx
    0x2cc933d: mov    esi,r12d
    0x2cc9340: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9345: jmp    2cc9370
    0x2cc9347: test   r14,r14
    0x2cc934a: je     2cc934f
    0x2cc934c: mov    DWORD PTR [r14],r12d
    0x2cc934f: xor    eax,eax
    0x2cc9351: jmp    2cc9381
    0x2cc9353: mov    rdi,rbx
    0x2cc9356: mov    esi,r12d
    0x2cc9359: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc935e: mov    ebx,eax
    0x2cc9360: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc9365: mov    rcx,QWORD PTR [rax]
    0x2cc9368: mov    rdi,rax
    0x2cc936b: mov    esi,ebx
    0x2cc936d: call   QWORD PTR [rcx+0x48]
    0x2cc9370: mov    QWORD PTR [r15],rax
    0x2cc9373: mov    al,0x1
    0x2cc9375: test   r14,r14
    0x2cc9378: je     2cc9381
    0x2cc937a: add    r12d,0x1
    0x2cc937e: mov    DWORD PTR [r14],r12d
    0x2cc9381: pop    rbx
    0x2cc9382: pop    r12
    0x2cc9384: pop    r14
    0x2cc9386: pop    r15
    0x2cc9388: pop    rbp
    0x2cc9389: ret
    */
    xp2::unimplemented(0x2cc92b0);
}

// XP2 pending 0x2cc9470
bool IMapPlot::EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc9470: push   rbp
    0x2cc9471: push   r15
    0x2cc9473: push   r14
    0x2cc9475: push   r13
    0x2cc9477: push   r12
    0x2cc9479: push   rbx
    0x2cc947a: push   rax
    0x2cc947b: mov    r14,rcx
    0x2cc947e: mov    r12d,edx
    0x2cc9481: mov    r15,rsi
    0x2cc9484: mov    rbx,rdi
    0x2cc9487: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc948c: mov    ebp,eax
    0x2cc948e: cmp    ebp,r12d
    0x2cc9491: jge    2cc9497
    0x2cc9493: xor    eax,eax
    0x2cc9495: jmp    2cc9515
    0x2cc9497: lea    rdx,[rip+0x23b262]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc949e: mov    rdi,rbx
    0x2cc94a1: mov    esi,r12d
    0x2cc94a4: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc94a9: test   al,al
    0x2cc94ab: je     2cc94cd
    0x2cc94ad: mov    edx,0x1
    0x2cc94b2: mov    rdi,rbx
    0x2cc94b5: mov    esi,r12d
    0x2cc94b8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc94bd: mov    QWORD PTR [r15],rax
    0x2cc94c0: mov    al,0x1
    0x2cc94c2: test   r14,r14
    0x2cc94c5: je     2cc9515
    0x2cc94c7: add    r12d,0x1
    0x2cc94cb: jmp    2cc9512
    0x2cc94cd: cmp    ebp,r12d
    0x2cc94d0: jle    2cc9493
    0x2cc94d2: lea    ebp,[r12+0x1]
    0x2cc94d7: mov    rdi,rbx
    0x2cc94da: mov    esi,r12d
    0x2cc94dd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc94e2: mov    r13d,eax
    0x2cc94e5: mov    rdi,rbx
    0x2cc94e8: mov    esi,ebp
    0x2cc94ea: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc94ef: mov    ebx,eax
    0x2cc94f1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc94f6: mov    rcx,QWORD PTR [rax]
    0x2cc94f9: mov    rdi,rax
    0x2cc94fc: mov    esi,r13d
    0x2cc94ff: mov    edx,ebx
    0x2cc9501: call   QWORD PTR [rcx+0x60]
    0x2cc9504: mov    QWORD PTR [r15],rax
    0x2cc9507: mov    al,0x1
    0x2cc9509: test   r14,r14
    0x2cc950c: je     2cc9515
    0x2cc950e: add    r12d,0x2
    0x2cc9512: mov    DWORD PTR [r14],r12d
    0x2cc9515: add    rsp,0x8
    0x2cc9519: pop    rbx
    0x2cc951a: pop    r12
    0x2cc951c: pop    r13
    0x2cc951e: pop    r14
    0x2cc9520: pop    r15
    0x2cc9522: pop    rbp
    0x2cc9523: ret
    */
    xp2::unimplemented(0x2cc9470);
}

// XP2 pending 0x2cc9540
int32_t IMapPlot::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2cc9540: mov    rsi,QWORD PTR [rip+0xe40ef1]        # 3b0a438 <GameCore::Map::Plot::Instance::GetX() const+0x1a17288>
    0x2cc9547: xor    edx,edx
    0x2cc9549: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9540);
}

// XP2 pending 0x2cc9550
int32_t IMapPlot::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2cc9550: mov    rsi,QWORD PTR [rip+0xe3ec79]        # 3b081d0 <GameCore::Map::Plot::Instance::GetY() const+0x1a15010>
    0x2cc9557: xor    edx,edx
    0x2cc9559: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9550);
}

// XP2 pending 0x2cc9560
int32_t IMapPlot::lIsAt(lua_State * L) {
    /* XP2 assembly
    0x2cc9560: mov    rsi,QWORD PTR [rip+0xe431a1]        # 3b0c708 <GameCore::Map::Plot::Instance::IsAt(int, int) const+0xe429d8>
    0x2cc9567: xor    edx,edx
    0x2cc9569: jmp    1e4d270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int, int>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(int, int) const)@plt>
    */
    xp2::unimplemented(0x2cc9560);
}

// XP2 pending 0x2cc9570
int32_t IMapPlot::lGetIndex(lua_State * L) {
    /* XP2 assembly
    0x2cc9570: mov    rsi,QWORD PTR [rip+0xe46159]        # 3b0f6d0 <GameCore::Map::Plot::Instance::GetIndex() const+0xf46940>
    0x2cc9577: xor    edx,edx
    0x2cc9579: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9570);
}

// XP2 pending 0x2cc9580
int32_t IMapPlot::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc9580: mov    rsi,QWORD PTR [rip+0xe53f91]        # 3b1d518 <GameCore::Map::Plot::Instance::GetOwner() const+0x1b3b148>
    0x2cc9587: xor    edx,edx
    0x2cc9589: jmp    1f332d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9580);
}

// XP2 pending 0x2cc9590
int32_t IMapPlot::lIsOwned(lua_State * L) {
    /* XP2 assembly
    0x2cc9590: mov    rsi,QWORD PTR [rip+0xe58809]        # 3b21da0 <GameCore::Map::Plot::Instance::IsOwned() const+0x19e4bb0>
    0x2cc9597: xor    edx,edx
    0x2cc9599: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9590);
}

// XP2 pending 0x2cc95a0
int32_t IMapPlot::lIsFlatlands(lua_State * L) {
    /* XP2 assembly
    0x2cc95a0: mov    rsi,QWORD PTR [rip+0xe57119]        # 3b206c0 <GameCore::Map::Plot::Instance::IsFlatlands() const+0xe568c0>
    0x2cc95a7: xor    edx,edx
    0x2cc95a9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95a0);
}

// XP2 pending 0x2cc95b0
int32_t IMapPlot::lIsHills(lua_State * L) {
    /* XP2 assembly
    0x2cc95b0: mov    rsi,QWORD PTR [rip+0xe500b9]        # 3b19670 <GameCore::Map::Plot::Instance::IsHills() const+0xf4fc30>
    0x2cc95b7: xor    edx,edx
    0x2cc95b9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95b0);
}

// XP2 pending 0x2cc95c0
int32_t IMapPlot::lIsOpenGround(lua_State * L) {
    /* XP2 assembly
    0x2cc95c0: mov    rsi,QWORD PTR [rip+0xe4ec71]        # 3b18238 <GameCore::Map::Plot::Instance::IsOpenGround() const+0xe4e408>
    0x2cc95c7: xor    edx,edx
    0x2cc95c9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95c0);
}

// XP2 pending 0x2cc95d0
int32_t IMapPlot::lIsRoughGround(lua_State * L) {
    /* XP2 assembly
    0x2cc95d0: mov    rsi,QWORD PTR [rip+0xe54141]        # 3b1d718 <GameCore::Map::Plot::Instance::IsRoughGround() const+0xe538a8>
    0x2cc95d7: xor    edx,edx
    0x2cc95d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95d0);
}

// XP2 pending 0x2cc95e0
int32_t IMapPlot::lIsMountain(lua_State * L) {
    /* XP2 assembly
    0x2cc95e0: mov    rsi,QWORD PTR [rip+0xe49f59]        # 3b13540 <GameCore::Map::Plot::Instance::IsMountain() const+0x1a2ffc0>
    0x2cc95e7: xor    edx,edx
    0x2cc95e9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95e0);
}

// XP2 pending 0x2cc95f0
int32_t IMapPlot::lIsCanyon(lua_State * L) {
    /* XP2 assembly
    0x2cc95f0: mov    rsi,QWORD PTR [rip+0xe49009]        # 3b12600 <GameCore::Map::Plot::Instance::IsCanyon() const+0xf48a00>
    0x2cc95f7: xor    edx,edx
    0x2cc95f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc95f0);
}

// XP2 pending 0x2cc9600
int32_t IMapPlot::lIsRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9600: mov    rsi,QWORD PTR [rip+0xe47961]        # 3b10f68 <GameCore::Map::Plot::Instance::IsRiver() const+0x1a321d8>
    0x2cc9607: xor    edx,edx
    0x2cc9609: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9600);
}

// XP2 pending 0x2cc9610
int32_t IMapPlot::lIsWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9610: mov    rsi,QWORD PTR [rip+0xe56111]        # 3b1f728 <GameCore::Map::Plot::Instance::IsWater() const+0xf55f58>
    0x2cc9617: xor    edx,edx
    0x2cc9619: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9610);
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

// XP2 pending 0x2cc9630
int32_t IMapPlot::lIsLake(lua_State * L) {
    /* XP2 assembly
    0x2cc9630: mov    rsi,QWORD PTR [rip+0xe3dd71]        # 3b073a8 <GameCore::Map::Plot::Instance::IsLake() const+0xf3d8c8>
    0x2cc9637: xor    edx,edx
    0x2cc9639: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9630);
}

// XP2 pending 0x2cc9640
int32_t IMapPlot::lIsFreshWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9640: mov    rsi,QWORD PTR [rip+0xe4f331]        # 3b18978 <GameCore::Map::Plot::Instance::IsFreshWater() const+0xf4ee78>
    0x2cc9647: xor    edx,edx
    0x2cc9649: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9640);
}

// XP2 pending 0x2cc9650
int32_t IMapPlot::lIsImpassable(lua_State * L) {
    /* XP2 assembly
    0x2cc9650: mov    rsi,QWORD PTR [rip+0xe4d0e1]        # 3b16738 <GameCore::Map::Plot::Instance::IsImpassable() const+0x1b34278>
    0x2cc9657: xor    edx,edx
    0x2cc9659: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9650);
}

// XP2 pending 0x2cc9660
int32_t IMapPlot::lIsNaturalWonder(lua_State * L) {
    /* XP2 assembly
    0x2cc9660: mov    rsi,QWORD PTR [rip+0xe4e291]        # 3b178f8 <GameCore::Map::Plot::Instance::IsNaturalWonder() const+0xf4d2b8>
    0x2cc9667: xor    edx,edx
    0x2cc9669: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9660);
}

// XP2 pending 0x2cc9670
int32_t IMapPlot::lIsStartingPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc9670: mov    rsi,QWORD PTR [rip+0xe55fd9]        # 3b1f650 <GameCore::Map::Plot::Instance::IsStartingPlot() const+0xe557a0>
    0x2cc9677: xor    edx,edx
    0x2cc9679: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9670);
}

// XP2 pending 0x2cc9680
int32_t IMapPlot::lGetWorkerCount(lua_State * L) {
    /* XP2 assembly
    0x2cc9680: mov    rsi,QWORD PTR [rip+0xe3c9d9]        # 3b06060 <GameCore::Map::Plot::Instance::GetWorkerCount() const+0xf3b970>
    0x2cc9687: xor    edx,edx
    0x2cc9689: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9680);
}

// XP2 pending 0x2cc9690
int32_t IMapPlot::lIsCity(lua_State * L) {
    /* XP2 assembly
    0x2cc9690: mov    rsi,QWORD PTR [rip+0xe41471]        # 3b0ab08 <GameCore::Map::Plot::Instance::IsCity() const+0x1b28558>
    0x2cc9697: xor    edx,edx
    0x2cc9699: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9690);
}

// XP2 pending 0x2cc96a0
int32_t IMapPlot::lIsUnit(lua_State * L) {
    /* XP2 assembly
    0x2cc96a0: mov    rsi,QWORD PTR [rip+0xe56789]        # 3b1fe30 <GameCore::Map::Plot::Instance::IsUnit() const+0x11d4ef0>
    0x2cc96a7: xor    edx,edx
    0x2cc96a9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc96a0);
}

// XP2 pending 0x2cc96b0
int32_t IMapPlot::lGetUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2cc96b0: mov    rsi,QWORD PTR [rip+0xe548d9]        # 3b1df90 <GameCore::Map::Plot::Instance::GetUnitCount() const+0x19e0d70>
    0x2cc96b7: xor    edx,edx
    0x2cc96b9: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc96b0);
}

// XP2 pending 0x2cc96c0
int32_t IMapPlot::lIsRiverAdjacent(lua_State * L) {
    /* XP2 assembly
    0x2cc96c0: mov    rsi,QWORD PTR [rip+0xe51459]        # 3b1ab20 <GameCore::Map::Plot::Instance::IsRiverAdjacent() const+0xf50c10>
    0x2cc96c7: xor    edx,edx
    0x2cc96c9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc96c0);
}

// XP2 pending 0x2cc96d0
int32_t IMapPlot::lIsRiverSide(lua_State * L) {
    /* XP2 assembly
    0x2cc96d0: mov    rsi,QWORD PTR [rip+0xe50ed9]        # 3b1a5b0 <GameCore::Map::Plot::Instance::IsRiverSide() const+0xf50730>
    0x2cc96d7: xor    edx,edx
    0x2cc96d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc96d0);
}

// XP2 pending 0x2cc96e0
int32_t IMapPlot::lIsRiverConnection(lua_State * L) {
    /* XP2 assembly
    0x2cc96e0: mov    rsi,QWORD PTR [rip+0xe44b79]        # 3b0e260 <GameCore::Map::Plot::Instance::IsRiverConnection(GameCore::DirectionTypes) const+0xf442e0>
    0x2cc96e7: xor    edx,edx
    0x2cc96e9: jmp    1e102d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cc96e0);
}

// XP2 pending 0x2cc96f0
int32_t IMapPlot::lIsNEOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc96f0: mov    rsi,QWORD PTR [rip+0xe48279]        # 3b11970 <GameCore::Map::Plot::Instance::IsNEOfRiver() const+0xf46b80>
    0x2cc96f7: xor    edx,edx
    0x2cc96f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc96f0);
}

// XP2 pending 0x2cc9700
int32_t IMapPlot::lIsWOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9700: mov    rsi,QWORD PTR [rip+0xe4d419]        # 3b16b20 <GameCore::Map::Plot::Instance::IsWOfRiver() const+0xf4bd20>
    0x2cc9707: xor    edx,edx
    0x2cc9709: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9700);
}

// XP2 pending 0x2cc9710
int32_t IMapPlot::lIsNWOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9710: mov    rsi,QWORD PTR [rip+0xe4a651]        # 3b13d68 <GameCore::Map::Plot::Instance::IsNWOfRiver() const+0xf48f58>
    0x2cc9717: xor    edx,edx
    0x2cc9719: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9710);
}

// XP2 pending 0x2cc9720
int32_t IMapPlot::lGetRiverEFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9720: mov    rsi,QWORD PTR [rip+0xe4e639]        # 3b17d60 <GameCore::Map::Plot::Instance::GetRiverEFlowDirection() const+0xf4df00>
    0x2cc9727: xor    edx,edx
    0x2cc9729: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9720);
}

// XP2 pending 0x2cc9730
int32_t IMapPlot::lGetRiverSEFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9730: mov    rsi,QWORD PTR [rip+0xe4b569]        # 3b14ca0 <GameCore::Map::Plot::Instance::GetRiverSEFlowDirection() const+0xf4ae30>
    0x2cc9737: xor    edx,edx
    0x2cc9739: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9730);
}

// XP2 pending 0x2cc9740
int32_t IMapPlot::lGetRiverSWFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9740: mov    rsi,QWORD PTR [rip+0xe4f731]        # 3b18e78 <GameCore::Map::Plot::Instance::GetRiverSWFlowDirection() const+0xf4f028>
    0x2cc9747: xor    edx,edx
    0x2cc9749: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9740);
}

// XP2 pending 0x2cc9750
int32_t IMapPlot::lGetRiverCrossingCount(lua_State * L) {
    /* XP2 assembly
    0x2cc9750: mov    rsi,QWORD PTR [rip+0xe3f119]        # 3b08870 <GameCore::Map::Plot::Instance::GetRiverCrossingCount() const+0xe75e90>
    0x2cc9757: xor    edx,edx
    0x2cc9759: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9750);
}

// XP2 pending 0x2cc9760
int32_t IMapPlot::lIsRiverCrossing(lua_State * L) {
    /* XP2 assembly
    0x2cc9760: mov    rsi,QWORD PTR [rip+0xe57759]        # 3b20ec0 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const+0x146ff40>
    0x2cc9767: xor    edx,edx
    0x2cc9769: jmp    1e102d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cc9760);
}

// XP2 pending 0x2cc9770
int32_t IMapPlot::lIsNEOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9770: mov    rsi,QWORD PTR [rip+0xe46001]        # 3b0f778 <GameCore::Map::Plot::Instance::IsNEOfCliff() const+0xf44958>
    0x2cc9777: xor    edx,edx
    0x2cc9779: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9770);
}

// XP2 pending 0x2cc9780
int32_t IMapPlot::lIsWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9780: mov    rsi,QWORD PTR [rip+0xe48da1]        # 3b12528 <GameCore::Map::Plot::Instance::IsWOfCliff() const+0xf476f8>
    0x2cc9787: xor    edx,edx
    0x2cc9789: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9780);
}

// XP2 pending 0x2cc9790
int32_t IMapPlot::lIsNWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9790: mov    rsi,QWORD PTR [rip+0xe45fa1]        # 3b0f738 <GameCore::Map::Plot::Instance::IsNWOfCliff() const+0xf448f8>
    0x2cc9797: xor    edx,edx
    0x2cc9799: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9790);
}

// XP2 pending 0x2cc97a0
int32_t IMapPlot::lIsCoastalLand(lua_State * L) {
    /* XP2 assembly
    0x2cc97a0: mov    rsi,QWORD PTR [rip+0xe48d41]        # 3b124e8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const+0xf48dd8>
    0x2cc97a7: xor    edx,edx
    0x2cc97a9: jmp    1f0f440 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(int) const)@plt>
    */
    xp2::unimplemented(0x2cc97a0);
}

// XP2 pending 0x2cc97b0
int32_t IMapPlot::lGetResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2cc97b0: mov    rsi,QWORD PTR [rip+0xe4c221]        # 3b159d8 <GameCore::Map::Plot::Instance::GetResourceCount() const+0x19eb818>
    0x2cc97b7: xor    edx,edx
    0x2cc97b9: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc97b0);
}

// XP2 pending 0x2cc97c0
int32_t IMapPlot::lGetRouteType(lua_State * L) {
    /* XP2 assembly
    0x2cc97c0: mov    rsi,QWORD PTR [rip+0xe52911]        # 3b1c0d8 <GameCore::Map::Plot::Instance::GetRouteType() const+0x16eea38>
    0x2cc97c7: xor    edx,edx
    0x2cc97c9: jmp    1ee4dc0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::RouteTypes>(lua_State*, GameCore::RouteTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc97c0);
}

// XP2 pending 0x2cc97d0
int32_t IMapPlot::lIsRoute(lua_State * L) {
    /* XP2 assembly
    0x2cc97d0: mov    rsi,QWORD PTR [rip+0xe57581]        # 3b20d58 <GameCore::Map::Plot::Instance::IsRoute() const+0x1a3d7e8>
    0x2cc97d7: xor    edx,edx
    0x2cc97d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc97d0);
}

// XP2 pending 0x2cc97e0
int32_t IMapPlot::lIsRoutePillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc97e0: mov    rsi,QWORD PTR [rip+0xe3e411]        # 3b07bf8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const+0xf391e8>
    0x2cc97e7: xor    edx,edx
    0x2cc97e9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc97e0);
}

// XP2 pending 0x2cc97f0
int32_t IMapPlot::lHasFeatureBeenAdded(lua_State * L) {
    /* XP2 assembly
    0x2cc97f0: mov    rsi,QWORD PTR [rip+0xe3dde1]        # 3b075d8 <GameCore::Map::Plot::Instance::HasFeatureBeenAdded() const+0xf338c8>
    0x2cc97f7: xor    edx,edx
    0x2cc97f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc97f0);
}

// XP2 pending 0x2cc9800
int32_t IMapPlot::lGetImprovementType(lua_State * L) {
    /* XP2 assembly
    0x2cc9800: mov    rsi,QWORD PTR [rip+0xe4ad39]        # 3b14540 <GameCore::Map::Plot::Instance::GetImprovementType() const+0x1b32110>
    0x2cc9807: xor    edx,edx
    0x2cc9809: jmp    1f2c520 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::ImprovementTypes>(lua_State*, GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9800);
}

// XP2 pending 0x2cc9810
int32_t IMapPlot::lIsImprovementPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc9810: mov    rsi,QWORD PTR [rip+0xe440e9]        # 3b0d900 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const+0x1b2b4c0>
    0x2cc9817: xor    edx,edx
    0x2cc9819: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9810);
}

// XP2 pending 0x2cc9820
int32_t IMapPlot::lGetImprovementOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc9820: mov    rsi,QWORD PTR [rip+0xe50529]        # 3b19d50 <GameCore::Map::Plot::Instance::GetImprovementOwner() const+0x16eb680>
    0x2cc9827: xor    edx,edx
    0x2cc9829: jmp    1f332d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9820);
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

// XP2 pending 0x2cc9850
int32_t IMapPlot::lIsAdjacentOwned(lua_State * L) {
    /* XP2 assembly
    0x2cc9850: mov    rsi,QWORD PTR [rip+0xe42789]        # 3b0bfe0 <GameCore::Map::Plot::Instance::IsAdjacentOwned() const+0xf41c90>
    0x2cc9857: xor    edx,edx
    0x2cc9859: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9850);
}

// XP2 pending 0x2cc9860
int32_t IMapPlot::lIsAdjacentPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cc9860: mov    rsi,QWORD PTR [rip+0xe52d71]        # 3b1c5d8 <GameCore::Map::Plot::Instance::IsAdjacentPlayer(GameCore::PlayerTypes, bool) const+0xf52228>
    0x2cc9867: xor    edx,edx
    0x2cc9869: jmp    1e79730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, bool) const)@plt>
    */
    xp2::unimplemented(0x2cc9860);
}

// XP2 pending 0x2cc9870
int32_t IMapPlot::lGetAppeal(lua_State * L) {
    /* XP2 assembly
    0x2cc9870: mov    esi,0x31
    0x2cc9875: xor    edx,edx
    0x2cc9877: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cc9870);
}

} // namespace GameCore::Lua
