#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapArea.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2cc5010
int32 IMapArea::lGetID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetID());
    return 1;
}

// Linux XP2 RVA 0x2cc5040
int32 IMapArea::lGetPlotCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2cc5070
int32 IMapArea::lGetRiverEdgeCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetRiverEdgeCount());
    return 1;
}

// Linux XP2 RVA 0x2cc51b0
int32 IMapArea::lGetTotalResources(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalResources());
    return 1;
}

// Linux XP2 RVA 0x2cc5230
int32 IMapArea::lGetTotalImprovements(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalImprovements());
    return 1;
}

// Linux XP2 RVA 0x2cc5260
int32 IMapArea::lGetTotalNaturalWonders(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalNaturalWonders());
    return 1;
}

// Linux XP2 RVA 0x2cc5160
int32 IMapArea::lGetResourceCount(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceCount(ResourceTypes(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cc51e0
int32 IMapArea::lGetImprovementCount(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetImprovementCount(ImprovementTypes(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cc5290
int32 IMapArea::lGetBoundaries(lua_State* L) {
    const auto bounds = GetInstance(L, 1, true)->GetBoundaries();
    lua_createtable(L, 0, 4);
    lua_pushinteger(L, bounds.m_iNorthEdge);
    lua_setfield(L, -2, "NorthEdge");
    lua_pushinteger(L, bounds.m_iSouthEdge);
    lua_setfield(L, -2, "SouthEdge");
    lua_pushinteger(L, bounds.m_iEastEdge);
    lua_setfield(L, -2, "EastEdge");
    lua_pushinteger(L, bounds.m_iWestEdge);
    lua_setfield(L, -2, "WestEdge");
    return 1;
}

// Linux XP2 RVA 0x2cc4fe0
int32 IMapArea::lIsNone(lua_State * L) {
    const bool hasArea = GetInstance(L, 0, true) != nullptr;
    lua_pushboolean(L, hasArea);
    return 1;
}

// Linux XP2 RVA 0x2cc5360
void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
