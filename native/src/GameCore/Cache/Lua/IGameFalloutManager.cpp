#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2786730
void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2786ac0
const char * IGameFalloutManager::GetTypeName() { return "CacheGameFalloutManager"; }

} // namespace GameCore::Cache::Lua
