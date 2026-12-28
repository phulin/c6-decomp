#pragma once
#include "GameCore/Cache/Lua/ICityCitizens.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }
}
#include "lua_State.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
namespace GameCore::Cache::Lua {
inline void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsFavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsFavoredYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsDisfavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsDisfavoredYield);
}
}
