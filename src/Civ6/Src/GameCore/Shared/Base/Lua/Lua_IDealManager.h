#pragma once
namespace GameCore::Cache::Lua { class IDealManager; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IDealManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager> {
    friend class ::GameCore::Cache::Lua::IDealManager;
public:
    // XP2 declaration 0x2ce9950
    static const char * GetInstanceName();
    // XP2 declaration 0x2cab010
    static GameCore::Diplomacy::Deal::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cab020
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cab0f0
    static int32 lGetWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab420
    static int32 lGetPossibleDealItems(lua_State * L);
    // XP2 declaration 0x2cab180
    static int32 lSendWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab360
    static int32 lCopyIncomingToOutgoingWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab210
    static int32 lClearWorkingDeal(lua_State * L);
    // XP2 declaration 0x2cab2f0
    static int32 lAreWorkingDealsEqual(lua_State * L);
    // XP2 declaration 0x2cab3c0
    static int32 lHasPendingDeal(lua_State * L);
    // XP2 declaration 0x2cab630
    static int32 lGetPlayerDeals(lua_State * L);
    // XP2 declaration 0x2cab280
    static int32 lEnactWorkingDeal(lua_State * L);
};

inline const char * IDealManager::GetInstanceName() { return "DealManager"; }
}
