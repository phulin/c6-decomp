#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb1640
void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb1cc0
const char * IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }

} // namespace GameCore::Lua
