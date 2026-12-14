#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IAutoplayManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager">> {
public:
    // XP2 declaration 0x2ca0500
    // DWARF: static GameCore::Game::Autoplay::Manager * GetInstance(lua_State *, int);
    static GameCore::Game::Autoplay::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ca0510
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca05f0
    // DWARF: static int32 lSetTurns(lua_State * L);
    static int32_t lSetTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0610
    // DWARF: static int32 lGetTurns(lua_State * L);
    static int32_t lGetTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0630
    // DWARF: static int32 lSetReturnAsPlayer(lua_State * L);
    static int32_t lSetReturnAsPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0660
    // DWARF: static int32 lGetReturnAsPlayer(lua_State * L);
    static int32_t lGetReturnAsPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0680
    // DWARF: static int32 lSetObserveAsPlayer(lua_State * L);
    static int32_t lSetObserveAsPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca06d0
    // DWARF: static int32 lGetObserveAsPlayer(lua_State * L);
    static int32_t lGetObserveAsPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca06f0
    // DWARF: static int32 lSetDisableAssertsForAutoplay(lua_State * L);
    static int32_t lSetDisableAssertsForAutoplay(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0710
    // DWARF: static int32 lGetDisableAssertsForAutoplay(lua_State * L);
    static int32_t lGetDisableAssertsForAutoplay(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0730
    // DWARF: static int32 lSetActive(lua_State * L);
    static int32_t lSetActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0750
    // DWARF: static int32 lIsActive(lua_State * L);
    static int32_t lIsActive(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce99d0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
