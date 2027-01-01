#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Lua/Lua_DataVariantSupport.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b1210
void IUnitManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IUnitManager.cpp)", "Shared/Base/Cache/Cache_Lua_IUnitManager.cpp"),
            44, 51, 0) IUnitManager());
    }
    RegisterMethods(L);
}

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

// Linux XP2 RVA 0x27b37e0
static GameCore::Unit::Operations::Types::TypeHash GetOperationType(lua_State* L, int iStackPosition) {
    auto eOperation = static_cast<GameCore::Unit::Operations::Types::TypeHash>(0);
    if (lua_isnumber(L, iStackPosition)) {
        eOperation = static_cast<GameCore::Unit::Operations::Types::TypeHash>(lua_tointeger(L, 2));
    } else {
        if (lua_isstring(L, iStackPosition)) {
            const char* pszName = lua_tostring(L, iStackPosition);
            if (pszName) {
                eOperation = static_cast<GameCore::Unit::Operations::Types::TypeHash>(GameCore::Utilities::MakeHash(pszName));
            }
        }
    }
    return eOperation;
}

// Linux XP2 RVA 0x27b1530
int32 IUnitManager::lCanStartOperation(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eOperation = GetOperationType(L, 2);
        bool bIsExclusionTest = false;
        auto eResultsType = GameCore::OperationResultsTypes::NO_OPERATION_RESULTS;
        const Map::Plot::Instance* pkPlot = nullptr;
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_type(L, 3) > 0) {
                pkPlot = reinterpret_cast<const Map::Plot::Instance*>(GameCore::Lua::IMapPlot::GetInstance(L, 3, true));
            }
            if (t >= 4) {
                if (lua_isboolean(L, 4)) {
                    bIsExclusionTest = lua_toboolean(L, 4);
                } else {
                    if (lua_istable(L, 4)) ::Lua::Details::TableToTypedVariantMap(L, 4, &kParameters);
                }
                if (t >= 5) {
                    if (lua_isboolean(L, 5)) {
                        eResultsType = lua_toboolean(L, 5) ? GameCore::OperationResultsTypes::OPERATION_RESULTS_ALL : GameCore::OperationResultsTypes::NO_OPERATION_RESULTS;
                    } else {
                        if (lua_isnumber(L, 5)) eResultsType = static_cast<GameCore::OperationResultsTypes>(lua_tointeger(L, 5));
                    }
                }
            }
        }
        if (eResultsType != GameCore::OperationResultsTypes::NO_OPERATION_RESULTS) {
            ::Data::TypedVariantMap kResults;
            if (eResultsType != GameCore::OperationResultsTypes::OPERATION_RESULTS_ALL) {
                kResults.SetVariant(0x3ba54863u, static_cast<uint>(eResultsType));
            }
            lua_pushboolean(L, Unit::Manager::CanStartOperation(pkUnit->GetComponentID(), eOperation, pkPlot, kParameters, bIsExclusionTest, &kResults));
            GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
            return 2;
        } else {
            lua_pushboolean(L, Unit::Manager::CanStartOperation(pkUnit->GetComponentID(), eOperation, pkPlot, kParameters, bIsExclusionTest, nullptr));
            return 1;
        }
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x27b1790
int32 IUnitManager::lGetOperationTargets(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eOperation = GetOperationType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        }
        ::Data::TypedVariantMap kResults;
        const auto& kMap = Context::GetMap();
        const auto* pkPlot = kMap.GetPlot(pkUnit->GetLocation());
        Unit::Manager::CanStartOperation(pkUnit->GetComponentID(), eOperation, pkPlot, kParameters, false, &kResults);
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, kResults, false);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b18e0
int32 IUnitManager::lRequestOperation(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eOperation = GetOperationType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        Unit::Manager::RequestOperation(pkUnit->GetComponentID(), eOperation, kParameters);
    }
    return 0;
}

// Linux XP2 RVA 0x27b3830
static GameCore::Unit::Commands::Types::TypeHash GetCommandType(lua_State* L, int iStackPosition) {
    auto eCommand = static_cast<GameCore::Unit::Commands::Types::TypeHash>(0);
    if (lua_isnumber(L, iStackPosition)) {
        eCommand = static_cast<GameCore::Unit::Commands::Types::TypeHash>(lua_tointeger(L, iStackPosition));
    } else {
        if (lua_isstring(L, iStackPosition)) {
            const char* szName = lua_tostring(L, iStackPosition);
            if (szName) eCommand = static_cast<GameCore::Unit::Commands::Types::TypeHash>(GameCore::Utilities::MakeHash(szName));
        }
    }
    return eCommand;
}

