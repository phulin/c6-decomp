#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameGossipManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278ec50
    static int32_t lGetRecentVisibleGossipStrings(lua_State * L);
public:
    IGameGossipManager();
};

} // namespace GameCore::Cache::Lua
