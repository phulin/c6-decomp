#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27997c0
const char * IMapPlotUnitList::GetTypeName() { return "CachePlotUnitList"; }

// Linux XP2 RVA 0x2799fc0
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
