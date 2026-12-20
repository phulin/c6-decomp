#include "GameCore/Cache/Lua/IUnitRockBand.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4710
void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27b48f0
const char * IUnitRockBand::GetTypeName() { return "CacheUnitRockBand"; }

} // namespace GameCore::Cache::Lua
