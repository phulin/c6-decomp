#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationInstance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.parts/Notification.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
namespace GameCore::Lua {
inline void INotificationInstance::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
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
