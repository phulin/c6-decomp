#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayer : public GameCore::Cache::Lua::IPlayer {
public:
    // XP2 declaration 0x280ec10
    static void Register(lua_State * L);
    // XP2 declaration 0x280ec80
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ed20
    static int32_t lIsFreeCities(lua_State * L);
    // XP2 declaration 0x280ed50
    static int32_t lGetCivilianLoyalty(lua_State * L);
    // XP2 declaration 0x280eda0
    static int32_t lGetGovernors(lua_State * L);
public:
    // XP2 declaration 0x280edd0
    IPlayer();
};

} // namespace GameCore::Cache::Lua::XP1
