#pragma once
#include "GameCore/Cache/Lua/ICityTrade.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityTrade::GetTypeName() { return "CacheCityTrade"; }
}
#include "lua_State.hpp"
#include "GameCore/Cache/City/Trade.hpp"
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
