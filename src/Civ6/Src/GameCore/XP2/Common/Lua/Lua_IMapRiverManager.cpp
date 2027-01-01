#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapRiverManager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"

#ifdef _MSC_VER
#endif

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccaeb0
void IMapRiverManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetNumRivers, "GetNumRivers");
    RegisterMethod(L, lGetRiverTypeAtIndex, "GetRiverTypeAtIndex");
    RegisterMethod(L, lGetRiverIDAtIndex, "GetRiverIDAtIndex");
    RegisterMethod(L, lGetRiverIndexByID, "GetRiverIndexByID");
    RegisterMethod(L, lIsFlooded, "IsFlooded");
    RegisterMethod(L, lGetRiverType, "GetRiverType");
    RegisterMethod(L, lGetRiverTypes, "GetRiverTypes");
    RegisterMethod(L, lGetRiverName, "GetRiverName");
    RegisterMethod(L, lGetRiverNameByType, "GetRiverNameByType");
    RegisterMethod(L, lGetFloodplainLocation, "GetFloodplainLocation");
    RegisterMethod(L, lGetFloodplainPlots, "GetFloodplainPlots");
    RegisterMethod(L, lGetNumFloodableRivers, "GetNumFloodableRivers");
    RegisterMethod(L, lGetNumFloods, "GetNumFloods");
    RegisterMethod(L, lGetRiverForFloodplain, "GetRiverForFloodplain");
    RegisterMethod(L, lCanBeFlooded, "CanBeFlooded");
    RegisterMethod(L, lEnumerateRivers, "EnumerateRivers");
    RegisterMethod(L, lGetRiverByIndex, "GetRiverByIndex");
    RegisterMethod(L, lGetRiverByID, "GetRiverByID");
}

static const Map::River::IRiverDataModel & GetSharedData(lua_State * L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L)) return Map::River::Manager::Get().GetRiverModel();
    return Cache::Map::River::Manager::Get().GetRiverModel();
}

// Linux XP2 RVA 0x2ccb040
int32 IMapRiverManager::lGetNumRivers(lua_State * L) {
    lua_pushinteger(L, GetSharedData(L).GetNumRivers());
    return 1;
}

// Linux XP2 RVA 0x2ccb070
int32 IMapRiverManager::lGetRiverTypeAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetSharedData(L);
    lua_pushinteger(L, static_cast<int>(riverModel.GetRiverTypeAtIndex(value)));
    return 1;
}

// Linux XP2 RVA 0x2ccb0b0
int32 IMapRiverManager::lGetRiverIDAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetSharedData(L);
    lua_pushinteger(L, static_cast<int>(riverModel.GetRiverIDAtIndex(value)));
    return 1;
}

// Linux XP2 RVA 0x2ccb0f0
int32 IMapRiverManager::lGetRiverIndexByID(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetSharedData(L);
    lua_pushinteger(L, riverModel.GetRiverIndexByID(static_cast<GameCore::Map::River::RiverID>(value)));
    return 1;
}

