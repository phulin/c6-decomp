#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Lua {

enum Type { TYPE_NONE = -1, TYPE_NIL = 0, TYPE_NUMBER = 3, TYPE_BOOLEAN = 1, TYPE_STRING = 4, TYPE_TABLE = 5, TYPE_FUNCTION = 6, TYPE_USERDATA = 7, TYPE_LIGHTUSERDATA = 2, TYPE_THREAD = 8, };

} // namespace Lua

namespace Lua::Details {

template<class T>
struct LuaAnalog {
};

} // namespace Lua::Details

struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/lua_Number.hpp"

namespace Lua::Details {

template<class T>
struct ArgValidator {
    // XP2 declaration 0x2ce89e0
    static void Validate(lua_Number & iArg, bool & bValid, lua_State * luaState);
    // XP2 declaration 0x27a19a0
    // XP2 declaration 0x2ce8ab0
    template<class MethodT0>
    static void Validate(MethodT0&, bool &, lua_State *);
};

} // namespace Lua::Details

namespace Lua::Details {

template<class T>
struct FromLuaAnalog {
    // XP2 declaration 0x2ce89f0
    static T Convert(const lua_Number fArg);
    // XP2 declaration 0x27a19b0
    // XP2 declaration 0x2ce8ac0
    template<class MethodT0>
    static MethodT0& Convert(MethodT0& arg);
};

} // namespace Lua::Details

namespace Lua::Details {

template<class TLuaAnalog>
struct ToLuaAnalog {
    static TLuaAnalog Convert(char &);
    // XP2 declaration 0x2775860
    // XP2 declaration 0x2775970
    // XP2 declaration 0x2775aa0
    // XP2 declaration 0x2779c50
    // XP2 declaration 0x277ef50
    // XP2 declaration 0x27862b0
    // XP2 declaration 0x27865b0
    // XP2 declaration 0x27866b0
    // XP2 declaration 0x278b9e0
    // XP2 declaration 0x2796f10
    // XP2 declaration 0x27acd80
    // XP2 declaration 0x27babd0
    // XP2 declaration 0x27bacd0
    // XP2 declaration 0x2cbec70
    template<class MethodT0>
    static MethodT0 & Convert(MethodT0 & arg);
};

} // namespace Lua::Details

struct lua_State;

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

namespace Lua::Details {

template<class T>
struct PushAnalog {
    using Result = T;
};

} // namespace Lua::Details
