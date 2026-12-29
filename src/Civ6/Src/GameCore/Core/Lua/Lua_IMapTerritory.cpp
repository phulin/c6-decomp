#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccef90
void IMapTerritory::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsNone, 0, "lIsNone", 0);
    lua_setfield(L, t, "IsNone");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetTerrainClass, 0, "lGetTerrainClass", 0);
    lua_setfield(L, t, "GetTerrainClass");
    hks_pushnamedcclosure(L, lGetPlotCount, 0, "lGetPlotCount", 0);
    lua_setfield(L, t, "GetPlotCount");
    hks_pushnamedcclosure(L, lGetFeatureCount, 0, "lGetFeatureCount", 0);
    lua_setfield(L, t, "GetFeatureCount");
    hks_pushnamedcclosure(L, lGetTotalFeatures, 0, "lGetTotalFeatures", 0);
    lua_setfield(L, t, "GetTotalFeatures");
    hks_pushnamedcclosure(L, lGetRiverEdgeCount, 0, "lGetRiverEdgeCount", 0);
    lua_setfield(L, t, "GetRiverEdgeCount");
    hks_pushnamedcclosure(L, lGetTotalNaturalWonders, 0, "lGetTotalNaturalWonders", 0);
    lua_setfield(L, t, "GetTotalNaturalWonders");
    hks_pushnamedcclosure(L, lIsLake, 0, "lIsLake", 0);
    lua_setfield(L, t, "IsLake");
    hks_pushnamedcclosure(L, lIsSea, 0, "lIsSea", 0);
    lua_setfield(L, t, "IsSea");
    hks_pushnamedcclosure(L, lGetBoundaries, 0, "lGetBoundaries", 0);
    lua_setfield(L, t, "GetBoundaries");
    hks_pushnamedcclosure(L, lGetCentroid, 0, "lGetCentroid", 0);
    lua_setfield(L, t, "GetCentroid");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        hks_pushnamedcclosure(L, lSetName, 0, "lSetName", 0);
        lua_setfield(L, t, "SetName");
    }
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf250
int32 IMapTerritory::lGetID(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetID());
    return 1;
}

// Linux XP2 RVA 0x2ccf4e0
int32 IMapTerritory::lGetName(lua_State * L) {
    Localization::String string(GetInstance(L, 1, true)->GetName());
    if (!string.IsEmpty()) {
        lua_pushstring(L, string.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccf2b0
int32 IMapTerritory::lGetPlotCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2ccf360
int32 IMapTerritory::lGetRiverEdgeCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetRiverEdgeCount());
    return 1;
}

// Linux XP2 RVA 0x2ccf330
int32 IMapTerritory::lGetTotalFeatures(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalFeatures());
    return 1;
}

// Linux XP2 RVA 0x2ccf390
int32 IMapTerritory::lGetTotalNaturalWonders(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalNaturalWonders());
    return 1;
}

// Linux XP2 RVA 0x2ccf3c0
int32 IMapTerritory::lIsLake(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsLake());
    return 1;
}

// Linux XP2 RVA 0x2ccf3f0
int32 IMapTerritory::lIsSea(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsSea());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf2e0
int32 IMapTerritory::lGetFeatureCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetFeatureCount(static_cast<GameCore::FeatureTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 1))));
    return 1;
}

// Linux XP2 RVA 0x2ccf280
int32 IMapTerritory::lGetTerrainClass(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1, true)->GetPrimaryTerrainClass()));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf420
int32 IMapTerritory::lGetBoundaries(lua_State * L) {
    auto& boundaries = GetInstance(L, 1, true)->GetBoundaries();
    lua_pushinteger(L, boundaries.m_iNorthEdge);
    lua_pushinteger(L, boundaries.m_iEastEdge);
    lua_pushinteger(L, boundaries.m_iSouthEdge);
    lua_pushinteger(L, boundaries.m_iWestEdge);
    return 4;
}

// Linux XP2 RVA 0x2ccf490
int32 IMapTerritory::lGetCentroid(lua_State * L) {
    GameCore::PlotCoord plotCoord(GetInstance(L, 1, true)->GetCentroid());
    lua_pushinteger(L, plotCoord.x);
    lua_pushinteger(L, plotCoord.y);
    return 2;
}

// Linux XP2 RVA 0x2ccf570
int32 IMapTerritory::lSetName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tostring(L, 1);
    if (value) {
        instance->SetName(Localization::String(value));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf220
int32 IMapTerritory::lIsNone(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 0, true) != nullptr);
    return 1;
}

} // namespace GameCore::Lua
