#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager> {
public:
    // XP2 declaration 0x2ce97d0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ce49b0
    static GameCore::Unit::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ce49c0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ce4b50
    static int32 lRestoreMovement(lua_State * L);
    // XP2 declaration 0x2ce4b80
    static int32 lRestoreMovementToFormation(lua_State * L);
    // XP2 declaration 0x2ce4bd0
    static int32 lRestoreUnitAttacks(lua_State * L);
    // XP2 declaration 0x2ce4c00
    static int32 lChangeMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce4c50
    static int32 lFinishMoves(lua_State * L);
    // XP2 declaration 0x2ce4c80
    static int32 lMoveUnit(lua_State * L);
    // XP2 declaration 0x2ce4cf0
    static int32 lPlaceUnit(lua_State * L);
    // XP2 declaration 0x2ce4d60
    static int32 lWakeUnit(lua_State * L);
    // XP2 declaration 0x2ce4d90
    static int32 lGetTypeName(lua_State * L);
    // XP2 declaration 0x2ce4dd0
    static int32 lGetMoveToPath(lua_State * L);
    // XP2 declaration 0x2ce5000
    static int32 lGetOperationTypeName(lua_State * L);
    // XP2 declaration 0x2ce5070
    static int32 lGetOwnerName(lua_State * L);
    // XP2 declaration 0x2ce50b0
    static int32 lKill(lua_State * L);
    // XP2 declaration 0x2ce5110
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x2ce55e0
    static int32 lGetFormationUnits(lua_State * L);
    // XP2 declaration 0x2ce57c0
    static int32 lGetFormationUnitIDs(lua_State * L);
    // XP2 declaration 0x2ce51c0
    static int32 lInitUnit(lua_State * L);
    // XP2 declaration 0x2ce52e0
    static int32 lInitUnitValidAdjacentHex(lua_State * L);
    // XP2 declaration 0x2ce5440
    static int32 lCanFormMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce54e0
    static int32 lReportActivation(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IUnitManager::GetInstanceName() { return "UnitManager"; }
}
