#include "GameCore/Cache/Lua/IUnitManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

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

// Linux XP2 RVA 0x27b41b0
const char * IUnitManager::GetInstanceName() { return "UnitManager"; }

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
