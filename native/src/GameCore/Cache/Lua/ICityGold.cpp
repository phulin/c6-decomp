#include "GameCore/Cache/Lua/ICityGold.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e60
const char * ICityGold::GetTypeName() { return "CacheCityGold"; }

// Linux XP2 RVA 0x277ac50
void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
