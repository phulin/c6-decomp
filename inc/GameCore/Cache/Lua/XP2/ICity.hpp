#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/XP1/ICity.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICity : public GameCore::Cache::Lua::XP1::ICity {
public:
    // XP2 declaration 0x280f6d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f740
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f7b0
    static int32 lGetPower(lua_State * L);
    // XP2 declaration 0x280f7e0
    static int32 lGetPowerAdvice(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
