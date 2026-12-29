#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCulture.h"
namespace GameCore::Cache::Lua {
inline const char * ICityCulture::GetTypeName() { return "CacheCityCulture"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
namespace GameCore::Cache::Lua {
inline void ICityCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetTurnsUntilExpansion(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetTurnsUntilExpansion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetNextPlotCultureCost(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetNextPlotCultureCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetNextPlot(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetNextPlot);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetCurrentCulture(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetCurrentCulture);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetCultureYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetCultureYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulture::lGetTourism(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetTourism);
}
}
