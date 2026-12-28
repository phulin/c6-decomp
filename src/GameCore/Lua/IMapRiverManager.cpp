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
