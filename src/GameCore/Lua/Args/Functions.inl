#pragma once

#include "GameCore/Lua/API.hpp"
#include "FixedPointT.inl"

#include <string>
#include <type_traits>

namespace GameCore::Lua::Args {

// Linux XP2 template Args.toValue
template<class T> struct C6Tag {};
__forceinline bool toValueImpl(C6Tag<bool>, lua_State* L, int idx) { return lua_toboolean(L, idx) != 0; }
__forceinline const char* toValueImpl(C6Tag<const char*>, lua_State* L, int idx) { return lua_tostring(L, idx); }
__forceinline FixedPointT<8> toValueImpl(C6Tag<FixedPointT<8>>, lua_State* L, int idx) { return FixedPointT<8>{static_cast<float>(lua_tonumber(L, idx))}; }
template<class T>
__forceinline T toValueImpl(C6Tag<T>, lua_State* L, int idx) { return static_cast<T>(lua_tointeger(L, idx)); }

template<class T>
T toValue(lua_State* L, int idx) {
    return toValueImpl(C6Tag<T>(), L, idx);
}

// Linux XP2 template Args.pushValue
__forceinline void pushValueImpl(C6Tag<bool>, lua_State* L, bool value) { lua_pushboolean(L, value); }
__forceinline void pushValueImpl(C6Tag<const char*>, lua_State* L, const char* value) { lua_pushstring(L, value); }
__forceinline void pushValueImpl(C6Tag<std::string>, lua_State* L, const std::string& value) { lua_pushstring(L, value.c_str()); }
__forceinline void pushValueImpl(C6Tag<FixedPointT<8>>, lua_State* L, const FixedPointT<8>& value) { lua_pushnumber(L, value.AsFloat()); }
template<class T>
__forceinline void pushValueImpl(C6Tag<T>, lua_State* L, const T& value) { lua_pushinteger(L, static_cast<int>(value)); }

template<class T>
void pushValue(lua_State* L, T value) {
    pushValueImpl(C6Tag<std::remove_cv_t<T>>(), L, value);
}

} // namespace GameCore::Lua::Args
