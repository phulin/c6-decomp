#include "GameCore/Cache/Lua/ICityCitizens.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e40
const char * ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }

// Linux XP2 RVA 0x27767b0
void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
