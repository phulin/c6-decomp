#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.inl"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.inl"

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
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnitManager.cpp"),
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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b2df0
int32 IUnitManager::lGetReachableZonesOfControl(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        const bool value = GameCore::luaL_optbool(L, 2, false);
        GameCore::Cache::Unit::PlotList plots;
        GameCore::Cache::Unit::Manager::GetReachableZonesOfControl(instance->GetComponentID(), plots, value);
        if (plots.size() > 0) {
            lua_createtable(L, plots.size(), 0);
            for (uint i = 0; i < plots.size(); ++i) {
                lua_pushinteger(L, plots[i].plotIndex);
                lua_rawseti(L, -2, i + 1);
            }
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x27b21c0
int32 IUnitManager::lGetUnit(lua_State * L) {
    const int count = lua_gettop(L);
    if (count > 0) {
        GameCore::Player::ComponentID id;
        const bool isID = ::Lua::Details::Get(L, &id, 1);
        if (count == 2 && !isID) {
            id.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
            id.SetID(lua_tointeger(L, 2));
        }
        if (id.IsValid()) {
            auto* unit = GameCore::Cache::Unit::Manager::GetUnit(id);
            if (unit) {
                GameCore::Cache::Lua::IUnit::Push(L, const_cast<GameCore::Cache::Unit::Instance*>(unit));
                return 1;
            }
        }
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetUnitTypeBaseLifespan(lua_State* L) {
    const auto type = static_cast<UnitTypes>(lua_tointeger(L, 1));
    lua_pushinteger(L, Rules::Units::Shared::Instance::GetUnitBaseLifespan(type));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Host/Windows/Actions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"

namespace GameCore::Cache::Lua {

int32 IUnitManager::lCanStartCommand(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L);
    return Action::CanStart(L, 3, false, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return Unit::Manager::CanStartCommand(unit->GetComponentID(), type, params, exclusion, results);
    });
}

int32 IUnitManager::lCanStartOperation(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::Unit::Operations::Types::TypeHash>(L);
    const auto* plot = lua_type(L, 3) > 0
        ? reinterpret_cast<const Map::Plot::Instance*>(GameCore::Lua::IMapPlot::GetInstance(L, 3, true))
        : nullptr;
    return Action::CanStart(L, 4, false, true, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return Unit::Manager::CanStartOperation(unit->GetComponentID(), type, plot, params, exclusion, results);
    });
}

int32 IUnitManager::lGetCommandTargets(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L);
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return Unit::Manager::CanStartCommand(unit->GetComponentID(), type, params, exclusion, results);
    });
}

int32 IUnitManager::lGetOperationTargets(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto type = Action::ReadType<GameCore::Unit::Operations::Types::TypeHash>(L);
    const auto* plot = Context::GetMap().GetPlot(unit->GetLocation());
    return Action::Targets(L, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return Unit::Manager::CanStartOperation(unit->GetComponentID(), type, plot, params, exclusion, results);
    });
}

int32 IUnitManager::lRequestCommand(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        Unit::Manager::RequestCommand(unit->GetComponentID(), type, params);
    });
}

int32 IUnitManager::lRequestOperation(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto type = Action::ReadType<GameCore::Unit::Operations::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        Unit::Manager::RequestOperation(unit->GetComponentID(), type, params);
    });
}

int32 IUnitManager::lGetCommandResults(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return Action::Invalid(L);
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L);
    return Action::CanStart(L, 3, false, false, [&](const ::Data::TypedVariantMap& params, bool exclusion,
                                               ::Data::TypedVariantMap* results) {
        return Unit::Manager::GetCommandResults(unit->GetComponentID(), type, params, exclusion, results);
    });
}

int32 IUnitManager::lRequestCommandImmediate(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L);
    return Action::Request(L, [&](const ::Data::TypedVariantMap& params) {
        Unit::Manager::RequestCommandImmediate(unit->GetComponentID(), type, params);
    });
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetCommandHelpText(lua_State* L) {
    const auto type = Action::ReadType<GameCore::Unit::Commands::Types::TypeHash>(L, 1);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    auto* unit = IUnit::GetInstance(L, 3, false);
    lua_pushstring(L, Unit::Manager::GetCommandHelpText(type, player, unit).toUTF8());
    return 1;
}

