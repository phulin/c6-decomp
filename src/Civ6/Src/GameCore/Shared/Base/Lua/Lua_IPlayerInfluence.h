#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Influence; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence> {
public:
    // XP2 declaration 0x2cda4b0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cda710
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cda720
    static int32 lCanGiveInfluence(lua_State * L);
    // XP2 declaration 0x2cda6d0
    static int32 lGiveFreeTokenToPlayer(lua_State * L);
    // XP2 declaration 0x2cda730
    static int32 lGetPointsEarned(lua_State * L);
    // XP2 declaration 0x2cda740
    static int32 lGetPointsPerTurn(lua_State * L);
    // XP2 declaration 0x2cda750
    static int32 lGetPointsThreshold(lua_State * L);
    // XP2 declaration 0x2cda760
    static int32 lGetTokensPerThreshold(lua_State * L);
    // XP2 declaration 0x2cda770
    static int32 lGetTokensToGive(lua_State * L);
    // XP2 declaration 0x2cda780
    static int32 lChangeTokensToGive(lua_State * L);
    // XP2 declaration 0x2cda790
    static int32 lCanReceiveInfluence(lua_State * L);
    // XP2 declaration 0x2cda7a0
    static int32 lGetSuzerain(lua_State * L);
    // XP2 declaration 0x2cda7b0
    static int32 lGetTokensReceived(lua_State * L);
    // XP2 declaration 0x2cda7c0
    static int32 lGetMostTokensReceived(lua_State * L);
};

} // namespace GameCore::Lua
