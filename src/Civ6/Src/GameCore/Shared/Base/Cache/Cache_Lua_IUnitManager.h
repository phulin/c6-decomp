#pragma once

namespace GameCore::Cache::Unit { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Lua {

class IUnitManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> {
public:
    // XP2 declaration 0x27b1210
    static void Register(lua_State * L);
    // XP2 declaration 0x27b41b0
    static const char * GetInstanceName();
    // XP2 declaration 0x27b1280
    static GameCore::Cache::Unit::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27b1290
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27b1530
    static int32 lCanStartOperation(lua_State * L);
    // XP2 declaration 0x27b18e0
    static int32 lRequestOperation(lua_State * L);
    // XP2 declaration 0x27b1790
    static int32 lGetOperationTargets(lua_State * L);
    // XP2 declaration 0x27b1980
    static int32 lCanStartCommand(lua_State * L);
    // XP2 declaration 0x27b1b50
    static int32 lGetCommandResults(lua_State * L);
    // XP2 declaration 0x27b1ee0
    static int32 lRequestCommand(lua_State * L);
    // XP2 declaration 0x27b1f90
    static int32 lRequestCommandImmediate(lua_State * L);
    // XP2 declaration 0x27b1d20
    static int32 lGetCommandTargets(lua_State * L);
    // XP2 declaration 0x27b1e40
    static int32 lGetCommandHelpText(lua_State * L);
    // XP2 declaration 0x27b2040
    static int32 lGetAbilitySummaries(lua_State * L);
    // XP2 declaration 0x27b2140
    static int32 lGetTypeName(lua_State * L);
    // XP2 declaration 0x27b21c0
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b2270
    static int32 lGetActivityType(lua_State * L);
    // XP2 declaration 0x27b22b0
    static int32 lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x27b2300
    static int32 lGetUnitCorpsMaintenance(lua_State * L);
    // XP2 declaration 0x27b23a0
    static int32 lGetUnitArmyMaintenance(lua_State * L);
    // XP2 declaration 0x27b2440
    static int32 lGetQueuedDestination(lua_State * L);
    // XP2 declaration 0x27b24a0
    static int32 lGetMoveToPath(lua_State * L);
    // XP2 declaration 0x27b26d0
    static int32 lGetMoveToPathEx(lua_State * L);
    // XP2 declaration 0x27b2df0
    static int32 lGetReachableZonesOfControl(lua_State * L);
    // XP2 declaration 0x27b2f20
    static int32 lGetReachableMovement(lua_State * L);
    // XP2 declaration 0x27b3060
    static int32 lGetReachableTargets(lua_State * L);
    // XP2 declaration 0x27b3320
    static int32 lGetResultProbability(lua_State * L);
    // XP2 declaration 0x27b34f0
    static int32 lGetTimeToComplete(lua_State * L);
    // XP2 declaration 0x27b3550
    static int32 lGetOperationConfirmationText(lua_State * L);
    // XP2 declaration 0x27b35e0
    static int32 lGetOperationDetailText(lua_State * L);
    // XP2 declaration 0x27b36b0
    static int32 lGetTravelTime(lua_State * L);
    // XP2 declaration 0x27b3710
    static int32 lGetEstablishInCityTime(lua_State * L);
    // XP2 declaration 0x27b3770
    static int32 lIsUnit(lua_State * L);
    // XP2 declaration 0x27b37b0
    static int32 lGetUnitTypeBaseLifespan(lua_State * L);
};

inline const char * IUnitManager::GetInstanceName() { return "UnitManager"; }
}

#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"

namespace Lua::Details {
void TableToTypedVariantMap(lua_State*, int, ::Data::TypedVariantMap*);
}

namespace GameCore::Cache::Lua {
namespace Action {

template<class T>
T ReadType(lua_State* L, int index = 2) {
    T type = static_cast<T>(0);
    if (lua_isnumber(L, index)) {
        type = static_cast<T>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        const char* name = lua_tostring(L, index);
        if (name) type = static_cast<T>(Utilities::MakeHash(name));
    }
    return type;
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
