#include "Lua/Host.hpp"

namespace Lua {

// Linux Civ6 VA 0x3bf7af0
Value::Value() : m_pkLuaState(nullptr), m_iRef(NO_REFERENCE) {}

// Linux Civ6 VA 0x3bf7b00
Value::Value(const Value& other) : m_pkLuaState(other.m_pkLuaState), m_iRef(NO_REFERENCE) {
    if (other.Valid()) {
        Details::LockAccess();
        CheckStack(m_pkLuaState, 1);
        lua_rawgeti(m_pkLuaState, REGISTRY, other.m_iRef);
        m_iRef = luaL_ref(m_pkLuaState, REGISTRY);
        Details::UnlockAccess();
    }
}

// Linux Civ6 VA 0x3bf7bb0
Value::Value(lua_State* L, int index) : m_pkLuaState(L), m_iRef(NO_REFERENCE) {
    Details::LockAccess();
    CheckStack(m_pkLuaState, 1);
    lua_pushvalue(m_pkLuaState, index);
    m_iRef = luaL_ref(m_pkLuaState, REGISTRY);
    Details::UnlockAccess();
}

// Linux Civ6 VA 0x3bf7c60
Value::~Value() { Unref(); }

// Linux Civ6 VA 0x3bf7c70
void Value::Unref() {
    if (Valid()) {
        Details::LockAccess();
        luaL_unref(m_pkLuaState, REGISTRY, m_iRef);
        Details::UnlockAccess();
    }
    m_pkLuaState = nullptr;
    m_iRef = NO_REFERENCE;
}

// Linux Civ6 VA 0x3bf7cd0
const Value& Value::operator=(const Value& other) {
    Unref();
    m_pkLuaState = other.m_pkLuaState;
    if (other.Valid()) {
        Details::LockAccess();
        CheckStack(m_pkLuaState, 1);
        lua_rawgeti(m_pkLuaState, REGISTRY, other.m_iRef);
        m_iRef = luaL_ref(m_pkLuaState, REGISTRY);
        Details::UnlockAccess();
    }
    return *this;
}

// Linux Civ6 VA 0x3bf7d50
void Value::Set(lua_State* L, int index) {
    Unref();
    if (L) {
        Details::LockAccess();
        m_pkLuaState = L;
        CheckStack(L, 1);
        lua_pushvalue(L, index);
        m_iRef = luaL_ref(L, REGISTRY);
        Details::UnlockAccess();
    }
}

// Linux Civ6 VA 0x36f2150
void Value::Clear() { Unref(); }

// Linux Civ6 VA 0x3b0b420
bool Value::Valid() const { return m_pkLuaState && m_iRef != NO_REFERENCE; }

// Linux Civ6 VA 0x3bf3700
int Value::GetRef() const { return m_iRef; }

// Linux Civ6 VA 0x3bf7e30
const bool Value::operator==(const Value& other) const {
    if (m_pkLuaState != other.m_pkLuaState) return false;
    if (!m_pkLuaState) return true;
    if (m_iRef == NO_REFERENCE) return other.m_iRef == NO_REFERENCE;
    Details::LockAccess();
    CheckStack(m_pkLuaState, 2);
    lua_rawgeti(m_pkLuaState, REGISTRY, m_iRef);
    lua_rawgeti(m_pkLuaState, REGISTRY, other.m_iRef);
    const bool equal = lua_equal(m_pkLuaState, -1, -2) == 1;
    lua_pop(m_pkLuaState, 2);
    Details::UnlockAccess();
    return equal;
}

// Linux Civ6 VA 0x3bf7ee0
bool Value::Push() const {
    if (!Valid()) return false;
    Details::LockAccess();
    CheckStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, REGISTRY, m_iRef);
    Details::UnlockAccess();
    return true;
}

// Linux Civ6 VA 0x3bf7f30
Type Value::GetType() const {
    if (!Valid()) return static_cast<Type>(-1);
    Details::LockAccess();
    CheckStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, REGISTRY, m_iRef);
    const int type = lua_type(m_pkLuaState, -1);
    lua_pop(m_pkLuaState, 1);
    Details::UnlockAccess();
    return static_cast<Type>(type);
}

// Linux Civ6 VA 0x3bf8050
bool Value::IsNil() const {
    Details::LockAccess();
    if (Push()) {
        const bool nil = lua_isnil(m_pkLuaState, -1) != 0;
        lua_pop(m_pkLuaState, 1);
        Details::UnlockAccess();
        return nil;
    }
    Details::UnlockAccess();
    return true;
}

// Linux Civ6 VA 0x3bf80a0
String Value::ToString() const {
    String text;
    if (m_pkLuaState) {
        Details::LockAccess();
        CheckStack(m_pkLuaState, 1);
        lua_getglobal(m_pkLuaState, "tostring");
        if (Push()) {
            if (Details::CallWithErrorHandling(m_pkLuaState, 1, 1)) {
                text.Set(m_pkLuaState, -1);
                lua_pop(m_pkLuaState, 1);
            }
        } else {
            lua_pop(m_pkLuaState, 1);
        }
        Details::UnlockAccess();
    }
    return text;
}

// Linux Civ6 VA 0x36f1ad0
String::String() {}

// Linux Civ6 VA 0x3283560
String::~String() {}

// Linux Civ6 VA 0x3bf9770
void String::Set(lua_State* L, int index) { m_kLuaVal.Set(L, index); }

// Linux Civ6 VA 0x3bf8220
const char* String::c_str() const {
    const char* text = "";
    Details::LockAccess();
    if (Push()) {
        lua_State* const L = m_kLuaVal.GetLuaState();
        text = lua_tostring(L, -1);
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return text;
}

// Linux Civ6 VA 0x3bf8280
bool String::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* const L = m_kLuaVal.GetLuaState();
        if (lua_isstring(L, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return false;
}

} // namespace Lua
