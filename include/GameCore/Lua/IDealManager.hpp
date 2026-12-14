#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IDealManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager> {
public:
    // XP2 declaration 0x2cab010
    static GameCore::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cab020
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cab0f0
    static int32_t lGetWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab180
    static int32_t lSendWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab210
    static int32_t lClearWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab280
    static int32_t lEnactWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab2f0
    static int32_t lAreWorkingDealsEqual(lua_State * L);
    // XP2 declaration 0x2cab360
    static int32_t lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab3c0
    static int32_t lHasPendingDeal(lua_State * L);
    // XP2 declaration 0x2cab420
    static int32_t lGetPossibleDealItems(lua_State * L);
    // XP2 declaration 0x2cab630
    static int32_t lGetPlayerDeals(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9950
    static const char* GetInstanceName() { return "DealManager"; }
};

} // namespace GameCore::Lua
