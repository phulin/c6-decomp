#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Diplomacy/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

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

// Linux XP2 RVA 0x2780890
void IDiplomacyManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDiplomacyManager.cpp",
            30, 51, 0) IDiplomacyManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
