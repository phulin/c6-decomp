#pragma once
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/UserData.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Kernel/Closure.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include <cstring>

// The parts of the Havok Script C API that its headers define inline, which the
// game library compiles for itself. The engine behind them belongs to the host.
void hks_obj_settable(lua_State*, const HksObject*, const HksObject*, const HksObject*);
void hks_obj_rawset(lua_State*, const HksObject*, const HksObject*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void hks_obj_next(lua_State*, const HksObject*, HksObject*, HksObject*);
int hks_obj_setmetatable(lua_State*, const HksObject*, const HksObject*);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int hks_obj_isnumber(lua_State*, const HksObject*);
lua_Number hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, std::size_t*);
std::size_t hks_obj_objlen(lua_State*, const HksObject*);

inline void lua_setfield(lua_State* L, int index, const char* name);
inline void lua_pushinteger(lua_State* L, lua_Integer value);
inline void lua_rawseti(lua_State* L, int index, int position);
inline void hksi_lua_setfield(lua_State* L, int index, const char* name);
inline void hksi_lua_pushstring(lua_State* L, const char* text);
inline void hksi_lua_insert(lua_State* L, int index);
inline void hksi_lua_settable(lua_State* L, int index);
inline void hksi_lua_pushnil(lua_State* L);
inline void hksi_lua_pushlstring(lua_State* L, const char* text, std::size_t length);
inline std::size_t hkss_stringLength(const char* text);
inline void hks_obj_newnil(HksObject* object);
inline void hksi_lua_pop(lua_State* L, int count);
inline void hksi_lua_pushinteger(lua_State* L, lua_Integer value);
inline void hks_obj_newinteger(int value, HksObject* object);
inline void hksi_lua_rawseti(lua_State* L, int index, int position);
inline int lua_gettop(lua_State* L);
inline int lua_type(lua_State* L, int index);
inline void lua_getfield(lua_State* L, int index, const char* name);
inline void*lua_touserdata(lua_State* L, int index);
inline void lua_settop(lua_State* L, int index);
inline int hksi_lua_gettop(lua_State* L);
inline int hksi_lua_type(lua_State* L, int index);
inline int hks_obj_type(const HksObject*);
inline void hksi_lua_getfield(lua_State* L, int index, const char* name);
inline void*hksi_lua_touserdata(lua_State* L, int index);
inline void*hks_obj_touserdata(const HksObject*);
inline void hksi_lua_settop(lua_State* L, int index);
inline void lua_pushstring(lua_State* L, const char* text);
inline lua_Integer lua_tointeger(lua_State* L, int index);
inline lua_Integer hksi_lua_tointeger(lua_State* L, int index);
inline void lua_pushboolean(lua_State* L, int value);
inline void hksi_lua_pushboolean(lua_State* L, int value);
inline void hks_obj_newboolean(int value, HksObject* object);
inline int lua_isnil(lua_State* L, int index);
inline int hksi_lua_isnil(lua_State* L, int index);
inline int hks_obj_isnil(const HksObject*);
inline void lua_getglobal(lua_State* L, const char* name);
inline void lua_pop(lua_State* L, int count);
inline void lua_rawset(lua_State* L, int index);
inline int lua_setmetatable(lua_State* L, int index);
inline void lua_pushvalue(lua_State* L, int index);
inline void lua_setglobal(lua_State* L, const char* name);
inline void lua_rawget(lua_State* L, int index);
inline void lua_pushlightuserdata(lua_State* L, void* pointer);
inline void lua_remove(lua_State* L, int index);
inline void lua_pushnil(lua_State* L);
inline void hksi_lua_getglobal(lua_State* L, const char* name);
inline void hksi_lua_rawset(lua_State* L, int index);
inline int hksi_lua_setmetatable(lua_State* L, int index);
inline void hksi_lua_pushvalue(lua_State* L, int index);
inline void hksi_lua_setglobal(lua_State* L, const char* name);
inline void hksi_lua_rawget(lua_State* L, int index);
inline void hksi_lua_pushlightuserdata(lua_State* L, void* pointer);
inline void hks_obj_newlightuserdata(void* pointer, HksObject* object);
inline void hksi_lua_remove(lua_State* L, int index);
inline int lua_isnumber(lua_State* L, int index);
inline int hksi_lua_isnumber(lua_State* L, int index);
inline int lua_isstring(lua_State* L, int index);
inline const char*lua_tostring(lua_State* L, int index);
inline void lua_pushnumber(lua_State* L, lua_Number value);
inline bool lua_toboolean(lua_State* L, int index);
inline int hksi_lua_isstring(lua_State* L, int index);
inline int hks_obj_isstring(const HksObject*);
inline const char*hksi_lua_tostring(lua_State* L, int index);
inline void hksi_lua_pushnumber(lua_State* L, lua_Number value);
inline void hks_obj_newnumber(lua_Number value, HksObject* object);
inline int hksi_lua_toboolean(lua_State* L, int index);
inline int lua_istable(lua_State* L, int index);
inline int lua_isboolean(lua_State* L, int index);
inline int hksi_lua_istable(lua_State* L, int index);
inline int hks_obj_istable(const HksObject*);
inline int hksi_lua_isboolean(lua_State* L, int index);
inline int hks_obj_isboolean(const HksObject*);
inline void lua_rawgeti(lua_State* L, int index, int position);
inline void hksi_lua_rawgeti(lua_State* L, int index, int position);
inline std::size_t lua_objlen(lua_State* L, int index);
inline std::size_t hksi_lua_objlen(lua_State* L, int index);
inline lua_Number lua_tonumber(lua_State* L, int index);
inline lua_Number hksi_lua_tonumber(lua_State* L, int index);
inline void lua_pushlstring(lua_State* L, const char* text, std::size_t length);
inline int lua_isfunction(lua_State* L, int index);
inline int hksi_lua_isfunction(lua_State* L, int index);
inline int hks_obj_isfunction(const HksObject*);
inline int lua_next(lua_State* L, int index);
inline int hksi_lua_next(lua_State* L, int index);

