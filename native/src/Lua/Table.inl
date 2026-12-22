#pragma once

#include "Lua/Table.hpp"
#include "Lua/Value.inl"

namespace Lua {

// Linux XP2 RVA 0x2779560
inline Table::Table(lua_State* L, int iStackIndex) : m_kLuaVal(L, iStackIndex) {}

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
