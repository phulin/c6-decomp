#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameSummary.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"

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

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include <algorithm>

namespace GameCore::Lua {

// Linux XP2 template GameCore.Lua.ExecuteGameCore
template<class T>
void ExecuteGameCore(T func) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    func();
    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

// Linux XP2 RVA 0x2cbf6e0
const GameSummary::Instance* IGameSummary::GetInstance() {
    const auto* game = Context::Globals::GetGame();
    return game ? &game->GetGameSummary() : nullptr;
}

// Linux XP2 RVA 0x2cbf7d0
int32 IGameSummary::lGetDataSetCount(lua_State* L) {
    uint count = 0;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            count = summary->GetOldRepository().GetDataSetCount();
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cbf810
int32 IGameSummary::lGetDataSetName(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    std::string name;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            const char* value = summary->GetOldRepository().GetDataSetName(index);
            if (value) {
                name = value;
            }
        }
    });
    lua_pushstring(L, name.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cbf890
int32 IGameSummary::lGetDataSetDisplayName(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    std::string name;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            const char* value = summary->GetOldRepository().GetDataSetDisplayName(index);
            if (value) {
                name = value;
            }
        }
    });
    lua_pushstring(L, name.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cbf910
int32 IGameSummary::lGetDataSetDisplayDescription(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    std::string name;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            const char* value = summary->GetOldRepository().GetDataSetDisplayDescription(index);
            if (value) {
                name = value;
            }
        }
    });
    lua_pushstring(L, name.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cbf990
int32 IGameSummary::lGetDataSetVisible(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    bool visible = false;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            visible = summary->GetOldRepository().GetDataSetVisible(index);
        }
    });
    lua_pushboolean(L, visible);
    return 1;
}

// Linux XP2 RVA 0x2cbfbb0
int32 IGameSummary::lGetDataSetValues(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    Shared::GameSummaryRepository::DataSet data;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            data = summary->GetOldRepository().GetDataSetValues(index);
        }
    });

    if (data.size() > 0) {
        ASL::StdLib::Sort::sort(data.begin(), data.end());

        // Group the samples into one table for each player, keyed by turn.
        lua_createtable(L, 0, 0);
        int results = lua_gettop(L);
        for (const auto& d : data) {
            uint p = std::get<0>(d);
            uint t = std::get<1>(d);
            FixedPoint v = std::get<2>(d);

            lua_rawgeti(L, results, p);
            if (lua_isnil(L, -1)) {
                lua_pop(L, 1);
                lua_createtable(L, 0, 0);
                lua_pushvalue(L, -1);
                lua_rawseti(L, results, p);
            }
            lua_pushnumber(L, v.AsFloat());
            lua_rawseti(L, -2, t);
            lua_pop(L, 1);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbfe00
int32 IGameSummary::lHasDataSetValues(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    bool hasValues = false;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            hasValues = summary->GetOldRepository().HasDataSetValues(index);
        }
    });
    lua_pushboolean(L, hasValues);
    return 1;
}

// Linux XP2 RVA 0x2cbf9e0
int32 IGameSummary::lCoalesceDataSet(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    uint initialTurn = luaL_checkinteger(L, 2);
    uint finalTurn = luaL_checkinteger(L, 3);
    Shared::GameSummaryRepository::DataSet data;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            data = summary->GetOldRepository().CoalesceDataSet(index, initialTurn, finalTurn);
        }
    });

    if (data.size() > 0) {
        ASL::StdLib::Sort::sort(data.begin(), data.end());

        // Group the samples into one table for each player, keyed by turn.
        lua_createtable(L, 0, 0);
        int results = lua_gettop(L);
        for (const auto& d : data) {
            uint p = std::get<0>(d);
            uint t = std::get<1>(d);
            FixedPoint v = std::get<2>(d);

            lua_rawgeti(L, results, p);
            if (lua_isnil(L, -1)) {
                lua_pop(L, 1);
                lua_createtable(L, 0, 0);
                lua_pushvalue(L, -1);
                lua_rawseti(L, results, p);
            }
            lua_pushnumber(L, v.AsFloat());
            lua_rawseti(L, -2, t);
            lua_pop(L, 1);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbfd30
int32 IGameSummary::lGetDataSetValue(lua_State* L) {
    uint index = luaL_checkinteger(L, 1);
    uint player = luaL_checkinteger(L, 2);
    uint turn = luaL_checkinteger(L, 3);
    FixedPoint value;
    bool found = false;
    ExecuteGameCore([&] {
        const auto* summary = GetInstance();
        if (summary) {
            found = summary->GetOldRepository().GetDataSetValue(index, player, turn, value);
        }
    });

    if (found) {
        lua_pushnumber(L, value.AsFloat());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua
