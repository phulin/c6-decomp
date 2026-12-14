#pragma once

#include "GameCore/Lua/api.hpp"
#include "GameCore/game_core_types.hpp"
#include "c6/fixed_point.hpp"

#include <string>
#include <type_traits>

namespace GameCore::Lua::Args {

// Linux XP2 template Args.toValue
template<class T>
T toValue(lua_State* L, int idx) {
    if constexpr (std::is_same_v<T, bool>)
        return lua_toboolean(L, idx) != 0;
    else if constexpr (std::is_same_v<T, const char*>)
        return lua_tolstring(L, idx, nullptr);
    else if constexpr (std::is_same_v<T, c6::FixedPointT<8>>)
        return {T::FromFloat(static_cast<float>(lua_tonumber(L, idx)))};
    else
        return static_cast<T>(static_cast<int>(lua_tointeger(L, idx)));
}

// Linux XP2 template Args.pushValue
template<class T>
void pushValue(lua_State* L, T value) {
    if constexpr (std::is_same_v<T, bool>)
        lua_pushboolean(L, value);
    else if constexpr (std::is_same_v<T, const char*>)
        lua_pushstring(L, value);
    else if constexpr (std::is_same_v<T, std::string>)
        lua_pushstring(L, value.c_str());
    else if constexpr (std::is_same_v<T, c6::FixedPointT<8>>)
        lua_pushnumber(L, static_cast<float>(value.raw) / T::scale);
    else
        lua_pushinteger(L, static_cast<int>(value));
}

} // namespace GameCore::Lua::Args
