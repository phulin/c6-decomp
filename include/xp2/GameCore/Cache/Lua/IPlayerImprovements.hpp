#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerImprovements : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements">> {
public:
    // XP2 declaration 0x279e9e0
    static const char * GetTypeName();
    // XP2 declaration 0x27a4e70
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4ee0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4ef0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a4f30
    // DWARF: static int32 lGetImprovementPlots(lua_State * L);
    static int32_t lGetImprovementPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a5010
    IPlayerImprovements();
};

} // namespace xp2::GameCore::Cache::Lua
