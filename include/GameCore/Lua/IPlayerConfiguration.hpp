#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerConfiguration : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance> {
public:
    static void Register(lua_State * L);
protected:
    static int pRegister(lua_State * L);
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetStartingPosition(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd6e50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetCivilizationTypeID(lua_State * L);
    static int32_t lGetCivilizationTypeName(lua_State * L);
    static int32_t lGetCivilizationDescription(lua_State * L);
    static int32_t lGetCivilizationShortDescription(lua_State * L);
    static int32_t lGetCivilizationLevelTypeID(lua_State * L);
    static int32_t lGetCivilizationLevelTypeName(lua_State * L);
    static int32_t lGetLeaderTypeID(lua_State * L);
    static int32_t lGetLeaderTypeName(lua_State * L);
    static int32_t lGetLeaderName(lua_State * L);
    static int32_t lGetNickName(lua_State * L);
    static int32_t lGetSlotName(lua_State * L);
    static int32_t lGetPlayerName(lua_State * L);
    static int32_t lGetHandicapTypeID(lua_State * L);
    static int32_t lGetColor(lua_State * L);
    static int32_t lGetSlotStatus(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd75c0
    static const char* GetTypeName() { return "PlayerConfiguration"; }
};

} // namespace GameCore::Lua
