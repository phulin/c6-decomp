#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reporting::Notification { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class INotificationManager : public GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager> {
public:
    // XP2 declaration 0x2ce98d0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cd0680
    static GameCore::Reporting::Notification::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cd0690
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cd0760
    static int32 lFind(lua_State * L);
    // XP2 declaration 0x2cd07e0
    static int32 lFindEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0850
    static int32 lFindType(lua_State * L);
    // XP2 declaration 0x2cd08c0
    static int32 lDismiss(lua_State * L);
    // XP2 declaration 0x2cd09b0
    static int32 lGetAllEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0b20
    static int32 lGetFirstEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0b60
    static int32 lGetList(lua_State * L);
    // XP2 declaration 0x2cd0c90
    static int32 lRestoreVisualState(lua_State * L);
    // XP2 declaration 0x2cd0cc0
    static int32 lSendNotification(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * INotificationManager::GetInstanceName() { return "NotificationManager"; }
}
