#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Lua {

enum Type { TYPE_NONE = -1, TYPE_NIL = 0, TYPE_NUMBER = 3, TYPE_BOOLEAN = 1, TYPE_STRING = 4, TYPE_TABLE = 5, TYPE_FUNCTION = 6, TYPE_USERDATA = 7, TYPE_LIGHTUSERDATA = 2, TYPE_THREAD = 8, };

} // namespace Lua

namespace Lua::Details {

template<class T>
struct LuaAnalog {
};

} // namespace Lua::Details

struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.h"

namespace Lua::Details {

template<class T>
struct ArgValidator {
    // XP2 declaration 0x2ce89e0
    static void Validate(lua_Number & iArg, bool & bValid, lua_State * luaState);
    // XP2 declaration 0x27a19a0
    // XP2 declaration 0x2ce8ab0
    template<class MethodT0>
    static void Validate(MethodT0&, bool &, lua_State *);
};

template<class T>
struct FromLuaAnalog {
    // XP2 declaration 0x2ce89f0
    static T Convert(const lua_Number fArg);
    // XP2 declaration 0x27a19b0
    // XP2 declaration 0x2ce8ac0
    template<class MethodT0>
    static MethodT0& Convert(MethodT0& arg);
};

template<class TLuaAnalog>
struct ToLuaAnalog {
    static TLuaAnalog Convert(char &);
    // XP2 declaration 0x2775860
    // XP2 declaration 0x2775970
    // XP2 declaration 0x2775aa0
    // XP2 declaration 0x2779c50
    // XP2 declaration 0x277ef50
    // XP2 declaration 0x27862b0
    // XP2 declaration 0x27865b0
    // XP2 declaration 0x27866b0
    // XP2 declaration 0x278b9e0
    // XP2 declaration 0x2796f10
    // XP2 declaration 0x27acd80
    // XP2 declaration 0x27babd0
    // XP2 declaration 0x27bacd0
    // XP2 declaration 0x2cbec70
    template<class MethodT0>
    static MethodT0 & Convert(MethodT0 & arg);
};

} // namespace Lua::Details

struct lua_State;

namespace Lua {

class StackValue {
    lua_State * m_pkLuaState;
    int m_iStackIndex;
public:
    StackValue(lua_State *, int);
    void Push() const;
    int Reference() const;
    ::Lua::Type GetType() const;
    const char * GetTypeName() const;
    bool IsNil() const;
    operator bool() const;
    operator int() const;
    operator char() const;
    operator unsigned int() const;
    operator float() const;
    operator double() const;
    operator const char *() const;
    int GetIndex() const;
    lua_State * GetLuaState() const;
};

} // namespace Lua

namespace Lua::Details {

template<class T>
struct PushAnalog {
    using Result = T;
};

} // namespace Lua::Details

#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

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

namespace Lua {

template<>
inline float Details::Get<float>(lua_State* L, int index) { return static_cast<float>(lua_tonumber(L, index)); }

template<>
inline bool Details::Get<bool>(lua_State* L, int index) { return lua_toboolean(L, index); }

template<>
inline void Details::ArgValidator<double>::Validate(lua_Number&, bool&, lua_State*) {}

template<>
inline double Details::FromLuaAnalog<double>::Convert(lua_Number value) { return value; }

} // namespace Lua

#include "CivTech/Libs/Lua/Lua_Types.h"

int luaL_ref(lua_State* L, int table);
void luaL_unref(lua_State* L, int table, int reference);
void lua_pushvalue(lua_State* L, int index);
int lua_equal(lua_State* L, int left, int right);
int lua_next(lua_State* L, int index);
int lua_pcall(lua_State* L, int arguments, int results, int handler);
namespace Lua::Details {
bool CCallWithErrorHandling(lua_State*, lua_CFunction, void*);
}

int lua_cpcall(lua_State* L, lua_CFunction function, void* data);

namespace Lua {

constexpr int REGISTRY = -10000;
constexpr int NO_REFERENCE = -2;

namespace Details {

void LockAccess();
void UnlockAccess();
void Error(const char* format, ...);
void Error(lua_State* L, const char* format, ...);
bool CallWithErrorHandling(lua_State* L, unsigned int arguments, unsigned int results);

} // namespace Details

// Makes room for values the caller is about to push.
__forceinline void CheckStack(lua_State* L, int count) {
    if (L->m_apistack.top + count > L->m_apistack.alloc_top) L->m_callStack.growApiStack(L, count);
}

} // namespace Lua
