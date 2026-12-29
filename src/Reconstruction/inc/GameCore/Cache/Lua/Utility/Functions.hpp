#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Lua::Utility {

// XP2 declaration 0x27bae00
bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x27bb110
bool GetPlotInstance(lua_State * L, const GameCore::Cache::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x27bb010
bool GetPlotLocation(lua_State * L, GameCore::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x27bada0
uint GetTypeHash(lua_State * L, int iStackPosition);

} // namespace GameCore::Cache::Lua::Utility
