#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/XP1/ICity.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICity : public GameCore::Cache::Lua::XP1::ICity {
public:
    // XP2 declaration 0x280f6d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f740
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f7b0
    static int32_t lGetPower(lua_State * L);
    // XP2 declaration 0x280f7e0
    static int32_t lGetPowerAdvice(lua_State * L);
public:
    // XP2 declaration 0x280f850
    ICity();
};

} // namespace GameCore::Cache::Lua::XP2
