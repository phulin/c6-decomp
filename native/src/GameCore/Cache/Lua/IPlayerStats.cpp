#include "GameCore/Cache/Lua/IPlayerStats.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9f0
const char * IPlayerStats::GetTypeName() { return "CachePlayerStats"; }

// Linux XP2 RVA 0x27a7c70
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
