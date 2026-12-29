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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include <algorithm>

namespace GameCore::Lua {

const GameSummary::Instance* IGameSummary::GetInstance() {
    auto* game = Context::Globals::GetGame();
    return game ? &game->GetGameSummary() : nullptr;
}

namespace {
using SummaryRepository = Shared::GameSummaryRepository;
using SummaryValues = decltype(std::declval<const SummaryRepository&>().GetDataSetValues(0));

// Copy values under the game lock. Lua can run other scripts when pushing results.
class SummaryRead {
public:
    SummaryRead() {
        Context::Globals::GetEngineUtility()->GetGameCoreLock();
        const auto* summary = IGameSummary::GetInstance();
        data = summary ? &summary->GetOldRepository() : nullptr;
    }
    ~SummaryRead() { Context::Globals::GetEngineUtility()->ReleaseGameCoreLock(); }
    SummaryRead(const SummaryRead&) = delete;
    SummaryRead& operator=(const SummaryRead&) = delete;

    const SummaryRepository* data;
};

int32 PushSummaryLabel(lua_State* L, const char* (SummaryRepository::*getter)(uint) const) {
    const auto index = luaL_checkinteger(L, 1);
    std::string text;
    {
        SummaryRead lock;
        if (lock.data) {
            if (const char* value = (lock.data->*getter)(index)) text = value;
        }
    }
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 PushSummaryValues(lua_State* L, SummaryValues& values) {
    if (values.empty()) return 0;
    std::sort(values.begin(), values.end());
    lua_createtable(L, 0, 0);
    const auto table = lua_gettop(L);
    for (const auto& sample : values) {
        const auto player = std::get<0>(sample);
        lua_rawgeti(L, table, player);
        if (lua_isnil(L, -1)) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, -1);
            lua_rawseti(L, table, player);
        }
        lua_pushnumber(L, std::get<2>(sample).AsFloat());
        lua_rawseti(L, -2, std::get<1>(sample));
        lua_pop(L, 1);
    }
    return 1;
}
} // namespace

int32 IGameSummary::lGetDataSetCount(lua_State* L) {
    uint count = 0;
    {
        SummaryRead lock;
        if (lock.data) count = lock.data->GetDataSetCount();
    }
    lua_pushinteger(L, count);
    return 1;
}

int32 IGameSummary::lGetDataSetName(lua_State* L) {
    return PushSummaryLabel(L, &SummaryRepository::GetDataSetName);
}

int32 IGameSummary::lGetDataSetDisplayName(lua_State* L) {
    return PushSummaryLabel(L, &SummaryRepository::GetDataSetDisplayName);
}

int32 IGameSummary::lGetDataSetDisplayDescription(lua_State* L) {
    return PushSummaryLabel(L, &SummaryRepository::GetDataSetDisplayDescription);
}

int32 IGameSummary::lGetDataSetVisible(lua_State* L) {
    const auto index = luaL_checkinteger(L, 1);
    bool visible;
    {
        SummaryRead lock;
        visible = lock.data && lock.data->GetDataSetVisible(index);
    }
    lua_pushboolean(L, visible);
    return 1;
}

int32 IGameSummary::lHasDataSetValues(lua_State* L) {
    const auto index = luaL_checkinteger(L, 1);
    bool hasValues;
    {
        SummaryRead lock;
        hasValues = lock.data && lock.data->HasDataSetValues(index);
    }
    lua_pushboolean(L, hasValues);
    return 1;
}

int32 IGameSummary::lGetDataSetValue(lua_State* L) {
    const auto index = luaL_checkinteger(L, 1);
    const auto player = luaL_checkinteger(L, 2);
    const auto turn = luaL_checkinteger(L, 3);
    FixedPoint value;
    {
        SummaryRead lock;
        if (!lock.data || !lock.data->GetDataSetValue(index, player, turn, value)) return 0;
    }
    lua_pushnumber(L, value.AsFloat());
    return 1;
}

int32 IGameSummary::lGetDataSetValues(lua_State* L) {
    const auto index = luaL_checkinteger(L, 1);
    SummaryValues values;
    {
        SummaryRead lock;
        if (lock.data) values = lock.data->GetDataSetValues(index);
    }
    return PushSummaryValues(L, values);
}

int32 IGameSummary::lCoalesceDataSet(lua_State* L) {
    const auto index = luaL_checkinteger(L, 1);
    const auto start = luaL_checkinteger(L, 2);
    const auto end = luaL_checkinteger(L, 3);
    SummaryValues values;
    {
        SummaryRead lock;
        if (lock.data) values = lock.data->CoalesceDataSet(index, start, end);
    }
    return PushSummaryValues(L, values);
}

} // namespace GameCore::Lua
#endif
