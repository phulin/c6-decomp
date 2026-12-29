#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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
