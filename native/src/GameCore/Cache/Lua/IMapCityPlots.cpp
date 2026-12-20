#include "GameCore/Cache/Lua/IMapCityPlots.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27997b0
const char * IMapCityPlots::GetTypeName() { return "CityPlots"; }

// Linux XP2 RVA 0x2799840
void IMapCityPlots::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
