#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/XP1/IGame.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGame : public GameCore::Cache::Lua::XP1::IGame {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2812700
    static int32_t lGetWorldCongress(lua_State * L);
public:
    IGame();
};

} // namespace GameCore::Cache::Lua::XP2
