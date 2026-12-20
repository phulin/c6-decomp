#include "GameCore/Cache/Lua/ITradeManager.hpp"
#include "GameCore/Cache/Trade/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b1e0
const char * ITradeManager::GetTypeName() { return "CacheTradeManager"; }

// Linux XP2 RVA 0x27ab3b0
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
