#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IGame.hpp"

namespace xp2::GameCore::Lua::XP1 {

class IGame : public GameCore::Lua::IGame {
public:
    // XP2 declaration 0x2cea400
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cea470
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cea490
    // DWARF: static int32 lGetEras(lua_State * L);
    static int32_t lGetEras(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cea4d0
    IGame();
};

} // namespace xp2::GameCore::Lua::XP1
