#pragma once

namespace Lua { class Metatable; }
namespace Lua { class StackValue; }
namespace Lua { class String; }
struct lua_State;

#include "CivTech/Libs/Lua/Lua_Common.h"

namespace Lua {

class Value {
    lua_State * m_pkLuaState;
    int m_iRef;
public:
    Value();
    Value(const ::Lua::Value &);
    Value(const ::Lua::StackValue &);
    Value(lua_State *, int);
    Value(lua_State *, const char *);
    ~Value();
    void Swap(::Lua::Value &);
    const ::Lua::Value & operator=(const ::Lua::Value &);
    void Set(lua_State *, int);
    void Set(lua_State *, const char *);
    void Clear();
    void LuaStateDestroyed();
    bool Valid() const;
    const bool operator==(const ::Lua::Value &) const;
    const bool operator!=(const ::Lua::Value &) const;
    bool Push() const;
    ::Lua::Type GetType() const;
    const char * GetTypeName() const;
    bool IsNil() const;
    ::Lua::String ToString() const;
    const void * ToPointer() const;
    operator bool() const;
    // XP2 declaration 0x27a0fc0
    operator int() const;
    operator char() const;
    // XP2 declaration 0x2ce8940
    operator unsigned int() const;
    operator float() const;
    operator double() const;
    // XP2 declaration 0x2ce8a00
    operator const char *() const;
    ::Lua::Metatable GetMetatable() const;
    // XP2 declaration 0x2775870
    lua_State * GetLuaState() const;
    int GetRef() const;
private:
    void Unref();
public:
    // XP2 declaration 0x27a1910
    // XP2 declaration 0x2ce8950
    // XP2 declaration 0x2ce8a10
    template<class MethodT0>
    MethodT0 GetAs() const;
};

} // namespace Lua

namespace Lua { class StackValue; }
struct lua_State;

namespace Lua {

class String {
    ::Lua::Value m_kLuaVal;
public:
    String();
    String(const ::Lua::String &);
    String(const ::Lua::Value &);
    String(const ::Lua::StackValue &);
    String(lua_State *, int);
    ~String();
    static ::Lua::String Create(lua_State *, const char *);
    operator const char *() const;
    const char * c_str() const;
    void Swap(::Lua::String &);
    const ::Lua::String & operator=(const ::Lua::String &);
    const ::Lua::String & operator=(const ::Lua::Value &);
    void Set(lua_State *, int);
    void Set(lua_State *, const char *);
    void Clear();
    void LuaStateDestroyed();
    bool Valid() const;
    const bool operator==(const ::Lua::String &) const;
    const bool operator!=(const ::Lua::String &) const;
    const bool operator==(const ::Lua::Value &) const;
    const bool operator!=(const ::Lua::Value &) const;
    ::Lua::String operator+(const ::Lua::String &) const;
    ::Lua::String operator+(const char *) const;
    void Prepend(const ::Lua::String &);
    void Prepend(const char *);
    void Append(const ::Lua::String &);
    void Append(const char *);
    bool Push() const;
    const ::Lua::Value & GetLuaValue() const;
    lua_State * GetLuaState() const;
};

} // namespace Lua

namespace Lua { class Metatable; }
namespace Lua { class StackValue; }
namespace Lua { class String; }
struct lua_State;

