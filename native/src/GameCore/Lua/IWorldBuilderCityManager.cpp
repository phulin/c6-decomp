#include "GameCore/Lua/IWorldBuilderCityManager.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3fb70
void IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d40390
const char * IWorldBuilderCityManager::GetTypeName() { return "WorldBuilderCityManager"; }

} // namespace GameCore::Lua
