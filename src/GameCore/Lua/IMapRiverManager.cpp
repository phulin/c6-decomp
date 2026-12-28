#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/River/RiverID.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Lua/IMapRiverManager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapRiverManager.cpp.h"

#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "GameCore/Cache/Map/River/Manager.hpp"
#include "GameCore/Cache/Map/River/RiverDataModel.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccb9c0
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
    lua_pushboolean(L, GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr) && GetRiverModel(L).CanBeFlooded(intValue));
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
