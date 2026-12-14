#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence> {
public:
    // Linux XP2 RVA 0x279e9b0
    static const char* GetTypeName() { return "CachePlayerInfluence"; }
    // XP2 declaration 0x27a5110
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a5180
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a5190
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a5490
    IPlayerInfluence();
protected:
    // XP2 declaration 0x27a54b0
    static int32_t lCanGiveInfluence(lua_State * L);
    // XP2 declaration 0x27a54c0
    static int32_t lCanGiveTokensToPlayer(lua_State * L);
    // XP2 declaration 0x27a54d0
    static int32_t lGetPointsEarned(lua_State * L);
    // XP2 declaration 0x27a54e0
    static int32_t lGetPointsPerTurn(lua_State * L);
    // XP2 declaration 0x27a54f0
    static int32_t lGetPointsThreshold(lua_State * L);
    // XP2 declaration 0x27a5500
    static int32_t lGetTokensPerThreshold(lua_State * L);
    // XP2 declaration 0x27a5510
    static int32_t lGetTokensToGive(lua_State * L);
    // XP2 declaration 0x27a5520
    static int32_t lCanLevyMilitary(lua_State * L);
    // XP2 declaration 0x27a5530
    static int32_t lGetLevyMilitaryCost(lua_State * L);
    // XP2 declaration 0x27a5540
    static int32_t lIsGivingTokensConsidered(lua_State * L);
    // XP2 declaration 0x27a5550
    static int32_t lSetGivingTokensConsidered(lua_State * L);
    // XP2 declaration 0x27a5560
    static int32_t lCanReceiveInfluence(lua_State * L);
    // XP2 declaration 0x27a5570
    static int32_t lGetSuzerain(lua_State * L);
    // XP2 declaration 0x27a5580
    static int32_t lGetTokensReceived(lua_State * L);
    // XP2 declaration 0x27a5590
    static int32_t lGetMostTokensReceived(lua_State * L);
    // XP2 declaration 0x27a55a0
    static int32_t lGetLevyTurnCounter(lua_State * L);
    // XP2 declaration 0x27a55b0
    static int32_t lGetLevyTurnLimit(lua_State * L);
};

} // namespace GameCore::Cache::Lua
