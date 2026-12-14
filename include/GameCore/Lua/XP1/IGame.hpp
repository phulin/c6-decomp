#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IGame.hpp"

namespace GameCore::Lua::XP1 {

class IGame : public GameCore::Lua::IGame {
public:
    // XP2 declaration 0x2cea400
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea470
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea490
    static int32_t lGetEras(lua_State * L);
public:
    // XP2 declaration 0x2cea4d0
    IGame();
};

} // namespace GameCore::Lua::XP1
