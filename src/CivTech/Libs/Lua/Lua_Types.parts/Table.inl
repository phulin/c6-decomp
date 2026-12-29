#pragma once

#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Value.inl"
#include "CivTech/Libs/Lua/Lua_Common.parts/Push.inl"

namespace Lua {

// Linux XP2 RVA 0x2775530
inline Table::Table(const Table& other) : m_kLuaVal(other.m_kLuaVal) {}

// Linux XP2 RVA 0x27b3f30
inline Table::Table(const Value& value) : m_kLuaVal(value) {}

// Linux XP2 RVA 0x2ccc4c0
inline const Table& Table::operator=(const Table& other) {
    m_kLuaVal = other.m_kLuaVal;
    return *this;
}

// Linux XP2 RVA 0x27b3c60
inline bool Table::Field::Exists() const {
    return !m_kTable.GetField(m_kKey).IsNil();
}

// Linux XP2 RVA 0x27b3e30
inline Type Table::Field::GetType() const {
    return m_kTable.GetField(m_kKey).GetType();
}

// Linux XP2 RVA 0x2779560
inline Table::Table(lua_State* L, int iStackIndex) : m_kLuaVal(L, iStackIndex) {}

// Linux XP2 RVA 0x2775850
inline lua_State* Table::GetLuaState() const {
    return m_kLuaVal.GetLuaState();
}

// Linux XP2 RVA 0x27754d0
// Linux XP2 RVA 0x2785eb0
// Linux XP2 RVA 0x278b810
template<class Key>
Table::Field Table::operator[](Key key) {
    return Field(*this, key);
}

// Linux XP2 RVA 0x2775790
// Linux XP2 RVA 0x27861f0
// Linux XP2 RVA 0x278b840
template<class Key>
Table::Field::Field(const Table& table, Key key) : m_kTable(const_cast<Table&>(table)) {
    Details::LockAccess();
    if (auto* L = table.GetLuaState()) {
        using Analog = Details::LuaAnalog_<Key>;
        auto converted = Details::ToLuaAnalog<Analog>::Convert(key);
        if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 1);
        Details::Push(L, static_cast<Analog>(converted));
        m_kKey.Set(L, -1);
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
}

// Linux XP2 RVA 0x27754e0
// Linux XP2 RVA 0x2775540
// Linux XP2 RVA 0x2779760
// Linux XP2 RVA 0x2785ec0
// Linux XP2 RVA 0x2785ee0
// Linux XP2 RVA 0x2785f50
// Linux XP2 RVA 0x2785f70
// Linux XP2 RVA 0x278b820
// Linux XP2 RVA 0x2796e00
// Linux XP2 RVA 0x27b3b40
// Linux XP2 RVA 0x27ba7f0
// Linux XP2 RVA 0x27ba820
// Linux XP2 RVA 0x27ba8e0
// Linux XP2 RVA 0x2cbeb60
template<class T>
const Table::Field& Table::Field::operator=(T value) {
    m_kTable.SetField(m_kKey, value);
    return *this;
}

// Linux XP2 RVA 0x2779780
// Linux XP2 RVA 0x277eae0
// Linux XP2 RVA 0x277eeb0
// Linux XP2 RVA 0x2796040
// Linux XP2 RVA 0x27ac7e0
// Linux XP2 RVA 0x2ccc410
template<class T>
void Table::SetField(int index, T value) {
    Details::LockAccess();
    if (Push()) {
        auto* L = m_kLuaVal.GetLuaState();
        using Analog = Details::LuaAnalog_<T>;
        Analog converted = Details::ToLuaAnalog<Analog>::Convert(value);
        if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 1);
        C6If(std::is_enum<Analog>(),
            [&](auto id) { Details::Push(L, static_cast<int>(id(converted))); },
            [&](auto id) { Details::Push(L, id(converted)); });
        lua_rawseti(L, -2, index);
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
}

// Linux XP2 RVA 0x2775880
// Linux XP2 RVA 0x2775980
// Linux XP2 RVA 0x2779b50
// Linux XP2 RVA 0x27862c0
// Linux XP2 RVA 0x27863c0
// Linux XP2 RVA 0x27864c0
// Linux XP2 RVA 0x27865c0
// Linux XP2 RVA 0x278b8f0
// Linux XP2 RVA 0x2796e20
// Linux XP2 RVA 0x27b41c0
// Linux XP2 RVA 0x27ba9e0
// Linux XP2 RVA 0x27baae0
// Linux XP2 RVA 0x27babe0
// Linux XP2 RVA 0x2cbeb80
template<class T>
void Table::SetField(const Value& key, T value) {
    Details::LockAccess();
    auto* L = m_kLuaVal.GetLuaState();
    if (L != key.GetLuaState()) {
        Details::Error("Key sent to Lua::Table::SetField belongs to a different lua state");
    } else if (Push()) {
        if (!key.Push()) {
            Details::Error("Invalid key sent to Lua::Table::SetField");
        } else if (lua_isnil(L, -1)) {
            lua_pop(L, 1);
            Details::Error("nil key sent to Lua::Table::SetField");
        } else {
            using Analog = Details::LuaAnalog_<T>;
            Analog converted = Details::ToLuaAnalog<Analog>::Convert(value);
            if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
                L->m_callStack.growApiStack(L, 1);
            C6If(std::is_enum<Analog>(),
                [&](auto id) { Details::Push(L, static_cast<int>(id(converted))); },
                [&](auto id) { Details::Push(L, id(converted)); });
            lua_rawset(L, -3);
        }
        lua_pop(L, 1);
    }
    Details::UnlockAccess();
}

// Linux XP2 RVA 0x27b3cb0
// Linux XP2 RVA 0x27b3e80
// Linux XP2 RVA 0x2ce88a0
// Linux XP2 RVA 0x2ce88f0
template<class T>
Table::Field::operator T() const {
    return m_kTable.GetField(m_kKey);
}

// Linux XP2 RVA 0x27a0f90
inline const bool Table::iterator::operator!=(const iterator& other) const {
    return !(*this == other);
}

// Linux XP2 RVA 0x27a0fb0
inline const Table::iterator::Pos* Table::iterator::operator->() const {
    return &m_kPos;
}

// Linux XP2 RVA 0x27a0fd0
inline const Table::iterator& Table::iterator::operator++() {
    Advance();
    return *this;
}

} // namespace Lua
