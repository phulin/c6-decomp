#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager">> {
public:
    // XP2 declaration 0x27866c0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2786730
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2786740
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2786800
    // DWARF: static int32 lGetFalloutTurnsRemaining(lua_State * L);
    static int32_t lGetFalloutTurnsRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2786870
    // DWARF: static int32 lHasFallout(lua_State * L);
    static int32_t lHasFallout(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27868d0
    // DWARF: static int32 lGetFalloutPreventsWork(lua_State * L);
    static int32_t lGetFalloutPreventsWork(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2786930
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2786950
    // DWARF: static int32 lGetFalloutDamageOverride(lua_State * L);
    static int32_t lGetFalloutDamageOverride(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2786ac0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
