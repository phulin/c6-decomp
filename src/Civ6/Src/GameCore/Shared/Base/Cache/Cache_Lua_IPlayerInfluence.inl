#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerInfluence.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerInfluence::GetTypeName() { return "CachePlayerInfluence"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanGiveInfluence);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lCanGiveTokensToPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanGiveTokensToPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lCanLevyMilitary(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanLevyMilitary);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::CanReceiveInfluence);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetLevyMilitaryCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyMilitaryCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetLevyTurnCounter(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyTurnCounter);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetLevyTurnLimit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetLevyTurnLimit);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetMostTokensReceived);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsEarned);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsPerTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetPointsThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetSuzerain(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetSuzerain);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensPerThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensReceived);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::GetTokensToGive);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lIsGivingTokensConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::IsGivingTokensConsidered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerInfluence::lSetGivingTokensConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::SetGivingTokensConsidered);
}
}
