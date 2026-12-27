#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IGame.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP1 {

class IGame : public GameCore::Lua::IGame {
public:
    // XP2 declaration 0x2cea400
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea470
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea490
    static int32 lGetEras(lua_State * L);
};

} // namespace GameCore::Lua::XP1
