#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerManager.h"
namespace GameCore::Lua {
inline const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
