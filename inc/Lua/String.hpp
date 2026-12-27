#pragma once

#include "Libraries.hpp"

namespace Lua { class StackValue; }
struct lua_State;

#include "Lua/Value.hpp"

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
