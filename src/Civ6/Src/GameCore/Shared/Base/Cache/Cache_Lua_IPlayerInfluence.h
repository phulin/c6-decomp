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

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerInfluence::GetTypeName() { return "CachePlayerInfluence"; }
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