namespace Lua {

class Table {
public:
    class Field;
    class iterator;
    class Field {
        friend class Table;
        ::Lua::Table & m_kTable;
        ::Lua::Value m_kKey;
    public:
        Field(const ::Lua::Table::Field &);
        const ::Lua::Table::Field & operator=(const ::Lua::Table::Field &);
        // XP2 declaration 0x27b3e30
        ::Lua::Type GetType() const;
        const char * GetTypeName() const;
        // XP2 declaration 0x27b3c60
        bool Exists() const;
        ::Lua::String ToString() const;
        // XP2 declaration 0x27b3cb0
        // XP2 declaration 0x27b3e80
        // XP2 declaration 0x2ce88a0
        // XP2 declaration 0x2ce88f0
        template<class MethodT0>
        operator MethodT0() const;
        const bool operator==(const ::Lua::Table::Field &) const;
        const bool operator!=(const ::Lua::Table::Field &) const;
    private:
        // XP2 declaration 0x2775790
        // XP2 declaration 0x27861f0
        // XP2 declaration 0x278b840
        template<class MethodT0>
        Field(const ::Lua::Table & kTable, MethodT0 key);
    public:
        // XP2 declaration 0x27754e0
        // XP2 declaration 0x2775540
        // XP2 declaration 0x2779760
        // XP2 declaration 0x2785ec0
        // XP2 declaration 0x2785ee0
        // XP2 declaration 0x2785f50
        // XP2 declaration 0x2785f70
        // XP2 declaration 0x278b820
        // XP2 declaration 0x2796e00
        // XP2 declaration 0x27b3b40
        // XP2 declaration 0x27ba7f0
        // XP2 declaration 0x27ba820
        // XP2 declaration 0x27ba8e0
        // XP2 declaration 0x2cbeb60
        template<class MethodT0>
        const ::Lua::Table::Field & operator=(MethodT0 val);
    };
    class iterator {
        friend class Table;
        struct Pos;
        struct Pos {
            ::Lua::Value first;
            ::Lua::Value second;
        };
        const ::Lua::Table * m_pkTable;
        ::Lua::Table::iterator::Pos m_kPos;
    public:
        iterator();
        iterator(const ::Lua::Table::iterator &);
        const ::Lua::Table::iterator & operator=(const ::Lua::Table::iterator &);
        const bool operator==(const ::Lua::Table::iterator &) const;
        // XP2 declaration 0x27a0f90
        const bool operator!=(const ::Lua::Table::iterator & kRhs) const;
        // XP2 declaration 0x27a0fd0
        const ::Lua::Table::iterator & operator++();
        ::Lua::Table::iterator operator++(int);
        const ::Lua::Table::iterator::Pos * operator*() const;
        // XP2 declaration 0x27a0fb0
        const ::Lua::Table::iterator::Pos * operator->() const;
    private:
        void Advance();
    };
private:
    ::Lua::Value m_kLuaVal;
public:
    // XP2 declaration 0x2ccc4b0
    Table() = default;
    // XP2 declaration 0x2775530
    Table(const ::Lua::Table & kRhs);
    // XP2 declaration 0x27b3f30
    Table(const ::Lua::Value & kLuaVal);
    Table(const ::Lua::StackValue &);
    // XP2 declaration 0x2779560
    Table(lua_State * L, int iStackIndex);
    Table(lua_State *, const char *);
    Table(lua_State *);
    // XP2 declaration 0x27755a0
    ~Table() = default;
    static ::Lua::Table Create(lua_State *, unsigned int, unsigned int);
    void Swap(::Lua::Table &);
    // XP2 declaration 0x2ccc4c0
    const ::Lua::Table & operator=(const ::Lua::Table & kRhs);
    const ::Lua::Table & operator=(const ::Lua::Value &);
    void Set(lua_State *, int);
    void Set(lua_State *, const char *);
    void Clear();
    void LuaStateDestroyed();
    bool Valid() const;
    const bool operator==(const ::Lua::Table &) const;
    const bool operator!=(const ::Lua::Table &) const;
    const bool operator==(const ::Lua::Value &) const;
    const bool operator!=(const ::Lua::Value &) const;
    bool Push() const;
    ::Lua::Metatable GetMetatable() const;
    void SetMetatable(const ::Lua::Table &);
    bool UsesWeakKeys() const;
    bool UsesWeakValues() const;
    void UseWeakKeys(bool);
    void UseWeakValues(bool);
    const char * GetMode() const;
    void SetMode(const char *);
    void SetMode(bool, bool);
    const ::Lua::Value & GetLuaValue() const;
    // XP2 declaration 0x2775850
    lua_State * GetLuaState() const;
    int GetRef() const;
    const ::Lua::Value GetField(const char *) const;
    const ::Lua::Value GetField(int) const;
    const ::Lua::Value GetField(const ::Lua::Value &) const;
    bool PushField(const ::Lua::Value &) const;
    void SetFieldToNil(const char *);
    void SetFieldToNil(int);
    ::Lua::Table::iterator begin() const;
    ::Lua::Table::iterator end() const;
    // XP2 declaration 0x27754d0
    // XP2 declaration 0x2785eb0
    // XP2 declaration 0x278b810
    template<class MethodT0>
    ::Lua::Table::Field operator[](MethodT0 key);
    // XP2 declaration 0x2779780
    // XP2 declaration 0x277eae0
    // XP2 declaration 0x277eeb0
    // XP2 declaration 0x2796040
    // XP2 declaration 0x27ac7e0
    // XP2 declaration 0x2ccc410
    template<class MethodT0>
    void SetField(int iIndex, MethodT0 val);
    // XP2 declaration 0x2775880
    // XP2 declaration 0x2775980
    // XP2 declaration 0x2779b50
    // XP2 declaration 0x27862c0
    // XP2 declaration 0x27863c0
    // XP2 declaration 0x27864c0
    // XP2 declaration 0x27865c0
    // XP2 declaration 0x278b8f0
    // XP2 declaration 0x2796e20
    // XP2 declaration 0x27b41c0
    // XP2 declaration 0x27ba9e0
    // XP2 declaration 0x27baae0
    // XP2 declaration 0x27babe0
    // XP2 declaration 0x2cbeb80
    template<class MethodT0>
    void SetField(const ::Lua::Value & kKey, MethodT0 val);
};

} // namespace Lua

