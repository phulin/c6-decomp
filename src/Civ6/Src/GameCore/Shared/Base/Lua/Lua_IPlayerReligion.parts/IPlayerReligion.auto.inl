#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerReligion.h"
namespace GameCore::Lua {
inline const char * IPlayerReligion::GetTypeName() { return "PlayerReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Lua {
inline void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &Player::Religion::HasLaunchedInquisition);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetFaithYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lSetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::SetFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lChangeFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::ChangeFaithBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetPantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetPantheon);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lCanCreatePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::CanCreatePantheon);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetReligionInMajorityOfCities(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionInMajorityOfCities);
}
}
namespace GameCore::Lua {
inline int32 IPlayerReligion::lGetReligionTypeCreated(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionTypeCreated);
}
}
