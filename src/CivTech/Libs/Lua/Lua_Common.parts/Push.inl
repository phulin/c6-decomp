#pragma once

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Lua/Lua_Common.parts/Conversions.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace Lua { class Table; }

namespace Lua::Details {

void Error(const char* format, ...);
void Push(lua_State* L, const Table& value);

// These primitive overloads have internal linkage in each XP2 binding unit.
// Linux XP2 RVA 0x2775380
// Linux XP2 RVA 0x2ce7750
static inline void Push(lua_State* L, const char* value) {
    lua_pushstring(L, value);
}

// Linux XP2 RVA 0x2775390
static inline void Push(lua_State* L, int value) {
    lua_pushinteger(L, value);
}

// Linux XP2 RVA 0x2779370
static inline void Push(lua_State* L, float value) {
    lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x2785d60
static inline void Push(lua_State* L, double value) {
    lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x277e810
static inline void Push(lua_State* L, bool value) {
    lua_pushboolean(L, value);
}

template<class T>
using LuaAnalog_ = std::conditional_t<std::is_same<T, unsigned int>::value, lua_Number, T>;

} // namespace Lua::Details
