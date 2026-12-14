#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IBarbarians : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">> {
public:
    // XP2 declaration 0x276efe0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f050
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f060
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x276f310
    // DWARF: static int32 lGetTribeCampLocation(lua_State * L);
    static int32_t lGetTribeCampLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f370
    // DWARF: static int32 lGetTribeConversionDisabledHelp(lua_State * L);
    static int32_t lGetTribeConversionDisabledHelp(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f400
    // DWARF: static int32 lGetTribeInciteTargets(lua_State * L);
    static int32_t lGetTribeInciteTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f500
    // DWARF: static int32 lGetTribeRansomUnit(lua_State * L);
    static int32_t lGetTribeRansomUnit(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276f570
    IBarbarians();
protected:
    // XP2 declaration 0x276f590
    // DWARF: static int32 lGetTribeIndexAtLocation(lua_State * L);
    static int32_t lGetTribeIndexAtLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5a0
    // DWARF: static int32 lGetTribeType(lua_State * L);
    static int32_t lGetTribeType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5b0
    // DWARF: static int32 lGetTribeNameType(lua_State * L);
    static int32_t lGetTribeNameType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5c0
    // DWARF: static int32 lGetTribeConversionPointsRequired(lua_State * L);
    static int32_t lGetTribeConversionPointsRequired(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5d0
    // DWARF: static int32 lGetTribeConversionPoints(lua_State * L);
    static int32_t lGetTribeConversionPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5e0
    // DWARF: static int32 lGetTribeConversionPercent(lua_State * L);
    static int32_t lGetTribeConversionPercent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f5f0
    // DWARF: static int32 lGetTribeBribeTurnsRemaining(lua_State * L);
    static int32_t lGetTribeBribeTurnsRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f600
    // DWARF: static int32 lGetTribeInciteTargetPlayer(lua_State * L);
    static int32_t lGetTribeInciteTargetPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f610
    // DWARF: static int32 lGetTribeInciteSourcePlayer(lua_State * L);
    static int32_t lGetTribeInciteSourcePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f620
    // DWARF: static int32 lGetTribeInciteCost(lua_State * L);
    static int32_t lGetTribeInciteCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276f630
    // DWARF: static int32 lIsClanExcludeUnitType(lua_State * L);
    static int32_t lIsClanExcludeUnitType(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276ff30
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
