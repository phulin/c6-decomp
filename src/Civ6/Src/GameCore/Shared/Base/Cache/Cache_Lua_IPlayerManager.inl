#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerManager.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline Player::Manager* IPlayerManager::GetInstance(lua_State*, int) {
    return &Player::Manager::GetInstance();
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lGetAliveBarbariansCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveBarbariansCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lGetAliveMajorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveMajorsCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lGetAliveMinorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveMinorsCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lGetWasEverAliveCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetWasEverAliveCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lGetWasEverAliveMajorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetWasEverAliveMajorsCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lIsAlive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsAlive);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lIsBarbarian(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsBarbarian);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lIsMajor(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsMajor);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerManager::lIsValid(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsValid);
}
}
