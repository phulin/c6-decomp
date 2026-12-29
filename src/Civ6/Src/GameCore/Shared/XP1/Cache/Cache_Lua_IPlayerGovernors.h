#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Governors; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors> {
public:
    // XP2 declaration 0x27a39a0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a3a20
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a3a10
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27a4b50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a4440
    static int32 lCanAppoint(lua_State * L);
    // XP2 declaration 0x27a3dd0
    static int32 lCanAppointGovernor(lua_State * L);
    // XP2 declaration 0x27a3e30
    static int32 lCanEverAppointGovernor(lua_State * L);
    // XP2 declaration 0x27a4450
    static int32 lCanPromote(lua_State * L);
    // XP2 declaration 0x27a4430
    static int32 lGetGovernorPoints(lua_State * L);
    // XP2 declaration 0x27a4460
    static int32 lGetGovernorPointsSpent(lua_State * L);
    // XP2 declaration 0x27a3e90
    static int32 lHasGovernor(lua_State * L);
    // XP2 declaration 0x27a3ef0
    static int32 lIsGovernorEstablished(lua_State * L);
    // XP2 declaration 0x27a3f40
    static int32 lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x27a3fa0
    static int32 lGetAssignedCity(lua_State * L);
    // XP2 declaration 0x27a4000
    static int32 lGetGovernor(lua_State * L);
    // XP2 declaration 0x27a4060
    static int32 lGetGovernorList(lua_State * L);
    // XP2 declaration 0x27a4300
    static int32 lCanPromoteGovernor(lua_State * L);
    // XP2 declaration 0x27a4360
    static int32 lCanEarnPromotion(lua_State * L);
    // XP2 declaration 0x27a4140
    static int32 lGetTurnsToEstablish(lua_State * L);
    // XP2 declaration 0x27a4470
    static int32 lGetBaseTurnsUntilEstablished(lua_State * L);
    // XP2 declaration 0x27a41a0
    static int32 lCanAssignGovernor(lua_State * L);
    // XP2 declaration 0x27a4480
    static int32 lHasTitleBeenConsidered(lua_State * L);
    // XP2 declaration 0x27a4490
    static int32 lSetTitleConsidered(lua_State * L);
    // XP2 declaration 0x27a44a0
    static int32 lGetSecretSociety(lua_State * L);
    // XP2 declaration 0x27a44b0
    static int32 lIsAwareOfSecretSociety(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"

namespace GameCore::Cache::Lua {
inline const char * IPlayerGovernors::GetTypeName() { return "CachePlayerGovernors"; }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lCanAppoint(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanAppoint);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lCanPromote(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanPromote);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPoints);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPointsSpent);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lHasTitleBeenConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::HasTitleBeenConsidered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lSetTitleConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::SetTitleConsidered);
}
}

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a44a0
inline int32 IPlayerGovernors::lGetSecretSociety(lua_State * L) {
    return BasicLuaMethod<GameCore::HashID>(L, &GameCore::Cache::Player::Governors::GetSecretSociety);
}

// Linux XP2 RVA 0x27a44b0
inline int32 IPlayerGovernors::lIsAwareOfSecretSociety(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::HashID>(L, &GameCore::Cache::Player::Governors::IsAwareOfSecretSociety);
}

} // namespace GameCore::Cache::Lua
