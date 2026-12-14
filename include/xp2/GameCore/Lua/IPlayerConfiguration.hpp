#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerConfiguration : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">> {
public:
    // XP2 declaration 0x2cd69d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd69e0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd6a90
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd6d60
    // DWARF: static int32 lGetStartingPosition(lua_State * L);
    static int32_t lGetStartingPosition(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd6e50
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd6e80
    // DWARF: static int32 lGetCivilizationTypeID(lua_State * L);
    static int32_t lGetCivilizationTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6e90
    // DWARF: static int32 lGetCivilizationTypeName(lua_State * L);
    static int32_t lGetCivilizationTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6ea0
    // DWARF: static int32 lGetCivilizationDescription(lua_State * L);
    static int32_t lGetCivilizationDescription(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6eb0
    // DWARF: static int32 lGetCivilizationShortDescription(lua_State * L);
    static int32_t lGetCivilizationShortDescription(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6ec0
    // DWARF: static int32 lGetCivilizationLevelTypeID(lua_State * L);
    static int32_t lGetCivilizationLevelTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6ed0
    // DWARF: static int32 lGetCivilizationLevelTypeName(lua_State * L);
    static int32_t lGetCivilizationLevelTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6ee0
    // DWARF: static int32 lGetLeaderTypeID(lua_State * L);
    static int32_t lGetLeaderTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6ef0
    // DWARF: static int32 lGetLeaderTypeName(lua_State * L);
    static int32_t lGetLeaderTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f00
    // DWARF: static int32 lGetLeaderName(lua_State * L);
    static int32_t lGetLeaderName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f10
    // DWARF: static int32 lGetNickName(lua_State * L);
    static int32_t lGetNickName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f20
    // DWARF: static int32 lGetSlotName(lua_State * L);
    static int32_t lGetSlotName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f30
    // DWARF: static int32 lGetPlayerName(lua_State * L);
    static int32_t lGetPlayerName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f40
    // DWARF: static int32 lGetHandicapTypeID(lua_State * L);
    static int32_t lGetHandicapTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f50
    // DWARF: static int32 lGetColor(lua_State * L);
    static int32_t lGetColor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6f60
    // DWARF: static int32 lGetSlotStatus(lua_State * L);
    static int32_t lGetSlotStatus(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd75c0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
