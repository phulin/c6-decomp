#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">> {
public:
    // XP2 declaration 0x2cd62c0
    static const char * GetTypeName();
    // XP2 declaration 0x2cda4b0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cda6d0
    // DWARF: static int32 lGiveFreeTokenToPlayer(lua_State * L);
    static int32_t lGiveFreeTokenToPlayer(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cda710
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cda720
    // DWARF: static int32 lCanGiveInfluence(lua_State * L);
    static int32_t lCanGiveInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda730
    // DWARF: static int32 lGetPointsEarned(lua_State * L);
    static int32_t lGetPointsEarned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda740
    // DWARF: static int32 lGetPointsPerTurn(lua_State * L);
    static int32_t lGetPointsPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda750
    // DWARF: static int32 lGetPointsThreshold(lua_State * L);
    static int32_t lGetPointsThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda760
    // DWARF: static int32 lGetTokensPerThreshold(lua_State * L);
    static int32_t lGetTokensPerThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda770
    // DWARF: static int32 lGetTokensToGive(lua_State * L);
    static int32_t lGetTokensToGive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda780
    // DWARF: static int32 lChangeTokensToGive(lua_State * L);
    static int32_t lChangeTokensToGive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda790
    // DWARF: static int32 lCanReceiveInfluence(lua_State * L);
    static int32_t lCanReceiveInfluence(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda7a0
    // DWARF: static int32 lGetSuzerain(lua_State * L);
    static int32_t lGetSuzerain(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda7b0
    // DWARF: static int32 lGetTokensReceived(lua_State * L);
    static int32_t lGetTokensReceived(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda7c0
    // DWARF: static int32 lGetMostTokensReceived(lua_State * L);
    static int32_t lGetMostTokensReceived(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