#include <type_traits>

namespace Lua {

// Linux XP2 RVA 0x2775870
inline lua_State* Value::GetLuaState() const { return m_pkLuaState; }

// Linux Civ6 VA 0x3bf3700
inline int Value::GetRef() const { return m_iRef; }

// Linux XP2 RVA 0x27a1910
// Linux XP2 RVA 0x2ce8950
// Linux XP2 RVA 0x2ce8a10
template<class T>
T Value::GetAs() const {
    using Analog = std::conditional_t<std::is_same<T, unsigned int>::value, lua_Number, T>;
    Details::LockAccess();
    T result{};
    if (Push()) {
        Analog analog = Details::Get<Analog>(m_pkLuaState, lua_gettop(m_pkLuaState));
        bool valid = true;
        Details::ArgValidator<T>::Validate(analog, valid, nullptr);
        if (valid) result = Details::FromLuaAnalog<T>::Convert(analog);
        lua_pop(m_pkLuaState, 1);
    }
    Details::UnlockAccess();
    return result;
}

// Linux Civ6 VA 0x3255ff0
inline Value::operator bool() const { return GetAs<bool>(); }

// Linux Civ6 VA 0x3bf5400
inline Value::operator double() const { return GetAs<double>(); }

// Linux XP2 RVA 0x27a0fc0
inline Value::operator int() const { return GetAs<int>(); }

// Linux XP2 RVA 0x2ce8940
inline Value::operator unsigned int() const { return GetAs<unsigned int>(); }

// Linux XP2 RVA 0x2ce8a00
inline Value::operator const char*() const { return GetAs<const char*>(); }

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

// Linux Civ6 VA 0x3bf3710
inline int Table::GetRef() const { return m_kLuaVal.GetRef(); }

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
        Analog converted = Details::ToLuaAnalog<Analog>::Convert(key);
        if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 1);
        Details::Push(L, converted);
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

namespace Details {

// An enum reaches the stack as an integer.
template<class Analog>
void PushConverted(lua_State* L, const Analog& value, std::true_type) { Push(L, static_cast<int>(value)); }

template<class Analog>
void PushConverted(lua_State* L, const Analog& value, std::false_type) { Push(L, value); }

} // namespace Details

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
        Details::PushConverted(L, converted, std::is_enum<Analog>());
#ifdef _MSC_VER
        // The Windows build drops the value and the table in one step.
        hks_obj_rawseti(L, L->m_apistack.top - 2, index, L->m_apistack.top - 1);
        lua_pop(L, 2);
#else
        lua_rawseti(L, -2, index);
        lua_pop(L, 1);
#endif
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
        if (key.Push()) {
            if (lua_isnil(L, -1)) {
                lua_pop(L, 1);
                Details::Error("nil key sent to Lua::Table::SetField");
            } else {
                using Analog = Details::LuaAnalog_<T>;
                Analog converted = Details::ToLuaAnalog<Analog>::Convert(value);
                if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
                    L->m_callStack.growApiStack(L, 1);
                Details::PushConverted(L, converted, std::is_enum<Analog>());
                lua_rawset(L, -3);
            }
        } else {
            Details::Error("Invalid key sent to Lua::Table::SetField");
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
