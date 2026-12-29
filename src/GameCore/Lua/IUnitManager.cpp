#include "auto/GameCore/Pathfinder/ResultNode.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementObstacles.hpp"
#include "GameCore/Unit/MovementNode.hpp"
#include "auto/GameCore/AI/Governors.inl"
#include "auto/GameCore/Boost/Manager.inl"
#include "auto/GameCore/ScopedRandom.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "auto/GameCore/Unit/Instance.inl"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitAutomateTypes.hpp"
#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "au/GameCore/Lua/IUnitManager.cpp.h"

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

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
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementObstacles.hpp"
#include "GameCore/Unit/Manager.hpp"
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
