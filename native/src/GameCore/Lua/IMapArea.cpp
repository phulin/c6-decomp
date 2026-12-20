#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5360
void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5530
const char * IMapArea::GetTypeName() { return "Area"; }

// Linux XP2 RVA 0x2cc4d60
void IMapArea::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsNone, 0, "lIsNone", 0);
    lua_setfield(L, t, "IsNone");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetPlotCount, 0, "lGetPlotCount", 0);
    lua_setfield(L, t, "GetPlotCount");
    hks_pushnamedcclosure(L, lGetRiverEdgeCount, 0, "lGetRiverEdgeCount", 0);
    lua_setfield(L, t, "GetRiverEdgeCount");
    hks_pushnamedcclosure(L, lIsWater, 0, "lIsWater", 0);
    lua_setfield(L, t, "IsWater");
    hks_pushnamedcclosure(L, lIsMountains, 0, "lIsMountains", 0);
    lua_setfield(L, t, "IsMountains");
    hks_pushnamedcclosure(L, lIsCanyons, 0, "lIsCanyons", 0);
    lua_setfield(L, t, "IsCanyons");
    hks_pushnamedcclosure(L, lHasNoFlatCoast, 0, "lHasNoFlatCoast", 0);
    lua_setfield(L, t, "HasNoFlatCoast");
    hks_pushnamedcclosure(L, lGetResourceCount, 0, "lGetResourceCount", 0);
    lua_setfield(L, t, "GetResourceCount");
    hks_pushnamedcclosure(L, lGetTotalResources, 0, "lGetTotalResources", 0);
    lua_setfield(L, t, "GetTotalResources");
    hks_pushnamedcclosure(L, lGetImprovementCount, 0, "lGetImprovementCount", 0);
    lua_setfield(L, t, "GetImprovementCount");
    hks_pushnamedcclosure(L, lGetTotalImprovements, 0, "lGetTotalImprovements", 0);
    lua_setfield(L, t, "GetTotalImprovements");
    hks_pushnamedcclosure(L, lGetTotalNaturalWonders, 0, "lGetTotalNaturalWonders", 0);
    lua_setfield(L, t, "GetTotalNaturalWonders");
    hks_pushnamedcclosure(L, lGetBoundaries, 0, "lGetBoundaries", 0);
    lua_setfield(L, t, "GetBoundaries");
}

// Linux XP2 RVA 0x2cc50a0
int32 IMapArea::lIsWater(lua_State* L) {
    auto* area = GetInstance(L, 1, true);
    lua_pushboolean(L, area->IsWater());
    return 1;
}

// Linux XP2 RVA 0x2cc50d0
int32 IMapArea::lIsMountains(lua_State* L) {
    auto* area = GetInstance(L, 1, true);
    lua_pushboolean(L, area->IsMountains());
    return 1;
}

// Linux XP2 RVA 0x2cc5100
int32 IMapArea::lIsCanyons(lua_State* L) {
    auto* area = GetInstance(L, 1, true);
    lua_pushboolean(L, area->IsCanyons());
    return 1;
}

// Linux XP2 RVA 0x2cc5130
int32 IMapArea::lHasNoFlatCoast(lua_State* L) {
    auto* area = GetInstance(L, 1, true);
    lua_pushboolean(L, area->HasNoFlatCoast());
    return 1;
}

} // namespace GameCore::Lua