namespace {

constexpr hksUint32 TYPE_MASK = 15;
constexpr int LUA_REGISTRYINDEX = -10000;
constexpr int LUA_ENVIRONINDEX = -10001;
constexpr int LUA_GLOBALSINDEX = -10002;

__forceinline HksObject* GetPseudoObject(lua_State* L, int index) {
    if (index == LUA_REGISTRYINDEX) return &L->m_global->m_registry;
    if (index == LUA_GLOBALSINDEX) return &L->globals;
    if (index == LUA_ENVIRONINDEX) {
        L->m_cEnv.v.table = L->m_apistack.base[-1].v.cClosure->m_env;
        L->m_cEnv.t = TTABLE;
        return &L->m_cEnv;
    }
    return &L->m_apistack.base[-1].v.cClosure->m_upvalues[LUA_GLOBALSINDEX - index - 1];
}

// The slot an index names, without checking that the stack reaches it.
__forceinline HksObject* GetObject(lua_State* L, int index) {
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) return L->m_apistack.base + index - 1;
        return L->m_apistack.top + index;
    }
    return GetPseudoObject(L, index);
}

// Finds the slot an index names; false when it is outside the function's stack.
__forceinline bool LookUp(lua_State* L, int index, HksObject*& object) {
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            HksObject* const slot = L->m_apistack.base - 1 + index;
            if (slot < L->m_apistack.top) {
                object = slot;
            } else {
                object = nullptr;
                return false;
            }
        } else {
            if (index >= 0) return false;
            HksObject* const slot = L->m_apistack.top + index;
            if (slot >= L->m_apistack.base) {
                object = slot;
            } else {
                object = nullptr;
                return false;
            }
        }
    } else {
        object = GetPseudoObject(L, index);
    }
    return true;
}

__forceinline int ToBoolean(const HksObject* object) {
    switch (object->t & TYPE_MASK) {
    case TNIL: return 0;
    case TBOOLEAN: if (!object->v.boolean) return 0;
    default: return 1;
    }
}

