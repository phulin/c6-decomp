#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Player/Influence.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerInfluence.cpp.h"

namespace GameCore::Lua {



// Linux XP2 RVA 0x2cda710
void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cda4b0
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanGiveInfluence, 0, "lCanGiveInfluence", 0);
    lua_setfield(L, t, "CanGiveInfluence");
    hks_pushnamedcclosure(L, lGiveFreeTokenToPlayer, 0, "lGiveFreeTokenToPlayer", 0);
    lua_setfield(L, t, "GiveFreeTokenToPlayer");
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
    hks_pushnamedcclosure(L, lChangeTokensToGive, 0, "lChangeTokensToGive", 0);
    lua_setfield(L, t, "ChangeTokensToGive");
    hks_pushnamedcclosure(L, lCanReceiveInfluence, 0, "lCanReceiveInfluence", 0);
    lua_setfield(L, t, "CanReceiveInfluence");
    hks_pushnamedcclosure(L, lGetSuzerain, 0, "lGetSuzerain", 0);
    lua_setfield(L, t, "GetSuzerain");
    hks_pushnamedcclosure(L, lGetTokensReceived, 0, "lGetTokensReceived", 0);
    lua_setfield(L, t, "GetTokensReceived");
    hks_pushnamedcclosure(L, lGetMostTokensReceived, 0, "lGetMostTokensReceived", 0);
    lua_setfield(L, t, "GetMostTokensReceived");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda720
int32 IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::CanGiveInfluence);
}

// Linux XP2 RVA 0x2cda790
int32 IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::CanReceiveInfluence);
}

// Linux XP2 RVA 0x2cda780
int32 IPlayerInfluence::lChangeTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::ChangeTokensToGive);
}

// Linux XP2 RVA 0x2cda7c0
int32 IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetMostTokensReceived);
}

// Linux XP2 RVA 0x2cda730
int32 IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsEarned);
}

// Linux XP2 RVA 0x2cda740
int32 IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsPerTurn);
}

// Linux XP2 RVA 0x2cda750
int32 IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsThreshold);
}

// Linux XP2 RVA 0x2cda7a0
int32 IPlayerInfluence::lGetSuzerain(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetSuzerain);
}

// Linux XP2 RVA 0x2cda760
int32 IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensPerThreshold);
}

// Linux XP2 RVA 0x2cda7b0
int32 IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensReceived);
}

// Linux XP2 RVA 0x2cda770
int32 IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensToGive);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda6d0
int32 IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->GiveFreeTokenToPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
    return 0;
}

} // namespace GameCore::Lua
