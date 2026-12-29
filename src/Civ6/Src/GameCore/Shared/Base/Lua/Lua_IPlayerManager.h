#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> {
public:
    // XP2 declaration 0x2cdaaf0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdbc90
    static const char * GetInstanceName();
    // XP2 declaration 0x2cdab60
    static GameCore::Player::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cdab70
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cdbb40
    static int32 lGetWasEverAliveCount(lua_State * L);
    // XP2 declaration 0x2cdbb50
    static int32 lGetAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb60
    static int32 lGetWasEverAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb70
    static int32 lGetAliveMinorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb80
    static int32 lGetAliveBarbariansCount(lua_State * L);
    // XP2 declaration 0x2cdade0
    static int32 lIsValid(lua_State * L);
    // XP2 declaration 0x2cdae40
    static int32 lIsValidID(lua_State * L);
    // XP2 declaration 0x2cdaea0
    static int32 lIsAlive(lua_State * L);
    // XP2 declaration 0x2cdaf00
    static int32 lWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cdaf60
    static int32 lGetPlayer(lua_State * L);
    // XP2 declaration 0x2cdafd0
    static int32 lGetAlive(lua_State * L);
    // XP2 declaration 0x2cdb080
    static int32 lGetAliveIDs(lua_State * L);
    // XP2 declaration 0x2cdb120
    static int32 lGetWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cdb1d0
    static int32 lGetWasEverAliveIDs(lua_State * L);
    // XP2 declaration 0x2cdb270
    static int32 lGetAliveMajors(lua_State * L);
    // XP2 declaration 0x2cdb320
    static int32 lGetAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x2cdb3c0
    static int32 lGetWasEverAliveMajors(lua_State * L);
    // XP2 declaration 0x2cdb470
    static int32 lGetWasEverAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x2cdb510
    static int32 lGetAliveMinors(lua_State * L);
    // XP2 declaration 0x2cdb5c0
    static int32 lGetAliveMinorIDs(lua_State * L);
    // XP2 declaration 0x2cdb660
    static int32 lGetAliveBarbarians(lua_State * L);
    // XP2 declaration 0x2cdb710
    static int32 lGetAliveBarbarianIDs(lua_State * L);
    // XP2 declaration 0x2cdb7b0
    static int32 lSetLocalObserverTo(lua_State * L);
    // XP2 declaration 0x2cdb7e0
    static int32 lSetLocalPlayerAndObserver(lua_State * L);
    // XP2 declaration 0x2cdb830
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cdb8f0
    static int32 lGetDefaultProperty(lua_State * L);
    // XP2 declaration 0x2cdb990
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2cdba90
    static int32 lSetDefaultProperty(lua_State * L);
};

} // namespace GameCore::Lua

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
