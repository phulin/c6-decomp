#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Player { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerConfiguration : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance> {
public:
    // XP2 declaration 0x2cd69d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd6a90
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd6e50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd75c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd69e0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cd6e80
    static int32 lGetCivilizationTypeID(lua_State * L);
    // XP2 declaration 0x2cd6e90
    static int32 lGetCivilizationTypeName(lua_State * L);
    // XP2 declaration 0x2cd6ea0
    static int32 lGetCivilizationDescription(lua_State * L);
    // XP2 declaration 0x2cd6eb0
    static int32 lGetCivilizationShortDescription(lua_State * L);
    // XP2 declaration 0x2cd6ec0
    static int32 lGetCivilizationLevelTypeID(lua_State * L);
    // XP2 declaration 0x2cd6ed0
    static int32 lGetCivilizationLevelTypeName(lua_State * L);
    // XP2 declaration 0x2cd6ee0
    static int32 lGetLeaderTypeID(lua_State * L);
    // XP2 declaration 0x2cd6ef0
    static int32 lGetLeaderTypeName(lua_State * L);
    // XP2 declaration 0x2cd6f00
    static int32 lGetLeaderName(lua_State * L);
    // XP2 declaration 0x2cd6f10
    static int32 lGetNickName(lua_State * L);
    // XP2 declaration 0x2cd6f20
    static int32 lGetSlotName(lua_State * L);
    // XP2 declaration 0x2cd6f30
    static int32 lGetPlayerName(lua_State * L);
    // XP2 declaration 0x2cd6f40
    static int32 lGetHandicapTypeID(lua_State * L);
    // XP2 declaration 0x2cd6f50
    static int32 lGetColor(lua_State * L);
    // XP2 declaration 0x2cd6f60
    static int32 lGetSlotStatus(lua_State * L);
    // XP2 declaration 0x2cd6d60
    static int32 lGetStartingPosition(lua_State * L);
};

} // namespace GameCore::Lua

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
