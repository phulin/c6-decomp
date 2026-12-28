#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "auto/GameCore/Pathfinder/ResultNode.inl"
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"
#include "GameCore/Cache/Unit/MovementObstacles.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "Lua/Table.inl"
#include "Lua/Table.hpp"
#include "GameCore/UnitTypes.hpp"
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

// Linux XP2 RVA 0x27b2f20
int32 IUnitManager::lGetReachableMovement(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_gettop(L);
        ::Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> > vector;
        GameCore::Cache::Unit::Manager::GetReachableMovement(instance->GetComponentID(), (value >= 2 ? lua_tointeger(L, 2) : 1), vector);
        if (vector.size() != 0) {
            lua_createtable(L, vector.size(), 0);
            for (int i2 = 0; i2 < vector.size(); ++i2) {
                lua_pushinteger(L, vector[i2].plotIndex);
                lua_rawseti(L, -2, i2 + 1);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x27b2140
int32 IUnitManager::lGetTypeName(lua_State * L) {
    int result2;
    HksInteger result;
    if (lua_isnumber(L, 1) != 0) {
        result = lua_tointeger(L, 1);
    } else {
        if (GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Cache::Lua::IUnit::GetTypeName())) {
            auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
            result2 = static_cast<int>((instance ? instance->GetUnitType() : static_cast<GameCore::UnitTypes>(-1)));
        } else {
            result2 = -1;
        }
        result = result2;
    }
    lua_pushstring(L, GameCore::Cache::Unit::Manager::GetTypeName(static_cast<GameCore::UnitTypes>(result)));
    return 1;
}

// Linux XP2 RVA 0x27b23a0
int32 IUnitManager::lGetUnitArmyMaintenance(lua_State * L) {
    int result;
    int result2;
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 1);
    if (typeHash != 0xffffffff) {
        auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        auto* value = unitDefinitions.Find(typeHash);
        if (value) {
            const auto maintenance = value->GetMaintenance();
            result = (maintenance > 0 ? (FixedPointT<8u>(maintenance) * FixedPointT<8u>(GameCore::Context::Globals::GetParameters()->UNIT_ARMY_COST_MODIFIER())).Round() : 0);
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushinteger(L, result2);
    return 1;
}

// Linux XP2 RVA 0x27b2300
int32 IUnitManager::lGetUnitCorpsMaintenance(lua_State * L) {
    int result;
    int result2;
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 1);
    if (typeHash != 0xffffffff) {
        auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        auto* value = unitDefinitions.Find(typeHash);
        if (value) {
            const auto maintenance = value->GetMaintenance();
            result = (maintenance > 0 ? (FixedPointT<8u>(maintenance) * FixedPointT<8u>(GameCore::Context::Globals::GetParameters()->UNIT_CORPS_COST_MODIFIER())).Round() : 0);
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushinteger(L, result2);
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
