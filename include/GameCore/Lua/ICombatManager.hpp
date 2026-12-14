#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class ICombatManager : public GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager> {
public:
    // XP2 declaration 0x2ca64f0
    static GameCore::Combat::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca6500
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca65c0
    static int32_t lSimulateAttackInto(lua_State * L);
    // XP2 declaration 0x2ca65e0
    static int32_t lSimulatePriorityAttackInto(lua_State * L);
    // XP2 declaration 0x2ca6600
    static int32_t lSimulateAttackVersus(lua_State * L);
    // XP2 declaration 0x2ca6ae0
    static int32_t lGenerateCombatResults(lua_State * L);
    // XP2 declaration 0x2ca6e00
    static int32_t lGetBestDefender(lua_State * L);
    // XP2 declaration 0x2ca6f30
    static int32_t lGetBestInterceptor(lua_State * L);
    // XP2 declaration 0x2ca6ff0
    static int32_t lIsAttackChangeWarState(lua_State * L);
    // XP2 declaration 0x2ca7a20
    static int32_t lCanAttackTarget(lua_State * L);
private:
    // XP2 declaration 0x2ca7b30
    static int SimulateAttackInto_Internal(lua_State * L, int iAttacker, int iCombatType, int iPlotLocation, bool bPriorityAttack);
public:
    // Linux XP2 RVA 0x2ce9850
    static const char* GetInstanceName() { return "CombatManager"; }
};

} // namespace GameCore::Lua
