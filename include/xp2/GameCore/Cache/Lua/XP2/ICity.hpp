#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/ICity.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class ICity : public GameCore::Cache::Lua::XP1::ICity {
public:
    // XP2 declaration 0x280f6d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f740
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280f7b0
    // DWARF: static int32 lGetPower(lua_State * L);
    static int32_t lGetPower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f7e0
    // DWARF: static int32 lGetPowerAdvice(lua_State * L);
    static int32_t lGetPowerAdvice(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280f850
    ICity();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
