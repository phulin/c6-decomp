#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager">> {
public:
    // XP2 declaration 0x2cb15d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1640
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1650
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cb17f0
    // DWARF: static int32 lAddFallout(lua_State * L);
    static int32_t lAddFallout(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1860
    // DWARF: static int32 lRemoveFallout(lua_State * L);
    static int32_t lRemoveFallout(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb18b0
    // DWARF: static int32 lGetFalloutTurnsRemaining(lua_State * L);
    static int32_t lGetFalloutTurnsRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1920
    // DWARF: static int32 lSetFalloutTurnsRemaining(lua_State * L);
    static int32_t lSetFalloutTurnsRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1990
    // DWARF: static int32 lGetFalloutPreventsWork(lua_State * L);
    static int32_t lGetFalloutPreventsWork(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb19f0
    // DWARF: static int32 lSetFalloutPreventsWork(lua_State * L);
    static int32_t lSetFalloutPreventsWork(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1a60
    // DWARF: static int32 lHasFallout(lua_State * L);
    static int32_t lHasFallout(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1ac0
    // DWARF: static int32 lGetFalloutDamageOverride(lua_State * L);
    static int32_t lGetFalloutDamageOverride(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1af0
    // DWARF: static int32 lSetFalloutDamageOverride(lua_State * L);
    static int32_t lSetFalloutDamageOverride(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb1b30
    IGameFalloutManager();
    // XP2 declaration 0x2cb1cc0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
