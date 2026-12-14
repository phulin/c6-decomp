#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence> {
public:
    // Linux XP2 RVA 0x2cd62c0
    static const char* GetTypeName() { return "PlayerInfluence"; }
    // XP2 declaration 0x2cda4b0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cda6d0
    static int32_t lGiveFreeTokenToPlayer(lua_State * L);
public:
    // Linux XP2 RVA 0x2cda710
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cda720
    static int32_t lCanGiveInfluence(lua_State * L);
    // XP2 declaration 0x2cda730
    static int32_t lGetPointsEarned(lua_State * L);
    // XP2 declaration 0x2cda740
    static int32_t lGetPointsPerTurn(lua_State * L);
    // XP2 declaration 0x2cda750
    static int32_t lGetPointsThreshold(lua_State * L);
    // XP2 declaration 0x2cda760
    static int32_t lGetTokensPerThreshold(lua_State * L);
    // XP2 declaration 0x2cda770
    static int32_t lGetTokensToGive(lua_State * L);
    // XP2 declaration 0x2cda780
    static int32_t lChangeTokensToGive(lua_State * L);
    // XP2 declaration 0x2cda790
    static int32_t lCanReceiveInfluence(lua_State * L);
    // XP2 declaration 0x2cda7a0
    static int32_t lGetSuzerain(lua_State * L);
    // XP2 declaration 0x2cda7b0
    static int32_t lGetTokensReceived(lua_State * L);
    // XP2 declaration 0x2cda7c0
    static int32_t lGetMostTokensReceived(lua_State * L);
};

} // namespace GameCore::Lua
