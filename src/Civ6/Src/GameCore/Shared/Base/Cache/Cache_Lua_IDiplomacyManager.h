#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Diplomacy { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IDiplomacyManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager> {
public:
    // XP2 declaration 0x2780890
    static void Register(lua_State * L);
    // XP2 declaration 0x2781580
    static const char * GetInstanceName();
    // XP2 declaration 0x2780900
    static GameCore::Cache::Diplomacy::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2780910
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2780a60
    static int32 lGetKeyName(lua_State * L);
    // XP2 declaration 0x2780a90
    static int32 lFindTextKey(lua_State * L);
    // XP2 declaration 0x2780b90
    static int32 lFindReasonTextKey(lua_State * L);
    // XP2 declaration 0x2780ca0
    static int32 lFindReasonAgendaTextKey(lua_State * L);
    // XP2 declaration 0x2780db0
    static int32 lRequestSession(lua_State * L);
    // XP2 declaration 0x2780eb0
    static int32 lAddResponse(lua_State * L);
    // XP2 declaration 0x2780f40
    static int32 lAddStatement(lua_State * L);
    // XP2 declaration 0x2780e40
    static int32 lAddCommand(lua_State * L);
    // XP2 declaration 0x2780fd0
    static int32 lCloseSession(lua_State * L);
    // XP2 declaration 0x2781000
    static int32 lSendAction(lua_State * L);
    // XP2 declaration 0x27810e0
    static int32 lTestAction(lua_State * L);
    // XP2 declaration 0x2781220
    static int32 lFindOpenSessionID(lua_State * L);
    // XP2 declaration 0x2781280
    static int32 lGetSessionInfo(lua_State * L);
    // XP2 declaration 0x2781380
    static int32 lHasQueuedSession(lua_State * L);
    // XP2 declaration 0x27813b0
    static int32 lIsSessionIDOpen(lua_State * L);
};

inline const char * IDiplomacyManager::GetInstanceName() { return "DiplomacyManager"; }
}
