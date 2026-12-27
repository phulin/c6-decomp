#pragma once

#include "Libraries.hpp"

namespace Lua { class Metatable; }
namespace Lua { class StackValue; }
namespace Lua { class String; }
struct lua_State;

#include "Lua/Type.hpp"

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
