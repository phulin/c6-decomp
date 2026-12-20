#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27900c0
void IGameHistoryManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2792c60
const char * IGameHistoryManager::GetTypeName() { return "CacheGameHistoryManager"; }

} // namespace GameCore::Cache::Lua
