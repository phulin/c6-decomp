#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerInfluence.cpp.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2cda6d0
int32 IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->GiveFreeTokenToPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
    return 0;
}

} // namespace GameCore::Lua
