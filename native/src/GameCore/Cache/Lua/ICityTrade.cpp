#include "GameCore/Cache/Lua/ICityTrade.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773ea0
const char * ICityTrade::GetTypeName() { return "CacheCityTrade"; }

// Linux XP2 RVA 0x277f8a0
void ICityTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
