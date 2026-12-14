#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IUnitManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager> {
public:
    // XP2 declaration 0x2ce49b0
    static GameCore::Unit::Manager * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lRestoreMovement(lua_State * L);
    static int32_t lRestoreMovementToFormation(lua_State * L);
    // XP2 declaration 0x2ce4bd0
    static int32_t lRestoreUnitAttacks(lua_State * L);
    static int32_t lChangeMovesRemaining(lua_State * L);
    static int32_t lFinishMoves(lua_State * L);
    static int32_t lMoveUnit(lua_State * L);
    static int32_t lPlaceUnit(lua_State * L);
    // XP2 declaration 0x2ce4d60
    static int32_t lWakeUnit(lua_State * L);
    // XP2 declaration 0x2ce4d90
    static int32_t lGetTypeName(lua_State * L);
    // XP2 declaration 0x2ce4dd0
    static int32_t lGetMoveToPath(lua_State * L);
    // XP2 declaration 0x2ce5000
    static int32_t lGetOperationTypeName(lua_State * L);
    // XP2 declaration 0x2ce5070
    static int32_t lGetOwnerName(lua_State * L);
    static int32_t lKill(lua_State * L);
    // XP2 declaration 0x2ce5110
    static int32_t lGetUnit(lua_State * L);
    static int32_t lInitUnit(lua_State * L);
    static int32_t lInitUnitValidAdjacentHex(lua_State * L);
    // XP2 declaration 0x2ce5440
    static int32_t lCanFormMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce54e0
    static int32_t lReportActivation(lua_State * L);
    // XP2 declaration 0x2ce55e0
    static int32_t lGetFormationUnits(lua_State * L);
    // XP2 declaration 0x2ce57c0
    static int32_t lGetFormationUnitIDs(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce97d0
    static const char* GetInstanceName() { return "UnitManager"; }
};

} // namespace GameCore::Lua
