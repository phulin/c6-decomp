#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameEras : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameEras, GameCore::Game::Eras">> {
public:
    // XP2 declaration 0x2cbd080
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd0f0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd100
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cbd170
    // DWARF: static int32 lChangePlayerEraScore(lua_State * L);
    static int32_t lChangePlayerEraScore(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbd1c0
    IGameEras();
protected:
    // XP2 declaration 0x2cbd1e0
    // DWARF: static int32 lGetCurrentEra(lua_State * L);
    static int32_t lGetCurrentEra(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbd340
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
