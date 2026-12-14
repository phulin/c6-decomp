#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference">> {
public:
    // XP2 declaration 0x2cde770
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cde780
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cde820
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cde9c0
    // DWARF: static int32 lIsRevealed(lua_State * L);
    static int32_t lIsRevealed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdea50
    // DWARF: static int32 lIsVisible(lua_State * L);
    static int32_t lIsVisible(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdeae0
    // DWARF: static int32 lGetState(lua_State * L);
    static int32_t lGetState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdeb80
    // DWARF: static int32 lChangeVisibilityCount(lua_State * L);
    static int32_t lChangeVisibilityCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdec40
    // DWARF: static int32 lGetVisibilityCount(lua_State * L);
    static int32_t lGetVisibilityCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdecd0
    // DWARF: static int32 lRevealAllPlots(lua_State * L);
    static int32_t lRevealAllPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cded30
    // DWARF: static int32 lAddOutgoingVisibility(lua_State * L);
    static int32_t lAddOutgoingVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdedc0
    // DWARF: static int32 lRemoveOutgoingVisibility(lua_State * L);
    static int32_t lRemoveOutgoingVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdee50
    // DWARF: static int32 lGetNumRevealedHexes(lua_State * L);
    static int32_t lGetNumRevealedHexes(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdeed0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdf260
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
