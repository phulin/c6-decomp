#include "auto/GameCore/Player/NotificationID.inl"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Lua/INotificationInstance.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/EndTurnBlockingTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "auto/GameCore/Reporting/Notification/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Notifications/Types.hpp"
#include "Localization/String.hpp"
#include "GameCore/PlotCoord.hpp"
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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd07e0
int32 INotificationManager::lFindEndTurnBlocking(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    lua_tointeger(L, 2);
    auto& value2 = GameCore::Reporting::Notification::Manager::Edit();
    auto* value3 = value2.Find(value);
    if (value3) {
        GameCore::Lua::INotificationInstance::Push(L, value3);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd08c0
int32 INotificationManager::lDismiss(lua_State * L) {
    int result;
    int result2;
    const auto value = lua_gettop(L);
    if (value == 1) {
        if (GameCore::Lua::CheckScopedInstanceType(L, 1, GameCore::Lua::INotificationInstance::GetTypeName())) {
            auto* instance = GameCore::Lua::INotificationInstance::GetInstance(L, 1, true);
            result = instance && GameCore::Reporting::Notification::Manager::Edit().Activate(instance->GetID());
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = value >= 2 && GameCore::Reporting::Notification::Manager::Edit().Activate(GameCore::Player::NotificationID(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)), lua_tointeger(L, 2)));
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2cd0cc0
int32 INotificationManager::lSendNotification(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        const auto value = lua_tointeger(L, 1);
        auto& instance = GameCore::Player::Manager::GetInstance();
        if (instance.IsValid(static_cast<GameCore::PlayerTypes>(value))) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
            if (lua_istable(L, 3) != 0) {
                GameCore::Lua::Utility::TableToTypedVariantMap(L, 3, &Data::TypedVariantMap());
                auto& value2 = GameCore::Reporting::Notification::Manager::Edit();
                auto* typeValue = value2.FindType(static_cast<GameCore::Notifications::Types>(numberOrHash), static_cast<GameCore::PlayerTypes>(value));
                if (typeValue) {
                    auto& value3 = GameCore::Reporting::Notification::Manager::Edit();
                    value3.Send(static_cast<GameCore::PlayerTypes>(value), *typeValue);
                }
                return 0;
            }
            auto& value4 = GameCore::Reporting::Notification::Manager::Edit();
            auto* typeValue2 = value4.FindType(static_cast<GameCore::Notifications::Types>(numberOrHash), static_cast<GameCore::PlayerTypes>(value));
            if (typeValue2) {
                const auto value5 = lua_tostring(L, 3);
                const auto value6 = lua_tostring(L, 4);
                if (value5) typeValue2->SetMessage(Localization::String(value5));
                if (value6) typeValue2->SetSummary(Localization::String(value6));
                GameCore::PlotCoord plotCoord(luaL_optinteger(L, 5, -9999), luaL_optinteger(L, 6, -9999));
                if (plotCoord.IsValid()) typeValue2->SetLocation(plotCoord);
                auto& value7 = GameCore::Reporting::Notification::Manager::Edit();
                value7.Send(static_cast<GameCore::PlayerTypes>(value), *typeValue2);
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
