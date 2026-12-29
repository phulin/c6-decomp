#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerDiplomacy::GetTypeName() { return "CacheTeamDiplomacy"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanDeclareWarOn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lCanLiberateCityTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanLiberateCityTo);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanMakePeaceWith);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lComputeResearchAgreementTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::ComputeResearchAgreementTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetAtWarChangeTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAtWarChangeTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetDeclaredFriendshipTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetDeclaredFriendshipTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetDenounceTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetDenounceTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetMetTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetNextEscapingSpyID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNextEscapingSpyID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetNextPursuedSpyID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNextPursuedSpyID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetNumPlayersMet(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumPlayersMet);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetNumSpiesCaptured(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumSpiesCaptured);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetNumSpiesOffMap(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumSpiesOffMap);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetResearchAgreementTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetResearchAgreementTech);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetSpyCapacity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetSpyCapacity);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetVisibilityOn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lHasDefensivePact(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasDefensivePact);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasDelegationAt);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasEmbassyAt);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lHasMet(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasMet);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lHasOpenBordersFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasOpenBordersFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsAtWarWith);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsAtWarWithHumans);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lIsFightingAnyJointWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsFightingAnyJointWarWith);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lIsFightingJointWarAgainst(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsFightingJointWarAgainst);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsVisibilitySourceActive);
}
}
