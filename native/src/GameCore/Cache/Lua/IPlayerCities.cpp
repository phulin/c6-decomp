#include "GameCore/Cache/Lua/IPlayerCities.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e980
const char * IPlayerCities::GetTypeName() { return "CachePlayerCities"; }

// Linux XP2 RVA 0x279ecb0
void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
