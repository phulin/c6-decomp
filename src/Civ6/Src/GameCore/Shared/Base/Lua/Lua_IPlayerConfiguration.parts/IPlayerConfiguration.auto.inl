#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerConfiguration.h"
namespace GameCore::Lua {
inline const char * IPlayerConfiguration::GetTypeName() { return "PlayerConfiguration"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
namespace GameCore::Lua {
inline void IPlayerConfiguration::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationTypeName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetLeaderTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderTypeName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetColor(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetColor);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationDescription(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationDescription);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationShortDescription(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationShortDescription);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetLeaderName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetNickName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetNickName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetSlotName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetSlotName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetCivilizationTypeID);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetCivilizationLevelTypeID);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetLeaderTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetLeaderTypeID);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetPlayerName(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetPlayerName);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetHandicapTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetHandicapTypeID);
}
}
namespace GameCore::Lua {
inline int32 IPlayerConfiguration::lGetSlotStatus(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetSlotStatus);
}
}
