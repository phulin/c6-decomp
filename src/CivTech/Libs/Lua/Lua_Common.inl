#pragma once

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Lua/Lua_Common.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"

#include <limits>

namespace Lua::Details {

void LockAccess();
void UnlockAccess();

// Linux XP2 RVA 0x27a0be0
static inline int DecodeS32(lua_Number value) {
    if (value > std::numeric_limits<int>::max()) {
        const auto bits = static_cast<unsigned int>(value);
        return static_cast<int>(bits);
    }
    return static_cast<int>(value);
}

// Linux XP2 RVA 0x2ce8880
static inline unsigned int DecodeU32(lua_Number value) {
    if (value < 0) return static_cast<unsigned int>(static_cast<int>(value));
    return static_cast<unsigned int>(value);
}

// Linux XP2 RVA 0x27a1990
template<>
inline int Get<int>(lua_State* L, int index) {
    return DecodeS32(lua_tonumber(L, index));
}

// Linux XP2 RVA 0x2ce89d0
template<>
inline double Get<double>(lua_State* L, int index) {
    return lua_tonumber(L, index);
}

// Linux XP2 RVA 0x2ce8aa0
template<>
inline const char* Get<const char*>(lua_State* L, int index) {
    return lua_tostring(L, index);
}

// Linux XP2 RVA 0x27a19a0
// Linux XP2 RVA 0x2ce8ab0
template<class T>
template<class Analog>
void ArgValidator<T>::Validate(Analog&, bool&, lua_State*) {}

// Linux XP2 RVA 0x2ce89e0
template<>
inline void ArgValidator<unsigned int>::Validate(lua_Number&, bool&, lua_State*) {}

// Linux XP2 RVA 0x27a19b0
// Linux XP2 RVA 0x2ce8ac0
template<class T>
template<class Analog>
Analog& FromLuaAnalog<T>::Convert(Analog& value) {
    return value;
}

// Linux XP2 RVA 0x2ce89f0
template<>
inline unsigned int FromLuaAnalog<unsigned int>::Convert(lua_Number value) {
    return DecodeU32(value);
}

// Linux XP2 RVA 0x2775860
// Linux XP2 RVA 0x2775970
// Linux XP2 RVA 0x2779c50
// Linux XP2 RVA 0x277ef50
// Linux XP2 RVA 0x27862b0
// Linux XP2 RVA 0x27865b0
// Linux XP2 RVA 0x27866b0
// Linux XP2 RVA 0x278b9e0
// Linux XP2 RVA 0x2796f10
// Linux XP2 RVA 0x27acd80
// Linux XP2 RVA 0x27babd0
// Linux XP2 RVA 0x27bacd0
// Linux XP2 RVA 0x2cbec70
template<class TLuaAnalog>
template<class T>
T& ToLuaAnalog<TLuaAnalog>::Convert(T& arg) {
    return arg;
}

} // namespace Lua::Details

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
