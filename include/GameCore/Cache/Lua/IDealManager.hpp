#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IDealManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager> {
public:
    // XP2 declaration 0x2780050
    static void Register(lua_State * L);
    // XP2 declaration 0x27800c0
    static GameCore::Cache::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27800d0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27801c0
    static int32_t lGetWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801d0
    static int32_t lEditWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801e0
    static int32_t lClearWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801f0
    static int32_t lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    // XP2 declaration 0x2780200
    static int32_t lSendWorkingDeal(lua_State * L);
    // XP2 declaration 0x2780210
    static int32_t lHasPendingDeal(lua_State * L);
    // XP2 declaration 0x2780220
    static int32_t lAreWorkingDealsEqual(lua_State * L);
    // XP2 declaration 0x2780230
    static int32_t lGetPossibleDealItems(lua_State * L);
    // XP2 declaration 0x2780240
    static int32_t lViewPendingDeal(lua_State * L);
    // XP2 declaration 0x2780280
    static int32_t lGetPlayerDeals(lua_State * L);
public:
    // XP2 declaration 0x2780290
    IDealManager();
    // Linux XP2 RVA 0x27803a0
    static const char* GetInstanceName() { return "DealManager"; }
};

} // namespace GameCore::Cache::Lua
