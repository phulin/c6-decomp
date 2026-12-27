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
