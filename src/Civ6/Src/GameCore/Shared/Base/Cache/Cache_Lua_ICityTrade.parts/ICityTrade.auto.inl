#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityTrade.h"
namespace GameCore::Cache::Lua {
inline const char * ICityTrade::GetTypeName() { return "CacheCityTrade"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"
namespace GameCore::Cache::Lua {
inline void ICityTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityTrade::lHasActiveTradingPost(lua_State* L) {
    return BasicLuaMethod(L, &City::Trade::HasActiveTradingPost);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityTrade::lHasInactiveTradingPost(lua_State* L) {
    return BasicLuaMethod(L, &City::Trade::HasInactiveTradingPost);
}
}
