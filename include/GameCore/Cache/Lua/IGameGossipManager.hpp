#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameGossipManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
public:
    // Linux XP2 RVA 0x278b210
    static const char* GetTypeName() { return "CacheGameGossipManager"; }
    // XP2 declaration 0x278eb90
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x278ec00
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x278ec10
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278ec50
    static int32_t lGetRecentVisibleGossipStrings(lua_State * L);
public:
    // XP2 declaration 0x278ee70
    IGameGossipManager();
};

} // namespace GameCore::Cache::Lua
