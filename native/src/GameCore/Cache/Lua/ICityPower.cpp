#include "GameCore/Cache/Lua/ICityPower.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277e6b0
void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277edc0
const char * ICityPower::GetTypeName() { return "CacheCityPower"; }

} // namespace GameCore::Cache::Lua
