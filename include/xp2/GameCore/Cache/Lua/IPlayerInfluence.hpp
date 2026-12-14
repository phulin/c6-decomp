#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">> {
public:
    // XP2 declaration 0x279e9b0
    static const char * GetTypeName();
    // XP2 declaration 0x27a5110
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5180
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5190
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x27a5490
    IPlayerInfluence();
protected:
    // XP2 declaration 0x27a54b0
    // DWARF: static int32 lCanGiveInfluence(lua_State * L);
    static int32_t lCanGiveInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a54c0
    // DWARF: static int32 lCanGiveTokensToPlayer(lua_State * L);
    static int32_t lCanGiveTokensToPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a54d0
    // DWARF: static int32 lGetPointsEarned(lua_State * L);
    static int32_t lGetPointsEarned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a54e0
    // DWARF: static int32 lGetPointsPerTurn(lua_State * L);
    static int32_t lGetPointsPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a54f0
    // DWARF: static int32 lGetPointsThreshold(lua_State * L);
    static int32_t lGetPointsThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5500
    // DWARF: static int32 lGetTokensPerThreshold(lua_State * L);
    static int32_t lGetTokensPerThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5510
    // DWARF: static int32 lGetTokensToGive(lua_State * L);
    static int32_t lGetTokensToGive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5520
    // DWARF: static int32 lCanLevyMilitary(lua_State * L);
    static int32_t lCanLevyMilitary(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5530
    // DWARF: static int32 lGetLevyMilitaryCost(lua_State * L);
    static int32_t lGetLevyMilitaryCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5540
    // DWARF: static int32 lIsGivingTokensConsidered(lua_State * L);
    static int32_t lIsGivingTokensConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5550
    // DWARF: static int32 lSetGivingTokensConsidered(lua_State * L);
    static int32_t lSetGivingTokensConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5560
    // DWARF: static int32 lCanReceiveInfluence(lua_State * L);
    static int32_t lCanReceiveInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5570
    // DWARF: static int32 lGetSuzerain(lua_State * L);
    static int32_t lGetSuzerain(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5580
    // DWARF: static int32 lGetTokensReceived(lua_State * L);
    static int32_t lGetTokensReceived(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5590
    // DWARF: static int32 lGetMostTokensReceived(lua_State * L);
    static int32_t lGetMostTokensReceived(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a55a0
    // DWARF: static int32 lGetLevyTurnCounter(lua_State * L);
    static int32_t lGetLevyTurnCounter(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a55b0
    // DWARF: static int32 lGetLevyTurnLimit(lua_State * L);
    static int32_t lGetLevyTurnLimit(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
