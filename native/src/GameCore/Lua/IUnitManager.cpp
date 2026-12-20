#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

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

// Linux XP2 RVA 0x2ce97d0
const char * IUnitManager::GetInstanceName() { return "UnitManager"; }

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

} // namespace GameCore::Lua
