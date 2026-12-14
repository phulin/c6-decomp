#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs">> {
public:
    // XP2 declaration 0x2cd6290
    static const char * GetTypeName();
    // XP2 declaration 0x2cdf370
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdf400
    // DWARF: static int32 lGetWeaponCount(lua_State * L);
    static int32_t lGetWeaponCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdf450
    // DWARF: static int32 lCanDeployWMD(lua_State * L);
    static int32_t lCanDeployWMD(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdf4b0
    // DWARF: static int32 lChangeWeaponCount(lua_State * L);
    static int32_t lChangeWeaponCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdf500
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
