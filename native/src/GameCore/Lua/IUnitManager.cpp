#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "lua_State.hpp"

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

} // namespace GameCore::Lua
