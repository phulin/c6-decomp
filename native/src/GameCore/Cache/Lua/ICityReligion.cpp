#include "GameCore/Cache/Lua/ICityReligion.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e90
const char * ICityReligion::GetTypeName() { return "CacheCityReligion"; }

// Linux XP2 RVA 0x277efd0
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
