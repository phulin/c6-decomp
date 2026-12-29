#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerInfluence.h"
namespace GameCore::Lua {
inline const char * IPlayerInfluence::GetTypeName() { return "PlayerInfluence"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
namespace GameCore::Lua {
inline void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::CanGiveInfluence);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::CanReceiveInfluence);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lChangeTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::ChangeTokensToGive);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetMostTokensReceived);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsEarned);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsPerTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetPointsThreshold);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetSuzerain(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetSuzerain);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensPerThreshold);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensReceived);
}
}
namespace GameCore::Lua {
inline int32 IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Influence::GetTokensToGive);
}
}
