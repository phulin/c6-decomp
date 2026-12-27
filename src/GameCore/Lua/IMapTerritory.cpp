#include "GameCore/Lua/IMapTerritory.hpp"
#include "GameCore/Map/Territory/Instance.inl"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IMapTerritory.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccef80
const char * IMapTerritory::GetTypeName() { return "Territory"; }

// Linux XP2 RVA 0x2ccf5f0
void IMapTerritory::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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
