#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager> {
public:
    // XP2 declaration 0x27a5940
    static void Register(lua_State * L);
    // XP2 declaration 0x27a66b0
    static const char * GetInstanceName();
    // XP2 declaration 0x27a59b0
    static GameCore::Cache::Player::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27a59c0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27a63e0
    static int32 lGetWasEverAliveCount(lua_State * L);
    // XP2 declaration 0x27a63f0
    static int32 lGetAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x27a6400
    static int32 lGetWasEverAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x27a6410
    static int32 lGetAliveMinorsCount(lua_State * L);
    // XP2 declaration 0x27a6420
    static int32 lGetAliveBarbariansCount(lua_State * L);
    // XP2 declaration 0x27a6430
    static int32 lIsAlive(lua_State * L);
    // XP2 declaration 0x27a6440
    static int32 lIsValid(lua_State * L);
    // XP2 declaration 0x27a6450
    static int32 lIsMajor(lua_State * L);
    // XP2 declaration 0x27a6460
    static int32 lIsBarbarian(lua_State * L);
    // XP2 declaration 0x27a5ba0
    static int32 lGetAlive(lua_State * L);
    // XP2 declaration 0x27a5c50
    static int32 lGetAliveIDs(lua_State * L);
    // XP2 declaration 0x27a5cf0
    static int32 lGetWasEverAlive(lua_State * L);
    // XP2 declaration 0x27a5da0
    static int32 lGetWasEverAliveIDs(lua_State * L);
    // XP2 declaration 0x27a5e40
    static int32 lGetAliveMajors(lua_State * L);
    // XP2 declaration 0x27a5ef0
    static int32 lGetAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x27a5f90
    static int32 lGetWasEverAliveMajors(lua_State * L);
    // XP2 declaration 0x27a6040
    static int32 lGetWasEverAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x27a60e0
    static int32 lGetAliveMinors(lua_State * L);
    // XP2 declaration 0x27a6190
    static int32 lGetAliveMinorIDs(lua_State * L);
    // XP2 declaration 0x27a6230
    static int32 lGetAliveBarbarians(lua_State * L);
    // XP2 declaration 0x27a62e0
    static int32 lGetAliveBarbarianIDs(lua_State * L);
};

inline const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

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
