struct lua_State;
__declspec(dllexport) int lua_equal(lua_State*, int, int);
__declspec(dllexport) inline void hksi_lua_insert(lua_State*, int);

#include "CivTech/SDKSources/HavokScript/source/lua.h"

// XP2 supplies these stack operations. HavokScript handles the underlying objects.
int hks_obj_equal(lua_State*, const HksObject*, const HksObject*);
int hks_obj_lessthan(lua_State*, const HksObject*, const HksObject*);
int hks_obj_rawequal(lua_State*, const HksObject*, const HksObject*);
void hks_obj_getfenv(lua_State*, const HksObject*, HksObject*);
int hks_obj_setfenv(lua_State*, const HksObject*, const HksObject*);
int hks_obj_getmetatable(lua_State*, const HksObject*, HksObject*);
HksObject hks_obj_gettable(lua_State*, HksObject, const HksObject*);
HksObject hks_obj_rawget_array(lua_State*, const HksObject*, int);
void hks_obj_rawset_array(lua_State*, const HksObject*, int, const HksObject*);
std::size_t hks_obj_rawlength(lua_State*, const HksObject*);
void hks_obj_gc_write_barrier(lua_State*, hks::ChunkHeader*, const HksObject*);
int hksi_lua_error(lua_State*);

// Clear the result for all invalid indices, including zero. Comparison
// evaluates both lookups before deciding whether to call the host.
static __forceinline HksObject* CheckedSlot(lua_State* L, int index, int& missing) {
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            HksObject* slot = L->m_apistack.base + index - 1;
            if (slot < L->m_apistack.top) {
                missing = 0;
                return slot;
            }
            missing = 1;
            return nullptr;
        } else if (index < 0) {
            HksObject* slot = L->m_apistack.top + index;
            if (slot >= L->m_apistack.base) {
                missing = 0;
                return slot;
            }
            missing = 1;
            return nullptr;
        }
        missing = 1;
        return nullptr;
    }
    missing = 0;
    return GetPseudoObject(L, index);
}

static __forceinline bool LookupSlot(lua_State* L, int index, HksObject*& obj) {
    int missing;
    obj = CheckedSlot(L, index, missing);
    return !missing;
}

__declspec(dllexport) void* hksi_hks_getcontext(lua_State* L) { return L->m_context; }
__declspec(dllexport) void hksi_hks_setcontext(lua_State* L, void* context) { L->m_context = context; }
__declspec(dllexport) void* hks_getcontext(lua_State* L) { return hksi_hks_getcontext(L); }
__declspec(dllexport) void hks_setcontext(lua_State* L, void* context) { hksi_hks_setcontext(L, context); }

__declspec(dllexport) int hksi_hks_isstruct(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return 0;
    return (obj->t & TYPE_MASK) == TSTRUCT;
}

// Windows XP2 RVA 0x98d200. Userdata carries a header before the payload.
const void* hks_obj_topointer(const HksObject* obj) {
    switch (static_cast<int>(obj->t & TYPE_MASK)) {
    case TLIGHTUSERDATA:
    case TUSERDATA:
        return hks_obj_touserdata(obj);
    case TTABLE:
    case TTHREAD:
    case TIFUNCTION:
    case TCFUNCTION:
    case TSTRUCT:
        return obj->v.ptr;
    default:
        return nullptr;
    }
}

template<int (*compare)(lua_State*, const HksObject*, const HksObject*)>
static __forceinline int CompareObjects(lua_State* L, int left, int right) {
    int missingLeft, missingRight;
    auto* a = CheckedSlot(L, left, missingLeft);
    auto* b = CheckedSlot(L, right, missingRight);
    if (missingLeft || missingRight) return 0;
    return compare(L, a, b);
}

__declspec(dllexport) int hksi_lua_equal(lua_State* L, int left, int right) {
    return CompareObjects<hks_obj_equal>(L, left, right);
}

__declspec(dllexport) int hksi_lua_lessthan(lua_State* L, int left, int right) {
    return CompareObjects<hks_obj_lessthan>(L, left, right);
}

__declspec(dllexport) int hksi_lua_rawequal(lua_State* L, int left, int right) {
    return CompareObjects<hks_obj_rawequal>(L, left, right);
}

__declspec(dllexport) void hksi_lua_getfenv(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) {
        hksi_lua_pushnil(L);
        return;
    }
    HksObject* const top = L->m_apistack.top;
    hks_obj_getfenv(L, obj, top);
    L->m_apistack.top = top + 1;
}

__declspec(dllexport) int hksi_lua_getmetatable(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return 0;
    HksObject* const top = L->m_apistack.top;
    if (hks_obj_getmetatable(L, obj, top)) {
        L->m_apistack.top = top + 1;
        return 1;
    }
    return 0;
}

__declspec(dllexport) void hksi_lua_gettable(lua_State* L, int index) {
    const HksObject* table = GetObject(L, index);
    L->m_apistack.top[-1] = hks_obj_gettable(L, *table, L->m_apistack.top - 1);
}

__declspec(dllexport) int hksi_lua_iscfunction(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return 0;
    return (obj->t & TYPE_MASK) == TCFUNCTION;
}

__declspec(dllexport) int hksi_lua_isuserdata(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return 0;
    const auto type = obj->t & TYPE_MASK;
    return type == TUSERDATA || type == TLIGHTUSERDATA;
}

__declspec(dllexport) void* hksi_lua_rawget_array_lud(lua_State* L, int index, int key) {
    const HksObject value = hks_obj_rawget_array(L, GetObject(L, index), key);
    if ((value.t & TYPE_MASK) == TLIGHTUSERDATA) return value.v.ptr;
    return nullptr;
}

