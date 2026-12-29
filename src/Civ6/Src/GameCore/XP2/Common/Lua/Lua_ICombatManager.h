#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICombatManager : public GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager> {
public:
    // XP2 declaration 0x2ce9850
    static const char * GetInstanceName();
    // XP2 declaration 0x2ca64f0
    static GameCore::Combat::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca6500
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca65c0
    static int32 lSimulateAttackInto(lua_State * L);
    // XP2 declaration 0x2ca65e0
    static int32 lSimulatePriorityAttackInto(lua_State * L);
    // XP2 declaration 0x2ca6600
    static int32 lSimulateAttackVersus(lua_State * L);
    // XP2 declaration 0x2ca6ae0
    static int32 lGenerateCombatResults(lua_State * L);
    // XP2 declaration 0x2ca6e00
    static int32 lGetBestDefender(lua_State * L);
    // XP2 declaration 0x2ca6f30
    static int32 lGetBestInterceptor(lua_State * L);
    // XP2 declaration 0x2ca6ff0
    static int32 lIsAttackChangeWarState(lua_State * L);
    // XP2 declaration 0x2ca7a20
    static int32 lCanAttackTarget(lua_State * L);
private:
    // XP2 declaration 0x2ca7b30
    static int SimulateAttackInto_Internal(lua_State * L, int iAttacker, int iCombatType, int iPlotLocation, bool bPriorityAttack);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * ICombatManager::GetInstanceName() { return "CombatManager"; }
}
