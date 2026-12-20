#include "GameCore/Cache/Lua/IGameEconomicManager.hpp"
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b230
const char * IGameEconomicManager::GetTypeName() { return "CacheGameEconomicManager"; }

// Linux XP2 RVA 0x278bcb0
void IGameEconomicManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
