#include "GameCore/Lua/INotificationManager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/INotificationManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd0690
void INotificationManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lFind, "Find");
    RegisterMethod(L, lFindEndTurnBlocking, "FindEndTurnBlocking");
    RegisterMethod(L, lFindType, "FindType");
    RegisterMethod(L, lDismiss, "Dismiss");
    RegisterMethod(L, lGetAllEndTurnBlocking, "GetAllEndTurnBlocking");
    RegisterMethod(L, lGetFirstEndTurnBlocking, "GetFirstEndTurnBlocking");
    RegisterMethod(L, lGetList, "GetList");
    RegisterMethod(L, lRestoreVisualState, "RestoreVisualState");
    RegisterMethod(L, lSendNotification, "SendNotification");
}

// Linux XP2 RVA 0x2ce98d0
const char * INotificationManager::GetInstanceName() { return "NotificationManager"; }

} // namespace GameCore::Lua
