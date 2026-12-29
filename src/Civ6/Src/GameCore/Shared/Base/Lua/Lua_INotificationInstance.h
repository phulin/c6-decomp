#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reporting::Notification { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class INotificationInstance : public GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance> {
public:
    // XP2 declaration 0x2ccf790
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd00c0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd0670
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd00d0
    static int32 lAutoExpires(lua_State * L);
    // XP2 declaration 0x2cd00e0
    static int32 lCanUserDismiss(lua_State * L);
    // XP2 declaration 0x2cd00f0
    static int32 lGetAddedTurn(lua_State * L);
    // XP2 declaration 0x2cd0100
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cd0110
    static int32 lGetEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0120
    static int32 lGetExpireTurn(lua_State * L);
    // XP2 declaration 0x2cd0130
    static int32 lGetGroup(lua_State * L);
    // XP2 declaration 0x2ccfc70
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2ccfcc0
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2ccfd10
    static int32 lGetMessage(lua_State * L);
    // XP2 declaration 0x2cd0140
    static int32 lGetPlayerID(lua_State * L);
    // XP2 declaration 0x2cd0150
    static int32 lGetSeverity(lua_State * L);
    // XP2 declaration 0x2ccfd50
    static int32 lGetSummary(lua_State * L);
    // XP2 declaration 0x2ccfd90
    static int32 lGetTarget(lua_State * L);
    // XP2 declaration 0x2cd0160
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2ccfe10
    static int32 lGetTypeName(lua_State * L);
    // XP2 declaration 0x2cd0170
    static int32 lIsAutoNotify(lua_State * L);
    // XP2 declaration 0x2cd0180
    static int32 lIsDismissed(lua_State * L);
    // XP2 declaration 0x2cd0190
    static int32 lIsExpired(lua_State * L);
    // XP2 declaration 0x2cd01a0
    static int32 lIsLocationValid(lua_State * L);
    // XP2 declaration 0x2cd01b0
    static int32 lIsNeeded(lua_State * L);
    // XP2 declaration 0x2cd01c0
    static int32 lIsTargetValid(lua_State * L);
    // XP2 declaration 0x2cd01d0
    static int32 lIsValidForPhase(lua_State * L);
    // XP2 declaration 0x2cd01e0
    static int32 lIsVisibleInUI(lua_State * L);
    // XP2 declaration 0x2cd01f0
    static int32 lIsIconDisplayable(lua_State * L);
    // XP2 declaration 0x2ccfe70
    static int32 lActivate(lua_State * L);
    // XP2 declaration 0x2ccfed0
    static int32 lGetValue(lua_State * L);
    // XP2 declaration 0x2ccff90
    static int32 lGetIconName(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"

namespace GameCore::Lua {
inline const char * INotificationInstance::GetTypeName() { return "NotificationInstance"; }
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetAddedTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetAddedTurn);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetCount);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetExpireTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetExpireTurn);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetGroup(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetGroup);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetPlayerID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetPlayerID);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetSeverity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetSeverity);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lGetType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::GetType);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsAutoNotify(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsAutoNotify);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsDismissed(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsDismissed);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsIconDisplayable(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsIconDisplayable);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsLocationValid(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsLocationValid);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsTargetValid(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsTargetValid);
}
}
namespace GameCore::Lua {
inline int32 INotificationInstance::lIsVisibleInUI(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Reporting::Notification::Instance::IsVisibleInUI);
}
}

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd00d0
inline int32 INotificationInstance::lAutoExpires(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::AutoExpires);
}

// Linux XP2 RVA 0x2cd00e0
inline int32 INotificationInstance::lCanUserDismiss(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::CanUserDismiss);
}

// Linux XP2 RVA 0x2cd0110
inline int32 INotificationInstance::lGetEndTurnBlocking(lua_State * L) {
    return BasicLuaMethod<GameCore::EndTurnBlockingTypes>(L, &GameCore::Reporting::Notification::Instance::GetEndTurnBlocking);
}

// Linux XP2 RVA 0x2cd0190
inline int32 INotificationInstance::lIsExpired(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsExpired);
}

// Linux XP2 RVA 0x2cd01b0
inline int32 INotificationInstance::lIsNeeded(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsNeeded);
}

// Linux XP2 RVA 0x2cd01d0
inline int32 INotificationInstance::lIsValidForPhase(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsValidForPhase);
}

} // namespace GameCore::Lua
