#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.h"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_Vector.h"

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

// Linux XP2 RVA 0x2ccf5f0
void IMapTerritory::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ccf220
int32 IMapTerritory::lIsNone(lua_State * L) {
    const bool hasTerritory = GetInstance(L, 0, true) != nullptr;
    lua_pushboolean(L, hasTerritory);
    return 1;
}

// Linux XP2 RVA 0x2ccf250
int32 IMapTerritory::lGetID(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetID());
    return 1;
}

// Linux XP2 RVA 0x2ccf280
int32 IMapTerritory::lGetTerrainClass(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1, true)->GetPrimaryTerrainClass()));
    return 1;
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

// Linux XP2 RVA 0x2ccf2e0
int32 IMapTerritory::lGetFeatureCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetFeatureCount(static_cast<GameCore::FeatureTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 1))));
    return 1;
}

// Linux XP2 RVA 0x2ccf330
int32 IMapTerritory::lGetTotalFeatures(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTotalFeatures());
    return 1;
}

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

// Linux XP2 RVA 0x2ccf4e0
int32 IMapTerritory::lGetName(lua_State * L) {
    Localization::String string(GetInstance(L, 1, true)->GetName());
    if (!string.IsEmpty()) {
        lua_pushstring(L, string.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccf570
int32 IMapTerritory::lSetName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tostring(L, 1);
    if (value) {
        const Localization::String name(value);
        instance->SetName(name);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
