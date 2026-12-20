#include "GameCore/Lua/IWorldBuilderMapManager.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42220
const char * IWorldBuilderMapManager::GetTypeName() { return "WorldBuilderMapManager"; }

// Linux XP2 RVA 0x2d450d0
void IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
