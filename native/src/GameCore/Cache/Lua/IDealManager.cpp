#include "GameCore/Cache/Lua/IDealManager.hpp"
#include "GameCore/Cache/Diplomacy/Deal/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27800d0
void IDealManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWorkingDeal, "GetWorkingDeal");
    RegisterMethod(L, lEditWorkingDeal, "EditWorkingDeal");
    RegisterMethod(L, lClearWorkingDeal, "ClearWorkingDeal");
    RegisterMethod(L, lCopyIncomingToOutgoingWorkingDeal, "CopyIncomingToOutgoingWorkingDeal");
    RegisterMethod(L, lSendWorkingDeal, "SendWorkingDeal");
    RegisterMethod(L, lHasPendingDeal, "HasPendingDeal");
    RegisterMethod(L, lAreWorkingDealsEqual, "AreWorkingDealsEqual");
    RegisterMethod(L, lGetPossibleDealItems, "GetPossibleDealItems");
    RegisterMethod(L, lViewPendingDeal, "ViewPendingDeal");
    RegisterMethod(L, lGetPlayerDeals, "GetPlayerDeals");
}

// Linux XP2 RVA 0x27803a0
const char * IDealManager::GetInstanceName() { return "DealManager"; }

} // namespace GameCore::Cache::Lua
