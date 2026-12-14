#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IGame : public GameCore::Cache::Lua::IGame {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x280dfb0
    static int32_t lGetHistoryManager(lua_State * L);
    // XP2 declaration 0x280dff0
    static int32_t lGetEras(lua_State * L);
    // XP2 declaration 0x280e030
    static int32_t lGetEmergencyManager(lua_State * L);
public:
    IGame();
};

} // namespace GameCore::Cache::Lua::XP1
