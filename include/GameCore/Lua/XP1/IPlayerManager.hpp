#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerManager : public GameCore::Lua::IPlayerManager {
public:
    // XP2 declaration 0x2ceac20
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceac90
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ceacd0
    static int32_t lGetFreeCitiesPlayer(lua_State * L);
    // XP2 declaration 0x2cead00
    static int32_t lGetFreeCitiesPlayerID(lua_State * L);
public:
    // XP2 declaration 0x2cead30
    IPlayerManager();
};

} // namespace GameCore::Lua::XP1
