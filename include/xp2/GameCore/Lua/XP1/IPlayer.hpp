#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayer.hpp"

namespace xp2::GameCore::Lua::XP1 {

class IPlayer : public GameCore::Lua::IPlayer {
public:
    // XP2 declaration 0x2cea760
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cea7d0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cea810
    // DWARF: static int32 lGetGovernors(lua_State * L);
    static int32_t lGetGovernors(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cea840
    IPlayer();
};

} // namespace xp2::GameCore::Lua::XP1
