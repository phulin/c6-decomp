#pragma once
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
namespace GameCore::Lua {
inline void PushScopedInstanceTypeName(lua_State* L, int index) {
    if (lua_type(L, index) == detail::table)
        lua_getfield(L, index, "TypeName");
    else
        lua_pushnil(L);
}
}
