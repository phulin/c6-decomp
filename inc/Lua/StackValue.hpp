#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "Lua/Type.hpp"

namespace Lua {

class StackValue {
    lua_State * m_pkLuaState;
    int m_iStackIndex;
public:
    StackValue(lua_State *, int);
    void Push() const;
    int Reference() const;
    ::Lua::Type GetType() const;
    const char * GetTypeName() const;
    bool IsNil() const;
    operator bool() const;
    operator int() const;
    operator char() const;
    operator unsigned int() const;
    operator float() const;
    operator double() const;
    operator const char *() const;
    int GetIndex() const;
    lua_State * GetLuaState() const;
};

} // namespace Lua