// Linux XP2 RVA 0x27b1980
int32 IUnitManager::lCanStartCommand(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eCommand = GetCommandType(L, 2);
        bool bIsExclusionTest = false;
        bool bReturnResults = false;
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_isboolean(L, 3)) {
                bIsExclusionTest = lua_toboolean(L, 3);
            } else {
                if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
            }
            if (t >= 4) {
                if (lua_isboolean(L, 4)) bReturnResults = lua_toboolean(L, 4);
            }
        }
        if (bReturnResults) {
            ::Data::TypedVariantMap kResults;
            lua_pushboolean(L, Unit::Manager::CanStartCommand(pkUnit->GetComponentID(), eCommand, kParameters, bIsExclusionTest, &kResults));
            GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
            return 2;
        } else {
            lua_pushboolean(L, Unit::Manager::CanStartCommand(pkUnit->GetComponentID(), eCommand, kParameters, bIsExclusionTest, nullptr));
            return 1;
        }
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x27b1b50
int32 IUnitManager::lGetCommandResults(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eCommand = GetCommandType(L, 2);
        bool bIsExclusionTest = false;
        bool bReturnResults = false;
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_isboolean(L, 3)) {
                bIsExclusionTest = lua_toboolean(L, 3);
            } else {
                if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
            }
            if (t >= 4) {
                if (lua_isboolean(L, 4)) bReturnResults = lua_toboolean(L, 4);
            }
        }
        if (bReturnResults) {
            ::Data::TypedVariantMap kResults;
            lua_pushboolean(L, Unit::Manager::GetCommandResults(pkUnit->GetComponentID(), eCommand, kParameters, bIsExclusionTest, &kResults));
            GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
            return 2;
        } else {
            lua_pushboolean(L, Unit::Manager::GetCommandResults(pkUnit->GetComponentID(), eCommand, kParameters, bIsExclusionTest, nullptr));
            return 1;
        }
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x27b1d20
int32 IUnitManager::lGetCommandTargets(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eCommand = GetCommandType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_istable(L, 3)) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        }
        ::Data::TypedVariantMap kResults;
        Unit::Manager::CanStartCommand(pkUnit->GetComponentID(), eCommand, kParameters, false, &kResults);
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, kResults, false);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b1e40
int32 IUnitManager::lGetCommandHelpText(lua_State* L) {
    const auto eCommand = GetCommandType(L, 1);
    const auto ePlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    auto* pkUnit = IUnit::GetInstance(L, 3, false);
    Localization::String szString = Unit::Manager::GetCommandHelpText(eCommand, ePlayer, pkUnit);
    lua_pushstring(L, szString.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27b1ee0
int32 IUnitManager::lRequestCommand(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eCommand = GetCommandType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        Unit::Manager::RequestCommand(pkUnit->GetComponentID(), eCommand, kParameters);
    }
    return 0;
}

// Linux XP2 RVA 0x27b1f90
int32 IUnitManager::lRequestCommandImmediate(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const auto eCommand = GetCommandType(L, 2);
        ::Data::TypedVariantMap kParameters;
        const int t = lua_gettop(L);
        if (t >= 3) ::Lua::Details::TableToTypedVariantMap(L, 3, &kParameters);
        Unit::Manager::RequestCommandImmediate(pkUnit->GetComponentID(), eCommand, kParameters);
    }
    return 0;
}