int32 IUnitManager::lGetOperationDetailText(lua_State* L) {
    const auto type = static_cast<UnitOperationTypes>(lua_tointeger(L, 1));
    auto* unit = IUnit::GetInstance(L, 2, true);
    if (!unit) return 0;
    const auto* plot = lua_gettop(L) >= 3 && lua_type(L, 3) > 0
        ? reinterpret_cast<const Map::Plot::Instance*>(GameCore::Lua::IMapPlot::GetInstance(L, 3, true))
        : nullptr;
    lua_pushstring(L, Unit::Manager::GetOperationDetailText(type, unit, plot).toUTF8());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetAbilitySummaries(lua_State* L) {
    const auto type = static_cast<UnitAbilityTypes>(lua_tointeger(L, 1));
    ::Types::Vector<::String::Basic, ::Types::LinearAlloc::Default<1, 0>> lines;
    Unit::Manager::GetUnitAbilitySummaries(type, lines);
    lua_createtable(L, lines.size(), 0);
    int index = 1;
    for (const auto& text : lines) {
        lua_pushstring(L, text.c_str());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

int32 IUnitManager::lGetResultProbability(lua_State* L) {
    const auto operation = static_cast<UnitOperationTypes>(lua_tointeger(L, 1));
    auto* unit = IUnit::GetInstance(L, 2, true);
    auto* plot = GameCore::Lua::IMapPlot::GetInstance(L, 3, true);
    if (!unit) return 0;
    static const char* const names[] = {
        "ESPIONAGE_KILLED", "ESPIONAGE_CAPTURED", "ESPIONAGE_FAIL_MUST_ESCAPE",
        "ESPIONAGE_FAIL_UNDETECTED", "ESPIONAGE_SUCCESS_MUST_ESCAPE", "ESPIONAGE_SUCCESS_UNDETECTED"
    };
    lua_createtable(L, 0, 6);
    for (int i = 0; i < 6; ++i) {
        const auto result = static_cast<GameCore::Rules::EspionageResultTypes>(i);
        const auto chance = Unit::Manager::GetResultProbability(result, operation, unit, plot->GetLocation());
        lua_pushnumber(L, chance.AsFloat());
        lua_setfield(L, -2, names[i]);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Host/Windows/MovementPath.inl"
namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetMoveToPath(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto end = static_cast<uint>(lua_tointeger(L, 2));
    Unit::MovementNodeArray nodes;
    Unit::MovementObstacles obstacles;
    Unit::Manager::GetMoveToPath(unit->GetComponentID(), end, nodes, obstacles);
    return GameCore::Lua::PushMovementPath(L, Context::GetMap(), nodes, obstacles);
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetMoveToPathEx(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto end = static_cast<uint>(lua_tointeger(L, 2));
    Unit::MovementNodeArray nodes;
    Unit::MovementObstacles obstacles;
    Unit::Manager::GetMoveToPath(unit->GetComponentID(), end, nodes, obstacles);
    const auto& map = Context::GetMap();
    auto result = ::Lua::Table::Create(L, 0, 5);
    auto plots = ::Lua::Table::Create(L, nodes.size(), 0);
    auto turns = ::Lua::Table::Create(L, nodes.size(), 0);
    auto entrances = ::Lua::Table::Create(L, nodes.size(), 0);
    auto exits = ::Lua::Table::Create(L, nodes.size(), 0);
    int index = 1;
    for (auto it = nodes.end(); it != nodes.begin(); ++index) {
        --it;
        plots[index] = map.GetPlotIndex(it->m_iX, it->m_iY);
        turns[index] = it->GetTurns();
        entrances[index] = static_cast<int>(it->m_iPortalSource);
        exits[index] = static_cast<int>(it->m_iPortalDestination);
    }
    auto crossings = ::Lua::Table::Create(L, obstacles.rivers.size(), 0);
    index = 1;
    for (const auto& river : obstacles.rivers) crossings[index++] = river.plotIndex;
    result["plots"] = plots;
    result["turns"] = turns;
    result["obstacles"] = crossings;
    result["entrancePortals"] = entrances;
    result["exitPortals"] = exits;
    result.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

int32 IUnitManager::lGetReachableTargets(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    int turns = 1;
    Unit::CombatTypesArray exclude, include;
    if (lua_gettop(L) >= 2) {
        if (lua_istable(L, 2)) {
            lua_getfield(L, 2, "Turns");
            if (!lua_isnil(L, -1)) turns = lua_tointeger(L, -1);
            lua_pop(L, 1);
            auto read = [L](const char* key, Unit::CombatTypesArray& values) {
                lua_getfield(L, 2, key);
                if (lua_istable(L, -1)) {
                    lua_pushnil(L);
                    while (lua_next(L, -2)) {
                        values.push_back(CombatTypes(lua_tointeger(L, -1)));
                        lua_pop(L, 1);
                    }
                } else if (lua_isnumber(L, -1)) values.push_back(CombatTypes(lua_tointeger(L, -1)));
                lua_pop(L, 1);
            };
            read("ExcludeCombatTypes", exclude);
            read("IncludeCombatTypes", include);
        } else turns = lua_tointeger(L, 2);
    }
    Unit::PlotListWithTurns plots;
    Unit::Manager::GetReachableTargets(unit->GetComponentID(), turns, plots, &exclude, include.empty() ? nullptr : &include);
    if (!plots.size()) return 0;
    lua_createtable(L, plots.size(), 0);
    for (int i = 0; i < plots.size(); ++i) {
        lua_pushinteger(L, plots[i].plotIndex);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
