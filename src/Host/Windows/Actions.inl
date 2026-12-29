#pragma once
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"

namespace Lua::Details {
void TableToTypedVariantMap(lua_State*, int, ::Data::TypedVariantMap*);
}

namespace GameCore::Cache::Lua {
namespace Action {

template<class T>
T ReadType(lua_State* L, int index = 2) {
    if (lua_isnumber(L, index)) return static_cast<T>(lua_tointeger(L, index));
    if (lua_isstring(L, index)) return static_cast<T>(Utilities::MakeHash(lua_tostring(L, index)));
    return static_cast<T>(0);
}

inline int32 Invalid(lua_State* L) {
    lua_pushboolean(L, false);
    return 1;
}

template<class Check>
int32 CanStart(lua_State* L, int index, bool cityCommand, bool unitOperation, Check check) {
    ::Data::TypedVariantMap params;
    const int count = lua_gettop(L);
    bool exclusion = false;
    if (index <= count && lua_isboolean(L, index)) {
        exclusion = lua_toboolean(L, index);
        if (cityCommand) ++index;
    }
    const bool table = index <= count && lua_istable(L, index);
    if (table) ::Lua::Details::TableToTypedVariantMap(L, index, &params);
    if (!cityCommand || table) ++index;
    uint detail = 0;
    if (index <= count) {
        if (lua_isboolean(L, index)) detail = lua_toboolean(L, index);
        else if (unitOperation && lua_isnumber(L, index)) detail = lua_tointeger(L, index);
    }
    if (!detail) {
        lua_pushboolean(L, check(params, exclusion, nullptr));
        return 1;
    }
    ::Data::TypedVariantMap results;
    if (detail != 1) results.SetVariant(0x3ba54863u, detail);
    lua_pushboolean(L, check(params, exclusion, &results));
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, results, false);
    return 2;
}

template<class Check>
int32 Targets(lua_State* L, Check check) {
    ::Data::TypedVariantMap params;
    if (lua_gettop(L) >= 3 && lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &params);
    ::Data::TypedVariantMap results;
    check(params, false, &results);
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, results, false);
    return 1;
}

template<class Send>
int32 Request(lua_State* L, Send send) {
    ::Data::TypedVariantMap params;
    if (lua_gettop(L) >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &params);
    send(params);
    return 0;
}

} // namespace Action
} // namespace GameCore::Cache::Lua
