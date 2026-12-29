#include "CivTech/Libs/Lua/Lua_Common.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

#ifdef _MSC_VER
#include "CivTech/SDKSources/HavokScript/source/lua.h"

namespace Lua {

bool Value::Valid() const {
    return m_pkLuaState && m_iRef != NO_REFERENCE;
}

bool Value::Push() const {
    if (!Valid()) return false;

    Details::LockAccess();
    if (m_pkLuaState->m_apistack.top + 1 > m_pkLuaState->m_apistack.alloc_top)
        m_pkLuaState->m_callStack.growApiStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, LUA_REGISTRYINDEX, m_iRef);
    Details::UnlockAccess();
    return true;
}

Type Value::GetType() const {
    if (!Valid()) return TYPE_NONE;

    Details::LockAccess();
    if (m_pkLuaState->m_apistack.top + 1 > m_pkLuaState->m_apistack.alloc_top)
        m_pkLuaState->m_callStack.growApiStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, LUA_REGISTRYINDEX, m_iRef);
    Type type = static_cast<Type>(lua_type(m_pkLuaState, -1));
    lua_pop(m_pkLuaState, 1);
    Details::UnlockAccess();
    return type;
}

bool Table::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* state = m_kLuaVal.GetLuaState();
        if (lua_istable(state, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(state, 1);
    }
    Details::UnlockAccess();
    return false;
}

bool String::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* state = m_kLuaVal.GetLuaState();
        if (lua_isstring(state, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(state, 1);
    }
    Details::UnlockAccess();
    return false;
}

} // namespace Lua
#endif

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

} // namespace Lua

namespace Lua {

// Linux Civ6 VA 0x3bf8820
Table Table::Create(lua_State* L, unsigned int arraySize, unsigned int fieldCount) {
    Details::LockAccess();
    CheckStack(L, 1);
    lua_createtable(L, arraySize, fieldCount);
    Table table(L, -1);
    lua_pop(L, 1);
    Details::UnlockAccess();
    return table;
}

// Linux Civ6 VA 0x3bf88b0
bool Table::Valid() const {
    Details::LockAccess();
    bool valid = false;
    if (m_kLuaVal.Push()) {
        lua_State* const L = m_kLuaVal.GetLuaState();
        valid = lua_istable(L, -1) != 0;
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return valid;
}

// Linux Civ6 VA 0x3bf3710
int Table::GetRef() const { return m_kLuaVal.GetRef(); }

// Linux Civ6 VA 0x3bf8d10
const Value Table::GetField(const Value& key) const {
    lua_State* const L = m_kLuaVal.GetLuaState();
    Value field;
    Details::LockAccess();
    if (L != key.GetLuaState()) {
        Details::Error("Key sent to Lua::Table::GetField belongs to a different lua state");
    } else if (Push()) {
        if (key.Push()) {
            if (lua_isnil(L, -1)) {
                lua_pop(L, 1);
                Details::Error("nil key sent to Lua::Table::GetField");
            } else {
                lua_rawget(L, -2);
                field.Set(L, -1);
                lua_pop(L, 1);
            }
        } else {
            Details::Error("Invalid key sent to Lua::Table::GetField");
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return field;
}

// Linux Civ6 VA 0x3bf9810
const bool Table::operator==(const Table& other) const { return m_kLuaVal == other.m_kLuaVal; }

// Linux Civ6 VA 0x3bf9160
Table::iterator Table::begin() const {
    iterator first;
    first.m_pkTable = this;
    Details::LockAccess();
    if (Push()) {
        lua_State* const L = GetLuaState();
        CheckStack(L, 2);
        lua_pushnil(L);
        if (lua_next(L, -2)) {
            first.m_kPos.first.Set(L, -2);
            first.m_kPos.second.Set(L, -1);
            lua_pop(L, 2);
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return first;
}

// Linux Civ6 VA 0x3bf9230
Table::iterator Table::end() const {
    iterator last;
    last.m_pkTable = this;
    return last;
}

// Linux Civ6 VA 0x3bf8fe0
Table::iterator::iterator() : m_pkTable(nullptr) {}

// Linux Civ6 VA 0x3bf9030
const bool Table::iterator::operator==(const iterator& other) const {
    if (m_pkTable && other.m_pkTable) return *m_pkTable == *other.m_pkTable && m_kPos.first == other.m_kPos.first;
    return m_pkTable == other.m_pkTable;
}

// Linux Civ6 VA 0x3bf9080
void Table::iterator::Advance() {
    Details::LockAccess();
    if (m_pkTable && m_pkTable->Push()) {
        lua_State* const L = m_pkTable->GetLuaState();
        CheckStack(L, 2);
        if (m_kPos.first.Push() && lua_next(L, -2)) {
            m_kPos.first.Set(L, -2);
            m_kPos.second.Set(L, -1);
            lua_pop(L, 2);
        } else {
            m_kPos.first.Clear();
            m_kPos.second.Clear();
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
}

} // namespace Lua
