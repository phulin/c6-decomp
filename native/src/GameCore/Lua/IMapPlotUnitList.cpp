#include "GameCore/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc4d50
const char * IMapPlotUnitList::GetTypeName() { return "PlotUnitList"; }

// Linux XP2 RVA 0x2cca480
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
