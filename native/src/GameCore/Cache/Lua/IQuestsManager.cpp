#include "GameCore/Cache/Lua/IQuestsManager.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b200
const char * IQuestsManager::GetTypeName() { return "CacheQuestsManager"; }

// Linux XP2 RVA 0x27aae90
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
