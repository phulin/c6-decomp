#include "GameCore/Cache/Lua/IPlayerDistricts.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e990
const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }

// Linux XP2 RVA 0x27a3590
void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
