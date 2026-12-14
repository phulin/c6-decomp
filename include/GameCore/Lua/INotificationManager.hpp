#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class INotificationManager : public GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager> {
public:
    // XP2 declaration 0x2cd0680
    static GameCore::Reporting::Notification::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cd0690
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cd0760
    static int32_t lFind(lua_State * L);
    // XP2 declaration 0x2cd07e0
    static int32_t lFindEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0850
    static int32_t lFindType(lua_State * L);
    // XP2 declaration 0x2cd08c0
    static int32_t lDismiss(lua_State * L);
    // XP2 declaration 0x2cd09b0
    static int32_t lGetAllEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0b20
    static int32_t lGetFirstEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0b60
    static int32_t lGetList(lua_State * L);
    // XP2 declaration 0x2cd0c90
    static int32_t lRestoreVisualState(lua_State * L);
    // XP2 declaration 0x2cd0cc0
    static int32_t lSendNotification(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce98d0
    static const char* GetInstanceName() { return "NotificationManager"; }
};

} // namespace GameCore::Lua
