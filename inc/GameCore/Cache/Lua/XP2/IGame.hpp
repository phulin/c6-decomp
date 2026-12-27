#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGame : public GameCore::Cache::Lua::XP1::IGame {
public:
    // XP2 declaration 0x2812670
    static void Register(lua_State * L);
    // XP2 declaration 0x28126e0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2812700
    static int32 lGetWorldCongress(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
