#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerManager : public GameCore::Lua::IPlayerManager {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ceacd0
    static int32_t lGetFreeCitiesPlayer(lua_State * L);
    // XP2 declaration 0x2cead00
    static int32_t lGetFreeCitiesPlayerID(lua_State * L);
public:
    IPlayerManager();
};

} // namespace GameCore::Lua::XP1
