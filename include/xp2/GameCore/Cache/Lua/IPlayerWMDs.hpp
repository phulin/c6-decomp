#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs">> {
public:
    // XP2 declaration 0x279e9d0
    static const char * GetTypeName();
    // XP2 declaration 0x27aab80
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aabf0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aac00
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27aac70
    // DWARF: static int32 lGetWeaponCount(lua_State * L);
    static int32_t lGetWeaponCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aacc0
    // DWARF: static int32 lCanDeployWMD(lua_State * L);
    static int32_t lCanDeployWMD(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aad20
    IPlayerWMDs();
};

} // namespace xp2::GameCore::Cache::Lua
