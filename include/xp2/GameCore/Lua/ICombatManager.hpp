#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class ICombatManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::ICombatManager, GameCore::Combat::Manager">> {
public:
    // XP2 declaration 0x2ca64f0
    // DWARF: static GameCore::Combat::Manager * GetInstance(lua_State *, int);
    static GameCore::Combat::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ca6500
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca65c0
    // DWARF: static int32 lSimulateAttackInto(lua_State * L);
    static int32_t lSimulateAttackInto(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca65e0
    // DWARF: static int32 lSimulatePriorityAttackInto(lua_State * L);
    static int32_t lSimulatePriorityAttackInto(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6600
    // DWARF: static int32 lSimulateAttackVersus(lua_State * L);
    static int32_t lSimulateAttackVersus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6ae0
    // DWARF: static int32 lGenerateCombatResults(lua_State * L);
    static int32_t lGenerateCombatResults(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6e00
    // DWARF: static int32 lGetBestDefender(lua_State * L);
    static int32_t lGetBestDefender(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6f30
    // DWARF: static int32 lGetBestInterceptor(lua_State * L);
    static int32_t lGetBestInterceptor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6ff0
    // DWARF: static int32 lIsAttackChangeWarState(lua_State * L);
    static int32_t lIsAttackChangeWarState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca7a20
    // DWARF: static int32 lCanAttackTarget(lua_State * L);
    static int32_t lCanAttackTarget(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x2ca7b30
    // DWARF: static int SimulateAttackInto_Internal(lua_State * L, int iAttacker, int iCombatType, int iPlotLocation, bool bPriorityAttack);
    static int SimulateAttackInto_Internal(xp2::Type<"lua_State"> * L, int iAttacker, int iCombatType, int iPlotLocation, bool bPriorityAttack);
public:
    // XP2 declaration 0x2ce9850
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
