#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapArea.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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
    lua_pushboolean(L, GetInstance(L, 0, true) != nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cc5360
void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
