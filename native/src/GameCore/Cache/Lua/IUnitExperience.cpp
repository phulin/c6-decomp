#include "GameCore/Cache/Lua/IUnitExperience.hpp"
#include "GameCore/Cache/Unit/Experience.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6a0
const char * IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }

// Linux XP2 RVA 0x27b0560
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
