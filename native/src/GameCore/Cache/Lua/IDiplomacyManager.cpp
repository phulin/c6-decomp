#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "GameCore/Cache/Diplomacy/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780910
void IDiplomacyManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetKeyName, "GetKeyName");
    RegisterMethod(L, lFindTextKey, "FindTextKey");
    RegisterMethod(L, lFindReasonTextKey, "FindReasonTextKey");
    RegisterMethod(L, lFindReasonAgendaTextKey, "FindReasonAgendaTextKey");
    RegisterMethod(L, lRequestSession, "RequestSession");
    RegisterMethod(L, lAddCommand, "AddCommand");
    RegisterMethod(L, lAddResponse, "AddResponse");
    RegisterMethod(L, lAddStatement, "AddStatement");
    RegisterMethod(L, lCloseSession, "CloseSession");
    RegisterMethod(L, lSendAction, "SendAction");
    RegisterMethod(L, lTestAction, "TestAction");
    RegisterMethod(L, lFindOpenSessionID, "FindOpenSessionID");
    RegisterMethod(L, lGetSessionInfo, "GetSessionInfo");
    RegisterMethod(L, lHasQueuedSession, "HasQueuedSession");
    RegisterMethod(L, lIsSessionIDOpen, "IsSessionIDOpen");
}

// Linux XP2 RVA 0x2781580
const char * IDiplomacyManager::GetInstanceName() { return "DiplomacyManager"; }

} // namespace GameCore::Cache::Lua
