#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276d120
void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276dc50
const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }

} // namespace GameCore::Cache::Lua