__declspec(dllexport) std::size_t hksi_lua_rawlength(lua_State* L, int index) {
    return hks_obj_rawlength(L, GetObject(L, index));
}

__declspec(dllexport) void hksi_lua_rawset_array(lua_State* L, int index, int key) {
    hks_obj_rawset_array(L, GetObject(L, index), key, L->m_apistack.top - 1);
    hksi_lua_pop(L, 1);
}

__declspec(dllexport) void hksi_lua_rawset_array_lud(lua_State* L, int index, int key, void* ptr) {
    const auto* table = GetObject(L, index);
    HksObject value;
    hks_obj_newlightuserdata(ptr, &value);
    hks_obj_rawset_array(L, table, key, &value);
}

inline hksInt32 hks::CallStack::getLevel() const {
    return static_cast<hksInt32>(m_current - m_records);
}

__declspec(dllexport) void hksi_lua_replace(lua_State* L, int index) {
    if (index == LUA_ENVIRONINDEX && L->m_callStack.getLevel() < 0) {
        hksi_lua_pushstring(L, "no calling environment");
        hksi_lua_error(L);
    }
    HksObject* dst = GetObject(L, index);
    HksObject* value = L->m_apistack.top - 1;
    *dst = *value;
    // A pseudo-index writes into an object owned by the garbage collector.
    if (index <= LUA_REGISTRYINDEX) {
        if (index == LUA_REGISTRYINDEX) {
            hks_obj_gc_write_barrier(L, L->m_global->m_root, value);
        } else if (index == LUA_GLOBALSINDEX) {
            hks_obj_gc_write_barrier(L, L, value);
        } else if (index == LUA_ENVIRONINDEX) {
            auto* closure = L->m_apistack.base[-1].v.cClosure;
            closure->m_env = value->v.table;
            hks_obj_gc_write_barrier(L, closure, value);
        } else {
            hks_obj_gc_write_barrier(L, L->m_apistack.base[-1].v.cClosure, value);
        }
    }
    L->m_apistack.top = value;
}

__declspec(dllexport) int hksi_lua_setfenv(lua_State* L, int index) {
    HksObject* obj;
    const int result = LookupSlot(L, index, obj)
        ? hks_obj_setfenv(L, obj, L->m_apistack.top - 1) : 0;
    hksi_lua_pop(L, 1);
    return result;
}

__declspec(dllexport) lua_CFunction hksi_lua_tocfunction(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return nullptr;
    if ((obj->t & TYPE_MASK) == TCFUNCTION) return obj->v.cClosure->m_function;
    return nullptr;
}

__declspec(dllexport) const char* hksi_lua_tolstring(lua_State* L, int index, std::size_t* len) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return nullptr;
    return hks_obj_tolstring(L, obj, len);
}

__declspec(dllexport) const void* hksi_lua_topointer(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return nullptr;
    return hks_obj_topointer(obj);
}

__declspec(dllexport) lua_State* hksi_lua_tothread(lua_State* L, int index) {
    HksObject* obj;
    if (!LookupSlot(L, index, obj)) return nullptr;
    return (obj->t & TYPE_MASK) == TTHREAD ? obj->v.thread : nullptr;
}

__declspec(dllexport) int hksi_lua_pushthread(lua_State* L) {
    auto* top = L->m_apistack.top;
    top->v.thread = L;
    top->t = TTHREAD;
    const int mainThread = L->m_global->m_root == L;
    L->m_apistack.top = top + 1;
    return mainThread;
}

__declspec(dllexport) int hks_isstruct(lua_State* L, int i) { return hksi_hks_isstruct(L, i); }
__declspec(dllexport) int lua_equal(lua_State* L, int a, int b) { return hksi_lua_equal(L, a, b); }
__declspec(dllexport) void lua_getfenv(lua_State* L, int i) { hksi_lua_getfenv(L, i); }
__declspec(dllexport) int lua_getmetatable(lua_State* L, int i) { return hksi_lua_getmetatable(L, i); }
__declspec(dllexport) void lua_gettable(lua_State* L, int i) { hksi_lua_gettable(L, i); }

__declspec(dllexport) void lua_insert(lua_State* L, int index) { hksi_lua_insert(L, index); }
__declspec(dllexport) int lua_iscfunction(lua_State* L, int i) { return hksi_lua_iscfunction(L, i); }
__declspec(dllexport) int lua_isuserdata(lua_State* L, int i) { return hksi_lua_isuserdata(L, i); }
__declspec(dllexport) int lua_lessthan(lua_State* L, int a, int b) { return hksi_lua_lessthan(L, a, b); }
__declspec(dllexport) int lua_pushthread(lua_State* L) { return hksi_lua_pushthread(L); }
__declspec(dllexport) int lua_rawequal(lua_State* L, int a, int b) { return hksi_lua_rawequal(L, a, b); }
__declspec(dllexport) void lua_replace(lua_State* L, int i) { hksi_lua_replace(L, i); }
__declspec(dllexport) int lua_setfenv(lua_State* L, int i) { return hksi_lua_setfenv(L, i); }
__declspec(dllexport) lua_CFunction lua_tocfunction(lua_State* L, int i) { return hksi_lua_tocfunction(L, i); }
__declspec(dllexport) const char* lua_tolstring(lua_State* L, int i, std::size_t* len) { return hksi_lua_tolstring(L, i, len); }
__declspec(dllexport) const void* lua_topointer(lua_State* L, int i) { return hksi_lua_topointer(L, i); }
__declspec(dllexport) lua_State* lua_tothread(lua_State* L, int i) { return hksi_lua_tothread(L, i); }
