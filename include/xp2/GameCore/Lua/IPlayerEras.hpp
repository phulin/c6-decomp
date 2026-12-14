#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerEras : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerEras, GameCore::Player::Eras">> {
public:
    // XP2 declaration 0x2cd62d0
    static const char * GetTypeName();
    // XP2 declaration 0x2cd9b20
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd9bb0
    // DWARF: static int32 lSetEra(lua_State * L);
    static int32_t lSetEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9bf0
    // DWARF: static int32 lSetStartingEra(lua_State * L);
    static int32_t lSetStartingEra(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9c30
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd9c40
    // DWARF: static int32 lGetEra(lua_State * L);
    static int32_t lGetEra(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
