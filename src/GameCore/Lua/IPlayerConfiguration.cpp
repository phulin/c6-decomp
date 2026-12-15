#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd69d0
void IPlayerConfiguration::Register(lua_State* L) {
    detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cd69e0
int IPlayerConfiguration::pRegister(lua_State* L) {
    auto& config = ScriptMapBindings::Get(L).map.world.game.config;
    detail::pushGlobalTable(L, "PlayerConfigurations");
    for (int id = 0; id < 64; ++id) {
        Push(L, const_cast<GameCore::Configuration::Player::Instance*>(&config.GetPlayerConfiguration(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd6a90
void IPlayerConfiguration::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationTypeID", lGetCivilizationTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationTypeName", lGetCivilizationTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationDescription", lGetCivilizationDescription);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationShortDescription", lGetCivilizationShortDescription);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationLevelTypeID", lGetCivilizationLevelTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationLevelTypeName", lGetCivilizationLevelTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderTypeID", lGetLeaderTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderTypeName", lGetLeaderTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderName", lGetLeaderName);
    GameCore::Lua::detail::setMethod(L, t, "GetNickName", lGetNickName);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotName", lGetSlotName);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerName", lGetPlayerName);
    GameCore::Lua::detail::setMethod(L, t, "GetHandicapTypeID", lGetHandicapTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetColor", lGetColor);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotStatus", lGetSlotStatus);
    GameCore::Lua::detail::setMethod(L, t, "GetStartingPosition", lGetStartingPosition);
}

// Linux XP2 RVA 0x2cd6d60
int32_t IPlayerConfiguration::lGetStartingPosition(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetStartingPosition());
    return 1;
}

// Linux XP2 RVA 0x2cd6e80
int32_t IPlayerConfiguration::lGetCivilizationTypeID(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationTypeID);
}

// Linux XP2 RVA 0x2cd6e90
int32_t IPlayerConfiguration::lGetCivilizationTypeName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationTypeName);
}

// Linux XP2 RVA 0x2cd6ea0
int32_t IPlayerConfiguration::lGetCivilizationDescription(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetCivilizationDescription().data());
    return 1;
}

// Linux XP2 RVA 0x2cd6eb0
int32_t IPlayerConfiguration::lGetCivilizationShortDescription(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetCivilizationShortDescription().data());
    return 1;
}

// Linux XP2 RVA 0x2cd6ec0
int32_t IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID);
}

// Linux XP2 RVA 0x2cd6ed0
int32_t IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName);
}

// Linux XP2 RVA 0x2cd6ee0
int32_t IPlayerConfiguration::lGetLeaderTypeID(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderTypeID);
}

// Linux XP2 RVA 0x2cd6ef0
int32_t IPlayerConfiguration::lGetLeaderTypeName(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetLeaderTypeName);
}

// Linux XP2 RVA 0x2cd6f00
int32_t IPlayerConfiguration::lGetLeaderName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetLeaderName().data());
    return 1;
}

// Linux XP2 RVA 0x2cd6f10
int32_t IPlayerConfiguration::lGetNickName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetNickName().data());
    return 1;
}

// Linux XP2 RVA 0x2cd6f20
int32_t IPlayerConfiguration::lGetSlotName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetSlotName().data());
    return 1;
}

// Linux XP2 RVA 0x2cd6f30
int32_t IPlayerConfiguration::lGetPlayerName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1)->GetPlayerName(ScriptMapBindings::Get(L).map.world.game.config).data());
    return 1;
}

// Linux XP2 RVA 0x2cd6f40
int32_t IPlayerConfiguration::lGetHandicapTypeID(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetHandicapTypeID);
}

// Linux XP2 RVA 0x2cd6f50
int32_t IPlayerConfiguration::lGetColor(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetColor);
}

// Linux XP2 RVA 0x2cd6f60
int32_t IPlayerConfiguration::lGetSlotStatus(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Configuration::Player::Instance::GetSlotStatus);
}

// Linux XP2 RVA 0x2cd6e50
void IPlayerConfiguration::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd75c0
const char* IPlayerConfiguration::GetTypeName() { return "PlayerConfiguration"; }

} // namespace GameCore::Lua
