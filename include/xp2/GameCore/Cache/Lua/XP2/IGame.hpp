#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/IGame.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IGame : public GameCore::Cache::Lua::XP1::IGame {
public:
    // XP2 declaration 0x2812670
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28126e0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2812700
    // DWARF: static int32 lGetWorldCongress(lua_State * L);
    static int32_t lGetWorldCongress(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2812740
    IGame();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
