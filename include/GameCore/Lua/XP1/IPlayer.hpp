#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/IPlayer.hpp"

namespace GameCore::Lua::XP1 {

class IPlayer : public GameCore::Lua::IPlayer {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea810
    static int32_t lGetGovernors(lua_State * L);
public:
    IPlayer();
};

} // namespace GameCore::Lua::XP1
