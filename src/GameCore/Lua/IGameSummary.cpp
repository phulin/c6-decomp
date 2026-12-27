#include "GameCore/Lua/IGameSummary.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IGameSummary.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbf700
void IGameSummary::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetDataSetCount, "GetDataSetCount");
    RegisterMethod(L, lGetDataSetName, "GetDataSetName");
    RegisterMethod(L, lGetDataSetDisplayName, "GetDataSetDisplayName");
    RegisterMethod(L, lGetDataSetDisplayDescription, "GetDataSetDisplayDescription");
    RegisterMethod(L, lGetDataSetVisible, "GetDataSetVisible");
    RegisterMethod(L, lCoalesceDataSet, "CoalesceDataSet");
    RegisterMethod(L, lGetDataSetValues, "GetDataSetValues");
    RegisterMethod(L, lGetDataSetValue, "GetDataSetValue");
    RegisterMethod(L, lHasDataSetValues, "HasDataSetValues");
}

// Linux XP2 RVA 0x2ce9560
const char * IGameSummary::GetInstanceName() { return "GameSummary"; }

} // namespace GameCore::Lua