__forceinline hksUint32 Rotate(hksUint32 value, int bits) {
    return value << bits | value >> (32 - bits);
}

__forceinline hksUint32 WordAt(const unsigned char* bytes, int index) {
    return reinterpret_cast<const hksUint32*>(bytes)[index];
}

__forceinline void MixWords(hksUint32& a, hksUint32& b, hksUint32& c, const unsigned char* bytes) {
    a += WordAt(bytes, 0);
    b += WordAt(bytes, 1);
    c += WordAt(bytes, 2);
    a -= c; a ^= Rotate(c, 4); c += b;
    b -= a; b ^= Rotate(a, 6); a += c;
    c -= b; c ^= Rotate(b, 8); b += a;
    a -= c; a ^= Rotate(c, 16); c += b;
    b -= a; b ^= Rotate(a, 19); a += c;
    c -= b; c ^= Rotate(b, 4); b += a;
}

// Bob Jenkins' lookup3, over at most the first 31 characters.
__forceinline hksUint32 HashString(const char* text, std::size_t length) {
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(text);
    hksUint32 a, b, c;
    a = b = c = 0x6b6f7265 + static_cast<hksUint32>(length);
    std::size_t remaining = length < 31 ? length : 31;
    // At most 31 characters count, so two rounds always suffice.
    if (remaining > 12) {
        MixWords(a, b, c, bytes);
        remaining -= 12;
        bytes += 12;
        if (remaining > 12) {
            MixWords(a, b, c, bytes);
            remaining -= 12;
            bytes += 12;
        }
    }
    switch (remaining) {
    case 12: c += WordAt(bytes, 2); b += WordAt(bytes, 1); a += WordAt(bytes, 0); break;
    case 11: c += static_cast<hksUint32>(bytes[10]) << 8;
    case 10: c += static_cast<hksUint32>(bytes[9]) << 16;
    case 9: c += static_cast<hksUint32>(bytes[8]) << 24;
    case 8: b += WordAt(bytes, 1); a += WordAt(bytes, 0); break;
    case 7: b += static_cast<hksUint32>(bytes[6]) << 8;
    case 6: b += static_cast<hksUint32>(bytes[5]) << 16;
    case 5: b += static_cast<hksUint32>(bytes[4]) << 24;
    case 4: a += WordAt(bytes, 0); break;
    case 3: a += static_cast<hksUint32>(bytes[2]) << 8;
    case 2: a += static_cast<hksUint32>(bytes[1]) << 16;
    case 1: a += static_cast<hksUint32>(bytes[0]) << 24; break;
    case 0: return c;
    }
    c ^= b; c -= Rotate(b, 14);
    a ^= c; a -= Rotate(c, 11);
    b ^= a; b -= Rotate(a, 25);
    c ^= b; c -= Rotate(b, 16);
    a ^= c; a -= Rotate(c, 4);
    b ^= a; b -= Rotate(a, 14);
    c ^= b; c -= Rotate(b, 24);
    return c;
}

} // namespace

// Linux XP2 RVA 0x276d700
inline void hksi_lua_setfield(lua_State* L, int index, const char* name) {
    if (L->m_apistack.top + 2 > L->m_apistack.alloc_top) L->m_callStack.growApiStack(L, 2);
    hksi_lua_pushstring(L, name);
    hksi_lua_insert(L, -2);
    hksi_lua_settable(L, index - (index > LUA_REGISTRYINDEX && index < 0));
}

// Linux XP2 RVA 0x276d760
inline void hksi_lua_pushstring(lua_State* L, const char* text) {
    if (!text) hksi_lua_pushnil(L);
    else hksi_lua_pushlstring(L, text, hkss_stringLength(text));
}

