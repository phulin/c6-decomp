#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.parts/Manager.inl"
#endif

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccb9c0
#ifdef _MSC_VER
__forceinline
#endif
static const Map::River::IRiverDataModel & GetRiverModel(lua_State * L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L)) return Map::River::Manager::Get().GetRiverModel();
    return Cache::Map::River::Manager::Get().GetRiverModel();
}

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccb6e0
int32 IMapRiverManager::lCanBeFlooded(lua_State * L) {
    int intValue;
    bool result = false;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        result = GetRiverModel(L).CanBeFlooded(intValue);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ccb4d0
int32 IMapRiverManager::lGetFloodplainLocation(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetRiverModel(L);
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
    lua_pushinteger(L, GetRiverModel(L).GetNumFloodableRivers());
    return 1;
}

// Linux XP2 RVA 0x2ccb650
int32 IMapRiverManager::lGetNumFloods(lua_State * L) {
    lua_pushinteger(L, GetRiverModel(L).GetNumFloods());
    return 1;
}

// Linux XP2 RVA 0x2ccb040
int32 IMapRiverManager::lGetNumRivers(lua_State * L) {
    lua_pushinteger(L, GetRiverModel(L).GetNumRivers());
    return 1;
}

// Linux XP2 RVA 0x2ccb680
int32 IMapRiverManager::lGetRiverForFloodplain(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& riverModel = GetRiverModel(L);
        lua_pushinteger(L, static_cast<int>(riverModel.GetRiverForFloodplain(intValue)));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb0b0
int32 IMapRiverManager::lGetRiverIDAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetRiverModel(L);
    lua_pushinteger(L, static_cast<int>(riverModel.GetRiverIDAtIndex(value)));
    return 1;
}

// Linux XP2 RVA 0x2ccb0f0
int32 IMapRiverManager::lGetRiverIndexByID(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetRiverModel(L);
    lua_pushinteger(L, riverModel.GetRiverIndexByID(static_cast<GameCore::Map::River::RiverID>(value)));
    return 1;
}

// Linux XP2 RVA 0x2ccb390
int32 IMapRiverManager::lGetRiverName(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto& riverModel = GetRiverModel(L);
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
    auto& riverModel = GetRiverModel(L);
    auto riverName = riverModel.GetRiverName(static_cast<GameCore::NamedRiverTypes>(value));
    if (!riverName.IsEmpty()) {
        lua_pushstring(L, riverName.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccb070
int32 IMapRiverManager::lGetRiverTypeAtIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& riverModel = GetRiverModel(L);
    lua_pushinteger(L, static_cast<int>(riverModel.GetRiverTypeAtIndex(value)));
    return 1;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"

namespace GameCore::Lua {

static ::Lua::Table RiverPlots(lua_State* L, Map::River::PlotIndexVectorPtr plots) {
    auto table = ::Lua::Table::Create(L, plots->size(), 0);
    int index = 1;
    for (int plot : *plots) table.SetField<int>(index++, plot);
    return table;
}

static ::Lua::Table RiverEdges(lua_State* L, Map::River::PlotIndexPairVectorPtr edges) {
    auto table = ::Lua::Table::Create(L, edges->size(), 0);
    int index = 1;
    for (const auto& edge : *edges) {
        auto pair = ::Lua::Table::Create(L, 2, 0);
        pair.SetField<int>(1, edge.x);
        pair.SetField<int>(2, edge.y);
        table.SetField<::Lua::Table>(index++, pair);
    }
    return table;
}

int32 IMapRiverManager::lEnumerateRivers(lua_State* L) {
    const auto& model = GetRiverModel(L);
    ::Lua::Table table;
    int next = 1;
    auto append = [&](NamedRiverTypes type) {
        if (static_cast<int>(type) == -1) return;
        auto edges = model.GetRiverEdges(type);
        auto name = model.GetRiverName(type);
        if (!edges || edges->empty()) return;
        auto pairs = RiverEdges(L, edges);
        auto river = ::Lua::Table::Create(L, 0, 4);
        river["Name"] = name.toUTF8();
        river["TypeID"] = static_cast<int>(type);
        river["Edges"] = pairs;
        table.SetField<::Lua::Table>(next++, river);
    };
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        auto types = model.GetRiverTypes(plot);
        if (types.empty()) {
            lua_pushnil(L);
            return 1;
        }
        table = ::Lua::Table::Create(L, types.size(), 0);
        for (auto type : types) append(type);
    } else {
        const uint count = model.GetNumRivers();
        table = ::Lua::Table::Create(L, count, 0);
        for (uint i = 0; i < count; ++i) append(model.GetRiverTypeAtIndex(i));
    }
    table.Push();
    return 1;
}

static int PushRiverInfo(lua_State* L, uint index) {
    const auto& model = GetRiverModel(L);
    const auto count = model.GetNumRivers();
    const bool edges = Utility::AnyStringParamEquals(L, 2, "edges", false);
    const bool plots = Utility::AnyStringParamEquals(L, 2, "plots", false);
    const bool floodplain = Utility::AnyStringParamEquals(L, 2, "floodplain", false);
    if (index >= count) return 0;
    auto river = ::Lua::Table::Create(L, 0, 3);
    const auto type = model.GetRiverTypeAtIndex(index);
    auto name = model.GetRiverName(type);
    river["ID"] = static_cast<int>(model.GetRiverIDAtIndex(index));
    river["Name"] = name.toUTF8();
    river["TypeID"] = static_cast<int>(type);
    const auto pairs = model.GetRiverEdgesAtIndex(index);
    if (edges && pairs) river["Edges"] = RiverEdges(L, pairs);
    const auto path = model.GetRiverPlotsAtIndex(index);
    if (plots && path) river["Plots"] = RiverPlots(L, path);
    const auto flood = model.GetFloodplainPlotsAtIndex(index);
    if (floodplain && flood) river["Floodplain"] = RiverPlots(L, flood);
    river.Push();
    return 1;
}

int32 IMapRiverManager::lGetRiverByID(lua_State* L) {
    const auto& model = GetRiverModel(L);
    const auto count = static_cast<int>(model.GetNumRivers());
    const int index = model.GetRiverIndexByID(static_cast<Map::River::RiverID>(lua_tointeger(L, 1)));
    return index < count ? PushRiverInfo(L, index) : 0;
}

int32 IMapRiverManager::lGetRiverByIndex(lua_State* L) {
    // XP2 selects the state-specific manager before reading the index.
    GetRiverModel(L);
    return PushRiverInfo(L, lua_tointeger(L, 1));
}

int32 IMapRiverManager::lGetFloodplainPlots(lua_State* L) {
    const auto type = static_cast<NamedRiverTypes>(lua_tointeger(L, 1));
    auto plots = GetRiverModel(L).GetFloodplainPlots(type);
    if (plots && !plots->empty()) RiverPlots(L, plots).Push();
    else lua_pushnil(L);
    return 1;
}

int32 IMapRiverManager::lGetRiverType(lua_State* L) {
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        auto types = GetRiverModel(L).GetRiverTypes(plot);
        if (!types.empty()) {
            lua_pushinteger(L, static_cast<int>(types.front()));
            return 1;
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

int32 IMapRiverManager::lGetRiverTypes(lua_State* L) {
    int plot;
    if (!Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) return 0;
    auto types = GetRiverModel(L).GetRiverTypes(plot);
    if (types.empty()) return 0;
    lua_createtable(L, types.size(), 0);
    int index = 1;
    for (auto type : types) {
        lua_pushinteger(L, static_cast<int>(type));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

int32 IMapRiverManager::lIsFlooded(lua_State* L) {
    int plot;
    Map::River::FloodInfo info;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr) && GetRiverModel(L).IsFlooded(plot, &info)) {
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
#endif
