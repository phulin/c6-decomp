#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Player/Influence.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62c0
const char * IPlayerInfluence::GetTypeName() { return "PlayerInfluence"; }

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
