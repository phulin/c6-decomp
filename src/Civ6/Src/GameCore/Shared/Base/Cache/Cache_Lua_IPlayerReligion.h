#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> {
public:
    // XP2 declaration 0x27a66c0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a6740
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a6730
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e950
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a6a50
    static int32 lGetFaithYield(lua_State * L);
    // XP2 declaration 0x27a6a60
    static int32 lGetFaithYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a6a70
    static int32 lGetFaithBalance(lua_State * L);
    // XP2 declaration 0x27a6a80
    static int32 lGetReligionTypeCreated(lua_State * L);
    // XP2 declaration 0x27a6a90
    static int32 lGetPantheon(lua_State * L);
    // XP2 declaration 0x27a6aa0
    static int32 lCanCreatePantheon(lua_State * L);
    // XP2 declaration 0x27a6ab0
    static int32 lHasReligiousFoundingUnit(lua_State * L);
    // XP2 declaration 0x27a6ac0
    static int32 lHasLaunchedInquisition(lua_State * L);
    // XP2 declaration 0x27a6ad0
    static int32 lGetReligionInMajorityOfCities(lua_State * L);
    // XP2 declaration 0x27a6ae0
    static int32 lGetNumBeliefsEarned(lua_State * L);
    // XP2 declaration 0x27a6960
    static int32 lGetHolyCityID(lua_State * L);
    // XP2 declaration 0x27a69a0
    static int32 lCanAfford(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerReligion::GetTypeName() { return "CachePlayerReligion"; }
}

namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::CanCreatePantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetFaithBalance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithBalance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetFaithYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetFaithYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithYieldToolTip);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetNumBeliefsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetNumBeliefsEarned);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetPantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetPantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetReligionInMajorityOfCities);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetReligionTypeCreated);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::HasLaunchedInquisition);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerReligion::lHasReligiousFoundingUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::HasReligiousFoundingUnit);
}
}
