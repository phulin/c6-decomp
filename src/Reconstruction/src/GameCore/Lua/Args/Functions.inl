#pragma once

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include <string>
#include <type_traits>

namespace GameCore::Lua::Args {

// Linux XP2 template Args.toValue
template<class T>
inline T toValue(lua_State* L, int idx) { return static_cast<T>(lua_tointeger(L, idx)); }
template<>
inline bool toValue<bool>(lua_State* L, int idx) { return lua_toboolean(L, idx); }
template<>
inline const char* toValue<const char*>(lua_State* L, int idx) { return lua_tostring(L, idx); }
template<>
inline FixedPointT<8> toValue<FixedPointT<8>>(lua_State* L, int idx) { return FixedPointT<8>{static_cast<float>(lua_tonumber(L, idx))}; }

// What Lua holds for an argument, before it becomes the parameter's own type.
template<class T> struct Raw { typedef int type; };
template<> struct Raw<const char*> { typedef const char* type; };
template<> struct Raw<FixedPointT<8>> { typedef FixedPointT<8> type; };
template<class T>
inline typename Raw<T>::type read(lua_State* L, int idx) { return lua_tointeger(L, idx); }
template<>
inline int read<bool>(lua_State* L, int idx) { return hksi_lua_toboolean(L, idx); }
template<>
inline const char* read<const char*>(lua_State* L, int idx) { return lua_tostring(L, idx); }
template<>
inline FixedPointT<8> read<FixedPointT<8>>(lua_State* L, int idx) { return toValue<FixedPointT<8>>(L, idx); }
template<class T>
inline T convert(typename Raw<T>::type value) { return static_cast<T>(value); }
template<>
inline bool convert<bool>(int value) { return value != 0; }

// Linux XP2 template Args.pushValue
template<class T>
inline void pushValue(lua_State* L, T value) { lua_pushinteger(L, static_cast<int>(value)); }
template<>
inline void pushValue<bool>(lua_State* L, bool value) { lua_pushboolean(L, value); }
template<>
inline void pushValue<const char*>(lua_State* L, const char* value) { lua_pushstring(L, value); }
template<>
inline void pushValue<std::string>(lua_State* L, std::string value) { lua_pushstring(L, value.c_str()); }
template<>
inline void pushValue<FixedPointT<8>>(lua_State* L, FixedPointT<8> value) { lua_pushnumber(L, value.AsFloat()); }

} // namespace GameCore::Lua::Args
