#include "GameCore/Cache/Lua/ICityBuildings.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e20
const char * ICityBuildings::GetTypeName() { return "CacheCityBuildings"; }

// Linux XP2 RVA 0x2775b20
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
