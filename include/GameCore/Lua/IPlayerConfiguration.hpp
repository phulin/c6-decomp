#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerConfiguration : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance> {
public:
    // XP2 declaration 0x2cd69d0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cd69e0
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x2cd6a90
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd6d60
    static int32_t lGetStartingPosition(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd6e50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cd6e80
    static int32_t lGetCivilizationTypeID(lua_State * L);
    // XP2 declaration 0x2cd6e90
    static int32_t lGetCivilizationTypeName(lua_State * L);
    // XP2 declaration 0x2cd6ea0
    static int32_t lGetCivilizationDescription(lua_State * L);
    // XP2 declaration 0x2cd6eb0
    static int32_t lGetCivilizationShortDescription(lua_State * L);
    // XP2 declaration 0x2cd6ec0
    static int32_t lGetCivilizationLevelTypeID(lua_State * L);
    // XP2 declaration 0x2cd6ed0
    static int32_t lGetCivilizationLevelTypeName(lua_State * L);
    // XP2 declaration 0x2cd6ee0
    static int32_t lGetLeaderTypeID(lua_State * L);
    // XP2 declaration 0x2cd6ef0
    static int32_t lGetLeaderTypeName(lua_State * L);
    // XP2 declaration 0x2cd6f00
    static int32_t lGetLeaderName(lua_State * L);
    // XP2 declaration 0x2cd6f10
    static int32_t lGetNickName(lua_State * L);
    // XP2 declaration 0x2cd6f20
    static int32_t lGetSlotName(lua_State * L);
    // XP2 declaration 0x2cd6f30
    static int32_t lGetPlayerName(lua_State * L);
    // XP2 declaration 0x2cd6f40
    static int32_t lGetHandicapTypeID(lua_State * L);
    // XP2 declaration 0x2cd6f50
    static int32_t lGetColor(lua_State * L);
    // XP2 declaration 0x2cd6f60
    static int32_t lGetSlotStatus(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd75c0
    static const char* GetTypeName() { return "PlayerConfiguration"; }
};

} // namespace GameCore::Lua
