#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerInfluence.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9b0
const char * IPlayerInfluence::GetTypeName() { return "CachePlayerInfluence"; }

// Linux XP2 RVA 0x27a5180
void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a5110
void IPlayerInfluence::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerInfluence.cpp",
            27, 51, 0) IPlayerInfluence());
    }
}

// Linux XP2 RVA 0x27a5190
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanGiveInfluence, 0, "lCanGiveInfluence", 0);
    lua_setfield(L, t, "CanGiveInfluence");
    hks_pushnamedcclosure(L, lCanGiveTokensToPlayer, 0, "lCanGiveTokensToPlayer", 0);
    lua_setfield(L, t, "CanGiveTokensToPlayer");
    hks_pushnamedcclosure(L, lGetPointsEarned, 0, "lGetPointsEarned", 0);
    lua_setfield(L, t, "GetPointsEarned");
    hks_pushnamedcclosure(L, lGetPointsPerTurn, 0, "lGetPointsPerTurn", 0);
    lua_setfield(L, t, "GetPointsPerTurn");
    hks_pushnamedcclosure(L, lGetPointsThreshold, 0, "lGetPointsThreshold", 0);
    lua_setfield(L, t, "GetPointsThreshold");
    hks_pushnamedcclosure(L, lGetTokensPerThreshold, 0, "lGetTokensPerThreshold", 0);
    lua_setfield(L, t, "GetTokensPerThreshold");
    hks_pushnamedcclosure(L, lGetTokensToGive, 0, "lGetTokensToGive", 0);
    lua_setfield(L, t, "GetTokensToGive");
    hks_pushnamedcclosure(L, lCanLevyMilitary, 0, "lCanLevyMilitary", 0);
    lua_setfield(L, t, "CanLevyMilitary");
    hks_pushnamedcclosure(L, lGetLevyMilitaryCost, 0, "lGetLevyMilitaryCost", 0);
    lua_setfield(L, t, "GetLevyMilitaryCost");
    hks_pushnamedcclosure(L, lIsGivingTokensConsidered, 0, "lIsGivingTokensConsidered", 0);
    lua_setfield(L, t, "IsGivingTokensConsidered");
    hks_pushnamedcclosure(L, lSetGivingTokensConsidered, 0, "lSetGivingTokensConsidered", 0);
    lua_setfield(L, t, "SetGivingTokensConsidered");
    hks_pushnamedcclosure(L, lCanReceiveInfluence, 0, "lCanReceiveInfluence", 0);
    lua_setfield(L, t, "CanReceiveInfluence");
    hks_pushnamedcclosure(L, lGetSuzerain, 0, "lGetSuzerain", 0);
    lua_setfield(L, t, "GetSuzerain");
    hks_pushnamedcclosure(L, lGetTokensReceived, 0, "lGetTokensReceived", 0);
    lua_setfield(L, t, "GetTokensReceived");
    hks_pushnamedcclosure(L, lGetMostTokensReceived, 0, "lGetMostTokensReceived", 0);
    lua_setfield(L, t, "GetMostTokensReceived");
    hks_pushnamedcclosure(L, lGetLevyTurnCounter, 0, "lGetLevyTurnCounter", 0);
    lua_setfield(L, t, "GetLevyTurnCounter");
    hks_pushnamedcclosure(L, lGetLevyTurnLimit, 0, "lGetLevyTurnLimit", 0);
    lua_setfield(L, t, "GetLevyTurnLimit");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a54b0
int32 IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanGiveInfluence);
}

// Linux XP2 RVA 0x27a54c0
int32 IPlayerInfluence::lCanGiveTokensToPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanGiveTokensToPlayer);
}

// Linux XP2 RVA 0x27a5520
int32 IPlayerInfluence::lCanLevyMilitary(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanLevyMilitary);
}

// Linux XP2 RVA 0x27a5560
int32 IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanReceiveInfluence);
}

// Linux XP2 RVA 0x27a5530
int32 IPlayerInfluence::lGetLevyMilitaryCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyMilitaryCost);
}

// Linux XP2 RVA 0x27a55a0
int32 IPlayerInfluence::lGetLevyTurnCounter(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyTurnCounter);
}

// Linux XP2 RVA 0x27a55b0
int32 IPlayerInfluence::lGetLevyTurnLimit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyTurnLimit);
}

// Linux XP2 RVA 0x27a5590
int32 IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetMostTokensReceived);
}

// Linux XP2 RVA 0x27a54d0
int32 IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsEarned);
}

// Linux XP2 RVA 0x27a54e0
int32 IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsPerTurn);
}

// Linux XP2 RVA 0x27a54f0
int32 IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsThreshold);
}

// Linux XP2 RVA 0x27a5570
int32 IPlayerInfluence::lGetSuzerain(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetSuzerain);
}

// Linux XP2 RVA 0x27a5500
int32 IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensPerThreshold);
}

// Linux XP2 RVA 0x27a5580
int32 IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensReceived);
}

// Linux XP2 RVA 0x27a5510
int32 IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensToGive);
}

// Linux XP2 RVA 0x27a5540
int32 IPlayerInfluence::lIsGivingTokensConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::IsGivingTokensConsidered);
}

// Linux XP2 RVA 0x27a5550
int32 IPlayerInfluence::lSetGivingTokensConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::SetGivingTokensConsidered);
}

} // namespace GameCore::Cache::Lua
