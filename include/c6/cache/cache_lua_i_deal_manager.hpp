#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IDealManager
namespace GameCore::Cache::Lua {
class IDealManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager> {
public:
    // XP2 declaration 0x2780290
    IDealManager();
    // XP2 declaration 0x2780050
    static void Register(lua_State * L);
    // XP2 declaration 0x27803a0
    static const char * GetInstanceName();
    // XP2 declaration 0x27800c0
    static GameCore::Cache::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27800d0
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x27801d0
    static int32 lEditWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801c0
    static int32 lGetWorkingDeal(lua_State * L);
    // XP2 declaration 0x2780200
    static int32 lSendWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801f0
    static int32 lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    // XP2 declaration 0x27801e0
    static int32 lClearWorkingDeal(lua_State * L);
    // XP2 declaration 0x2780220
    static int32 lAreWorkingDealsEqual(lua_State * L);
    // XP2 declaration 0x2780210
    static int32 lHasPendingDeal(lua_State * L);
    // XP2 declaration 0x2780230
    static int32 lGetPossibleDealItems(lua_State * L);
    // XP2 declaration 0x2780240
    static int32 lViewPendingDeal(lua_State * L);
    // XP2 declaration 0x2780280
    static int32 lGetPlayerDeals(lua_State * L);
};
}
#endif // XP2 scaffold
