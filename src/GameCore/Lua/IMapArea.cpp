#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc4d60
void IMapArea::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsNone", lIsNone);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetPlotCount", lGetPlotCount);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverEdgeCount", lGetRiverEdgeCount);
    GameCore::Lua::detail::setMethod(L, t, "IsWater", lIsWater);
    GameCore::Lua::detail::setMethod(L, t, "IsMountains", lIsMountains);
    GameCore::Lua::detail::setMethod(L, t, "IsCanyons", lIsCanyons);
    GameCore::Lua::detail::setMethod(L, t, "HasNoFlatCoast", lHasNoFlatCoast);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceCount", lGetResourceCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalResources", lGetTotalResources);
    GameCore::Lua::detail::setMethod(L, t, "GetImprovementCount", lGetImprovementCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalImprovements", lGetTotalImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalNaturalWonders", lGetTotalNaturalWonders);
    GameCore::Lua::detail::setMethod(L, t, "GetBoundaries", lGetBoundaries);
}

// XP2 pending 0x2cc4fe0
int32_t IMapArea::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2cc4fe0: push   rbx
    0x2cc4fe1: mov    rbx,rdi
    0x2cc4fe4: xor    esi,esi
    0x2cc4fe6: mov    edx,0x1
    0x2cc4feb: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc4ff0: xor    esi,esi
    0x2cc4ff2: test   rax,rax
    0x2cc4ff5: setne  sil
    0x2cc4ff9: mov    rdi,rbx
    0x2cc4ffc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5001: mov    eax,0x1
    0x2cc5006: pop    rbx
    0x2cc5007: ret
    */
    xp2::unimplemented(0x2cc4fe0);
}

// Linux XP2 RVA 0x2cc5010
int32_t IMapArea::lGetID(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetID());
    return 1;
}

// Linux XP2 RVA 0x2cc5040
int32_t IMapArea::lGetPlotCount(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2cc5070
int32_t IMapArea::lGetRiverEdgeCount(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetRiverEdgeCount());
    return 1;
}

// Linux XP2 RVA 0x2cc50a0
int32_t IMapArea::lIsWater(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushboolean(L, area->IsWater());
    return 1;
}

// Linux XP2 RVA 0x2cc50d0
int32_t IMapArea::lIsMountains(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushboolean(L, area->IsMountains());
    return 1;
}

// Linux XP2 RVA 0x2cc5100
int32_t IMapArea::lIsCanyons(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushboolean(L, area->IsCanyons());
    return 1;
}

// Linux XP2 RVA 0x2cc5130
int32_t IMapArea::lHasNoFlatCoast(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushboolean(L, area->HasNoFlatCoast());
    return 1;
}

// Linux XP2 RVA 0x2cc5160
int32_t IMapArea::lGetResourceCount(lua_State* L) {
    auto* area = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    if (type < 0 || unsigned(type) >= area->terrain->world.build.yields.defs.resources.size())
        return luaL_error(L, "Invalid area definition index.");
    lua_pushinteger(L, area->GetResourceCount(type));
    return 1;
}

// Linux XP2 RVA 0x2cc51b0
int32_t IMapArea::lGetTotalResources(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetTotalResources());
    return 1;
}

// Linux XP2 RVA 0x2cc51e0
int32_t IMapArea::lGetImprovementCount(lua_State* L) {
    auto* area = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    if (type < 0 || unsigned(type) >= area->terrain->world.build.definitions.size())
        return luaL_error(L, "Invalid area definition index.");
    lua_pushinteger(L, area->GetImprovementCount(type));
    return 1;
}

// Linux XP2 RVA 0x2cc5230
int32_t IMapArea::lGetTotalImprovements(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetTotalImprovements());
    return 1;
}

// Linux XP2 RVA 0x2cc5260
int32_t IMapArea::lGetTotalNaturalWonders(lua_State* L) {
    auto* area = GetInstance(L, 1);
    lua_pushinteger(L, area->GetTotalNaturalWonders());
    return 1;
}

// Linux XP2 RVA 0x2cc5290
int32_t IMapArea::lGetBoundaries(lua_State* L) {
    auto* area = GetInstance(L, 1);
    const auto bounds = area->GetBoundaries();
    lua_createtable(L, 0, 4);
    lua_pushinteger(L, bounds.north);
    lua_setfield(L, -2, "NorthEdge");
    lua_pushinteger(L, bounds.south);
    lua_setfield(L, -2, "SouthEdge");
    lua_pushinteger(L, bounds.east);
    lua_setfield(L, -2, "EastEdge");
    lua_pushinteger(L, bounds.west);
    lua_setfield(L, -2, "WestEdge");
    return 1;
}

// Linux XP2 RVA 0x2cc5360
void IMapArea::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5530
const char* IMapArea::GetTypeName() { return "Area"; }

} // namespace GameCore::Lua
