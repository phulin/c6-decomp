#include "GameCore/Lua/IWorldBuilderUnitManager.hpp"
#include "GameCore/WorldBuilder/Unit/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42210
const char * IWorldBuilderUnitManager::GetTypeName() { return "WorldBuilderUnitManager"; }

// Linux XP2 RVA 0x2d48140
void IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
