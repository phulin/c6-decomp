#include "Lua/Table.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

#include <mutex>

extern "C" {
int luaL_ref(lua_State*, int);
void luaL_unref(lua_State*, int, int);
int lua_equal(lua_State*, int, int);
}

namespace Lua {
namespace {
constexpr int registry = -10000;
constexpr int noRef = -2;
// Access nests when iteration captures a pair or reads a registry value.
std::recursive_mutex accessLock;

void reserve(lua_State* state, int count) {
    if (!lua_checkstack(state, count)) throw std::runtime_error("Lua stack full");
}
}

// Linux Civ6 VA 0x3bf7af0
Value::Value() : m_pkLuaState(nullptr), m_iRef(noRef) {}

// Linux Civ6 VA 0x3bf7bb0
Value::Value(lua_State* state, int index) : m_pkLuaState(state) {
    std::lock_guard lock(accessLock);
    reserve(state, 1);
    lua_pushvalue(state, index);
    m_iRef = luaL_ref(state, registry);
}

// Linux Civ6 VA 0x3bf7b00
Value::Value(const Value& other) : m_pkLuaState(other.m_pkLuaState), m_iRef(noRef) {
    std::lock_guard lock(accessLock);
    if (other.Push()) m_iRef = luaL_ref(m_pkLuaState, registry);
}

// Linux Civ6 VA 0x3bf7cd0
const Value& Value::operator=(const Value& other) {
    Unref();
    m_pkLuaState = other.m_pkLuaState;
    std::lock_guard lock(accessLock);
    if (other.Push()) m_iRef = luaL_ref(m_pkLuaState, registry);
    return *this;
}

// Linux Civ6 VA 0x3bf7c60
Value::~Value() { Unref(); }

// Linux Civ6 VA 0x3b0b420
bool Value::Valid() const { return m_pkLuaState && m_iRef != noRef; }

// Linux Civ6 VA 0x3bf7c70
void Value::Unref() {
    if (Valid()) {
        std::lock_guard lock(accessLock);
        luaL_unref(m_pkLuaState, registry, m_iRef);
    }
    m_pkLuaState = nullptr;
    m_iRef = noRef;
}

// Linux Civ6 VA 0x3bf7d50
void Value::Set(lua_State* state, int index) {
    Unref();
    if (!state) return;
    std::lock_guard lock(accessLock);
    reserve(state, 1);
    lua_pushvalue(state, index);
    m_pkLuaState = state;
    m_iRef = luaL_ref(state, registry);
}

// Linux Civ6 VA 0x3bf7ee0
bool Value::Push() const {
    if (!Valid()) return false;
    std::lock_guard lock(accessLock);
    reserve(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, registry, m_iRef);
    return true;
}

// Linux Civ6 VA 0x3bf7e30
bool Value::operator==(const Value& other) const {
    if (m_pkLuaState != other.m_pkLuaState) return false;
    if (!m_pkLuaState) return true;
    if (m_iRef == noRef) return other.m_iRef == noRef;
    std::lock_guard lock(accessLock);
    reserve(m_pkLuaState, 2);
    lua_rawgeti(m_pkLuaState, registry, m_iRef);
    lua_rawgeti(m_pkLuaState, registry, other.m_iRef);
    const bool equal = lua_equal(m_pkLuaState, -1, -2) == 1;
    lua_settop(m_pkLuaState, -3);
    return equal;
}

// Linux XP2 RVA 0x27a1910
template<> int Value::GetAs<int>() const {
    std::lock_guard lock(accessLock);
    if (!Push()) return 0;
    int value = Details::Get<int>(m_pkLuaState, lua_gettop(m_pkLuaState));
    bool valid = true;
    Details::ArgValidator<int>::Validate(value, valid, nullptr);
    const int result = valid ? Details::FromLuaAnalog<int>::Convert(value) : 0;
    lua_settop(m_pkLuaState, -2);
    return result;
}

// Linux XP2 RVA 0x27a0fc0
Value::operator int() const { return GetAs<int>(); }

// Linux XP2 RVA 0x2779560
Table::Table(lua_State* state, int index) : m_kLuaVal(state, index) {}

// Linux XP2 RVA 0x27755a0
Table::~Table() = default;

// Linux Civ6 VA 0x3bf8910
bool Table::Push() const {
    std::lock_guard lock(accessLock);
    if (!m_kLuaVal.Push()) return false;
    if (lua_type(m_kLuaVal.m_pkLuaState, -1) == GameCore::Lua::detail::table) return true;
    lua_settop(m_kLuaVal.m_pkLuaState, -2);
    return false;
}

// Linux Civ6 VA 0x3bf8fe0
Table::iterator::iterator() : m_pkTable(nullptr) {}

// Linux Civ6 VA 0x3bf8ff0
Table::iterator::iterator(const iterator&) = default;

// Linux Civ6 VA 0x3bf9010
const Table::iterator& Table::iterator::operator=(const iterator& other) {
    m_pkTable = other.m_pkTable;
    m_kPos = other.m_kPos;
    return *this;
}

// Linux XP2 RVA 0x27a18f0
Table::iterator::Pos::~Pos() = default;

// Linux XP2 RVA 0x27a0fa0
Table::iterator::~iterator() = default;

// Linux XP2 RVA 0x27a0fb0
const Table::iterator::Pos* Table::iterator::operator->() const { return &m_kPos; }

// Linux Civ6 VA 0x3bf9030
bool Table::iterator::operator==(const iterator& other) const {
    if (!m_pkTable || !other.m_pkTable) return m_pkTable == other.m_pkTable;
    return m_pkTable->m_kLuaVal == other.m_pkTable->m_kLuaVal && m_kPos.first == other.m_kPos.first;
}

// Linux XP2 RVA 0x27a0f90
bool Table::iterator::operator!=(const iterator& other) const { return !(*this == other); }

// Linux XP2 RVA 0x27a0fd0
const Table::iterator& Table::iterator::operator++() {
    Advance();
    return *this;
}

// Linux Civ6 VA 0x3bf9080
void Table::iterator::Advance() {
    std::lock_guard lock(accessLock);
    if (!m_pkTable || !m_pkTable->Push()) return;
    auto* state = m_pkTable->m_kLuaVal.m_pkLuaState;
    reserve(state, 2);
    if (m_kPos.first.Push() && lua_next(state, -2)) {
        m_kPos.first.Set(state, -2);
        m_kPos.second.Set(state, -1);
        lua_settop(state, -3);
    } else {
        m_kPos.first.Unref();
        m_kPos.second.Unref();
    }
    lua_settop(state, -2);
}

// Linux Civ6 VA 0x3bf9160
Table::iterator Table::begin() const {
    auto result = end();
    std::lock_guard lock(accessLock);
    if (!Push()) return result;
    auto* state = m_kLuaVal.m_pkLuaState;
    reserve(state, 2);
    lua_pushnil(state);
    if (lua_next(state, -2)) {
        result.m_kPos.first.Set(state, -2);
        result.m_kPos.second.Set(state, -1);
        lua_settop(state, -3);
    }
    lua_settop(state, -2);
    return result;
}

// Linux Civ6 VA 0x3bf9230
Table::iterator Table::end() const {
    iterator result;
    result.m_pkTable = this;
    return result;
}
} // namespace Lua
