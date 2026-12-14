#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IDistrict : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">> {
public:
    // XP2 declaration 0x2ca3d00
    static const char * GetTypeName();
    // XP2 declaration 0x2caba10
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cabd40
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabd90
    // DWARF: static int32 lSetPillaged(lua_State * L);
    static int32_t lSetPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabe00
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabe40
    // DWARF: static int32 lGetDefenseStrength(lua_State * L);
    static int32_t lGetDefenseStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabe80
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabeb0
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cabf30
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cabf40
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabf50
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabf60
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabf70
    // DWARF: static int32 lIsComplete(lua_State * L);
    static int32_t lIsComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabf80
    // DWARF: static int32 lIsPillaged(lua_State * L);
    static int32_t lIsPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabf90
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabfa0
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabfb0
    // DWARF: static int32 lGetDamage(lua_State * L);
    static int32_t lGetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabfc0
    // DWARF: static int32 lSetDamage(lua_State * L);
    static int32_t lSetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabfd0
    // DWARF: static int32 lChangeDamage(lua_State * L);
    static int32_t lChangeDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabfe0
    // DWARF: static int32 lGetMaxDamage(lua_State * L);
    static int32_t lGetMaxDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cabff0
    // DWARF: static int32 lGetYield(lua_State * L);
    static int32_t lGetYield(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
