#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Influence; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerInfluence : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence> {
public:
    // XP2 declaration 0x27a5110
    static void Register(lua_State * L);
    // XP2 declaration 0x27a5190
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a5180
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a54b0
    static int32 lCanGiveInfluence(lua_State * L);
    // XP2 declaration 0x27a54c0
    static int32 lCanGiveTokensToPlayer(lua_State * L);
    // XP2 declaration 0x27a54d0
    static int32 lGetPointsEarned(lua_State * L);
    // XP2 declaration 0x27a54e0
    static int32 lGetPointsPerTurn(lua_State * L);
    // XP2 declaration 0x27a54f0
    static int32 lGetPointsThreshold(lua_State * L);
    // XP2 declaration 0x27a5500
    static int32 lGetTokensPerThreshold(lua_State * L);
    // XP2 declaration 0x27a5510
    static int32 lGetTokensToGive(lua_State * L);
    // XP2 declaration 0x27a5520
    static int32 lCanLevyMilitary(lua_State * L);
    // XP2 declaration 0x27a5530
    static int32 lGetLevyMilitaryCost(lua_State * L);
    // XP2 declaration 0x27a5540
    static int32 lIsGivingTokensConsidered(lua_State * L);
    // XP2 declaration 0x27a5550
    static int32 lSetGivingTokensConsidered(lua_State * L);
    // XP2 declaration 0x27a5560
    static int32 lCanReceiveInfluence(lua_State * L);
    // XP2 declaration 0x27a5570
    static int32 lGetSuzerain(lua_State * L);
    // XP2 declaration 0x27a5580
    static int32 lGetTokensReceived(lua_State * L);
    // XP2 declaration 0x27a5590
    static int32 lGetMostTokensReceived(lua_State * L);
    // XP2 declaration 0x27a55a0
    static int32 lGetLevyTurnCounter(lua_State * L);
    // XP2 declaration 0x27a55b0
    static int32 lGetLevyTurnLimit(lua_State * L);
};

} // namespace GameCore::Cache::Lua
