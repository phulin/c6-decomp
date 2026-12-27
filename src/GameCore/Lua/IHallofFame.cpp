#include "GameCore/Lua/IHallofFame.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IHallofFame.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc15a0
void IHallofFame::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetRulesetTypes, "GetRulesetTypes");
    RegisterMethod(L, lSetRulesetType, "SetRulesetType");
    RegisterMethod(L, lCreateObject, "CreateObject");
    RegisterMethod(L, lGetObjects, "GetObjects");
    RegisterMethod(L, lGetCityObject, "GetCityObject");
    RegisterMethod(L, lGetPlayerObject, "GetPlayerObject");
    RegisterMethod(L, lFindDataPoint, "FindDataPoint");
    RegisterMethod(L, lGetOrCreateDataPoint, "GetOrCreateDataPoint");
    RegisterMethod(L, lGetDataPoints, "GetDataPoints");
    RegisterMethod(L, lSetDataPoint, "SetDataPoint");
    RegisterMethod(L, lUpdateDataPoint, "UpdateDataPoint");
    RegisterMethod(L, lLookupDataPoint, "LookupDataPoint");
    RegisterMethod(L, lFindDataSet, "FindDataSet");
    RegisterMethod(L, lGetOrCreateDataSet, "GetOrCreateDataSet");
    RegisterMethod(L, lGetDataSets, "GetDataSets");
    RegisterMethod(L, lGetDataSetValue, "GetDataSetValue");
    RegisterMethod(L, lGetLastDataSetValue, "GetLastDataSetValue");
    RegisterMethod(L, lSetDataSetValue, "SetDataSetValue");
    RegisterMethod(L, lAdjustDataSetValue, "AdjustDataSetValue");
    RegisterMethod(L, lLookupDataSet, "LookupDataSet");
}

// Linux XP2 RVA 0x2ce95e0
const char * IHallofFame::GetInstanceName() { return "GameSummary"; }

} // namespace GameCore::Lua
