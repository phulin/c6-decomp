#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "Types/Vector.hpp"
#include "Types/Functions.hpp"
#include "GameCore/Unit/Movement/PlotEntryWithTurns.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "GameCore/Unit/Movement/PlotEntry.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Definition/UnitMaintenance.inl"
#include "GameCore/Game/TreasuryParameters.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "auto/GameCore/Cache/Lua/IUnit.inl"
#include "GameCore/Lua/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/IUnitManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IUnitManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b1290
void IUnitManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lCanStartOperation, "CanStartOperation");
    RegisterMethod(L, lGetOperationTargets, "GetOperationTargets");
    RegisterMethod(L, lRequestOperation, "RequestOperation");
    RegisterMethod(L, lCanStartCommand, "CanStartCommand");
    RegisterMethod(L, lGetCommandResults, "GetCommandResults");
    RegisterMethod(L, lGetCommandTargets, "GetCommandTargets");
    RegisterMethod(L, lGetCommandHelpText, "GetCommandHelpText");
    RegisterMethod(L, lRequestCommand, "RequestCommand");
    RegisterMethod(L, lRequestCommandImmediate, "RequestCommandImmediate");
    RegisterMethod(L, lGetAbilitySummaries, "GetAbilitySummaries");
    RegisterMethod(L, lGetTypeName, "GetTypeName");
    RegisterMethod(L, lGetUnit, "GetUnit");
    RegisterMethod(L, lGetActivityType, "GetActivityType");
    RegisterMethod(L, lGetUnitMaintenance, "GetUnitMaintenance");
    RegisterMethod(L, lGetUnitCorpsMaintenance, "GetUnitCorpsMaintenance");
    RegisterMethod(L, lGetUnitArmyMaintenance, "GetUnitArmyMaintenance");
    RegisterMethod(L, lGetQueuedDestination, "GetQueuedDestination");
    RegisterMethod(L, lGetMoveToPath, "GetMoveToPath");
    RegisterMethod(L, lGetMoveToPathEx, "GetMoveToPathEx");
    RegisterMethod(L, lGetReachableZonesOfControl, "GetReachableZonesOfControl");
    RegisterMethod(L, lGetReachableMovement, "GetReachableMovement");
    RegisterMethod(L, lGetReachableTargets, "GetReachableTargets");
    RegisterMethod(L, lGetResultProbability, "GetResultProbability");
    RegisterMethod(L, lGetTimeToComplete, "GetTimeToComplete");
    RegisterMethod(L, lGetOperationConfirmationText, "GetOperationConfirmationText");
    RegisterMethod(L, lGetOperationDetailText, "GetOperationDetailText");
    RegisterMethod(L, lGetTravelTime, "GetTravelTime");
    RegisterMethod(L, lGetEstablishInCityTime, "GetEstablishInCityTime");
    RegisterMethod(L, lIsUnit, "IsUnit");
    RegisterMethod(L, lGetUnitTypeBaseLifespan, "GetUnitTypeBaseLifespan");
}

// Linux XP2 RVA 0x27b1210
void IUnitManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.cpp",
            44, 51, 0) IUnitManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b2270
int32 IUnitManager::lGetActivityType(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        lua_pushinteger(L, instance->GetActivityType());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b3710
int32 IUnitManager::lGetEstablishInCityTime(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    if (instance) {
        lua_pushinteger(L, GameCore::Cache::Unit::Manager::GetEstablishInCityTime(instance, instance2));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b34f0
int32 IUnitManager::lGetTimeToComplete(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 2, true);
    if (instance) {
        lua_pushinteger(L, GameCore::Cache::Unit::Manager::GetTimeToComplete(static_cast<GameCore::UnitOperationTypes>(value), instance));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b36b0
int32 IUnitManager::lGetTravelTime(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    if (instance) {
        if (instance2) {
            lua_pushinteger(L, GameCore::Cache::Unit::Manager::GetTravelTime(instance, instance2));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b3550
int32 IUnitManager::lGetOperationConfirmationText(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 2, true);
    if (instance) {
        lua_pushstring(L, GameCore::Cache::Unit::Manager::GetOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(value), instance).toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b2440
int32 IUnitManager::lGetQueuedDestination(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        const auto queuedDestination = GameCore::Cache::Unit::Manager::GetQueuedDestination(instance->GetComponentID());
        if (queuedDestination != -1) {
            lua_pushinteger(L, queuedDestination);
            return 1;
        }
        lua_pushnil(L);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x27b22b0
int32 IUnitManager::lGetUnitMaintenance(lua_State * L) {
    int result;
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 1);
    if (typeHash != 0xffffffff) {
        auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        auto* value = unitDefinitions.Find(typeHash);
        result = (value ? value->GetMaintenance() : 0);
    } else {
        result = 0;
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x27b3770
int32 IUnitManager::lIsUnit(lua_State * L) {
    lua_pushboolean(L, lua_gettop(L) > 0 && GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Cache::Lua::IUnit::GetTypeName()));
    return 1;
}

} // namespace GameCore::Cache::Lua
