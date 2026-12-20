#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "lua_State.hpp"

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

// Linux XP2 RVA 0x2cd75c0
const char * IPlayerConfiguration::GetTypeName() { return "PlayerConfiguration"; }

} // namespace GameCore::Lua