// Linux XP2 RVA 0x27b2040
int32 IUnitManager::lGetAbilitySummaries(lua_State* L) {
    const auto type = static_cast<UnitAbilityTypes>(lua_tointeger(L, 1));
    ::Types::Vector<::String::Basic, ::Types::LinearAlloc::Default<1, 0>> lines;
    Unit::Manager::GetUnitAbilitySummaries(type, lines);
    lua_createtable(L, lines.size(), 0);
    int index = 1;
    for (auto text : lines) {
        lua_pushstring(L, text.c_str());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x27b2140
int32 IUnitManager::lGetTypeName(lua_State * L) {
    auto eType = static_cast<GameCore::UnitTypes>(-1);
    if (lua_isnumber(L, 1)) {
        eType = static_cast<GameCore::UnitTypes>(lua_tointeger(L, 1));
    } else {
        if (GameCore::Lua::CheckScopedInstanceType(L, 1, IUnit::GetTypeName())) {
            auto* pkUnit = IUnit::GetInstance(L, 1, true);
            if (pkUnit) eType = pkUnit->GetUnitType();
        }
    }
    lua_pushstring(L, Unit::Manager::GetTypeName(eType));
    return 1;
}

// Linux XP2 RVA 0x27b21c0
int32 IUnitManager::lGetUnit(lua_State * L) {
    const int iParamCount = lua_gettop(L);
    if (iParamCount > 0) {
        GameCore::Player::ComponentID kID;
        if (!::Lua::Details::Get(L, &kID, 1)) {
            if (iParamCount == 2) {
                kID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
                kID.SetID(lua_tointeger(L, 2));
            }
        }
        if (kID.IsValid()) {
            const auto* pkUnit = Unit::Manager::GetUnit(kID);
            if (pkUnit) {
                IUnit::Push(L, const_cast<Unit::Instance*>(pkUnit));
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x27b2270
int32 IUnitManager::lGetActivityType(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        lua_pushinteger(L, instance->GetActivityType());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b22b0
int32 IUnitManager::lGetUnitMaintenance(lua_State * L) {
    int iMaintenance = 0;
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 1);
    if (typeHash != 0xffffffff) {
        const auto* pkDefinition = GameCore::Definitions::GetUnitDefinitions().Find(typeHash);
        if (pkDefinition) iMaintenance = pkDefinition->GetMaintenance();
    }
    lua_pushinteger(L, iMaintenance);
    return 1;
}

// Linux XP2 RVA 0x27b2300
int32 IUnitManager::lGetUnitCorpsMaintenance(lua_State * L) {
    int iMaintenanceCost = 0;
    const auto eUnit = static_cast<GameCore::UnitTypes>(Utility::GetTypeHash(L, 1));
    if (eUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const auto pUnitInfo = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint>(eUnit));
        if (pUnitInfo != nullptr) {
            const int iBaseCost = pUnitInfo->GetMaintenance();
            if (iBaseCost > 0) {
                iMaintenanceCost = (FixedPoint(iBaseCost) * FixedPoint(GameCore::Context::Globals::GetParameters()->UNIT_CORPS_COST_MODIFIER())).Round();
            }
        }
    }
    lua_pushinteger(L, iMaintenanceCost);
    return 1;
}

// Linux XP2 RVA 0x27b23a0
int32 IUnitManager::lGetUnitArmyMaintenance(lua_State * L) {
    int iMaintenanceCost = 0;
    const auto eUnit = static_cast<GameCore::UnitTypes>(Utility::GetTypeHash(L, 1));
    if (eUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const auto pUnitInfo = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint>(eUnit));
        if (pUnitInfo != nullptr) {
            const int iBaseCost = pUnitInfo->GetMaintenance();
            if (iBaseCost > 0) {
                iMaintenanceCost = (FixedPoint(iBaseCost) * FixedPoint(GameCore::Context::Globals::GetParameters()->UNIT_ARMY_COST_MODIFIER())).Round();
            }
        }
    }
    lua_pushinteger(L, iMaintenanceCost);
    return 1;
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

// Linux XP2 RVA 0x27b24a0
int32 IUnitManager::lGetMoveToPath(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const uint nEndPlotID = lua_tointeger(L, 2);
        Unit::MovementNodeArray kPath;
        Unit::MovementObstacles obstacles;
        Unit::Manager::GetMoveToPath(pkUnit->GetComponentID(), nEndPlotID, kPath, obstacles);
        const auto& kMap = Context::GetMap();
        lua_createtable(L, kPath.size(), 0);
        int i = 1;
        const auto begin = kPath.begin();
        auto itr = kPath.end();
        while (itr > begin) {
            --itr;
            lua_pushinteger(L, kMap.GetPlotIndex(itr->m_iX, itr->m_iY));
            lua_rawseti(L, -2, i++);
        }

        lua_createtable(L, kPath.size(), 0);
        i = 1;
        itr = kPath.end();
        while (itr > begin) {
            --itr;
            lua_pushinteger(L, itr->GetTurns());
            lua_rawseti(L, -2, i++);
        }

        lua_createtable(L, obstacles.rivers.size(), 0);
        for (i = 0; i < static_cast<int>(obstacles.rivers.size()); ++i) {
            lua_pushinteger(L, obstacles.rivers[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
        return 3;
    }
    return 0;
}

// Linux XP2 RVA 0x27b26d0
int32 IUnitManager::lGetMoveToPathEx(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (pkUnit) {
        const uint nEndPlotID = lua_tointeger(L, 2);
        Unit::MovementNodeArray kPath;
        Unit::MovementObstacles obstacles;
        Unit::Manager::GetMoveToPath(pkUnit->GetComponentID(), nEndPlotID, kPath, obstacles);
        const auto& kMap = Context::GetMap();
        auto returnTable = ::Lua::Table::Create(L, 0, 5);
        const auto begin = kPath.begin();
        auto itr = kPath.end();
        {
            auto innerTable = ::Lua::Table::Create(L, kPath.size(), 0);
            int i = 1;
            while (itr > begin) {
                --itr;
                innerTable[i++] = kMap.GetPlotIndex(itr->m_iX, itr->m_iY);
            }
            returnTable["plots"] = innerTable;
        }
        {
            auto innerTable = ::Lua::Table::Create(L, kPath.size(), 0);
            int i = 1;
            itr = kPath.end();
            while (itr > begin) {
                --itr;
                innerTable[i++] = itr->GetTurns();
            }
            returnTable["turns"] = innerTable;
        }
        {
            auto innerTable = ::Lua::Table::Create(L, obstacles.rivers.size(), 0);
            for (int i = 0; i < static_cast<int>(obstacles.rivers.size()); ++i) {
                innerTable[i + 1] = obstacles.rivers[i].plotIndex;
            }
            returnTable["obstacles"] = innerTable;
        }
        {
            auto innerTable = ::Lua::Table::Create(L, kPath.size(), 0);
            int i = 1;
            itr = kPath.end();
            while (itr > begin) {
                --itr;
                innerTable[i++] = itr->m_iPortalSource;
            }
            returnTable["entrancePortals"] = innerTable;
        }
        {
            auto innerTable = ::Lua::Table::Create(L, kPath.size(), 0);
            int i = 1;
            itr = kPath.end();
            while (itr > begin) {
                --itr;
                innerTable[i++] = itr->m_iPortalDestination;
            }
            returnTable["exitPortals"] = innerTable;
        }
        returnTable.Push();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b2df0
int32 IUnitManager::lGetReachableZonesOfControl(lua_State * L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (!pkUnit) return 0;
    const bool bOnlyVisible = GameCore::luaL_optbool(L, 2, false);
    Unit::PlotList hexList;
    Unit::Manager::GetReachableZonesOfControl(pkUnit->GetComponentID(), hexList, bOnlyVisible);
    if (hexList.size() > 0) {
        lua_createtable(L, hexList.size(), 0);
        for (int i = 0; i < static_cast<int>(hexList.size()); ++i) {
            lua_pushinteger(L, hexList[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b2f20
int32 IUnitManager::lGetReachableMovement(lua_State * L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (!pkUnit) return 0;
    int iTurns = 1;
    if (lua_gettop(L) >= 2) iTurns = lua_tointeger(L, 2);
    Unit::PlotListWithTurns hexList;
    Unit::Manager::GetReachableMovement(pkUnit->GetComponentID(), iTurns, hexList);
    if (hexList.size() > 0) {
        lua_createtable(L, hexList.size(), 0);
        for (int i = 0; i < static_cast<int>(hexList.size()); ++i) {
            lua_pushinteger(L, hexList[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b3890
static void GetCombatTypes(const ::Lua::Table::Field& kField, Unit::CombatTypesArray& kCombatTypesArray) {
    if (kField.Exists()) {
        if (kField.GetType() == ::Lua::TYPE_TABLE) {
            const ::Lua::Table kTable = kField;
            auto itr = kTable.begin();
            const auto itrEnd = kTable.end();
            while (itr != itrEnd) {
                kCombatTypesArray.push_back(static_cast<GameCore::CombatTypes>(static_cast<int>(itr->second)));
                ++itr;
            }
        } else if (kField.GetType() == ::Lua::TYPE_NUMBER) {
            kCombatTypesArray.push_back(static_cast<GameCore::CombatTypes>(static_cast<int>(kField)));
        }
    }
}

// Linux XP2 RVA 0x27b3060
int32 IUnitManager::lGetReachableTargets(lua_State* L) {
    auto* pkUnit = IUnit::GetInstance(L, 1, true);
    if (!pkUnit) return 0;
    int iTurns = 1;
    Unit::CombatTypesArray kExcludeCombatTypesArray;
    Unit::CombatTypesArray kIncludeCombatTypesArray;
    if (lua_gettop(L) >= 2) {
        if (lua_istable(L, 2)) {
            ::Lua::Table kTable(L, 2);
            const auto& kTurns = kTable["Turns"];
            if (kTurns.Exists()) iTurns = kTurns;
            const auto& kExcludeCombatTypes = kTable["ExcludeCombatTypes"];
            GetCombatTypes(kExcludeCombatTypes, kExcludeCombatTypesArray);
            const auto& kIncludeCombatTypes = kTable["IncludeCombatTypes"];
            GetCombatTypes(kIncludeCombatTypes, kIncludeCombatTypesArray);
        } else {
            iTurns = lua_tointeger(L, 2);
        }
    }
    Unit::PlotListWithTurns hexList;
    Unit::Manager::GetReachableTargets(pkUnit->GetComponentID(), iTurns, hexList, &kExcludeCombatTypesArray, kIncludeCombatTypesArray.empty() ? nullptr : &kIncludeCombatTypesArray);
    if (hexList.size() > 0) {
        lua_createtable(L, hexList.size(), 0);
        for (int i = 0; i < static_cast<int>(hexList.size()); ++i) {
            lua_pushinteger(L, hexList[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b3320
int32 IUnitManager::lGetResultProbability(lua_State* L) {
    const auto eOperation = static_cast<GameCore::UnitOperationTypes>(lua_tointeger(L, 1));
    auto* pkUnit = IUnit::GetInstance(L, 2, true);
    const auto* pkPlot = GameCore::Lua::IMapPlot::GetInstance(L, 3, true);
    if (pkUnit) {
        const int iNumResults = static_cast<int>(GameCore::Rules::EspionageResultTypes::NUM_ESPIONAGE_RESULTS);
        lua_createtable(L, 0, iNumResults);
        for (int iI = 0; iI < iNumResults; ++iI) {
            const FixedPoint xProb = Unit::Manager::GetResultProbability(static_cast<GameCore::Rules::EspionageResultTypes>(iI), eOperation, pkUnit, pkPlot->GetLocation());
            switch (iI) {
            case 0:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_KILLED");
                break;
            case 1:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_CAPTURED");
                break;
            case 2:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_FAIL_MUST_ESCAPE");
                break;
            case 3:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_FAIL_UNDETECTED");
                break;
            case 4:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_SUCCESS_MUST_ESCAPE");
                break;
            case 5:
                lua_pushnumber(L, xProb.AsFloat());
                lua_setfield(L, -2, "ESPIONAGE_SUCCESS_UNDETECTED");
                break;
            default:
                break;
            }
        }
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

// Linux XP2 RVA 0x27b3550
int32 IUnitManager::lGetOperationConfirmationText(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 2, true);
    if (instance) {
        auto text = GameCore::Cache::Unit::Manager::GetOperationConfirmationText(
            static_cast<GameCore::UnitOperationTypes>(value), instance);
        lua_pushstring(L, text.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b35e0
int32 IUnitManager::lGetOperationDetailText(lua_State* L) {
    const auto eOperation = static_cast<GameCore::UnitOperationTypes>(lua_tointeger(L, 1));
    auto* pkUnit = IUnit::GetInstance(L, 2, true);
    if (pkUnit) {
        const Map::Plot::Instance* pkPlot = nullptr;
        const int t = lua_gettop(L);
        if (t >= 3) {
            if (lua_type(L, 3) > 0) {
                pkPlot = reinterpret_cast<const Map::Plot::Instance*>(GameCore::Lua::IMapPlot::GetInstance(L, 3, true));
            }
        }
        Localization::String szString = Unit::Manager::GetOperationDetailText(eOperation, pkUnit, pkPlot);
        lua_pushstring(L, szString.toUTF8());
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

// Linux XP2 RVA 0x27b3770
int32 IUnitManager::lIsUnit(lua_State * L) {
    bool bResult = false;
    if (lua_gettop(L) >= 1) {
        bResult = GameCore::Lua::CheckScopedInstanceType(L, 1, IUnit::GetTypeName());
    }
    lua_pushboolean(L, bResult);
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetUnitTypeBaseLifespan(lua_State* L) {
    const auto type = static_cast<UnitTypes>(lua_tointeger(L, 1));
    lua_pushinteger(L, Rules::Units::Shared::Instance::GetUnitBaseLifespan(type));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
