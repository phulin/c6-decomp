#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Autoplay { class Manager; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IAutoplayManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager> {
public:
    // XP2 declaration 0x2ce99d0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ca0500
    static GameCore::Game::Autoplay::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca0510
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca05f0
    static int32 lSetTurns(lua_State * L);
    // XP2 declaration 0x2ca0610
    static int32 lGetTurns(lua_State * L);
    // XP2 declaration 0x2ca0630
    static int32 lSetReturnAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca0660
    static int32 lGetReturnAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca0680
    static int32 lSetObserveAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca06d0
    static int32 lGetObserveAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca06f0
    static int32 lSetDisableAssertsForAutoplay(lua_State * L);
    // XP2 declaration 0x2ca0710
    static int32 lGetDisableAssertsForAutoplay(lua_State * L);
    // XP2 declaration 0x2ca0730
    static int32 lSetActive(lua_State * L);
    // XP2 declaration 0x2ca0750
    static int32 lIsActive(lua_State * L);
};

} // namespace GameCore::Lua
