#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitAbility : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability">> {
public:
    // XP2 declaration 0x27af6b0
    static const char * GetTypeName();
    // XP2 declaration 0x27af740
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27af7b0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27af7c0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27af800
    // DWARF: static int32 lGetAbilities(lua_State * L);
    static int32_t lGetAbilities(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27af8e0
    IUnitAbility();
};

} // namespace xp2::GameCore::Cache::Lua
