#include "GameCore/Cache/Lua/ICityDistricts.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e50
const char * ICityDistricts::GetTypeName() { return "CacheCityDistricts"; }

// Linux XP2 RVA 0x277a0e0
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
