#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IAutoplayManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager> {
public:
    // XP2 declaration 0x2ca0500
    static GameCore::Game::Autoplay::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca0510
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca05f0
    static int32_t lSetTurns(lua_State * L);
    // XP2 declaration 0x2ca0610
    static int32_t lGetTurns(lua_State * L);
    // XP2 declaration 0x2ca0630
    static int32_t lSetReturnAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca0660
    static int32_t lGetReturnAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca0680
    static int32_t lSetObserveAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca06d0
    static int32_t lGetObserveAsPlayer(lua_State * L);
    // XP2 declaration 0x2ca06f0
    static int32_t lSetDisableAssertsForAutoplay(lua_State * L);
    // XP2 declaration 0x2ca0710
    static int32_t lGetDisableAssertsForAutoplay(lua_State * L);
    // XP2 declaration 0x2ca0730
    static int32_t lSetActive(lua_State * L);
    // XP2 declaration 0x2ca0750
    static int32_t lIsActive(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce99d0
    static const char* GetInstanceName() { return "AutoplayManager"; }
};

} // namespace GameCore::Lua
