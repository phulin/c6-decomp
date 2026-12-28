#pragma once
#include "GameCore/Lua/IPlayerManager.hpp"
namespace GameCore::Lua {
inline const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }
}
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IPlayerManager::lGetWasEverAliveCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetWasEverAliveCount);
}
}
namespace GameCore::Lua {
inline int32 IPlayerManager::lGetAliveMajorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveMajorsCount);
}
}
namespace GameCore::Lua {
inline int32 IPlayerManager::lGetWasEverAliveMajorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetWasEverAliveMajorsCount);
}
}
namespace GameCore::Lua {
inline int32 IPlayerManager::lGetAliveMinorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveMinorsCount);
}
}
namespace GameCore::Lua {
inline int32 IPlayerManager::lGetAliveBarbariansCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveBarbariansCount);
}
}
namespace GameCore::Lua {
inline Player::Manager* IPlayerManager::GetInstance(lua_State*, int) {
    return &Player::Manager::GetInstance();
}
}
