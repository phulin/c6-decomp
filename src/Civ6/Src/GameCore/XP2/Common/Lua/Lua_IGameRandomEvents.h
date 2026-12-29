#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class RandomEvents; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameRandomEvents : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents> {
public:
    // XP2 declaration 0x2ce9b50
    static const char * GetInstanceName();
    // XP2 declaration 0x2cbe0c0
    static GameCore::Game::RandomEvents * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cbe0d0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cbe3d0
    static int32 lGetCurrentTurnEventAtPlot(lua_State * L);
    // XP2 declaration 0x2cbe160
    static int32 lGetCurrentTurnEvent(lua_State * L);
    // XP2 declaration 0x2cbe1a0
    static int32 lGetEventsForTurn(lua_State * L);
    // XP2 declaration 0x2cbe430
    static int32 lApplyEvent(lua_State * L);
    // XP2 declaration 0x2cbe290
    static int32 lGetCurrentAffectedCities(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameRandomEvents::GetInstanceName() { return "GameRandomEvents"; }
}
