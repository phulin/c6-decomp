#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b210
const char * IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }

// Linux XP2 RVA 0x278ec00
void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
