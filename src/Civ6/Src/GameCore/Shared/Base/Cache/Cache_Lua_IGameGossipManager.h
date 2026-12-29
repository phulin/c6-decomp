#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Gossip { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameGossipManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
public:
    // XP2 declaration 0x278eb90
    static void Register(lua_State * L);
    // XP2 declaration 0x278ec10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278ec00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278ec50
    static int32 lGetRecentVisibleGossipStrings(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }
}
