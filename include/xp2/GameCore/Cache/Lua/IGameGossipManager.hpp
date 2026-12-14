#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameGossipManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager">> {
public:
    // XP2 declaration 0x278b210
    static const char * GetTypeName();
    // XP2 declaration 0x278eb90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278ec00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278ec10
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278ec50
    // DWARF: static int32 lGetRecentVisibleGossipStrings(lua_State * L);
    static int32_t lGetRecentVisibleGossipStrings(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278ee70
    IGameGossipManager();
};

} // namespace xp2::GameCore::Cache::Lua
