#include "GameCore/Lua/IWorldBuilderConfigurationManager.hpp"
#include "GameCore/WorldBuilder/Configuration/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d408d0
void IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d40a60
const char * IWorldBuilderConfigurationManager::GetTypeName() { return "WorldBuilderConfigurationManager"; }

} // namespace GameCore::Lua
