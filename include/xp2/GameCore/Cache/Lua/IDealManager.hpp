#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IDealManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager">> {
public:
    // XP2 declaration 0x2780050
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27800c0
    // DWARF: static GameCore::Cache::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::Diplomacy::Deal::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27800d0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27801c0
    // DWARF: static int32 lGetWorkingDeal(lua_State * L);
    static int32_t lGetWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27801d0
    // DWARF: static int32 lEditWorkingDeal(lua_State * L);
    static int32_t lEditWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27801e0
    // DWARF: static int32 lClearWorkingDeal(lua_State * L);
    static int32_t lClearWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27801f0
    // DWARF: static int32 lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    static int32_t lCopyIncomingToOutgoingWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780200
    // DWARF: static int32 lSendWorkingDeal(lua_State * L);
    static int32_t lSendWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780210
    // DWARF: static int32 lHasPendingDeal(lua_State * L);
    static int32_t lHasPendingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780220
    // DWARF: static int32 lAreWorkingDealsEqual(lua_State * L);
    static int32_t lAreWorkingDealsEqual(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780230
    // DWARF: static int32 lGetPossibleDealItems(lua_State * L);
    static int32_t lGetPossibleDealItems(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780240
    // DWARF: static int32 lViewPendingDeal(lua_State * L);
    static int32_t lViewPendingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780280
    // DWARF: static int32 lGetPlayerDeals(lua_State * L);
    static int32_t lGetPlayerDeals(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2780290
    IDealManager();
    // XP2 declaration 0x27803a0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
