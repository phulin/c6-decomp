#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IDealManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cab020
void IDealManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWorkingDeal, "GetWorkingDeal");
    RegisterMethod(L, lSendWorkingDeal, "SendWorkingDeal");
    RegisterMethod(L, lClearWorkingDeal, "ClearWorkingDeal");
    RegisterMethod(L, lEnactWorkingDeal, "EnactWorkingDeal");
    RegisterMethod(L, lAreWorkingDealsEqual, "AreWorkingDealsEqual");
    RegisterMethod(L, lCopyIncomingToOutgoingWorkingDeal, "CopyIncomingToOutgoingWorkingDeal");
    RegisterMethod(L, lHasPendingDeal, "HasPendingDeal");
    RegisterMethod(L, lGetPossibleDealItems, "GetPossibleDealItems");
    RegisterMethod(L, lGetPlayerDeals, "GetPlayerDeals");
}

// Linux XP2 RVA 0x2ce9950
const char * IDealManager::GetInstanceName() { return "DealManager"; }

} // namespace GameCore::Lua
