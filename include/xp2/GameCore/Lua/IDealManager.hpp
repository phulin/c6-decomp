#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IDealManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager">> {
public:
    // XP2 declaration 0x2cab010
    // DWARF: static GameCore::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    static GameCore::Diplomacy::Deal::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cab020
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cab0f0
    // DWARF: static int32 lGetWorkingDeal(lua_State * L);
    static int32_t lGetWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab180
    // DWARF: static int32 lSendWorkingDeal(lua_State * L);
    static int32_t lSendWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab210
    // DWARF: static int32 lClearWorkingDeal(lua_State * L);
    static int32_t lClearWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab280
    // DWARF: static int32 lEnactWorkingDeal(lua_State * L);
    static int32_t lEnactWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab2f0
    // DWARF: static int32 lAreWorkingDealsEqual(lua_State * L);
    static int32_t lAreWorkingDealsEqual(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab360
    // DWARF: static int32 lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    static int32_t lCopyIncomingToOutgoingWorkingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab3c0
    // DWARF: static int32 lHasPendingDeal(lua_State * L);
    static int32_t lHasPendingDeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab420
    // DWARF: static int32 lGetPossibleDealItems(lua_State * L);
    static int32_t lGetPossibleDealItems(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cab630
    // DWARF: static int32 lGetPlayerDeals(lua_State * L);
    static int32_t lGetPlayerDeals(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9950
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
