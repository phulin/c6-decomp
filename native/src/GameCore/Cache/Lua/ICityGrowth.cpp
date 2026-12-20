#include "GameCore/Cache/Lua/ICityGrowth.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e70
const char * ICityGrowth::GetTypeName() { return "CacheCityGrowth"; }

// Linux XP2 RVA 0x277b0d0
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
