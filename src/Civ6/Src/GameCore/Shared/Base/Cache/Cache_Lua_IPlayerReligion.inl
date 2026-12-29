#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerReligion::GetTypeName() { return "CachePlayerReligion"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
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
