#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IPlayer.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP1 {

class IPlayer : public GameCore::Lua::IPlayer {
public:
    // XP2 declaration 0x2cea760
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea7d0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea810
    static int32 lGetGovernors(lua_State * L);
};

} // namespace GameCore::Lua::XP1
