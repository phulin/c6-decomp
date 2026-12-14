#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IBarbarians : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager> {
public:
    // XP2 declaration 0x276efe0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x276f050
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x276f060
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x276f310
    static int32_t lGetTribeCampLocation(lua_State * L);
    // XP2 declaration 0x276f370
    static int32_t lGetTribeConversionDisabledHelp(lua_State * L);
    // XP2 declaration 0x276f400
    static int32_t lGetTribeInciteTargets(lua_State * L);
    // XP2 declaration 0x276f500
    static int32_t lGetTribeRansomUnit(lua_State * L);
public:
    // XP2 declaration 0x276f570
    IBarbarians();
protected:
    // XP2 declaration 0x276f590
    static int32_t lGetTribeIndexAtLocation(lua_State * L);
    // XP2 declaration 0x276f5a0
    static int32_t lGetTribeType(lua_State * L);
    // XP2 declaration 0x276f5b0
    static int32_t lGetTribeNameType(lua_State * L);
    // XP2 declaration 0x276f5c0
    static int32_t lGetTribeConversionPointsRequired(lua_State * L);
    // XP2 declaration 0x276f5d0
    static int32_t lGetTribeConversionPoints(lua_State * L);
    // XP2 declaration 0x276f5e0
    static int32_t lGetTribeConversionPercent(lua_State * L);
    // XP2 declaration 0x276f5f0
    static int32_t lGetTribeBribeTurnsRemaining(lua_State * L);
    // XP2 declaration 0x276f600
    static int32_t lGetTribeInciteTargetPlayer(lua_State * L);
    // XP2 declaration 0x276f610
    static int32_t lGetTribeInciteSourcePlayer(lua_State * L);
    // XP2 declaration 0x276f620
    static int32_t lGetTribeInciteCost(lua_State * L);
    // XP2 declaration 0x276f630
    static int32_t lIsClanExcludeUnitType(lua_State * L);
public:
    // Linux XP2 RVA 0x276ff30
    static const char* GetTypeName() { return "CacheBarbarians"; }
};

} // namespace GameCore::Cache::Lua