// Linux XP2 RVA 0x2ccb390
int32 IMapRiverManager::lGetRiverName(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& riverModel = GetSharedData(L);
        auto riverNameString = riverModel.GetRiverNameString(intValue);
        if (riverNameString.IsEmpty()) return 0;
        lua_pushstring(L, riverNameString.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb440
int32 IMapRiverManager::lGetRiverNameByType(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetSharedData(L);
    auto riverName = riverModel.GetRiverName(static_cast<GameCore::NamedRiverTypes>(value));
    if (!riverName.IsEmpty()) {
        lua_pushstring(L, riverName.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb4d0
int32 IMapRiverManager::lGetFloodplainLocation(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetSharedData(L);
    auto floodplainLocation = riverModel.GetFloodplainLocation(static_cast<GameCore::NamedRiverTypes>(value));
    if (floodplainLocation.IsValid()) {
        lua_pushinteger(L, floodplainLocation.x);
        lua_pushinteger(L, floodplainLocation.y);
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb620
int32 IMapRiverManager::lGetNumFloodableRivers(lua_State * L) {
    lua_pushinteger(L, GetSharedData(L).GetNumFloodableRivers());
    return 1;
}

// Linux XP2 RVA 0x2ccb650
int32 IMapRiverManager::lGetNumFloods(lua_State * L) {
    lua_pushinteger(L, GetSharedData(L).GetNumFloods());
    return 1;
}

// Linux XP2 RVA 0x2ccb680
int32 IMapRiverManager::lGetRiverForFloodplain(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& riverModel = GetSharedData(L);
        lua_pushinteger(L, static_cast<int>(riverModel.GetRiverForFloodplain(intValue)));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb6e0
int32 IMapRiverManager::lCanBeFlooded(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetSharedData(L).CanBeFlooded(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ccb740
int32 IMapRiverManager::lEnumerateRivers(lua_State* L) {
    const Map::River::IRiverDataModel& kRiverData = GetSharedData(L);

    ::Lua::Table kResult;
    int iLuaTableIndex = 1;
    auto PushRiver = [&](const NamedRiverTypes eRiver) {
        if (eRiver != NamedRiverTypes(-1)) {
            const Map::River::PlotIndexPairVectorPtr pEdgeList = kRiverData.GetRiverEdges(eRiver);
            Localization::String szRiverName = kRiverData.GetRiverName(eRiver);

            if (pEdgeList != nullptr && pEdgeList->size() > 0) {
                const uint nEdges = pEdgeList->size();
                ::Lua::Table kEdgeTable = ::Lua::Table::Create(L, nEdges, 0);

                int iLuaEdgeIndex = 1;
                for (PlotCoord kEdge : *pEdgeList) {
                    ::Lua::Table kEdgeEntry = ::Lua::Table::Create(L, 2, 0);
                    kEdgeEntry.SetField(1, kEdge.x);
                    kEdgeEntry.SetField(2, kEdge.y);
                    kEdgeTable.SetField(iLuaEdgeIndex++, kEdgeEntry);
                }

                ::Lua::Table kRiverEntry = ::Lua::Table::Create(L, 0, 4);
                kRiverEntry["Name"] = szRiverName.toUTF8();
                kRiverEntry["TypeID"] = static_cast<int>(eRiver);
                kRiverEntry["Edges"] = kEdgeTable;
                kResult.SetField(iLuaTableIndex++, kRiverEntry);
            }
        }
    };

    int iPlotIndex = -1;
    if (Utility::GetPlotIndex(L, &iPlotIndex, 1, 0, nullptr)) {
        eastl::vector<NamedRiverTypes, eastl::allocator> aRivers = kRiverData.GetRiverTypes(iPlotIndex);
        if (aRivers.size() == 0) {
            lua_pushnil(L);
            return 1;
        }

        const uint nRivers = aRivers.size();
        kResult = ::Lua::Table::Create(L, nRivers, 0);
        for (uint i = 0; i < nRivers; ++i) {
            const NamedRiverTypes eRiver = aRivers[i];
            PushRiver(eRiver);
        }
    } else {
        const uint nRivers = kRiverData.GetNumRivers();
        kResult = ::Lua::Table::Create(L, nRivers, 0);
        for (uint i = 0; i < nRivers; ++i) {
            const NamedRiverTypes eRiver = kRiverData.GetRiverTypeAtIndex(i);
            PushRiver(eRiver);
        }
    }

    kResult.Push();
    return 1;
}

// Linux XP2 RVA 0x2ccbd40
static int PushRiverInfo(lua_State* L, uint nWantRiver) {
    const Map::River::IRiverDataModel& kRiverData = GetSharedData(L);

    const uint nRivers = kRiverData.GetNumRivers();
    bool bReturnEdges = Utility::AnyStringParamEquals(L, 2, "edges", false);
    bool bReturnPlots = Utility::AnyStringParamEquals(L, 2, "plots", false);
    bool bReturnFloodplain = Utility::AnyStringParamEquals(L, 2, "floodplain", false);

    if (nWantRiver < nRivers) {
        ::Lua::Table kResult = ::Lua::Table::Create(L, 0, 3);
        NamedRiverTypes eRiver = kRiverData.GetRiverTypeAtIndex(nWantRiver);
        Localization::String szRiverName = kRiverData.GetRiverName(eRiver);

        kResult["ID"] = static_cast<int>(kRiverData.GetRiverIDAtIndex(nWantRiver));
        kResult["Name"] = szRiverName.toUTF8();
        kResult["TypeID"] = static_cast<int>(eRiver);

        {
            const Map::River::PlotIndexPairVectorPtr pEdgeList = kRiverData.GetRiverEdgesAtIndex(nWantRiver);
            if (bReturnEdges && pEdgeList != nullptr && pEdgeList->size() > 0) {
                const uint nEdges = pEdgeList->size();
                ::Lua::Table kEdgeTable = ::Lua::Table::Create(L, nEdges, 0);

                int iLuaEdgeIndex = 1;
                for (PlotCoord kEdge : *pEdgeList) {
                    ::Lua::Table kEdgeEntry = ::Lua::Table::Create(L, 2, 0);
                    kEdgeEntry.SetField(1, kEdge.x);
                    kEdgeEntry.SetField(2, kEdge.y);
                    kEdgeTable.SetField(iLuaEdgeIndex++, kEdgeEntry);
                }

                kResult["Edges"] = kEdgeTable;
            }
        }

        {
            const Map::River::PlotIndexVectorPtr pPlotList = kRiverData.GetRiverPlotsAtIndex(nWantRiver);
            if (bReturnPlots && pPlotList != nullptr && pPlotList->size() > 0) {
                const uint nPlots = pPlotList->size();
                ::Lua::Table kPlotTable = ::Lua::Table::Create(L, nPlots, 0);

                int iLuaPlotIndex = 1;
                for (int kPlotIndex : *pPlotList) {
                    kPlotTable.SetField(iLuaPlotIndex++, kPlotIndex);
                }

                kResult["Plots"] = kPlotTable;
            }
        }

        {
            const Map::River::PlotIndexVectorPtr pPlotList = kRiverData.GetFloodplainPlotsAtIndex(nWantRiver);
            if (bReturnFloodplain && pPlotList != nullptr && pPlotList->size() > 0) {
                const uint nPlots = pPlotList->size();
                ::Lua::Table kPlotTable = ::Lua::Table::Create(L, nPlots, 0);

                int iLuaPlotIndex = 1;
                for (int kPlotIndex : *pPlotList) {
                    kPlotTable.SetField(iLuaPlotIndex++, kPlotIndex);
                }

                kResult["Floodplain"] = kPlotTable;
            }
        }

        kResult.Push();
        return 1;
    }

    return 0;
}

// Linux XP2 RVA 0x2ccb970
int32 IMapRiverManager::lGetRiverByID(lua_State* L) {
    const Map::River::IRiverDataModel& kRiverData = GetSharedData(L);

    const uint nRivers = kRiverData.GetNumRivers();
    int nWantRiver = lua_tointeger(L, 1);

    nWantRiver = kRiverData.GetRiverIndexByID(static_cast<Map::River::RiverID>(nWantRiver));
    if (nWantRiver < static_cast<int>(nRivers)) {
        return PushRiverInfo(L, nWantRiver);
    }

    return 0;
}

int32 IMapRiverManager::lGetRiverByIndex(lua_State* L) {
    // XP2 selects the state-specific manager before reading the index.
    GetSharedData(L);
    return PushRiverInfo(L, lua_tointeger(L, 1));
}

// Linux XP2 RVA 0x2ccb540
int32 IMapRiverManager::lGetFloodplainPlots(lua_State* L) {
    NamedRiverTypes eType = static_cast<NamedRiverTypes>(lua_tointeger(L, 1));
    const Map::River::PlotIndexVectorPtr pPlots = GetSharedData(L).GetFloodplainPlots(eType);
    if (pPlots && pPlots->size() > 0) {
        const uint nPlots = pPlots->size();
        ::Lua::Table kResult = ::Lua::Table::Create(L, nPlots, 0);
        int iLuaTableIndex = 1;
        for (int iPlot : *pPlots) {
            kResult.SetField(iLuaTableIndex++, iPlot);
        }

        kResult.Push();
    } else {
        lua_pushnil(L);
    }
    return 1;
}

int32 IMapRiverManager::lGetRiverType(lua_State* L) {
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        auto types = GetSharedData(L).GetRiverTypes(plot);
        if (!types.empty()) {
            lua_pushinteger(L, static_cast<int>(types.front()));
            return 1;
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2ccb290
int32 IMapRiverManager::lGetRiverTypes(lua_State* L) {
    int iPlotIndex;
    if (Utility::GetPlotIndex(L, &iPlotIndex, 1, 0, nullptr)) {
        eastl::vector<NamedRiverTypes, eastl::allocator> aRivers = GetSharedData(L).GetRiverTypes(iPlotIndex);
        if (!aRivers.empty()) {
            lua_createtable(L, aRivers.size(), 0);
            int i = 1;
            for (NamedRiverTypes eRiver : aRivers) {
                lua_pushinteger(L, static_cast<int>(eRiver));
                lua_rawseti(L, -2, i++);
            }
            return 1;
        }
    }

    return 0;
}

int32 IMapRiverManager::lIsFlooded(lua_State* L) {
    int plot;
    Map::River::FloodInfo info;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr) && GetSharedData(L).IsFlooded(plot, &info)) {
        lua_pushboolean(L, 1);
        lua_pushinteger(L, static_cast<int>(info.m_eSeverity));
        const int turn = Scripting::Manager::GetInstance().IsGameCoreState(L)
            ? Game::GetInstance().GetCurrentGameTurn() : Cache::Game::GetInstance().GetCurrentGameTurn();
        lua_pushinteger(L, info.m_iTurn + info.m_iDuration - turn);
        lua_pushboolean(L, info.m_bMitigated);
        // The shipped binding returns only the last three stack entries.
        return 3;
    }
    lua_pushboolean(L, 0);
    return 1;
}

} // namespace GameCore::Lua
