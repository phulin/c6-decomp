#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IUnitManager, GameCore::Unit::Manager">> {
public:
    // XP2 declaration 0x2ce49b0
    // DWARF: static GameCore::Unit::Manager * GetInstance(lua_State *, int);
    static GameCore::Unit::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ce49c0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce4b50
    // DWARF: static int32 lRestoreMovement(lua_State * L);
    static int32_t lRestoreMovement(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4b80
    // DWARF: static int32 lRestoreMovementToFormation(lua_State * L);
    static int32_t lRestoreMovementToFormation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4bd0
    // DWARF: static int32 lRestoreUnitAttacks(lua_State * L);
    static int32_t lRestoreUnitAttacks(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4c00
    // DWARF: static int32 lChangeMovesRemaining(lua_State * L);
    static int32_t lChangeMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4c50
    // DWARF: static int32 lFinishMoves(lua_State * L);
    static int32_t lFinishMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4c80
    // DWARF: static int32 lMoveUnit(lua_State * L);
    static int32_t lMoveUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4cf0
    // DWARF: static int32 lPlaceUnit(lua_State * L);
    static int32_t lPlaceUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4d60
    // DWARF: static int32 lWakeUnit(lua_State * L);
    static int32_t lWakeUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4d90
    // DWARF: static int32 lGetTypeName(lua_State * L);
    static int32_t lGetTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4dd0
    // DWARF: static int32 lGetMoveToPath(lua_State * L);
    static int32_t lGetMoveToPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5000
    // DWARF: static int32 lGetOperationTypeName(lua_State * L);
    static int32_t lGetOperationTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5070
    // DWARF: static int32 lGetOwnerName(lua_State * L);
    static int32_t lGetOwnerName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce50b0
    // DWARF: static int32 lKill(lua_State * L);
    static int32_t lKill(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5110
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce51c0
    // DWARF: static int32 lInitUnit(lua_State * L);
    static int32_t lInitUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce52e0
    // DWARF: static int32 lInitUnitValidAdjacentHex(lua_State * L);
    static int32_t lInitUnitValidAdjacentHex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5440
    // DWARF: static int32 lCanFormMilitaryFormation(lua_State * L);
    static int32_t lCanFormMilitaryFormation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce54e0
    // DWARF: static int32 lReportActivation(lua_State * L);
    static int32_t lReportActivation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce55e0
    // DWARF: static int32 lGetFormationUnits(lua_State * L);
    static int32_t lGetFormationUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce57c0
    // DWARF: static int32 lGetFormationUnitIDs(lua_State * L);
    static int32_t lGetFormationUnitIDs(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce97d0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
