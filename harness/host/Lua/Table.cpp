#include "Lua/Host.hpp"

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

// Linux Civ6 VA 0x3bf8910
bool Table::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* const L = m_kLuaVal.GetLuaState();
        if (lua_istable(L, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
    return false;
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
