#include "GameCore/Lua/IWorldBuilderModManager.hpp"
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42230
const char * IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }

// Linux XP2 RVA 0x2d464a0
void IWorldBuilderModManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
