#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ICityManager.hpp"

namespace xp2::GameCore::Lua::XP1 {

class ICityManager : public GameCore::Lua::ICityManager {
public:
    // XP2 declaration 0x2cea090
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cea100
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cea120
    // DWARF: static int32 lGetFreeCityAt(lua_State * L);
    static int32_t lGetFreeCityAt(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cea190
    ICityManager();
};

} // namespace xp2::GameCore::Lua::XP1
