#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameGossipManager
namespace GameCore::Cache::Lua {
class IGameGossipManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
public:
    // XP2 declaration 0x278ee70
    IGameGossipManager();
    // XP2 declaration 0x278eb90
    static void Register(lua_State * L);
    // XP2 declaration 0x278ec10
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x278ec00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278ec50
    static int32 lGetRecentVisibleGossipStrings(lua_State * L);
};
}
#endif // XP2 scaffold
