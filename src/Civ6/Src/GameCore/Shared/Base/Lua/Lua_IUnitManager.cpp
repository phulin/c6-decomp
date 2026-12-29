#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/Shared/ScopedRandom.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce49c0
void IUnitManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRestoreMovement, "RestoreMovement");
    RegisterMethod(L, lRestoreMovementToFormation, "RestoreMovementToFormation");
    RegisterMethod(L, lRestoreUnitAttacks, "RestoreUnitAttacks");
    RegisterMethod(L, lChangeMovesRemaining, "ChangeMovesRemaining");
    RegisterMethod(L, lFinishMoves, "FinishMoves");
    RegisterMethod(L, lMoveUnit, "MoveUnit");
    RegisterMethod(L, lPlaceUnit, "PlaceUnit");
    RegisterMethod(L, lWakeUnit, "WakeUnit");
    RegisterMethod(L, lGetTypeName, "GetTypeName");
    RegisterMethod(L, lGetMoveToPath, "GetMoveToPath");
    RegisterMethod(L, lGetOperationTypeName, "GetOperationTypeName");
    RegisterMethod(L, lGetOwnerName, "GetOwnerName");
    RegisterMethod(L, lKill, "Kill");
    RegisterMethod(L, lGetUnit, "GetUnit");
    RegisterMethod(L, lInitUnit, "InitUnit");
    RegisterMethod(L, lInitUnitValidAdjacentHex, "InitUnitValidAdjacentHex");
    RegisterMethod(L, lCanFormMilitaryFormation, "CanFormMilitaryFormation");
    RegisterMethod(L, lReportActivation, "ReportActivation");
}

// Linux XP2 RVA 0x2ce4c00
int32 IUnitManager::lChangeMovesRemaining(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (unit) {
        const int delta = lua_tointeger(L, 2);
        Unit::Manager::Edit().ChangeMovesRemaining(unit, delta);
    }
    return 0;
}

// Linux XP2 RVA 0x2ce4c50
int32 IUnitManager::lFinishMoves(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (unit) Unit::Manager::Edit().FinishMoves(unit);
    return 0;
}

// Linux XP2 RVA 0x2ce4c80
int32 IUnitManager::lMoveUnit(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    PlotCoord location;
    Utility::GetPlotLocation(L, &location, 2, 0, nullptr);
    if (unit) Unit::Manager::Edit().MoveUnit(unit, location);
    return 0;
}

// Linux XP2 RVA 0x2ce4cf0
int32 IUnitManager::lPlaceUnit(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    PlotCoord location;
    Utility::GetPlotLocation(L, &location, 2, 0, nullptr);
    if (unit) Unit::Manager::Edit().PlaceUnit(unit, location);
    return 0;
}

// Linux XP2 RVA 0x2ce50b0
int32 IUnitManager::lKill(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (unit) {
        const bool delay = lua_toboolean(L, 2) != 0;
        Unit::Manager::Edit().Kill(unit, delay, static_cast<PlayerTypes>(-1));
    }
    return 0;
}

// Linux XP2 RVA 0x2ce4b50
int32 IUnitManager::lRestoreMovement(lua_State* L) {
    if (auto* unit = IUnit::GetInstance(L, 1, true))
        Unit::Manager::Edit().RestoreMovement(unit);
    return 0;
}

// Linux XP2 RVA 0x2ce4b80
int32 IUnitManager::lRestoreMovementToFormation(lua_State* L) {
    if (auto* unit = IUnit::GetInstance(L, 1, true))
        Unit::Manager::Edit().RestoreMovement(unit->EditFormation());
    return 0;
}

