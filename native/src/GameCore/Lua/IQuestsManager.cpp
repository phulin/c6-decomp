#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55d0
const char * IQuestsManager::GetTypeName() { return "QuestsManager"; }

// Linux XP2 RVA 0x2cdf640
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
