#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "Lua/Table.inl"
#include "au/GameCore/Lua/IPlayerConfiguration.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6e50
void IPlayerConfiguration::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd6e90
int32 IPlayerConfiguration::lGetCivilizationTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationTypeName);
}

// Linux XP2 RVA 0x2cd6ed0
int32 IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName);
}

// Linux XP2 RVA 0x2cd6ef0
int32 IPlayerConfiguration::lGetLeaderTypeName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderTypeName);
}

// Linux XP2 RVA 0x2cd6f50
int32 IPlayerConfiguration::lGetColor(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetColor);
}

// Linux XP2 RVA 0x2cd69d0
void IPlayerConfiguration::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cd6a90
void IPlayerConfiguration::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCivilizationTypeID, 0, "lGetCivilizationTypeID", 0);
    lua_setfield(L, t, "GetCivilizationTypeID");
    hks_pushnamedcclosure(L, lGetCivilizationTypeName, 0, "lGetCivilizationTypeName", 0);
    lua_setfield(L, t, "GetCivilizationTypeName");
    hks_pushnamedcclosure(L, lGetCivilizationDescription, 0, "lGetCivilizationDescription", 0);
    lua_setfield(L, t, "GetCivilizationDescription");
    hks_pushnamedcclosure(L, lGetCivilizationShortDescription, 0, "lGetCivilizationShortDescription", 0);
    lua_setfield(L, t, "GetCivilizationShortDescription");
    hks_pushnamedcclosure(L, lGetCivilizationLevelTypeID, 0, "lGetCivilizationLevelTypeID", 0);
    lua_setfield(L, t, "GetCivilizationLevelTypeID");
    hks_pushnamedcclosure(L, lGetCivilizationLevelTypeName, 0, "lGetCivilizationLevelTypeName", 0);
    lua_setfield(L, t, "GetCivilizationLevelTypeName");
    hks_pushnamedcclosure(L, lGetLeaderTypeID, 0, "lGetLeaderTypeID", 0);
    lua_setfield(L, t, "GetLeaderTypeID");
    hks_pushnamedcclosure(L, lGetLeaderTypeName, 0, "lGetLeaderTypeName", 0);
    lua_setfield(L, t, "GetLeaderTypeName");
    hks_pushnamedcclosure(L, lGetLeaderName, 0, "lGetLeaderName", 0);
    lua_setfield(L, t, "GetLeaderName");
    hks_pushnamedcclosure(L, lGetNickName, 0, "lGetNickName", 0);
    lua_setfield(L, t, "GetNickName");
    hks_pushnamedcclosure(L, lGetSlotName, 0, "lGetSlotName", 0);
    lua_setfield(L, t, "GetSlotName");
    hks_pushnamedcclosure(L, lGetPlayerName, 0, "lGetPlayerName", 0);
    lua_setfield(L, t, "GetPlayerName");
    hks_pushnamedcclosure(L, lGetHandicapTypeID, 0, "lGetHandicapTypeID", 0);
    lua_setfield(L, t, "GetHandicapTypeID");
    hks_pushnamedcclosure(L, lGetColor, 0, "lGetColor", 0);
    lua_setfield(L, t, "GetColor");
    hks_pushnamedcclosure(L, lGetSlotStatus, 0, "lGetSlotStatus", 0);
    lua_setfield(L, t, "GetSlotStatus");
    hks_pushnamedcclosure(L, lGetStartingPosition, 0, "lGetStartingPosition", 0);
    lua_setfield(L, t, "GetStartingPosition");
}

// Linux XP2 RVA 0x2cd6ea0
int32 IPlayerConfiguration::lGetCivilizationDescription(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationDescription);
}

// Linux XP2 RVA 0x2cd6eb0
int32 IPlayerConfiguration::lGetCivilizationShortDescription(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationShortDescription);
}

// Linux XP2 RVA 0x2cd6f00
int32 IPlayerConfiguration::lGetLeaderName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderName);
}

// Linux XP2 RVA 0x2cd6f10
int32 IPlayerConfiguration::lGetNickName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetNickName);
}

// Linux XP2 RVA 0x2cd6f20
int32 IPlayerConfiguration::lGetSlotName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetSlotName);
}

// Linux XP2 RVA 0x2cd6e80
int32 IPlayerConfiguration::lGetCivilizationTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetCivilizationTypeID);
}

// Linux XP2 RVA 0x2cd6ec0
int32 IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetCivilizationLevelTypeID);
}

// Linux XP2 RVA 0x2cd6ee0
int32 IPlayerConfiguration::lGetLeaderTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetLeaderTypeID);
}

// Linux XP2 RVA 0x2cd6f30
int32 IPlayerConfiguration::lGetPlayerName(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetPlayerName);
}

// Linux XP2 RVA 0x2cd6f40
int32 IPlayerConfiguration::lGetHandicapTypeID(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetHandicapTypeID);
}

// Linux XP2 RVA 0x2cd6f60
int32 IPlayerConfiguration::lGetSlotStatus(lua_State* L) {
    return BasicLuaMethod(L, &Configuration::Player::Instance::GetSlotStatus);
}

// Linux XP2 RVA 0x2cd6d60
int32 IPlayerConfiguration::lGetStartingPosition(lua_State* L) {
    auto* pPlayerConfig = GetInstance(L, 1, true);
    const auto location = pPlayerConfig->GetStartingPosition();

    lua_createtable(L, 0, 2);
    ::Lua::Table kLuaTable(L, -1);
    kLuaTable["x"] = location.x;
    kLuaTable["y"] = location.y;
    return 1;
}

// Linux XP2 RVA 0x2cd69e0
int IPlayerConfiguration::pRegister(lua_State* L) {
    const auto* config = Context::Globals::GetConfiguration();
    lua_getglobal(L, "PlayerConfigurations");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "PlayerConfigurations");
    }
    for (int id = 0; id < 64; ++id) {
        Push(L, const_cast<GameCore::Configuration::Player::Instance*>(&config->GetPlayerConfiguration(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

} // namespace GameCore::Lua
