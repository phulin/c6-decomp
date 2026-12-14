#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayer.hpp"

namespace GameCore::Lua::XP1 {

class IPlayer : public GameCore::Lua::IPlayer {
public:
    // XP2 declaration 0x2cea760
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea7d0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea810
    static int32_t lGetGovernors(lua_State * L);
public:
    // XP2 declaration 0x2cea840
    IPlayer();
};

} // namespace GameCore::Lua::XP1
