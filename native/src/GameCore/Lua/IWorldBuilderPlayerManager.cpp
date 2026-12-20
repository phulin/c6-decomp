#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42200
const char * IWorldBuilderPlayerManager::GetTypeName() { return "WorldBuilderPlayerManager"; }

// Linux XP2 RVA 0x2d47aa0
void IWorldBuilderPlayerManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