// Linux XP2 RVA 0x2ce51c0
int32 IUnitManager::lInitUnit(lua_State* L) {
    const PlayerTypes ePlayer = IPlayer::GetPlayerInstance(L, 1)->GetID();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    const UnitTypes eUnitType = static_cast<UnitTypes>(Utility::GetNumberOrHash(L, 2));
    if (eUnitType != UnitTypes::NO_UNIT) {
        PlotCoord kLocation;
        if (lua_gettop(L) >= 4)
            kLocation = PlotCoord(lua_tointeger(L, 3), lua_tointeger(L, 4));

        Unit::Instance* pkUnit = Unit::Manager::Edit().InitUnit(
            &kPlayer, eUnitType, kLocation);
        if (pkUnit) {
            Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkUnit, nullptr);
            IUnit::Push(L, pkUnit);
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ce52e0
int32 IUnitManager::lInitUnitValidAdjacentHex(lua_State* L) {
    const PlayerTypes ePlayer = IPlayer::GetPlayerInstance(L, 1)->GetID();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    const UnitTypes eUnitType = static_cast<UnitTypes>(Utility::GetNumberOrHash(L, 2));
    if (eUnitType != UnitTypes::NO_UNIT) {
        PlotCoord kLocation(lua_tointeger(L, 3), lua_tointeger(L, 4));
        const int iDistance = lua_tointeger(L, 5);
        Unit::Instance* pkUnit = Unit::Manager::Edit().InitUnit(
            &kPlayer, eUnitType, kLocation);

        PlotCoord kNewCoord;
        const auto eResult = Unit::Placement::IsValidLocation(
            pkUnit, kLocation, 0x20, &kNewCoord, iDistance, {});
        if (eResult == 2) {
            Unit::Placement::Set(pkUnit, kNewCoord, 0, 0);
            Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkUnit, nullptr);
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ce5070
int32 IUnitManager::lGetOwnerName(lua_State * L) {
    auto* instance = GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(L, 1, true);
    if (instance) {
        lua_pushstring(L, GameCore::Unit::CManager::GetOwnerName(instance));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce4d90
int32 IUnitManager::lGetTypeName(lua_State * L) {
    auto* instance = GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(L, 1, true);
    if (instance) {
        lua_pushstring(L, GameCore::Unit::CManager::GetTypeName(instance));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce4bd0
int32 IUnitManager::lRestoreUnitAttacks(lua_State * L) {
    auto* instance = GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(L, 1, true);
    if (instance) {
        GameCore::Unit::Manager::Edit().RestoreMovement(instance);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce5440
int32 IUnitManager::lCanFormMilitaryFormation(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_isnil(L, 4);
    auto& value5 = GameCore::Rules::Units::Get();
    lua_pushboolean(L, value5.CanFormMilitaryFormation(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::DomainTypes>(value2), static_cast<GameCore::MilitaryFormationTypes>(value3), (value4 != 0 ? nullptr : GameCore::Lua::IUnit::GetInstance(L, 4, true))));
    return 1;
}

// Linux XP2 RVA 0x2ce5000
int32 IUnitManager::lGetOperationTypeName(lua_State * L) {
    HksInteger result;
    auto* instance = GameCore::Lua::IUnit::GetInstance(L, 1, false);
    if (instance) {
        auto& operationQueue = instance->GetOperationQueue();
        result = static_cast<HksInteger>((operationQueue.GetSize() != 0 ? operationQueue.Front()->eOperation : static_cast<GameCore::UnitOperationTypes>(-1)));
    } else {
        result = lua_tointeger(L, 1);
    }
    lua_pushstring(L, GameCore::Types::GetName(static_cast<GameCore::UnitOperationTypes>(result)));
    return 1;
}

// Linux XP2 RVA 0x2ce54e0
int32 IUnitManager::lReportActivation(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        auto* instance = GameCore::Lua::IUnit::GetInstance(L, 1, true);
        if (instance) {
            GameCore::Reporting::Event::Type typeValue(0x981a9186, (value >= 2 ? GameCore::Lua::Utility::GetNumberOrHash(L, 2) : 0));
            GameCore::Reporting::Value value2(0xf0548bb7, instance->GetComponentID());
            auto& localPlayerVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility();
            GameCore::Reporting::Event::Send(typeValue, value2, GameCore::Reporting::Value(0x6e3a8f43, localPlayerVisibility.IsVisible(instance->GetLocation())));
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce4d60
int32 IUnitManager::lWakeUnit(lua_State * L) {
    auto* instance = GameCore::Lua::IUnit::GetInstance(L, 1, true);
    auto& value = GameCore::Unit::Operations::Manager::Edit();
    value.SetAutomateType(instance, static_cast<GameCore::UnitAutomateTypes>(1797587246));
    return 0;
}

// Linux XP2 RVA 0x2ce5110
int32 IUnitManager::lGetUnit(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        GameCore::Player::ComponentID componentID;
        const auto value2 = ::Lua::Details::Get(L, &componentID, 1);
        if (value == 2 && !value2) {
            componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)));
            componentID.SetID(lua_tointeger(L, 2));
        }
        if (componentID.IsValid()) {
            auto* unit = GameCore::Unit::CManager::EditUnit(componentID);
            if (unit) {
                GameCore::Lua::IUnit::Push(L, unit);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Host/Windows/MovementPath.inl"
namespace GameCore::Lua {

int32 IUnitManager::lGetMoveToPath(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    if (!unit) return 0;
    const auto end = static_cast<uint>(lua_tointeger(L, 2));
    Unit::MovementNodeArray nodes;
    Unit::MovementObstacles obstacles;
    Unit::Manager::GetMoveToPath(unit->GetComponentID(), end, nodes, obstacles);
    return GameCore::Lua::PushMovementPath(L, *Context::Globals::GetMap(), nodes, obstacles);
}

} // namespace GameCore::Lua
#endif