// Linux XP2 RVA 0x276d7a0
inline void hksi_lua_insert(lua_State* L, int index) {
    HksObject* const top = L->m_apistack.top;
#ifdef _MSC_VER
    const std::ptrdiff_t depth = index > 0
        ? static_cast<int>(top - L->m_apistack.base) - index + 1 : -index;
    HksObject* slot = top - 1;
    const HksObject value = top[-1];
    for (std::ptrdiff_t remaining = depth; remaining > 1; --remaining) {
        *slot = slot[-1];
        --slot;
    }
    top[-depth] = value;
#else
    const int depth = index > 0 ? static_cast<int>(top - L->m_apistack.base) - index + 1 : -index;
    HksObject* slot = top - 1;
    const HksObject value = *slot;
    for (int i = 1; i < depth; ++i, --slot) slot[0] = slot[-1];
    *(top - depth) = value;
#endif
    L->m_apistack.top = top;
}

// Linux XP2 RVA 0x276d810
inline void hksi_lua_settable(lua_State* L, int index) {
    hks_obj_settable(L, GetObject(L, index), L->m_apistack.top - 2, L->m_apistack.top - 1);
    hksi_lua_pop(L, 2);
}

// Linux XP2 RVA 0x276d8d0
inline void hksi_lua_pushnil(lua_State* L) {
    HksObject* const top = L->m_apistack.top;
    hks_obj_newnil(top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x276d900
inline void hksi_lua_pushlstring(lua_State* L, const char* text, std::size_t length) {
    const HksObject value = hks_obj_newlstringhashed(L, text, length, HashString(text, length));
    HksObject* const top = L->m_apistack.top;
    *top = value;
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x276db10
inline std::size_t hkss_stringLength(const char* text) {
    return std::strlen(text);
}

// Linux XP2 RVA 0x276db20
inline void hks_obj_newnil(HksObject* object) {
    object->t = TNIL;
}

// Linux XP2 RVA 0x276db30
inline void popref_(lua_State* L, int count) {
    HksObject*& top = L->m_apistack.top; top -= count;
}
inline void hksi_lua_pop(lua_State* L, int count) {
    L->m_apistack.top -= count;
}

// Linux XP2 RVA 0x276db40
inline void hksi_lua_pushinteger(lua_State* L, lua_Integer value) {
    HksObject* const top = L->m_apistack.top;
    hks_obj_newinteger(value, top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x276db70
inline void hks_obj_newinteger(int value, HksObject* object) {
    object->v.number = value;
    object->t = TNUMBER;
}

// Linux XP2 RVA 0x276db80
inline void hksi_lua_rawseti(lua_State* L, int index, int position) {
    hks_obj_rawseti(L, GetObject(L, index), position, L->m_apistack.top - 1);
    hksi_lua_pop(L, 1);
}

// Linux XP2 RVA 0x276dca0
inline int hksi_lua_gettop(lua_State* L) {
    return static_cast<int>(L->m_apistack.top - L->m_apistack.base);
}

// Linux XP2 RVA 0x276dcb0
inline int hksi_lua_type(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return LUA_TNONE;
    return hks_obj_type(object);
}

// Linux XP2 RVA 0x276dd80
inline int hks_obj_type(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    return type == TIFUNCTION || type == TCFUNCTION ? LUA_TFUNCTION : static_cast<int>(type);
}

// Linux XP2 RVA 0x276dda0
inline void hksi_lua_getfield(lua_State* L, int index, const char* name) {
    const HksObject table = *GetObject(L, index);
    hksi_lua_pushstring(L, name);
    const HksObject value = hks_obj_getfield(L, table, L->m_apistack.top[-1]);
    --L->m_apistack.top;
    HksObject* const top = L->m_apistack.top;
    *top = value;
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x276de80
inline void*hksi_lua_touserdata(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return nullptr;
    return hks_obj_touserdata(object);
}

// Linux XP2 RVA 0x276df50
inline void*hks_obj_touserdata(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    if (type == TUSERDATA) return object->v.userData->getData();
    if (type == TLIGHTUSERDATA) return object->v.ptr;
    return nullptr;
}

// Linux XP2 RVA 0x276df70
inline void* hks::UserData::getData() {
    return m_data;
}

// Linux XP2 RVA 0x276df80
inline void hksi_lua_settop(lua_State* L, int index) {
    if (index >= 0) {
        HksObject* top = L->m_apistack.top;
        HksObject* const newTop = L->m_apistack.base + index;
        while (top < newTop) {
            top->t = TNIL;
            ++top;
        }
        L->m_apistack.top = newTop;
    } else {
        L->m_apistack.top += index + 1;
    }
}

// Linux XP2 RVA 0x276e590
inline lua_Integer hksi_lua_tointeger(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return static_cast<lua_Integer>(hks_obj_tonumber(L, object));
}

// Linux XP2 RVA 0x276ef80
inline void hksi_lua_pushboolean(lua_State* L, int value) {
    HksObject* const top = L->m_apistack.top;
    hks_obj_newboolean(value, top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x276efb0
inline void hks_obj_newboolean(int value, HksObject* object) {
    object->v.boolean = value != 0;
    object->t = TBOOLEAN;
}

// Linux XP2 RVA 0x276fe50
inline int hksi_lua_isnil(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_isnil(object);
}

// Linux XP2 RVA 0x276ff20
inline int hks_obj_isnil(const HksObject* object) {
    return (object->t & TYPE_MASK) == TNIL;
}

// Linux XP2 RVA 0x276fff0
inline void hksi_lua_getglobal(lua_State* L, const char* name) {
    hksi_lua_getfield(L, LUA_GLOBALSINDEX, name);
}

// Linux XP2 RVA 0x2770000
inline void hksi_lua_rawset(lua_State* L, int index) {
    hks_obj_rawset(L, GetObject(L, index), L->m_apistack.top - 2, L->m_apistack.top - 1);
    popref_(L, 2);
}

// Linux XP2 RVA 0x27700c0
inline int hksi_lua_setmetatable(lua_State* L, int index) {
    HksObject* object;
    HksObject*& top_ = L->m_apistack.top;
    if (LookUp(L, index, object)) {
        hks_obj_setmetatable(L, object, top_ - 1);
        hksi_lua_pop(L, 1);
    }
    return 1;
}

// Linux XP2 RVA 0x27701a0
inline void hksi_lua_pushvalue(lua_State* L, int index) {
    const HksObject* const value = GetObject(L, index);
    HksObject* const top = L->m_apistack.top;
    *top = *value;
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x2770250
inline void hksi_lua_setglobal(lua_State* L, const char* name) {
    hksi_lua_setfield(L, LUA_GLOBALSINDEX, name);
}

// Linux XP2 RVA 0x2770260
inline void hksi_lua_rawget(lua_State* L, int index) {
    hks_obj_rawget(L, GetObject(L, index), L->m_apistack.top - 1, L->m_apistack.top - 1);
}

// Linux XP2 RVA 0x2770310
inline void hksi_lua_pushlightuserdata(lua_State* L, void* pointer) {
    HksObject* const top = L->m_apistack.top;
    hks_obj_newlightuserdata(pointer, top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x2770340
inline void hks_obj_newlightuserdata(void* pointer, HksObject* object) {
    object->v.ptr = pointer;
    object->t = TLIGHTUSERDATA;
}

// Linux XP2 RVA 0x2770350
inline void hksi_lua_remove(lua_State* L, int index) {
    HksObject* const top = L->m_apistack.top;
    if (index > 0) {
        index -= static_cast<int>(top - L->m_apistack.base);
        --index;
    }
    for (; index < 0; ++index) top[index] = top[index + 1];
    L->m_apistack.top = top - 1;
}

// Linux XP2 RVA 0x2770860
inline int hksi_lua_isnumber(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_isnumber(L, object);
}

// Linux XP2 RVA 0x2773b50
inline int hksi_lua_isstring(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_isstring(object);
}

// Linux XP2 RVA 0x2773c20
inline int hks_obj_isstring(const HksObject* object) {
    switch (object->t & TYPE_MASK) {
    case TNUMBER:
    case TSTRING: return 1;
    default: return 0;
    }
}

// Linux XP2 RVA 0x2773c40
inline const char*hksi_lua_tostring(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return nullptr;
    return hks_obj_tolstring(L, object, nullptr);
}

// Linux XP2 RVA 0x2773d10
inline void hksi_lua_pushnumber(lua_State* L, lua_Number value) {
    HksObject* const top = L->m_apistack.top;
    hks_obj_newnumber(value, top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x2773d40
inline void hks_obj_newnumber(lua_Number value, HksObject* object) {
    object->v.number = value;
    object->t = TNUMBER;
}

// Linux XP2 RVA 0x2773d50
inline int hksi_lua_toboolean(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return ToBoolean(object);
}

// Linux XP2 RVA 0x27755b0
inline int hksi_lua_istable(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_istable(object);
}

// Linux XP2 RVA 0x2775680
inline int hks_obj_istable(const HksObject* object) {
    switch (object->t & TYPE_MASK) {
    case TTABLE:
    case TSTRUCT: return 1;
    default: return 0;
    }
}

// Linux XP2 RVA 0x27756a0
inline int hksi_lua_isboolean(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_isboolean(object);
}

// Linux XP2 RVA 0x2775770
inline int hks_obj_isboolean(const HksObject* object) {
    return (object->t & TYPE_MASK) == TBOOLEAN;
}

// Linux XP2 RVA 0x278af90
inline void hksi_lua_rawgeti(lua_State* L, int index, int position) {
    const HksObject* const table = GetObject(L, index);
    HksObject* const top = L->m_apistack.top;
    hks_obj_rawgeti(L, table, position, top);
    L->m_apistack.top = top + 1;
}

// Linux XP2 RVA 0x279e840
inline std::size_t hksi_lua_objlen(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_objlen(L, object);
}

// Linux XP2 RVA 0x27a19d0
inline lua_Number hksi_lua_tonumber(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0.0;
    return hks_obj_tonumber(L, object);
}

// Linux XP2 RVA 0x2d023e0
inline int hksi_lua_isfunction(lua_State* L, int index) {
    HksObject* object;
    if (!LookUp(L, index, object)) return 0;
    return hks_obj_isfunction(object);
}

// Linux XP2 RVA 0x2d024b0
inline int hks_obj_isfunction(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    return type == TIFUNCTION || type == TCFUNCTION;
}

// Linux XP2 RVA 0x2d024e0
inline int hksi_lua_next(lua_State* L, int index) {
    const HksObject* const table = GetObject(L, index);
    HksObject* const top = L->m_apistack.top;
    hks_obj_next(L, table, top - 1, top);
    L->m_apistack.top = top + 1;
    if ((top[-1].t & TYPE_MASK) != TNIL) return 1;
    hksi_lua_pop(L, 2);
    return 0;
}

// Linux XP2 RVA 0x276d550
inline void lua_setfield(lua_State* L, int index, const char* name) {
    hksi_lua_setfield(L, index, name);
}

// Linux XP2 RVA 0x276d690
inline void lua_pushinteger(lua_State* L, lua_Integer value) {
    hksi_lua_pushinteger(L, value);
}

// Linux XP2 RVA 0x276d6b0
inline void lua_rawseti(lua_State* L, int index, int position) {
    hksi_lua_rawseti(L, index, position);
}

// Linux XP2 RVA 0x276dc40
inline int lua_gettop(lua_State* L) {
    return hksi_lua_gettop(L);
}

// Linux XP2 RVA 0x276dc60
inline int lua_type(lua_State* L, int index) {
    return hksi_lua_type(L, index);
}

// Linux XP2 RVA 0x276dc70
inline void lua_getfield(lua_State* L, int index, const char* name) {
    hksi_lua_getfield(L, index, name);
}

// Linux XP2 RVA 0x276dc80
inline void*lua_touserdata(lua_State* L, int index) {
    return hksi_lua_touserdata(L, index);
}

// Linux XP2 RVA 0x276dc90
inline void lua_settop(lua_State* L, int index) {
    hksi_lua_settop(L, index);
}

// Linux XP2 RVA 0x276e4b0
inline void lua_pushstring(lua_State* L, const char* text) {
    hksi_lua_pushstring(L, text);
}

// Linux XP2 RVA 0x276e580
inline lua_Integer lua_tointeger(lua_State* L, int index) {
    return hksi_lua_tointeger(L, index);
}

// Linux XP2 RVA 0x276ef10
inline void lua_pushboolean(lua_State* L, int value) {
    hksi_lua_pushboolean(L, value);
}

// Linux XP2 RVA 0x276f990
inline int lua_isnil(lua_State* L, int index) {
    return hksi_lua_isnil(L, index);
}

// Linux XP2 RVA 0x276ff40
inline void lua_getglobal(lua_State* L, const char* name) {
    hksi_lua_getglobal(L, name);
}

// Linux XP2 RVA 0x276ff60
inline void lua_pop(lua_State* L, int count) {
    hksi_lua_pop(L, count);
}

// Linux XP2 RVA 0x276ff70
inline void lua_rawset(lua_State* L, int index) {
    hksi_lua_rawset(L, index);
}

// Linux XP2 RVA 0x276ff80
inline int lua_setmetatable(lua_State* L, int index) {
    return hksi_lua_setmetatable(L, index);
}

// Linux XP2 RVA 0x276ff90
inline void lua_pushvalue(lua_State* L, int index) {
    hksi_lua_pushvalue(L, index);
}

// Linux XP2 RVA 0x276ffa0
inline void lua_setglobal(lua_State* L, const char* name) {
    hksi_lua_setglobal(L, name);
}

// Linux XP2 RVA 0x276ffb0
inline void lua_rawget(lua_State* L, int index) {
    hksi_lua_rawget(L, index);
}

// Linux XP2 RVA 0x276ffc0
inline void lua_pushlightuserdata(lua_State* L, void* pointer) {
    hksi_lua_pushlightuserdata(L, pointer);
}

// Linux XP2 RVA 0x276ffd0
inline void lua_remove(lua_State* L, int index) {
    hksi_lua_remove(L, index);
}

// Linux XP2 RVA 0x276ffe0
inline void lua_pushnil(lua_State* L) {
    hksi_lua_pushnil(L);
}

// Linux XP2 RVA 0x2770850
inline int lua_isnumber(lua_State* L, int index) {
    return hksi_lua_isnumber(L, index);
}

// Linux XP2 RVA 0x2773810
inline int lua_isstring(lua_State* L, int index) {
    return hksi_lua_isstring(L, index);
}

// Linux XP2 RVA 0x2773820
inline const char*lua_tostring(lua_State* L, int index) {
    return hksi_lua_tostring(L, index);
}

// Linux XP2 RVA 0x2773830
inline void lua_pushnumber(lua_State* L, lua_Number value) {
    hksi_lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x2773840
inline bool lua_toboolean(lua_State* L, int index) {
    return hksi_lua_toboolean(L, index) != 0;
}

// Linux XP2 RVA 0x27754a0
inline int lua_istable(lua_State* L, int index) {
    return hksi_lua_istable(L, index);
}

// Linux XP2 RVA 0x27754b0
inline int lua_isboolean(lua_State* L, int index) {
    return hksi_lua_isboolean(L, index);
}

// Linux XP2 RVA 0x278a420
inline void lua_rawgeti(lua_State* L, int index, int position) {
    hksi_lua_rawgeti(L, index, position);
}

// Linux XP2 RVA 0x279b5b0
inline std::size_t lua_objlen(lua_State* L, int index) {
    return hksi_lua_objlen(L, index);
}

// Linux XP2 RVA 0x27a19c0
inline lua_Number lua_tonumber(lua_State* L, int index) {
    return hksi_lua_tonumber(L, index);
}

// Linux XP2 RVA 0x2cc9c50
inline void lua_pushlstring(lua_State* L, const char* text, std::size_t length) {
    hksi_lua_pushlstring(L, text, length);
}

// Linux XP2 RVA 0x2d023d0
inline int lua_isfunction(lua_State* L, int index) {
    return hksi_lua_isfunction(L, index);
}

// Linux XP2 RVA 0x2d024d0
inline int lua_next(lua_State* L, int index) {
    return hksi_lua_next(L, index);
}
